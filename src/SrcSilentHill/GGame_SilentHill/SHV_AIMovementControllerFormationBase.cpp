#include "RenderAPI.h"
#include "SHV_AIMovementControllerFormationBase.h"
#include "AIDatabase.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "../../SrcCore/GCore/AISquad.h"
#include "../../SrcCore/GCore/AIMovement.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/IAIHint.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "ScriptCharacter.h"
#include "ICharacter.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
// GLOBAL: SHH 0x11debf00
TAIMovementControllerFormationBase::TSortRef_DotToAlignment TAIMovementControllerFormationBase::s_sortRef_DotToAlignment;

// GLOBAL: SHH 0x11debf10
TAIMovementControllerFormationBase::TSortRef_NearestToPoint TAIMovementControllerFormationBase::s_sortRef_NearestToPoint;





























// Starts inactive and without a leader, and asks to be told when the AI database is reloaded. By default, the
// leader waits for members that lag behind.
TAIMovementControllerFormationBase::TAIMovementControllerFormationBase() // FUNCTION: SHH 0x10e06fb0
	: m_bIsActive(false), m_hFormationLeader(0), m_bPausingForStragglers(false),
	  m_fPausingForStragglersTime(0.0f), m_bWaitForStragglers(true)
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
	s_sortRef_DotToAlignment.pFormationInstance = this;
	s_sortRef_DotToAlignment.pFormationInstance = this; // The original repeats this assignment.
}
TAIMovementControllerFormationBase::~TAIMovementControllerFormationBase() // FUNCTION: SHH 0x10e070d0
{
}






// Has the derived class define the slots of the formation, sorts them by how close they are to the center line,
// and reads the optional script that can forbid the formation. Returns false if no slots were defined.
bool TAIMovementControllerFormationBase::Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement) // FUNCTION: SHH 0x10e07190
{
	if (!Parent::Initialize(pAI, xmlData, pMovement))
		return false;




	DefineFormation();
	if (m_dFormationSectors.Length() == 0)
		return false;




	m_dSortedSectorIndices.Clear();
	for (unsigned short iSector = 0; iSector < m_dFormationSectors.Length(); ++iSector)
		m_dSortedSectorIndices.Add(iSector);


	m_dSortedSectorIndices.Sort(FormationSectorSort_DotToAlignment);

	Reset();

	const TXMLCustomField* pFieldCondition = m_xmlData.GetCustomField(TIDStringLiteral("ConditionScript"));
	const TXMLCustomField* pFieldConditionArg = m_xmlData.GetCustomField(TIDStringLiteral("ConditionScriptArg"));
	if (pFieldCondition)
	{
		m_conditionScript = TIDString(pFieldCondition->GetAsString());
		if (pFieldConditionArg)
			m_conditionScriptArg = TIDString(pFieldConditionArg->GetAsString());
	}

	return true;
}










// Does nothing: the formation keeps its settings when the AI database is reloaded.
void TAIMovementControllerFormationBase::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10e07440
{
}
// Returns true if an AI on the nav mesh heads to within 48 units of the leader's goal and its hint allows it.
bool TAIMovementControllerFormationBase::IsValidParticipant(TAI* pAI, const TVector& vLeaderDest) // FUNCTION: SHH 0x10e07450
{
	if (!pAI->GetCharacter()->GetNearestFace().IsValid())
		return false;
	if (!pAI->GetMovement()->IsMoving())
		return false;
	TAIStateBase* pState = pAI->GetActiveState(static_cast<EAIState>(0));
	if (!pState || pState->GetStatus() != 0)
		return false;
	if (!TAITools::DistanceWithinThreshold(pAI, pAI->GetBrain()->Get_DestPos(), vLeaderDest, 48.0f))
		return false;
	IAIHint* pHint = pAI->GetBrain()->Get_DestinationHint();
	if (pHint && !pHint->AllowFormationsDuringTask())
		return false;
	return true;
}


























































// Finds the slot that is assigned to this AI. Returns false and leaves iSector alone if it has none.
bool TAIMovementControllerFormationBase::GetOccupiedSector(unsigned int hAI, short& iSector) const // FUNCTION: SHH 0x10e07590
{


	TArray<TFormationSector>::const_iterator it;
	int iIndex = -1;
	for (it = m_dFormationSectors.Begin(); it != m_dFormationSectors.End(); ++it)
	{
		++iIndex;
		const TFormationSector& sector = *it;
		if (sector.m_hOccupant == hAI)
		{
			iSector = static_cast<short>(iIndex);
			return true;
		}
	}

	return false;
}
// Leads or follows in the squad's formation. Stays out of it if the AI is alone or a script forbids it.
unsigned int TAIMovementControllerFormationBase::Evaluate(bool bControllersBypassed) // FUNCTION: SHH 0x10e07610
{
	TAISquad* pCurrentSquad = m_pAI->GetCurrentSquad();
	if (!pCurrentSquad || pCurrentSquad->GetNumSquadMembers() <= 1)
	{
		Reset();
		return 1;
	}

	TAIMovementControllerFormationBase* pLeader = GetActiveControllerForSquad(m_eController, pCurrentSquad, NULL);
	TAIMovementControllerFormationBase* pFormController = pLeader ? pLeader : this;
	if (m_conditionScript.ToUlong() != 0)
	{
		TScriptData_FormationAllowQuery query;
		query.m_allow = true;
		query.m_formationName = pFormController->m_conditionScriptArg;
		if (m_pAI->GetCharacter()->m_script->Script_ExecuteScript(pFormController->m_conditionScript, &query) && !query.m_allow)
		{
			if (m_bIsActive)
				Reset();
			return 1;
		}
	}

	if (pLeader && pLeader != this)
		return EvaluateAsFollower(pCurrentSquad, pLeader);
	return EvaluateAsLeader(pCurrentSquad);
}



// Steers a member to its slot: first to the center, then on to the front edge, where it stops. If the slot lies
// behind the member, the slot's flags can make the member wait where it is or walk on by itself instead of
// turning back. Returns "pass" for an AI without a slot.
unsigned int TAIMovementControllerFormationBase::EvaluateAsFollower(TAISquad* pSquad, TAIMovementControllerFormationBase* pController) // FUNCTION: SHH 0x10e077d0
{



	unsigned int hLeader = pController->GetFormationLeader();

	TArray<TFormationSector>& dSectors = pController->GetConfiguration();
	for (int iSector = 0; iSector < dSectors.Length(); ++iSector)
	{
		TFormationSector& sector = dSectors.At(iSector);
		if (sector.m_hOccupant == m_pAI->GetHOBJECT())
		{





			if (sector.IsSet(0x40) && SectorIsBehindMember(hLeader, iSector, m_pAI))
			{
				if (sector.IsSet(0x80))
				{
					m_pAI->GetBrain()->Set_MovementDir(TVector::ZERO);
					return CONTROLLERFLAG_BypassAll;
				}
				else
					return CONTROLLERFLAG_Pass;
			}






			TVector vSectorCenter = pController->GetSectorWorldPosition(hLeader, iSector, Center);
			TVector vSectorTop = pController->GetSectorWorldPosition(hLeader, iSector, Center_Top);



			const TVector& vMyPos = m_pAI->GetPosition();
			m_pAI->GetOrientationPlane().ProjectPoint(vSectorCenter);
			m_pAI->GetOrientationPlane().ProjectPoint(vSectorTop);

			TVector vToSectorCenter = vSectorCenter - vMyPos;
			float fDistToCenterSq = vToSectorCenter.LengthSquared();

			TVector vToSectorTop = vSectorTop - vMyPos;
			float fDistToTopSq = vToSectorTop.LengthSquared();

			float fArrivalThresholdSq = sector.m_fSectorLength * 0.5;
			fArrivalThresholdSq *= fArrivalThresholdSq;

			if (fDistToCenterSq > fArrivalThresholdSq)
			{
				m_pAI->GetMovement()->SetMovementDest(vSectorCenter, false);
				return CONTROLLERFLAG_BypassControllers | CONTROLLERFLAG_DestinationOverriden;
			}
			else if (fDistToTopSq > fArrivalThresholdSq)
			{
				m_pAI->GetMovement()->SetMovementDest(vSectorTop, false);
				return CONTROLLERFLAG_BypassControllers | CONTROLLERFLAG_DestinationOverriden;
			}
			else
			{
				m_pAI->GetBrain()->Set_MovementDir(TVector::ZERO);
				return CONTROLLERFLAG_BypassAll;
			}
		}
	}

	return CONTROLLERFLAG_Pass;
}



#include "../../SrcCore/GCore/AIMovementControllerAvoidCharacters.h"
#include "AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include <float.h>

// As best leader, starts the formation unless near its goal, gives members free slots that they can walk
// straight to, and stops for stragglers. After 2 seconds of waiting, the slots are assigned anew.
unsigned int TAIMovementControllerFormationBase::EvaluateAsLeader(TAISquad* pSquad) // FUNCTION: SHH 0x10e07b30
{
	const TVector& vLeaderDest = m_pAI->GetBrain()->Get_DestPos();
	const TArray<TAI*>& dSquadMembers = pSquad->GetSquadMembers();
	bool bWasActive = m_bIsActive;
	if (!m_bIsActive)
	{
		if (m_pAI->GetMovement()->IsMoving() && m_pAI->GetBrain()->Get_DistanceToDest() < 240.0)
			return CONTROLLERFLAG_Pass;
		if (VerifyBestLeader(m_pAI))
			m_bIsActive = true;
	}

	if (m_bIsActive)
	{
		UpdateFormationMatrix(m_hFormationLeader, true);

		bool bInvalidParticipant = false;
		for (unsigned int i = 0; i < m_dCharactersInFormation.Length(); ++i)
		{
			ICharacter* pMember = TAITools::FastCharacterCast(m_dCharactersInFormation[i]);
			if (!pMember || !IsValidParticipant(pMember->GetAI(), vLeaderDest))
			{
				bInvalidParticipant = true;
				break;
			}
		}

		if (!bWasActive || bInvalidParticipant || (m_bPausingForStragglers && m_fPausingForStragglersTime > 2.0))
		{
			ICharacter* pLeader = TAITools::FastCharacterCast(m_hFormationLeader);
			const TVector& vLeaderPos = pLeader->Mtx_GetPosition();
			int nAssigned = 0;

			ResetConfiguration();
			m_dCharactersInFormation.Clear();
			UpdateFormationMatrix(m_hFormationLeader, false);

			static TArray<TAI*> dParticipants;
			dParticipants.Reserve(8);
			dParticipants.Clear();

			TVector vNearest(0.0f, 0.0f, 0.0f);
			float fNearestDistSq = FLT_MAX;
			TArray<TAI*>::const_iterator it;
			for (it = dSquadMembers.Begin(); it != dSquadMembers.End(); ++it)
			{
				TAI* pParticipant = *it;
				if (pParticipant->GetHOBJECT() == m_hFormationLeader)
					continue;
				if (!IsValidParticipant(pParticipant, vLeaderDest))
					continue;

				float fDistSq = (vLeaderPos - pParticipant->GetPosition()).LengthSquared();
				if (fDistSq < fNearestDistSq)
				{
					fNearestDistSq = fDistSq;
					vNearest = pParticipant->GetPosition();
				}
				dParticipants.Add(pParticipant);
			}

			if (dParticipants.Length() < 1)
			{
				Reset();
				return CONTROLLERFLAG_Pass;
			}

			TVector vShiftDelta = vLeaderPos - vNearest;
			s_sortRef_NearestToPoint.vPointWorld = vLeaderPos;
			s_sortRef_NearestToPoint.vShiftDelta = vShiftDelta;
			dParticipants.Sort(ParticipantSort_NearestToPoint);

			for (it = dParticipants.Begin(); it != dParticipants.End(); ++it)
			{
				TAI* pParticipant = *it;
				unsigned int hParticipant = TAITools::GetAIObjectID(pParticipant);
				TVector vShiftPeg = pParticipant->GetPosition() + vShiftDelta;

				short iOccupiedSector;
				if (GetOccupiedSector(pParticipant, iOccupiedSector))
					continue;

				TVector vPegToLeader = vLeaderPos - vShiftPeg;
				float fBestDistSq = FLT_MAX;
				float fBestDot = -1.0f;
				int iBestSector = -1;
				for (unsigned short i = 0; i < m_dSortedSectorIndices.Length(); ++i)
				{
					unsigned int iSector = m_dSortedSectorIndices[i];
					TFormationSector& sector = m_dFormationSectors.At(iSector);
					if (sector.m_hOccupant)
						continue;
					if (sector.IsSet(1) && iSector >= dParticipants.Length())
						continue;

					TVector vSectorPosition = GetSectorWorldPosition(m_hFormationLeader, iSector, Center);

					float fDot = FLT_MAX;
					if (sector.IsSet(2))
					{
						TVector vSectorToLeader = vLeaderPos - vSectorPosition;
						fDot = vSectorToLeader.Normal() ^ vPegToLeader.Normal();
						if (fDot < fBestDot)
							continue;
					}

					float fDistSq = FLT_MAX;
					if (sector.IsSet(4))
					{
						fDistSq = (vSectorPosition - pParticipant->GetPosition()).LengthSquared();
						if (fDistSq >= fBestDistSq)
							continue;
					}

					if (!TAIMgr::GetPathFinder()->StraightPathExists(pParticipant, vSectorPosition, NULL, NULL))
						continue;

					iBestSector = iSector;
					if (sector.IsSet(2))
						fBestDot = fDot;
					if (sector.IsSet(4))
						fBestDistSq = fDistSq;

					if (sector.IsSet(0x10))
					{
						float fDistToSectorSq = (vSectorPosition - pParticipant->GetPosition()).LengthSquared();
						float fSectorRadiusSq = MMax(sector.m_fSectorLength, sector.m_fSectorWidth);
						fSectorRadiusSq *= fSectorRadiusSq;
						if (fDistToSectorSq < fSectorRadiusSq)
							break;
					}
					if (sector.IsSet(8))
						break;
				}

				if (iBestSector >= 0)
				{
					++nAssigned;
					m_dCharactersInFormation.Add(hParticipant);
					m_dFormationSectors.At(iBestSector).m_hOccupant = hParticipant;
				}
			}

			if (nAssigned == 0)
			{
				Reset();
				return CONTROLLERFLAG_Pass;
			}
		}

		if (m_bWaitForStragglers)
		{
			m_bPausingForStragglers = false;
			m_dStragglers.Clear();
			for (short iSector = 0; iSector < m_dFormationSectors.Length(); ++iSector)
			{
				TFormationSector& sector = m_dFormationSectors.At(iSector);
				ICharacter* pMember = TAITools::FastCharacterCast(sector.m_hOccupant);
				if (pMember)
				{
					TVector vSectorWorldPosition = GetSectorWorldPosition(m_hFormationLeader, iSector, Center);
					TAIMovementControllerAvoidCharacters* pAvoidController = static_cast<TAIMovementControllerAvoidCharacters*>(pMember->GetAI()->GetMovement()->GetMovementController(MOVEMENTCONTROLLER_AvoidCharacters));
					if (pAvoidController && pAvoidController->IsQueueing())
						continue;
					if (sector.IsSet(0x40) && SectorIsBehindMember(m_hFormationLeader, iSector, pMember->GetAI()))
						continue;

					float fHalfLength = sector.m_fSectorLength * 0.5;
					const TVector& vMemberPos = pMember->Mtx_GetPosition(); // R36: unused, the distance below reads the position again
					pMember->GetAI()->GetOrientationPlane().ProjectPoint(vSectorWorldPosition);
					float fDistSq = (vSectorWorldPosition - pMember->Mtx_GetPosition()).LengthSquared();
					if (fDistSq > fHalfLength * fHalfLength)
					{
						m_bPausingForStragglers = true;
						m_dStragglers.Add(pMember->GetID());
						if (!TAIMgr::GetPathFinder()->StraightPathExists(pMember->GetAI(), vSectorWorldPosition, NULL, NULL))
						{
							m_fPausingForStragglersTime = FLT_MAX;
							return CONTROLLERFLAG_BypassControllers;
						}
					}
				}
			}
		}

		if (m_bPausingForStragglers)
		{
			m_fPausingForStragglersTime += TAITools::GetLastDelta();
			m_pAI->GetBrain()->Set_MovementDir(TVector::ZERO);
			return CONTROLLERFLAG_BypassAll;
		}
		else
		{
			m_fPausingForStragglersTime = 0.0f;
			return CONTROLLERFLAG_BypassControllers;
		}
	}

	return CONTROLLERFLAG_Pass;
}






































































































































































// Returns true if the AI has already passed the slot, that is, if it stands between the slot's front edge and
// the origin of the formation.
bool TAIMovementControllerFormationBase::SectorIsBehindMember(unsigned int hLeader, short iSectorIndex, TAI* pAI) // FUNCTION: SHH 0x10e08dd0
{
	TFormationSector& sector = m_dFormationSectors.At(iSectorIndex);
	TVector vSectorCenter = GetSectorWorldPosition(hLeader, iSectorIndex, Center_Top);
	ICharacter* pLeader = TAITools::FastCharacterCast(m_hFormationLeader);
	if (!pLeader)
		return false;
	const TVector& vLeaderPos = pLeader->Mtx_GetPosition();
	TVector vFormationToAI = m_formationMtx.rl - pAI->GetPosition();
	vFormationToAI.Normalize();
	TVector vSectorToAI = vSectorCenter - pAI->GetPosition();
	vSectorToAI.Normalize();
	if ((vFormationToAI ^ vSectorToAI) < 0.0f)
		return true;
	return false;
}
void TAIMovementControllerFormationBase::NotifyBypassed() // FUNCTION: SHH 0x10e08eb0
{
	Reset();
}

// Puts the formation's origin at the character, facing the place it moves to, or its target if it stands still.
// With bInterp set, a turn of more than about 25 degrees is made in steps of a tenth; smaller turns are taken
// over at once.
void TAIMovementControllerFormationBase::UpdateFormationMatrix(unsigned int hRelativeTo, bool bInterp) // FUNCTION: SHH 0x10e08ed0
{


	ICharacter* pChar = TAITools::FastCharacterCast(hRelativeTo);
	ASSERT(pChar);




	TVector vDest;
	if (pChar->GetAI()->GetMovement()->IsMoving())
		vDest = pChar->GetAI()->GetMovement()->GetMovementDest();
	else
		vDest = pChar->GetAI()->GetBrain()->Get_TargetPosition();

	pChar->GetAI()->GetOrientationPlane().ProjectPoint(vDest);
	TVector vTargetPos = (vDest - pChar->Mtx_GetPosition()).Normal();
	TMatrix4 mNewMtx;
	mNewMtx.rz = vTargetPos;
	mNewMtx.rx = TVector::UNITY % mNewMtx.rz;
	mNewMtx.ry = mNewMtx.rz % mNewMtx.rx;
	mNewMtx.rl = pChar->Mtx_GetPosition();

	if (!bInterp || (m_formationMtx.rl.x == 0.0 && m_formationMtx.rl.y == 0.0 && m_formationMtx.rl.z == 0.0))
	{
		m_formationMtx = mNewMtx;
	}
	else if ((m_formationMtx.rz ^ mNewMtx.rz) < 0.9f)
	{
		TRotator prevRotation(m_formationMtx);
		TRotator nextRotation(mNewMtx);
		TRotator adjusted = prevRotation.Interpolate(nextRotation, 0.1f);
		m_formationMtx.Set(adjusted.ToMatrix4(1, 2, 3));
		m_formationMtx.rl = mNewMtx.rl;
	}
	else
	{
		m_formationMtx = mNewMtx;
	}
}






















































// Returns true and makes this AI the leader if, of all squad members that can take part, it is nearest to its
// goal. Some formations accept only the squad's leader. Fails as long as a squad member has not been set up
// completely.
bool TAIMovementControllerFormationBase::VerifyBestLeader(TAI* pAI) // FUNCTION: SHH 0x10e09390
{
	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (!pSquad)
	{
		return false;
	}
	const TArray<TAI*>& dSquadMembers = pSquad->GetSquadMembers();
	const TVector& vDest = pAI->GetBrain()->Get_DestPos();
	float fBestDist = FLT_MAX;
	TAI* pBestLeader = NULL;
	TAI* const* ppMember;
	for (ppMember = dSquadMembers.Begin(); ppMember != dSquadMembers.End(); ++ppMember)
	{
		TAI* pMember = *ppMember;
		if (!pMember->GetCharacter()->m_hackInitialized)
			return false;
		if (!IsValidParticipant(pMember, vDest))
			continue;
		if (m_dFormationSectors.At(0).IsSet(0x20) && pMember != pSquad->GetSquadLeader()) // NOTE: the flag name is not recorded.
			continue;
		float fDist = pMember->GetBrain()->Get_DistanceToDest();
		if (fDist < fBestDist)
		{
			fBestDist = fDist;
			pBestLeader = pMember;
		}
	}
	if (pBestLeader != pAI)
		return false;
	m_hFormationLeader = TAITools::GetAIObjectID(pAI);
	return true;
}
TVector TAIMovementControllerFormationBase::FormationLocalToWorld(unsigned int hRelativeTo, const TVector& vLocal) const // FUNCTION: SHH 0x10e09510
{
	const TMatrix4& mtx = GetFormationAlignmentMatrix(hRelativeTo);
	TVector vWorld = mtx * vLocal;
	return vWorld;
}
TVector TAIMovementControllerFormationBase::GetSectorWorldPosition(unsigned int hRelativeTo, short iSector, ESectorPosition ePos) const // FUNCTION: SHH 0x10e095a0
{
	ASSERT(hRelativeTo);



	return FormationLocalToWorld(hRelativeTo, GetSectorLocalPosition(hRelativeTo, iSector, ePos));
}

// Returns the center, a corner or the middle of the front or back edge of a slot, in formation space.
TVector TAIMovementControllerFormationBase::GetSectorLocalPosition(unsigned int hRelativeTo, short iSector, ESectorPosition ePos) const // FUNCTION: SHH 0x10e09620
{




	TFormationSector sector = m_dFormationSectors.At(iSector);
	const TVector& vCenter = sector.m_vCenter;
	float fWidth = sector.m_fSectorWidth;
	float fLength = sector.m_fSectorLength;
	float fXOffset;
	float fZOffset;
	switch (ePos)
	{
	case Corner_TopLeft:
		fXOffset = vCenter.x - fWidth * 0.5f;
		fZOffset = vCenter.z + fLength * 0.5f;
		break;
	case Corner_TopRight:
		fXOffset = vCenter.x + fWidth * 0.5f;
		fZOffset = vCenter.z + fLength * 0.5f;
		break;
	case Corner_BottomLeft:
		fXOffset = vCenter.x - fWidth * 0.5f;
		fZOffset = vCenter.z - fLength * 0.5f;
		break;
	case Corner_BottomRight:
		fXOffset = vCenter.x + fWidth * 0.5f;
		fZOffset = vCenter.z - fLength * 0.5f;
		break;
	case Center:
		fXOffset = vCenter.x;
		fZOffset = vCenter.z;
		break;
	case Center_Top:
		fXOffset = vCenter.x;
		fZOffset = vCenter.z + fLength * 0.5f;
		break;
	case Center_Bottom:
		fXOffset = vCenter.x;
		fZOffset = vCenter.z - fLength * 0.5f;
		break;
	}

	return TVector(fXOffset, 0.0f, fZOffset);
}








// Returns the active formation controller of the first squad member that has one, or null. pIgnoreAI is
// skipped.
TAIMovementControllerFormationBase* TAIMovementControllerFormationBase::GetActiveControllerForSquad(EAIMovementController eController, TAISquad* pSquad, TAI* pIgnoreAI) // FUNCTION: SHH 0x10e098a0
{
	if (!pSquad)
	{
		return NULL;
	}

	const TArray<TAI*>& dMembers = pSquad->GetSquadMembers();


	for (TAI* const* ppMember = dMembers.Begin(); ppMember != dMembers.End(); ++ppMember)
	{
		TAI* pMember = *ppMember;
		if (pMember && pMember != pIgnoreAI)
		{




			TAIMovementControllerFormationBase* pController = static_cast<TAIMovementControllerFormationBase*>(pMember->GetMovement()->GetMovementController(eController));


			if (pController && pController->IsActive())
				return pController;
		}
	}



	return NULL;
}








// Returns true if the AI has a slot in its squad's active formation of the given kind. The leader has no slot
// and so does not count.
bool TAIMovementControllerFormationBase::IsInFormation(TAI* pAI, EAIMovementController eController) // FUNCTION: SHH 0x10e09940
{
	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (pSquad)
	{
		TAIMovementControllerFormationBase* pController = GetActiveControllerForSquad(eController, pSquad, NULL);

		if (pController && pController->m_dCharactersInFormation.Contains(TAITools::GetAIObjectID(pAI)))
		{
			return true;
		}
	}

	return false;
}









// Ends the formation: frees all slots and forgets its position and direction. The leader's ID is kept.
void TAIMovementControllerFormationBase::Reset() // FUNCTION: SHH 0x10e099b0
{
	ResetConfiguration();
	m_bIsActive = false;
	m_formationMtx.Identity();
}







// Frees all slots and makes every member that is controlled by the AI find a new path.
void TAIMovementControllerFormationBase::ResetConfiguration() // FUNCTION: SHH 0x10e099e0
{


	for (unsigned short i = 0; i < m_dFormationSectors.Length(); ++i)

		m_dFormationSectors.At(i).m_hOccupant = 0;




	for (short j = 0; j < m_dCharactersInFormation.Length(); ++j)
	{
		unsigned int hAI = m_dCharactersInFormation.At(j);
		if (hAI)
		{
			ICharacter* pCharacter = TAITools::FastCharacterCast(hAI);
			if (pCharacter && pCharacter->IsAIControlled())

				pCharacter->GetAI()->GetBrain()->Set_InvalidatePath(true);
		}
	}


	m_dCharactersInFormation.Clear();
}














// Draws the squad's active formation: a blue box for each slot and a green line from each member to its slot. A
// follower also gets a small red box at its slot's selection position, but nothing ever sets that position.
void TAIMovementControllerFormationBase::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x10e09ad0
{
	if (m_bIsActive)
	{
		unsigned int hPrimary = m_hFormationLeader;
		ICharacter* pPrimaryChar = TAITools::FastCharacterCast(hPrimary);
		if (!pPrimaryChar)
			return;
		TAI* pPrimary = pPrimaryChar->GetAI();
		if (!pPrimary)
			return;
		const TMatrix4& mChar = m_formationMtx;
		for (short iSector = 0; iSector < m_dFormationSectors.Length(); ++iSector)
		{
			const TFormationSector& sector = m_dFormationSectors.At(iSector);
			const TVector& vCenter = sector.m_vCenter;
			float fXOffset = vCenter.x;
			float fZOffset = vCenter.z;
			TVector vSectorPosLocal(fXOffset, 0.0f, fZOffset);
			TMatrix4 mBox;
			mBox.Identity();
			mBox.rl = vSectorPosLocal;
			mBox = mBox * mChar;
			TRnd3DPrim::Box(mBox, sector.m_fSectorWidth, 6.0f, sector.m_fSectorLength, TRGBA(0.2f, 0.0f, 0.0f, 0.8f), false, false, -1);
			if (sector.m_hOccupant)
			{
				TVector vPos;
				if (TAITools::GetObjectPosition(sector.m_hOccupant, vPos))
					TRnd3DPrim::Line(vPos, GetSectorWorldPosition(hPrimary, iSector, Center), 0.5f, TRGBA(0.3f, 0.0f, 1.0f, 0.0f), false, -1);
			}
		}
	}
	else
	{
		TAIMovementControllerFormationBase* pController = GetActiveControllerForSquad(m_eController, pAI->GetCurrentSquad(), NULL);
		if (pController)
		{
			pController->RenderDebug(pAI);
			TArray<TFormationSector>& dSectors = pController->GetConfiguration();
			for (int iSector = 0; iSector < dSectors.Length(); ++iSector)
			{
				if (dSectors[iSector].m_hOccupant == pAI->GetHOBJECT())
				{
					TMatrix4 mBoxPos(true);
					mBoxPos.rl = dSectors[iSector].m_vOccupantSelPos;
					TRnd3DPrim::Box(mBoxPos, 6.0f, 6.0f, 6.0f, TRGBA(TRGB(1.0f, 0.0f, 0.0f)), true, false, -1);
				}
			}
		}
	}
}
// Adds the leader, this AI's slot and whether the leader is waiting for stragglers to the debug text.
void TAIMovementControllerFormationBase::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x10e0a000
{
	short iSector;
	TAIMovementControllerFormationBase* pController = GetActiveControllerForSquad(m_eController, pAI->GetCurrentSquad(), NULL);
	if (pController)
	{
		if (pController->GetOccupiedSector(pAI, iSector))
		{
			text.Add(TString("Leader: %d", pController->GetFormationLeader()));
			text.Add(TString("Assigned to Sector: %d", iSector));
			if (pController->IsPausingForStragglers())
			{
				text.Add(TString("Pausing for Stragglers..."));
			}
		}
	}
}






















// Sort callback for slots: those nearest to the center line come first, as seen from a point 1000 units ahead
// of the formation. Never returns 0.
int TAIMovementControllerFormationBase::FormationSectorSort_DotToAlignment(const unsigned short* pSectorIdx1, const unsigned short* pSectorIdx2) // FUNCTION: SHH 0x10e0a180
{ ASSERT(pSectorIdx1 && pSectorIdx2);

	static TVector vPinDir(0.0f, 0.0f, -1.0f);
	static TVector vPinOrigin(0.0f, 0.0f, 1000.0f);

	TArray<TFormationSector>& dSectors = s_sortRef_DotToAlignment.pFormationInstance->GetConfiguration();
	TFormationSector& sector1 = dSectors[*pSectorIdx1];
	TFormationSector& sector2 = dSectors[*pSectorIdx2];

	const TVector& vSector1Center = sector1.m_vCenter;
	const TVector& vSector2Center = sector2.m_vCenter;
	TVector vSector1TestDir = (vSector1Center - vPinOrigin).Normal();
	TVector vSector2TestDir = (vSector2Center - vPinOrigin).Normal();
	float fDot1 = vPinDir ^ vSector1TestDir;
	float fDot2 = vPinDir ^ vSector2TestDir;

	float fSign1 = vPinDir.x * vSector1Center.z - vPinDir.z * vSector1Center.x; // QUIRK: Unused in original.
	float fSign2 = vPinDir.x * vSector2Center.z - vPinDir.z * vSector2Center.x; // QUIRK: Unused in original.

	if (fDot1 < fDot2)
		return 1;

	return -1;
}








// Sort callback for members: those nearest to the formation's center line come first. The formation's position
// is read only once, on the first call. Nothing uses this order.
int TAIMovementControllerFormationBase::ParticipantSort_DotToAlignment(TAI* const* ppParticipant1, TAI* const* ppParticipant2) // FUNCTION: SHH 0x10e0a510
{ ASSERT(ppParticipant1 && ppParticipant2);
	const TVector& vPosition1 = (*ppParticipant1)->GetPosition();
	const TVector& vPosition2 = (*ppParticipant2)->GetPosition();
	static const TMatrix4& mAlignment = s_sortRef_DotToAlignment.pFormationInstance->GetFormationAlignmentMatrix(s_sortRef_DotToAlignment.pFormationInstance->GetFormationLeader());
	static TMatrix4 mAlignmentInv(true);
	if (mAlignmentInv.rl.x == 0.0 && mAlignmentInv.rl.y == 0.0 && mAlignmentInv.rl.z == 0.0)
		Matrix4Inverse(&mAlignmentInv, &mAlignment);
	static TVector vPinDir(0.0f, 0.0f, -1.0f);
	static TVector vPinOrigin(0.0f, 0.0f, 1000.0f);
	TVector vPosition1Rel = mAlignmentInv * vPosition1;
	TVector vPosition2Rel = mAlignmentInv * vPosition2;
	TVector vPosition1TestDir = (vPosition1Rel - vPinOrigin).Normal();
	TVector vPosition2TestDir = (vPosition2Rel - vPinOrigin).Normal();
	float fDot1 = vPinDir ^ vPosition1TestDir;
	float fDot2 = vPinDir ^ vPosition2TestDir;
	float fSign1 = vPinDir.x * vPosition1TestDir.z - vPinDir.z * vPosition1TestDir.x; // QUIRK: Unused in original.
	float fSign2 = vPinDir.x * vPosition2TestDir.z - vPinDir.z * vPosition2TestDir.x; // QUIRK: Unused in original.
	if (fDot1 < fDot2) return 1; return -1; }


// Finds the slot that is assigned to this AI. Returns false and leaves iSector alone if it has none.
inline bool TAIMovementControllerFormationBase::GetOccupiedSector(TAI* pAI, short& iSector) const { unsigned int hAI = TAITools::GetAIObjectID(pAI); return GetOccupiedSector(hAI, iSector); }















// Sort callback for members: those nearest to the reference point come first, after all positions have been
// shifted by the same offset. Never returns 0.
int TAIMovementControllerFormationBase::ParticipantSort_NearestToPoint(TAI* const* ppParticipant1, TAI* const* ppParticipant2) // FUNCTION: SHH 0x10e0aa20
{
	ASSERT(ppParticipant1 && ppParticipant2);

	TVector vPos1 = (*ppParticipant1)->GetPosition();
	TVector vPos2 = (*ppParticipant2)->GetPosition();



	vPos1 += s_sortRef_NearestToPoint.vShiftDelta;
	vPos2 += s_sortRef_NearestToPoint.vShiftDelta;



	float fDistSq1 = (s_sortRef_NearestToPoint.vPointWorld - vPos1).LengthSquared();
	float fDistSq2 = (s_sortRef_NearestToPoint.vPointWorld - vPos2).LengthSquared();

	if (fDistSq1 < fDistSq2)
		return -1;
	else
		return 1;
}

// FUNCTION: SHH 0x10e0ba40 ??_ETAIMovementControllerFormationBase@@UAEPAXI@Z
// FUNCTION: SHH 0x10e0ba80 ??1TScriptData_FormationAllowQuery@@QAE@XZ

// FUNCTION: SHH 0x10e0bc80 ?Sort@?$TArray@PAUTAI@@@@QAEXP6AHPBQAUTAI@@0@Z@Z
// FUNCTION: SHH 0x10e0bf60 ?Sort@?$TArray@G@@QAEXP6AHPBG0@Z@Z
// FUNCTION: SHH 0x10e0bfd0 ?Sort@?$TArray@PAUTAI@@@@QAEXHHP6AHPBQAUTAI@@0@Z@Z
// FUNCTION: SHH 0x10e0c2c0 ?Sort@?$TArray@G@@QAEXHHP6AHPBG0@Z@Z






// FUNCTION: SHH 0x10e0bcb0 ??0?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QAE@XZ

// FUNCTION: SHH 0x10e0bd30 ??1?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAE@XZ

// FUNCTION: SHH 0x10e0be40 ?OnHeapSwitch@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAEXXZ

// FUNCTION: SHH 0x10e0be80 ?OnHeapReset@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAEXXZ

// FUNCTION: SHH 0x10e0c0e0 ?At@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QAEAAUTFormationSector@TAIMovementControllerFormationBase@@H@Z

// FUNCTION: SHH 0x10e0c1d0 ?At@?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@QBEABUTFormationSector@TAIMovementControllerFormationBase@@H@Z

// FUNCTION: SHH 0x10e0bf90 ??_E?$TArray@UTFormationSector@TAIMovementControllerFormationBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e0bba0 ??0TFormationSector@TAIMovementControllerFormationBase@@QAE@ABU01@@Z
