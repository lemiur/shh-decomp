#include "AITarget.h"
#include "AIWorldState.h"
#include "SrcCore\GCore\GObjects\AI.h"
#include "StdMemory.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "AIWorkingMemory.h"
#include "AITools.h"
#include "AIMgr.h"
#include "AIActionMgr.h"
#include "AIActionBase.h"
#include "AIDebug.h"
#include "StdDynArray.hpp"
#include <float.h>
#include "StdAssert.h"
#include "ICharacter.h"
#include "AIEvents.h"
#include "AITriggers.h"
#include "AIWeaponTools.h"
#include "AIDatabase.h"
#include "StdCollision.h"
#include "StdMathTrig.h"
#include "GObjects/GO.h"
// include: c:\slayer\PC
#include "HintBoundTypeNames.h"























// GLOBAL: SHH 0x11a9d574
TAIWorldState* TAITarget::s_pDummyWorldState = 0;
// GLOBAL: SHH 0x11a9d578
int TAITarget::s_nDummyWorldStateRefCount = 0;
// Starts without an AI or a target. The first target object also creates the world state they all share.
TAITarget::TAITarget() : m_pAI(0), m_hVisionBlocker(0), m_eTargetSelectionAction(ACTIONTYPE_INVALID), m_dwLastTargetTrackingFlags(TGTTRACK_Normal), m_fNextVisUpdateTime(0.0f), m_vVisiblePosition(0.0f, 0.0f, 0.0f), m_fTargetDistSq(0.0f), m_bPrevWalkableResult(false), m_fNextWalkableCheckTime(0.0f) // FUNCTION: SHH 0x1060ecc0
{
	// The shared planning state lives until the last target is destroyed.
	if (!s_pDummyWorldState)
		s_pDummyWorldState = new TAIWorldState;
	++s_nDummyWorldStateRefCount;


}
// Deletes the shared world state together with the last target object.
TAITarget::~TAITarget() // FUNCTION: SHH 0x1060edf0
{
	if (--s_nDummyWorldStateRefCount == 0)
	{
		delete s_pDummyWorldState;
		s_pDummyWorldState = 0;
	}

}








// Does nothing: the target is not saved.
void TAITarget::Save() // FUNCTION: SHH 0x1060ee50
{

}
// Does nothing: the target is not loaded.
void TAITarget::Load() // FUNCTION: SHH 0x1060ee60
{

}







// Attaches to an AI and resets what its brain knows about the target: not seen, not walkable and infinitely far
// away.
void TAITarget::InitializeTarget(TAI* pAI) // FUNCTION: SHH 0x1060ee70
{
	m_pAI = pAI;

	if (m_pAI)
	{
		// A new owner starts with no sight of its target.

		m_pAI->GetBrain()->Set_TargetVisibleFromEye(false);
		m_pAI->GetBrain()->Set_TargetVisibleFromWeapon(false);


		m_pAI->GetBrain()->Set_TargetVisibilityConfidence(0.0f);


		m_pAI->GetBrain()->Set_TargetIsWalkable(false);
		m_pAI->GetBrain()->Set_DistanceToEnemy(FLT_MAX);

		m_bPrevWalkableResult = false;
		m_fNextWalkableCheckTime = 0.0f;
	}


	m_hVisionBlocker = 0;
	m_fNextVisUpdateTime = 0.0f;
}








// Leaves the AI without a target and asks its brain to choose a new one.
void TAITarget::ClearTarget() // FUNCTION: SHH 0x1060ef40
{
	if (m_pAI)
	{
		m_pAI->GetBrain()->Set_TargetType(TARGET_None);
		m_pAI->GetBrain()->Set_TargetObject(0);
		m_pAI->GetBrain()->Set_TargetIsWalkable(false);
		m_pAI->GetBrain()->Set_TargetPosUpdateTime(0.0f);
	}
	DeselectTargetSelectionAction();


}











// Forgets the characters in the AI's memory that are dead or gone.
void TAITarget::RemoveInvalidCharacterFacts() // FUNCTION: SHH 0x1060efc0
{

	TAIWMFact* pFact = 0;
	TAIWMFact* const* itFact;


	const TArray<TAIWMFact*>& dFacts = m_pAI->GetWorkingMemory()->GetFactList();
	for (itFact = dFacts.Begin(); itFact != dFacts.End(); ++itFact)
	{
		pFact = *itFact;

		// Facts already marked for removal are skipped.

		if (pFact->IsDeleted())
		{
			continue;
		}


		if (pFact->GetFactType() != FACT_Character)
		{
			continue;
		}


		if (TAITools::ObjectIsDead(pFact->GetTargetObject()))
		{
			m_pAI->GetWorkingMemory()->ClearWMFact(pFact);
			continue;
		}
	}
}






// Keeps the AI's target up to date. Drops a target that is dead or gone, and lets the AI's target actions
// choose a new one when the brain asks for it. A new target is set up from scratch, while an old one is only
// followed. Also updates the distance to the target.
void TAITarget::UpdateTarget() // FUNCTION: SHH 0x1060f080
{





	unsigned int nCharacterTargetMask = TARGET_Character;



	EAITargetType eTargetType = m_pAI->GetBrain()->Get_TargetType();

	unsigned int hTarget = m_pAI->GetBrain()->Get_TargetObject();

	ICharacter* pCharacter = 0;
	TAIActionBase* pAction;

	// A dead or vanished character target is dropped, along with every character fact.
	if (eTargetType & nCharacterTargetMask)
	{
		pCharacter = TAITools::GetCharacterObject(hTarget);
		if ((pCharacter && TAITools::ObjectIsDead(pCharacter->id)) || !pCharacter)
		{
			ClearTarget();

			TAIWMFact targetQuery;
			targetQuery.SetFactType(FACT_Character, 1.0f);
			targetQuery.SetTargetObject(0, 1.0f);
			m_pAI->GetWorkingMemory()->ClearWMFacts(targetQuery);
		}
	}


	RemoveInvalidCharacterFacts();






	if (m_pAI->GetBrain()->Get_InvalidateTarget())
	{
		DeselectTargetSelectionAction();
		m_pAI->GetBrain()->Set_InvalidateTarget(false);
	}




	// The current target action is dropped once it is no longer valid.

	if (m_eTargetSelectionAction != ACTIONTYPE_INVALID)
	{
		pAction = TAIMgr::GetActionMgr()->GetAIAction(m_eTargetSelectionAction);

		if (!pAction || !pAction->ValidateAction(m_pAI))
		{
			DeselectTargetSelectionAction();
		}
	}
	EAITargetType ePrevTargetType = m_pAI->GetBrain()->Get_TargetType();
	float fCurTime = TAIMgr::GetElapsedTime();


	if (m_eTargetSelectionAction == ACTIONTYPE_INVALID && m_pAI->GetBrain()->Get_SelectTarget())
	{
		m_eTargetSelectionAction = SelectTargetSelectionAction();
		m_pAI->GetBrain()->Set_SelectTarget(false);
		if (m_eTargetSelectionAction != ACTIONTYPE_INVALID)
		{
			pAction = TAIMgr::GetActionMgr()->GetAIAction(m_eTargetSelectionAction);
			if (pAction)
			{
				AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWTARGETING, m_pAI, "Target", TString("AITarget: \"%s\" selected.", TAITools::ActionNameFromEnum(m_eTargetSelectionAction)));
				pAction->ActivateAction(m_pAI, *s_pDummyWorldState);
			}
		}
		else if (ePrevTargetType != TARGET_None)
		{
			ClearTarget();
			m_pAI->GetBrain()->Set_TargetChangeTime(fCurTime);
		}
	}




	// A target chosen this update is set up from scratch; an old one is only tracked.

	eTargetType = m_pAI->GetBrain()->Get_TargetType();
	if (m_pAI->GetBrain()->Get_TargetChangeTime() == fCurTime)
	{


		hTarget = m_pAI->GetBrain()->Get_TargetObject();
		switch (eTargetType)
		{
		case TARGET_Character:
		case TARGET_Disturbance:
		case TARGET_Object:

			InitializeTarget(m_pAI);
			SetupTargetObject(hTarget);
			TrackTargetPosition();
			break;
		default:


			ClearTarget();
			break;
		}



		m_pAI->GetBrain()->Set_ShotsFiredAtTarget(0);



		m_pAI->GetBrain()->Set_SelectAction(true);
	}



	else if (eTargetType != TARGET_None && m_pAI->GetBrain()->Get_TargetTrackFlags() != TGTTRACK_None)
	{

		TrackTargetPosition();
	}



	m_dwLastTargetTrackingFlags = m_pAI->GetBrain()->Get_TargetTrackFlags();

	// Keep the distance to the target current.

	if (hTarget)
	{
		TVector vTargetPos;
		TAITools::GetObjectPosition(hTarget, vTargetPos);
		TAITools::ApplyVerticalDisregardToPoint(m_pAI, vTargetPos);
		TVector vDelta = TAITools::GetDistanceDelta(m_pAI, vTargetPos, m_pAI->GetPosition());
		m_pAI->GetBrain()->Set_DistanceToEnemy(vDelta.Length());
	}
}








// Returns the cheapest action from the AI's set of target actions whose preconditions hold, or
// ACTIONTYPE_INVALID if there is none. The action chosen here decides which target the AI takes.
EAIActionType TAITarget::SelectTargetSelectionAction() // FUNCTION: SHH 0x1060f6b0
{


	unsigned int nActionSetID = m_pAI->GetBrain()->Get_TargetSelectionActionSetID();
	if (nActionSetID == -1)
	{
		return ACTIONTYPE_INVALID;
	}

	// Pick the cheapest action in the set whose context preconditions hold.

	float fMinimumCost = FLT_MAX;
	EAIActionType eBestAction = ACTIONTYPE_INVALID;
	EAIActionType eAction;
	TAIActionBase* pAction;


	unsigned int nActions = TAIMgr::GetActionMgr()->GetNumAIActions();

	for (unsigned int iAction = 0; iAction < nActions; ++iAction)
	{
		eAction = (EAIActionType)iAction;


		if (!TAIMgr::GetActionMgr()->IsActionInAIActionSet(nActionSetID, eAction))
		{
			continue;
		}



		pAction = TAIMgr::GetActionMgr()->GetAIAction(eAction);
		if (!pAction)
		{
			continue;
		}



		if (pAction->GetActionCost() >= fMinimumCost)
		{
			continue;
		}



		s_pDummyWorldState->ResetWS();
		if (pAction->ValidateContextPreconditions(m_pAI, *s_pDummyWorldState, false))
		{
			eBestAction = eAction;
			fMinimumCost = pAction->GetActionCost();
		}
	}


	return eBestAction;
}








// Stops the current target action, if there is one, and asks the brain to choose a target again.
void TAITarget::DeselectTargetSelectionAction() // FUNCTION: SHH 0x1060f7e0
{



	if (m_eTargetSelectionAction == ACTIONTYPE_INVALID)
	{
		if (m_pAI)
		{
			m_pAI->GetBrain()->Set_SelectTarget(true);
		}

		return;
	}



	TAIActionBase* pAction = TAIMgr::GetActionMgr()->GetAIAction(m_eTargetSelectionAction);
	if (pAction)
	{

		AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWTARGETING, m_pAI, "Target", TString("Deactivating target action \"%s\".", TAITools::ActionNameFromEnum(m_eTargetSelectionAction)));
		pAction->DeactivateAction(m_pAI);
	}





	m_eTargetSelectionAction = ACTIONTYPE_INVALID;

	if (m_pAI)
		m_pAI->GetBrain()->Set_SelectTarget(true);

}







// Copies the target's current position to the AI's brain; for a disturbance, that is the place where it was
// noticed. If the AI relies on its squad, nothing changes while no member can see a target.
void TAITarget::TrackTargetPosition() // FUNCTION: SHH 0x1060f900
{







	unsigned int hTarget = m_pAI->GetBrain()->Get_TargetObject();




	EAITargetType eTargetType = m_pAI->GetBrain()->Get_TargetType();

	TAIWMFact factQuery;

	TAIWMFact* pFact = 0;
	TVector vTargetPos;

	// A squad-tracked target only moves while someone in the squad can see it.
	if (m_pAI->GetBrain()->Get_TargetTrackFlags() == TGTTRACK_Squad && !TAITools::CanMySquadSeeTarget(m_pAI, eTargetType))
		return;

	switch (eTargetType)
	{
	case TARGET_Character:
		if (!TAITools::GetObjectPosition(hTarget, vTargetPos))
		{
			ASSERTMSG(0, "TAITarget::TrackTargetPosition(): Failed to retrieve position of character target.");
			return;
		}
		break;



	case TARGET_Disturbance:

		factQuery.SetFactType(FACT_Disturbance, 1.0f);
		factQuery.SetTargetObject(m_pAI->GetBrain()->Get_TargetObject(), 1.0f);
		pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pFact)
		{
			vTargetPos = pFact->GetPos();
		}
		break;


	case TARGET_Object:
		TAITools::GetObjectPosition(m_pAI->GetBrain()->Get_TargetObject(), vTargetPos);
		break;
	}









	TAITools::ApplyVerticalDisregardToPoint(m_pAI, vTargetPos);

	m_pAI->GetBrain()->Set_TargetPosition(vTargetPos);
	m_pAI->GetBrain()->Set_TargetPosUpdateTime(TAITools::GetElapsedTime());
}






// Works out whether the AI can see its target and stores the result in the brain, with the time and place it
// was last seen. The eyes rely on the AI's memory of the character (90% confidence or more), the weapon on ray
// casts. Seen targets are checked about once a second and unseen ones twice, unless bNoOptimize is set. A dead
// or forgotten target is dropped.
void TAITarget::UpdateVisibility(bool bNoOptimize) // FUNCTION: SHH 0x1060fc30
{

	unsigned int hTarget = m_pAI->GetBrain()->Get_TargetObject();



	if (!hTarget)
	{
		m_pAI->GetBrain()->Set_TargetVisibleFromEye(false);
		m_pAI->GetBrain()->Set_TargetVisibleFromWeapon(false);
		m_pAI->GetBrain()->Set_TargetVisibilityConfidence(0.0f);
		m_pAI->GetBrain()->Set_TargetAudibilityConfidence(0.0f);
		m_pAI->GetBrain()->Set_TargetVisibleRecently(false);
		m_pAI->GetBrain()->Set_TargetLastVisibleTime(0.0f);
	}




	if ((!hTarget || !m_pAI->GetBrain()->Get_TargetVisibleFromEye()) && m_pAI->GetBrain()->Get_TargetLastVisibleTime() != 0.0f)
	{
		HandleTargetNotVisible();
	}




	if (!hTarget || (!bNoOptimize && TAITools::GetElapsedTime() < m_fNextVisUpdateTime))
	{
		return;
	}



	EAITargetType eTargetType = m_pAI->GetBrain()->Get_TargetType();
	unsigned int nTargetFlags = TARGET_Character | TARGET_Disturbance;
	if (eTargetType & nTargetFlags)
	{
		IObject* pCharacter = TGO::GetObject(hTarget, false);
		if (pCharacter && TAITools::ObjectIsDead(pCharacter->id))
		{
			ClearTarget();
			return;
		}
	}



	TVector vTargetPos;
	TAITools::GetObjectPosition(hTarget, vTargetPos);
	TAITools::ApplyVerticalDisregardToPoint(m_pAI, vTargetPos);
	TVector vVisiblePos(0.0f, 0.0f, 0.0f);



	m_fTargetDistSq = (vTargetPos - m_pAI->GetPosition()).LengthSquared();

	bool bTargetWasVisibleFromWeapon = m_pAI->GetBrain()->Get_TargetVisibleFromWeapon();
	bool bTargetWasVisibleFromEye = m_pAI->GetBrain()->Get_TargetVisibleFromEye();

	float fSightDist = m_pAI->GetSightRange();
	float fSightDistSq = fSightDist * fSightDist; // Original quirk: the ray loop computes the squared range again.
	bool bTargetVisibleFromEye = false;
	bool bTargetVisibleFromWeapon = false;
	float fVisibilityConfidence = 0.0f;
	float fAudibleConfidence = 0.0f;
	float fCurrentTime = TAITools::GetElapsedTime();



	if (eTargetType == TARGET_Character)
	{
		TAIWMFact charFactQuery;
		charFactQuery.SetFactType(FACT_Character, 1.0f);
		charFactQuery.SetTargetObject(hTarget, 1.0f);
		TAIWMFact* pCharFact = m_pAI->GetWorkingMemory()->FindWMFact(charFactQuery);

		if (pCharFact)
		{
			fVisibilityConfidence = 0.0f;
			if (pCharFact->IsSet(TAIWMFact::FACTMASK_Stimulus))
			{
				fVisibilityConfidence = pCharFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus);
				if (fVisibilityConfidence >= 0.9f)
				{
					bTargetVisibleFromEye = true;
				}
			}
			vVisiblePos = pCharFact->GetPos();
		}
		else
		{
			ClearTarget();
			return;
		}

		TAIWMFact charDisturbQuery;
		charDisturbQuery.SetFactType(FACT_Disturbance, 1.0f);
		charDisturbQuery.SetTargetObject(hTarget, 1.0f);
		TAIWMFact* pCharSoundFact = m_pAI->GetWorkingMemory()->FindWMFact(charDisturbQuery);
		fAudibleConfidence = 0.0f;
		if (pCharSoundFact && pCharSoundFact->IsSet(TAIWMFact::FACTMASK_Stimulus))
		{
			fAudibleConfidence = pCharSoundFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus);
		}
	}











	else if (eTargetType == TARGET_Disturbance)
	{
		TAIWMFact factDisturbanceQuery;
		factDisturbanceQuery.SetFactType(FACT_Disturbance, 1.0f);
		factDisturbanceQuery.SetTargetObject(hTarget, 1.0f);
		TAIWMFact* pDisturbanceFact = m_pAI->GetWorkingMemory()->FindWMFact(factDisturbanceQuery);
		if (pDisturbanceFact && pDisturbanceFact->IsSet(TAIWMFact::FACTMASK_Stimulus))
		{
			fVisibilityConfidence = pDisturbanceFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus);
			fAudibleConfidence = fVisibilityConfidence;
			if (fVisibilityConfidence >= 0.9f)
			{
				bTargetVisibleFromEye = true;
			}
		}
	}




	if (eTargetType == TARGET_Object)
	{
		if (TAITools::GetObjectPosition(m_pAI->GetBrain()->Get_TargetObject(), vTargetPos))
		{
			bTargetVisibleFromEye = true;
			fVisibilityConfidence = 1.0f;
			fAudibleConfidence = 1.0f;
			vVisiblePos = vTargetPos;
		}
	}



	if (bTargetVisibleFromEye)
	{
		TCollision coll; // Original quirk: the sight rays no longer use this collision result.
		IObject* pHitObject = NULL; // Original quirk: the hit object is also unused.
		float fRayDistance = fSightDist;
		TArray<TVector> dObjectExtents;
		TVector vFromHead, vFromWeapon;
		m_pAI->m_debugLines.Clear();
		bTargetVisibleFromWeapon = false;

		vFromHead = TGO::GetEyeLocation(m_pAI->m_pCharacter);
		vFromWeapon = TAIWeaponTools::GetWeaponVisiblityPosition(m_pAI);

		if (TAITools::GetObjectExtents(hTarget, dObjectExtents, vFromHead))
		{









			ASSERT(dObjectExtents.Length() < 100);

			for (unsigned int iTestPoint = 0; iTestPoint < dObjectExtents.Length(); ++iTestPoint)
			{
				TVector& vTestPoint = dObjectExtents.At(iTestPoint);
				TVector vBetween;
				vBetween = vTestPoint - vFromHead;
				if (vBetween.LengthSquared() < fSightDist * fSightDist)
				{
					fRayDistance = vBetween.Length();
				}
				else
				{
					continue;
				}

				TVector vTo;
				vTo = vFromHead + vBetween.Normal() * fRayDistance;

				if (TAITools::TargetVisibleFrom(m_pAI, &vFromHead, &vTo, NULL, hTarget) ||
				    TAITools::TargetVisibleFrom(m_pAI, &vFromWeapon, &vTo, NULL, hTarget))
				{
					vVisiblePos = vTestPoint;
					bTargetVisibleFromWeapon = true;
					break;
				}
			}
		}
	}
















	if ((bTargetWasVisibleFromWeapon && !bTargetVisibleFromWeapon) || (bTargetWasVisibleFromEye && !bTargetVisibleFromEye))
	{
		m_pAI->GetBrain()->Set_SelectAction(true);
	}




	m_pAI->GetBrain()->Set_TargetVisibleFromEye(bTargetVisibleFromEye);
	m_pAI->GetBrain()->Set_TargetVisibleFromWeapon(bTargetVisibleFromWeapon);
	m_pAI->GetBrain()->Set_TargetVisibilityConfidence(fVisibilityConfidence);
	m_pAI->GetBrain()->Set_TargetAudibilityConfidence(fAudibleConfidence);



	if (bTargetVisibleFromWeapon || bTargetVisibleFromEye)
	{
		m_vVisiblePosition = vVisiblePos;

		if (!m_pAI->GetBrain()->Get_TargetVisibleFromEye())
		{
			m_pAI->GetBrain()->Set_SelectAction(true);
		}

		m_pAI->GetBrain()->Set_TargetLastVisiblePosition(vTargetPos);
		if (m_pAI->GetBrain()->Get_TargetFirstThreatSeenTime() == 0.0f)
		{
			m_pAI->GetBrain()->Set_TargetFirstThreatSeenTime(fCurrentTime);
			m_pAI->GetEvents()->HandleEvent(AIEVENT_FirstThreatSpotted, (void*)hTarget);
		}






		m_pAI->GetBrain()->Set_TargetLastVisibleTime(fCurrentTime);
		m_pAI->GetBrain()->Set_TargetVisibleRecently(true);

		m_fNextVisUpdateTime = TAITools::GetElapsedTime() + 1.0f * m_pAI->GetBrain()->Get_OptimizationDelayFactor();
	}
	else
	{
		m_fNextVisUpdateTime = TAITools::GetElapsedTime() + m_pAI->GetBrain()->Get_OptimizationDelayFactor() * 0.5;
	}





	if (TAITools::GetElapsedTime() > m_fNextWalkableCheckTime)
	{
		bool bWalkable = m_pAI->IsWalkable(vTargetPos, NULL, true, 0.0f);
		if (bWalkable && !m_bPrevWalkableResult)
		{
			m_pAI->GetBrain()->Set_SelectAction(true);
		}
		m_bPrevWalkableResult = bWalkable;
		m_pAI->GetBrain()->Set_TargetIsWalkable(bWalkable);
		m_fNextWalkableCheckTime = TAITools::GetElapsedTime() + TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->fTargetWalkableOptimizeTime;
	}






	if (m_pAI->GetBrain()->Get_TargetLastVisibleTime() < TAITools::GetElapsedTime() - m_pAI->GetAttributes()->Get_TargetRecentlyVisibleTime())
	{
		if (m_pAI->GetBrain()->Get_TargetVisibleRecently())
		{
			m_pAI->GetBrain()->Set_SelectAction(true);
		}
		m_pAI->GetBrain()->Set_TargetVisibleRecently(false);
	}




}









// Lowers the AI's awareness when its target has been out of sight for long enough: from alert to suspicious,
// and later to relaxed. Only for AIs whose attributes allow it.
void TAITarget::HandleTargetNotVisible() // FUNCTION: SHH 0x10610f50
{


	if (m_pAI->GetAttributes()->Get_AutoDecayAwareness())
	{
		float fTimeNotVisible = TAITools::GetElapsedTime() - m_pAI->GetBrain()->Get_TargetLastVisibleTime();
		float fDecayTimeAlert = m_pAI->GetAttributes()->Get_AwarenessDecayTimeWhenAlert();
		float fDecayTimeSuspicious = m_pAI->GetAttributes()->Get_AwarenessDecayTimeWhenSuspicious();

		if (m_pAI->GetBrain()->Get_Awareness() == AWARE_Alert && fDecayTimeAlert > 0.0)
		{
			if (fTimeNotVisible > fDecayTimeAlert)
			{
				m_pAI->GetBrain()->Set_Awareness(AWARE_Suspicious);
			}
		}
		else if (m_pAI->GetBrain()->Get_Awareness() == AWARE_Suspicious && fDecayTimeSuspicious > 0.0)
		{
			if (fTimeNotVisible > fDecayTimeSuspicious)
			{
				m_pAI->GetBrain()->Set_Awareness(AWARE_Relaxed);
			}
		}
	}
}







// Makes hObject the brain's target and stores the target before it as the previous one. UpdateTarget() calls
// this when the brain already has the new target, so the previous one is lost: both end up the same.
void TAITarget::SetupTargetObject(unsigned int hObject) // FUNCTION: SHH 0x10611080
{

	m_pAI->GetBrain()->Set_PreviousTargetObject(m_pAI->GetBrain()->Get_TargetObject());
	m_pAI->GetBrain()->Set_TargetObject(hObject);

	AI_DEBUG_MSG(AIDEBUG_FLAG_SHOWTARGETING, m_pAI, "Target", TString("Setting up new target \"%s\".", TAITools::GetObjectName(hObject)));

}








// Lists the target, the action that found it, how well it is seen and how it is tracked, for the AI debug text.
void TAITarget::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x10611160
{


	if (!pAI)
	{
		text.Add("WARNING: AITarget not initialized.");
		return;
	}



	unsigned int hTarget = pAI->GetBrain()->Get_TargetObject();
	if (hTarget)
	{

		bool bVisible = pAI->GetBrain()->Get_TargetVisibleFromWeapon();


		const char* szObjectName = TAITools::GetObjectName(hTarget);
		if (szObjectName)
			text.Add(TString("Current Target: %s %d (%s)", szObjectName, hTarget, bVisible ? "Visible" : "Not Visible"));
		else
			text.Add(TString("Current Target: Name N/A %d (%s)", hTarget, bVisible ? "Visible" : "Not Visible"));
	}
	else
	{
		text.Add(TString("Current Target: None"));
	}


	text.Add(TString("Found via: %s", TAITools::ActionNameFromEnum(m_eTargetSelectionAction)));

	text.Add(TString("Last Visible at: %.2f", pAI->GetBrain()->Get_TargetLastVisibleTime()));
	text.Add(TString("Visible Recently: %s", pAI->GetBrain()->Get_TargetVisibleRecently() ? "Yes" : "No"));
	text.Add(TString("Visible From Eye: %s", pAI->GetBrain()->Get_TargetVisibleFromEye() ? "Yes" : "No"));
	text.Add(TString("Visible From Wep: %s", pAI->GetBrain()->Get_TargetVisibleFromWeapon() ? "Yes" : "No"));



	if (pAI->GetBrain()->Get_TargetTrackFlags() & TGTTRACK_Normal)
	{
		text.Add("Target Tracking: Normal/On");
	}
	else if (pAI->GetBrain()->Get_TargetTrackFlags() & TGTTRACK_Squad)
	{
		text.Add("Target Tracking: Squad");
	}
	else
	{
		text.Add("Target Tracking: None");
	}
}
