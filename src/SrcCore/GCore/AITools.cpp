#include "AITools.h"
#include "AIMgr.h"
#include "StdMem_Helper.h"
#include "TGCoreInterface.h"
#include "StdDynArray.hpp"
#include "GObjects/GO.h"
#include "AIDatabase.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "../GScriptCore/ScriptCharacter.h"
#include "GObjects/ICutscene.h"
#include "IContainmentRegion.h"
#include "AISquad.h"
#include "AISquadMgr.h"
#include "AIStateUseHint.h"















































unsigned int TAITools::GetStringHash(const char* pString) // FUNCTION: SHH 0x106120c0
{







	const unsigned char* pChar = (const unsigned char*)pString;


	unsigned int hash = 0;
	for (; *pChar; ++pChar)
	{
		unsigned char c = *pChar; if (c >= 0x60) c -= 0x28; // guess: folds lower-case letters
		hash = (hash * 8 + (hash >> 28)) + c;
	}















	return hash & 0x3fffffff;
}








float TAITools::GetElapsedTime() // FUNCTION: SHH 0x10612130
{



	float fElapsed = TAIMgr::GetElapsedTime();
	if (fElapsed > 0.0)
	{
		return fElapsed;
	}



	return 0.0f;
}
float TAITools::GetLastDelta() // STUB: SHH 0x10612160
{


	float fDelta = TAIMgr::GetLastDelta();
	if (fDelta > 0.0)
	{
		return fDelta;
	}


	return 0.0f;
}




EAIActionType TAITools::ActionNameToEnum(const char* string) // FUNCTION: SHH 0x10612190
{
	int i = 0;

	for (; s_actionTypeNames[i] != 0; ++i)
	{
		if (StrICmp(s_actionTypeNames[i], string) == 0) return (EAIActionType)i;
	}


	return TGCoreInterface::GetGCoreInterface()->AI_ActionStringToEnum(string);
}





const char* TAITools::ActionNameFromEnum(EAIActionType eAction) // FUNCTION: SHH 0x10612200
{
	if (eAction >= 0 && eAction < ACTIONTYPE_MAX_CORE) return s_actionTypeNames[eAction];

	return TGCoreInterface::GetGCoreInterface()->AI_ActionEnumToString(eAction);


}






EAIGoalType TAITools::GoalTypeNameToEnum(const char* string) // FUNCTION: SHH 0x10612240
{
	int i = 0;

	for (; s_goalTypeNames[i] != 0; ++i)
	{
		if (StrICmp(s_goalTypeNames[i], string) == 0) return (EAIGoalType)i;
	}


	return TGCoreInterface::GetGCoreInterface()->AI_GoalStringToEnum(string);
}





const char* TAITools::GoalTypeNameFromEnum(EAIGoalType eGoal) // FUNCTION: SHH 0x106122b0
{
	if (eGoal >= 0 && eGoal < GOALTYPE_MAX_CORE) return s_goalTypeNames[eGoal];

	return TGCoreInterface::GetGCoreInterface()->AI_GoalEnumToString(eGoal);


}







EAIAwareness TAITools::AwarenessNameToEnum(const char* string) // FUNCTION: SHH 0x106122f0
{
	int i = 0;

	for (; s_awarenessNames[i] != 0; ++i)
	{
		if (StrICmp(s_awarenessNames[i], string) == 0) return (EAIAwareness)i;
	}


	return AWARE_INVALID;
}





const char* TAITools::AwarenessNameFromEnum(EAIAwareness eAwareness) // FUNCTION: SHH 0x10612340
{
	if (eAwareness >= AWARE_None && eAwareness != AWARE_INVALID)
	{
		return s_awarenessNames[eAwareness];
	}

	return "";
}






EAISensorType TAITools::SensorTypeNameToEnum(const char* string) // FUNCTION: SHH 0x10612370
{
	int i = 0;

	for (; s_sensorTypeNames[i] != 0; ++i)
	{
		if (StrICmp(s_sensorTypeNames[i], string) == 0) return (EAISensorType)i;
	}


	return TGCoreInterface::GetGCoreInterface()->AI_SensorStringToEnum(string);

}





const char* TAITools::SensorTypeNameFromEnum(EAISensorType eSensor) // FUNCTION: SHH 0x106123e0
{
	if (eSensor >= 0 && eSensor < SENSORTYPE_MAX_CORE) return s_sensorTypeNames[eSensor];

	return TGCoreInterface::GetGCoreInterface()->AI_SensorEnumToString(eSensor);


}







EAIStateStatus TAITools::StateStatusNameToEnum(const char* string) // FUNCTION: SHH 0x10612420
{
	int i = 0;

	for (; s_stateStatusNames[i] != 0; ++i)
	{
		if (StrICmp(s_stateStatusNames[i], string) == 0) return (EAIStateStatus)i;
	}


	return STATESTATUS_INVALID;

}





const char* TAITools::StateStatusNameFromEnum(EAIStateStatus eStateStatus) // FUNCTION: SHH 0x10612470
{
	if (eStateStatus >= STATESTATUS_Ready && eStateStatus < STATESTATUS_MAX_CORE)
	{
		return s_stateStatusNames[eStateStatus];
	}

	return "";
}






EAIState TAITools::StateNameToEnum(const char* string) // FUNCTION: SHH 0x106124a0
{
	int i = 0;

	for (; s_stateNames[i] != 0; ++i)
	{
		if (StrICmp(s_stateNames[i], string) == 0) return (EAIState)i;
	}


	return TGCoreInterface::GetGCoreInterface()->AI_StateStringToEnum(string);

}





const char* TAITools::StateNameFromEnum(EAIState eState) // FUNCTION: SHH 0x10612510
{
	if (eState >= 0 && eState < STATE_MAX_CORE) return s_stateNames[eState];

	return TGCoreInterface::GetGCoreInterface()->AI_StateEnumToString(eState);


}






EAIHintType TAITools::HintTypeNameToEnum(const char* string) // FUNCTION: SHH 0x10612550
{
	int i = 0;

	for (; s_hintTypeNames[i] != 0; ++i)
	{
		if (StrICmp(s_hintTypeNames[i], string) == 0) return (EAIHintType)(1 << i);
	}


	return HINTTYPE_INVALID;
}







const char* TAITools::HintTypeNameFromEnum(EAIHintType eHintType) // FUNCTION: SHH 0x106125b0
{
	int i = 0;

	for (; s_hintTypeNames[i] != 0; ++i)
	{
		if ((1 << i) == eHintType) return s_hintTypeNames[i];
	}


	return "";
}






EAISenseType TAITools::SenseTypeToEnum(const char* string) // FUNCTION: SHH 0x10612600
{
	int i = 0;

	for (; s_senseTypesNames[i] != 0; ++i)
	{
		if (StrICmp(s_senseTypesNames[i], string) == 0) return (EAISenseType)(1 << i);
	}


	return SENSETYPE_INVALID;
}





const char* TAITools::SenseTypeFromEnum(EAISenseType eSenseType) // FUNCTION: SHH 0x10612660
{
	int i = 0;

	for (; s_senseTypesNames[i] != 0; ++i)
	{
		if ((1 << i) == eSenseType) return s_senseTypesNames[i];
	}


	return "";
}






EAIStimulusType TAITools::StimulusNameToEnum(const char* string) // FUNCTION: SHH 0x106126b0
{
	int i = 0;

	for (; s_stimulusTypesNames[i] != 0; ++i)
	{
		if (StrICmp(s_stimulusTypesNames[i], string) == 0) return (EAIStimulusType)(1 << i);
	}


	return TGCoreInterface::GetGCoreInterface()->AI_StimulusStringToEnum(string);
}

const char* TAITools::StimulusNameFromEnum(EAIStimulusType eStimType) // FUNCTION: SHH 0x10612720
{
	int i = 0;

	for (; s_stimulusTypesNames[i] != 0; ++i)
	{
		if ((1 << i) == eStimType) return s_stimulusTypesNames[i];
	}


	return TGCoreInterface::GetGCoreInterface()->AI_StimulusEnumToString(eStimType);
}






EAINavStatus TAITools::NavStatusNameToEnum(const char* string) // FUNCTION: SHH 0x10612790
{
	int i = 0;

	for (; s_navStatusNames[i] != 0; ++i)
	{
		if (StrICmp(s_navStatusNames[i], string) == 0) return (EAINavStatus)i;
	}


	return NAV_Unset;
}





const char* TAITools::NavStatusNameFromEnum(EAINavStatus eNavStatus) // FUNCTION: SHH 0x106127e0
{
	if (eNavStatus >= NAV_Unset && eNavStatus < NAV_Count)
	{
		return s_navStatusNames[eNavStatus];
	}

	return "";
}






EAINavMode TAITools::NavModeNameToEnum(const char* string) // FUNCTION: SHH 0x10612810
{
	int i = 0;

	for (; s_navModeNames[i] != 0; ++i)
	{
		if (StrICmp(s_navModeNames[i], string) == 0) return (EAINavMode)i;
	}


	return NAVMODE_None;
}





const char* TAITools::NavModeNameFromEnum(EAINavMode eNavMode) // FUNCTION: SHH 0x10612860
{
	if (eNavMode >= NAVMODE_None && eNavMode < NAV_Count)
	{
		return s_navModeNames[eNavMode];
	}

	return "";
}






EAIStance TAITools::StanceNameToEnum(const char* string) // FUNCTION: SHH 0x10612890
{
	int i = 0;

	for (; s_stanceNames[i] != 0; ++i)
	{
		if (StrICmp(s_stanceNames[i], string) == 0) return (EAIStance)i;
	}


	return STANCE_INVALID;
}





const char* TAITools::StanceNameFromEnum(EAIStance eStance) // FUNCTION: SHH 0x106128e0
{
	if (eStance >= STANCE_Like && eStance != STANCE_INVALID)
	{
		return s_stanceNames[eStance];
	}

	return "";
}






EAICharClass TAITools::CharClassNameToEnum(const char* characterClassName) // FUNCTION: SHH 0x10612910
{

	unsigned int i = 0;

	for (; i < CHARCLASS_MAX_CORE; ++i)
	{
		if (StrICmp(s_charClassNames[i], characterClassName) == 0) return (EAICharClass)i;
	}
	return TGCoreInterface::GetGCoreInterface()->AI_CharacterClassStringToEnum(characterClassName);
}






const char* TAITools::CharClassNameFromEnum(EAICharClass eCharClass) // FUNCTION: SHH 0x10612980
{

	unsigned int i = 0;

	for (; i < CHARCLASS_MAX_CORE; ++i)
	{
		if (eCharClass == i) return s_charClassNames[i];
	}
	return TGCoreInterface::GetGCoreInterface()->AI_CharacterClassEnumToString(eCharClass);
}






EAIActivityType TAITools::ActivityNameToEnum(const char* string) // FUNCTION: SHH 0x106129e0
{
	int i = 0;

	for (; s_activityTypeNames[i] != 0; ++i)
	{
		if (StrICmp(s_activityTypeNames[i], string) == 0) return (EAIActivityType)i;
	}


	return TGCoreInterface::GetGCoreInterface()->AI_ActivityStringToEnum(string);
}





const char* TAITools::ActivityNameFromEnum(EAIActivityType eActivity) // FUNCTION: SHH 0x10612a50
{
	if (eActivity >= 0 && eActivity < ACTIVITYTYPE_MAX_CORE) return s_activityTypeNames[eActivity];

	return TGCoreInterface::GetGCoreInterface()->AI_ActivityEnumToString(eActivity);


}







EAICoverFlag TAITools::CoverFlagNameToEnum(const char* string) // FUNCTION: SHH 0x10612a90
{
	int i = 0;

	for (; s_coverFlagNames[i] != 0; ++i)
		if (StrICmp(string, s_coverFlagNames[i]) == 0)


			return (EAICoverFlag)(1 << i);
	return COVERFLAG_INVALID;
}




const char* TAITools::CoverFlagNameFromEnum(EAICoverFlag eCoverFlag) // FUNCTION: SHH 0x10612af0
{

	int i = 0;

	for (; s_coverFlagNames[i] != 0; ++i)
		if ((1 << i) == eCoverFlag) return s_coverFlagNames[i];


	return "";
}

EAIPathType TAITools::PathTypeNameToEnum(const char* string) // FUNCTION: SHH 0x10612b40
{
	int i = 0;

	for (; s_pathTypeNames[i] != 0; ++i)
	{
		if (StrICmp(string, s_pathTypeNames[i]) == 0) return (EAIPathType)i;
	}


	return PATHTYPE_Standard;
}

const char* TAITools::PathTypeNameFromEnum(EAIPathType ePathType) // FUNCTION: SHH 0x10612b90
{
	int i = 0;

	for (; s_pathTypeNames[i] != 0; ++i)
	{
		if (i == ePathType) return s_pathTypeNames[i];
	}


	return "";
}

EAIAttackQuadrant TAITools::QuadrantNameToEnum(const char* string) // FUNCTION: SHH 0x10612be0
{
	int i = 0;

	for (; s_attackQuadrantNames[i] != 0; ++i)
	{
		if (StrICmp(string, s_attackQuadrantNames[i]) == 0) return (EAIAttackQuadrant)i;
	}


	return QUADRANT_INVALID;
}

const char* TAITools::QuadrantTypeFromEnum(EAIAttackQuadrant eQuadrant) // FUNCTION: SHH 0x10612c30
{
	int i = 0;

	for (; s_attackQuadrantNames[i] != 0; ++i)
	{
		if (i == eQuadrant) return s_attackQuadrantNames[i];
	}


	return "";
}

EAIMovementController TAITools::MovementControllerNameToEnum(const char* string) // FUNCTION: SHH 0x10612c80
{
	int i = 0;

	for (; s_movementControllerNames[i] != 0; ++i)
	{
		if (StrICmp(string, s_movementControllerNames[i]) == 0) return (EAIMovementController)i;
	}


	return TGCoreInterface::GetGCoreInterface()->AI_MovementControllerStringToEnum(string);
}

const char* TAITools::MovementControllerNameFromEnum(EAIMovementController eController) // FUNCTION: SHH 0x10612cf0
{
	int i = 0;

	for (; s_movementControllerNames[i] != 0; ++i)
	{
		if (i == eController) return s_movementControllerNames[i];
	}


	return TGCoreInterface::GetGCoreInterface()->AI_MovementControllerEnumToString(eController);
}











bool TAITools::ObjectIsDead(unsigned int hObject) // STUB: SHH 0x10612d50
{



























	return false; // STUB: body not yet reconstructed
}

bool TAITools::CharacterIsDead(const ICharacter* pCharacter) // STUB: SHH 0x10612e10
{










	return false; // STUB: body not yet reconstructed
}

TAI* TAITools::GetCharacterAI(unsigned int hObject) // FUNCTION: SHH 0x10612e90
{
	if (hObject)
	{
		ICharacter* pCharacter = FastCharacterCast(TGO::GetObject(hObject, false));
		if (!pCharacter)
			return 0;

		if (!pCharacter->Ghosted())
		{
			return pCharacter->GetAI();
		}
	}


	return 0;
}


ICharacter* TAITools::FastCharacterCast(unsigned int hObject) // FUNCTION: SHH 0x10612ef0
{
	IObject* pObject = TGO::GetObject(hObject, false);
	return FastCharacterCast(pObject);
}

ICharacter* TAITools::FastCharacterCast(IObject* pObject) // FUNCTION: SHH 0x10612f20
{

	if (pObject != 0 && (pObject->managerFlags & MANAGERFLAG_UNK100) > 0)
	{
		return (ICharacter*)pObject;
	}

	return 0;
}

void TAITools::ApplyVerticalDisregardToPoint(TAI* pAI, TVector& vPos) // STUB: SHH 0x10612f40
{











}

EAIAttackQuadrant TAITools::GetNearestQuadrant(unsigned int source, unsigned int target) // STUB: SHH 0x10613060
{



































































	return (EAIAttackQuadrant)0; // STUB: body not yet reconstructed
}

EAIAttackQuadrant TAITools::GetNearestQuadrant(const TVector& facing, unsigned int target) // STUB: SHH 0x10613250
{































































	return (EAIAttackQuadrant)0; // STUB: body not yet reconstructed
}

EAIAttackQuadrant TAITools::GetOccupiedQuadrant(unsigned int source, unsigned int target) // FUNCTION: SHH 0x106133d0
{
	TAI* pAI = GetCharacterAI(target);
	if (pAI)
	{
		for (int i = 0; i < QUADRANT_Count; i++)
		{
			if (pAI->GetBrain()->Get_AttackZoneTarget((EAIAttackQuadrant)i) == source)
			{
				return (EAIAttackQuadrant)i;
			}
		}
	}
	return QUADRANT_INVALID;


}

TVector TAITools::GetQuadrantFacing(unsigned int target, EAIAttackQuadrant quadrant) // STUB: SHH 0x10613440
{







































































	return TVector(); // STUB: body not yet reconstructed
}










ICharacter* TAITools::GetCharacterObject(unsigned int hObject) // FUNCTION: SHH 0x10613cb0
{
	ICharacter* pChar;
	IObject* pObject;
	pObject = GetObject(hObject);
	if (pObject == 0) return 0;

	pChar = FastCharacterCast(pObject);


	return pChar;

}










IObject* TAITools::GetObject(unsigned int hObject) // FUNCTION: SHH 0x10613cf0
{
	if (hObject == 0) return 0;






	IObject* pObject = TGO::GetObject(hObject, false);
	return pObject;
}











const char* TAITools::GetObjectName(unsigned int hObject) // FUNCTION: SHH 0x10613d20
{



	IObject* pObject = GetObject(hObject);
	if (pObject == 0)
	{
		return 0;
	}

	return pObject->GetScriptName();
}











bool TAITools::GetObjectPosition(unsigned int hObject, TVector& vPosition) // FUNCTION: SHH 0x10613d50
{



	IObject* pObject = GetObject(hObject);
	if (pObject == 0)
	{
		return false;
	}



	vPosition = pObject->Mtx_GetWorld().rl;

	return true;
}

bool TAITools::GetObjectChestPosition(unsigned int hObject, TVector& vPosition) // FUNCTION: SHH 0x10613da0
{


	IObject* pObject = GetObject(hObject);
	if (pObject == 0)
	{
		return false;
	}



	vPosition = TGO::GetChestLocation(pObject);

	return true;
}

bool TAITools::GetObjectEyePosition(unsigned int hObject, TVector& vPosition) // FUNCTION: SHH 0x10613e00
{


	IObject* pObject = GetObject(hObject);
	if (pObject == 0)
	{
		return false;
	}



	vPosition = TGO::GetEyeLocation(pObject);

	return true;
}










bool TAITools::GetObjectRotation(unsigned int hObject, TMatrix4& mRotation) // FUNCTION: SHH 0x10613e60
{


	IObject* pObject = GetObject(hObject);
	if (!pObject)
	{
		return false;
	}

	TMatrix4 m(pObject->Mtx_GetWorld());

	m.rl.x = 0.0f;
	m.rl.y = 0.0f;
	m.rl.z = 0.0f;
	mRotation = m;
	return true;
}










int TAITools::GetAIObjectID(TAI* pAI) // FUNCTION: SHH 0x10613ee0
{
	if (pAI == 0) return -1;

	if (pAI->m_bHandledDeath) return -1;


	if (pAI->GetCharacter()) return pAI->GetCharacter()->id;

	return -1;












}










bool TAITools::ShouldAttack(TAI* pAI, unsigned int hObject, bool bCheckCinematic) // STUB: SHH 0x10613f30
{











































































































	return false; // STUB: body not yet reconstructed
}









void TAITools::FindHints(TAI* pAI, EAIHintType eHintType, TArray<IInstancePtr<IAIHint> >& dHints, TAIHintValidatorStruct* pValidator, float fMaxDist) // STUB: SHH 0x106143b0
{



















































































}










int TAITools::GetNumActions() // FUNCTION: SHH 0x106149b0
{
	return TAIDatabaseMgr::GetInstance()->GetNumActions();
}

int TAITools::GetNumSensors() // FUNCTION: SHH 0x106149d0
{
	return TAIDatabaseMgr::GetInstance()->GetNumSensors();
}

int TAITools::GetNumGoals() // FUNCTION: SHH 0x106149f0
{
	return TAIDatabaseMgr::GetInstance()->GetNumGoals();
}

int TAITools::GetNumCharacterClasses() // FUNCTION: SHH 0x10614a10
{
	return TAIDatabaseMgr::GetInstance()->GetNumCharClasses();
}

int TAITools::GetNumStates() // FUNCTION: SHH 0x10614a30
{
	return TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfStates();
}

int TAITools::GetNumActivities() // FUNCTION: SHH 0x10614a50
{
	return TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfActivities();
}

int TAITools::GetNumWorldStateProps() // FUNCTION: SHH 0x10614a70
{
	if (m_nNumWorldStateProps == 0)
	{
		m_nNumWorldStateProps = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfWorldStateProps();
	}

	return m_nNumWorldStateProps;
}










bool TAITools::DistanceWithinThreshold(TAI* pAI, const TVector& vA, const TVector& vB, float fThreshold) // FUNCTION: SHH 0x10614ab0
{


	TVector vDelta = GetDistanceDelta(pAI, vA, vB);
	if (vDelta.LengthSquared() > fThreshold * fThreshold)
	{
		return false;
	}

	return true;
}









TVector TAITools::GetDistanceDelta(TAI* pAI, const TVector& vA, const TVector& vB) // STUB: SHH 0x10614b00
{



















	return TVector(); // STUB: body not yet reconstructed
}









bool TAITools::ClaimHint(unsigned int hHint, TAI* pAI) // FUNCTION: SHH 0x10614c90
{
	IAIHint* pHint = static_cast<IAIHint*>(GetObject(hHint));
	if (pHint)
	{
		if (pHint->ValidForCharacter(pAI->m_pCharacter))
		{
			return pHint->ClaimHint(pAI);
		}
	}

	return false;
}


void TAITools::ScriptSendActionMsg(TAI* pAI, EAIActionType eActionType, EAIScriptEvent eEvent, float fTimeInAction, float fElapsedFrame, TAIBrain& brain, bool bInterrupted) // FUNCTION: SHH 0x10614cf0 // Verify the virtual action-handler call.
{
	pAI->m_pCharacter->m_script->HandleAction(eActionType, eEvent, fTimeInAction, fElapsedFrame, brain, bInterrupted);
}

void TAITools::HandleAIInCombat(TAI* pAI) // FUNCTION: SHH 0x10614d40
{


	if (pAI->GetBrain()->Get_ContainmentRegion())
	{
		IContainmentRegion* pRegion = pAI->GetBrain()->Get_ContainmentRegion();
		pRegion->NotifyAIInCombat(pAI);
	}
}

void TAITools::HandleDeadAI(TAI* pAI, bool bCharacterDeleted) // STUB: SHH 0x10614d90
{



































































}

bool TAITools::CheckGuardLogic(TAI* pAI) // FUNCTION: SHH 0x10614fc0
{
	if (pAI && !pAI->GetAttributes()->Get_GuardSequence().IsEmpty() && pAI->GetBrain()->Get_GuardErosionTimer() > 0.0 &&
		pAI->GetBrain()->Get_HitsBlocked() >= pAI->GetBrain()->Get_HitCountBeforeBlocking() && pAI->GetBrain()->Get_HitCountBeforeBlocking() > 0)
	{
		return true;
	}
	return false;





}

bool TAITools::CheckBlowbackLogic(TAI* pAI) // FUNCTION: SHH 0x10615090
{
	if (pAI && !pAI->GetAttributes()->Get_GuardSequence().IsEmpty() && pAI->GetBrain()->Get_GuardErosionTimer() > 0.0 &&
		pAI->GetBrain()->Get_BlockCount() >= pAI->GetBrain()->Get_HitCountBeforeBlowback() && pAI->GetBrain()->Get_HitCountBeforeBlowback() > 0)
	{
		return true;
	}
	return false;





}

TVector TAITools::ClosestPointOnLineToPosition(const TVector& vStart, const TVector& vEnd, const TVector& vPos) // STUB: SHH 0x10615160
{














	return TVector(); // STUB: body not yet reconstructed
}












bool TAITools::GetObjectExtents(unsigned int hObject, TArray<TVector>& dExtents, const TVector& vFromPos) // STUB: SHH 0x106152f0
{









































































































	return false; // STUB: body not yet reconstructed
}

bool TAITools::CanMySquadSeeTarget(TAI* pAI, EAITargetType eType) // FUNCTION: SHH 0x10615ed0
{
	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(pAI);
	if (squadID != -1)
	{
		TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);
		if (pSquad && pSquad->SquadCanSeeTarget(eType, 0))
		{
			return true;
		}
	}

	return false;
}

ICharacter* TAITools::GetClosestSquadMember(TAI* pAI, const TVector& direction, float angle, float range) // STUB: SHH 0x10615f30
{






























































	return 0; // STUB: body not yet reconstructed
}

void TAITools::OfferDialog(TAI* pAI, char* dialogType) // STUB: SHH 0x10616380
{





}








































































bool TAITools::CanMoveToTarget(TAI* pAI) // FUNCTION: SHH 0x106166a0
{
	if (pAI->GetBrain()->Get_ContainmentRegion() && !pAI->GetBrain()->Get_TargetInContainmentRegion())
	{
		return false;
	}
	TAIStateUseHint* pUseHintState = (TAIStateUseHint*)pAI->GetActiveState(STATE_UseHint);
	if (pUseHintState && pUseHintState->IsPaused())
	{
		return false;
	}
	return true;






}

bool TAITools::AllowCover(TAI* pAI) // STUB: SHH 0x10616710
{









	return false; // STUB: body not yet reconstructed
}

bool TAITools::CanAttackMelee(TAI* pAI) // FUNCTION: SHH 0x10616890
{


	if (TGO::Cine_IsCutsceneRunning() && !ICutscene::IsCurrentAllowCombat())
	{
		return false;
	}

	return true;
}

bool TAITools::DestinationTooRisky(TAI* pAI, const TVector& vToPos) // FUNCTION: SHH 0x106168c0
{




























	return false; // STUB: body not yet reconstructed
}

bool TAITools::TargetVisibleFrom(TAI* pAI, const TVector* pvFromPos, const TVector* pvTargetPos, const TVector* pvContactPos, unsigned int hOverrideTarget) // STUB: SHH 0x106168d0
{




























































	return false; // STUB: body not yet reconstructed
}

EAIAggressionLevel TAITools::GetAggressionIndex(const TIDString& aggrName) // STUB: SHH 0x10616bb0 // The database lookup inlining reserves one fewer stack slot than retail.
{






	int iIndex = -1;
	if (TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->m_dAggressionLevels.FindItem(aggrName, iIndex))
		return static_cast<EAIAggressionLevel>(iIndex);
	return AGGRESSION_INVALID;
}


















void TBezierCurve::Initialize(const TVector& vStart, const TVector& vEnd, const TVector& vTan1, const TVector& vTan2) // FUNCTION: SHH 0x10616bf0
{




	m_aEndPoints[0] = vStart; m_aEndPoints[1] = vEnd; m_aTanPoints[0] = vTan1; m_aTanPoints[1] = vTan2;
}










void TBezierCurve::GetPointAtT(float t, TVector& vPoint) const // STUB: SHH 0x10616c80
{

















}












float TBezierCurve::GetClosestT(const TVector& vP, float* pfDistSq, const TPlane* pProjectionPlane, float fStartAtT, unsigned int nSamples) const // STUB: SHH 0x106172a0
{



























	return 0.0f; // STUB: body not yet reconstructed
}

// STUB: SHH 0x106163f0 (no PDB evidence: ?CanMoveToHint@TAITools@@SA_NPAUTAI@@PAUIAIHint@@M@Z)

// STUB: SHH 0x10616620 (no PDB evidence: ?CanMoveTo@TAITools@@SA_NPAUTAI@@ABUTVector@@M@Z)
