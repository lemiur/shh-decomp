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
#include "GObjects/CharacterInventory.h"
#include "IAIHint.h"
#include "AIStimulusMgr.h"
#include "AIWorkingMemory.h"
#include <float.h>
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "PC/StdMathMatrix_pc.hpp"
#include "AISensorHintBase.h"
#include "ICoverHint.h"
#include "IInterestPoint.h"
#include "ISearchHint.h"
#include "IAIHintRegion.h"
#include "IFleeToRegion.h"
#include "../GHavokPhysics/HavokCollisionSystem.h"
#include "../GHavokPhysics/HavokRigidBody.h"
#include "../GHavokPhysics/HavokWorldApi.h"
#include "../GHavokPhysics/HavokCharacterProxyApi.h"
#include "../GMesh/GMMesh.h"
#include "StdMathBound.h"
#undef GetObject

unsigned int TAITools::m_nRayCastCount = 0;
unsigned int TAITools::m_nNumWorldStateProps = 0;






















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
float TAITools::GetLastDelta() // FUNCTION: SHH 0x10612160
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











bool TAITools::ObjectIsDead(unsigned int hObject) // FUNCTION: SHH 0x10612d50
{
	if (!hObject)
		return true;

	IObject* pObject = TGO::GetObject(hObject, false);
	if (!pObject)
		return true;

	ICharacter* pCharacter = FastCharacterCast(pObject);
	if (pCharacter)
		return pCharacter->m_health.isDead || pCharacter->m_health.current <= 0.0f;

	if (pCharacter && pCharacter->WaitingForDeletion())
		return true;

	if (!pObject->Ghosted())
		return false;

	return true;
}













bool TAITools::CharacterIsDead(const ICharacter* pCharacter) // FUNCTION: SHH 0x10612e10
{
	if (!pCharacter)
		return true;

	if (!TGO::GetObject(pCharacter->GetID(), false))
		return true;

	if (pCharacter->m_health.isDead || pCharacter->m_health.current == 0.0f || const_cast<ICharacter*>(pCharacter)->WaitingForDeletion())
		return true;

	return false;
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

void TAITools::ApplyVerticalDisregardToPoint(TAI* pAI, TVector& vPos) // FUNCTION: SHH 0x10612f40
{





	ASSERT(pAI);
	float fMax = pAI->GetAttributes()->Get_VerticalDisregardDistance();
	if (fMax > 0.0f)
	{
		TVector vDelta = vPos - pAI->GetPosition();
		TVector vVert = vDelta * TVector(pAI->GetOrientationPlane().n);
		if (vVert.LengthSquared() < fMax * fMax)
			pAI->GetOrientationPlane().ProjectPoint(vPos);
	}
}

EAIAttackQuadrant TAITools::GetNearestQuadrant(unsigned int source, unsigned int target) // FUNCTION: SHH 0x10613060
{
	EAIAttackQuadrant eQuad = QUADRANT_INVALID;
	IObject* pSource = TGO::GetObject(source, false);
	IObject* pTarget = TGO::GetObject(target, false);
	if (pSource && pTarget)
	{
		TVector vDir = (pSource->Mtx_GetPosition() - pTarget->Mtx_GetPosition()).Normal();
		float fRight = pTarget->Mtx_GetWorld().rx ^ vDir;
		float fForward = pTarget->Mtx_GetWorld().rz ^ vDir;
		if (fForward >= 0.5f)
		{
			eQuad = (EAIAttackQuadrant)0;
			if (fRight > 0.333f)
				eQuad = (EAIAttackQuadrant)1;
			else if (fRight < -0.333f)
				eQuad = (EAIAttackQuadrant)2;
		}
		else if (fForward <= -0.5f)
		{
			eQuad = (EAIAttackQuadrant)11;
			if (fRight > 0.333f)
				eQuad = (EAIAttackQuadrant)10;
			else if (fRight < -0.333f)
				eQuad = (EAIAttackQuadrant)9;
		}
		else if (fRight >= 0.5f)
		{
			eQuad = (EAIAttackQuadrant)6;
			if (fForward > 0.333f)
				eQuad = (EAIAttackQuadrant)4;
			else if (fForward < -0.333f)
				eQuad = (EAIAttackQuadrant)8;
		}
		else
		{
			eQuad = (EAIAttackQuadrant)5;
			if (fForward > 0.333f)
				eQuad = (EAIAttackQuadrant)3;
			else if (fForward < -0.333f)
				eQuad = (EAIAttackQuadrant)7;
		}
	}
	return eQuad;
}
























EAIAttackQuadrant TAITools::GetNearestQuadrant(const TVector& facing, unsigned int target) // FUNCTION: SHH 0x10613250
{
	EAIAttackQuadrant eQuad = QUADRANT_INVALID;
	IObject* pTarget = TGO::GetObject(target, false);
	if (pTarget)
	{
		float fRight = pTarget->Mtx_GetWorld().rx ^ facing;
		float fForward = pTarget->Mtx_GetWorld().rz ^ facing;
		if (fForward >= 0.5f)
		{
			eQuad = (EAIAttackQuadrant)0;
			if (fRight > 0.333f)
				eQuad = (EAIAttackQuadrant)1;
			else if (fRight < -0.333f)
				eQuad = (EAIAttackQuadrant)2;
		}
		else if (fForward <= -0.5f)
		{
			eQuad = (EAIAttackQuadrant)11;
			if (fRight > 0.333f)
				eQuad = (EAIAttackQuadrant)10;
			else if (fRight < -0.333f)
				eQuad = (EAIAttackQuadrant)9;
		}
		else if (fRight >= 0.5f)
		{
			eQuad = (EAIAttackQuadrant)6;
			if (fForward > 0.333f)
				eQuad = (EAIAttackQuadrant)4;
			else if (fForward < -0.333f)
				eQuad = (EAIAttackQuadrant)8;
		}
		else
		{
			eQuad = (EAIAttackQuadrant)5;
			if (fForward > 0.333f)
				eQuad = (EAIAttackQuadrant)3;
			else if (fForward < -0.333f)
				eQuad = (EAIAttackQuadrant)7;
		}
	}
	return eQuad;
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

TVector TAITools::GetQuadrantFacing(unsigned int target, EAIAttackQuadrant quadrant) // FUNCTION: SHH 0x10613440
{
	IObject* object = TGO::GetObject(target, false);

	if (object)
	{
		TVector vUp(0.0f, 1.0f, 0.0f);
		TVector vZDir = object->Mtx_GetWorld().rz;
		TVector vXDir = object->Mtx_GetWorld().rx;
		// Retail computes an elevated position before selecting the direction.
		TVector vPos = object->Mtx_GetWorld().rl + vUp * 5.0f;

		switch (quadrant)
		{
		case QUADRANT_Front:
			return vZDir;

		case QUADRANT_Back:
			return -vZDir;

		case QUADRANT_Left:
			return -vXDir;

		case QUADRANT_Right:
			return vXDir;

		case QUADRANT_Front_Left:
			vZDir.RotateAroundVector(vUp, -0.5236f);
			return vZDir;

		case QUADRANT_Front_Right:
			vZDir.RotateAroundVector(vUp, 0.5236f);
			return vZDir;

		case QUADRANT_Back_Left:
			vZDir = -vZDir;
			vZDir.RotateAroundVector(vUp, 0.5236f);
			return vZDir;

		case QUADRANT_Back_Right:
			vZDir = -vZDir;
			vZDir.RotateAroundVector(vUp, -0.5236f);
			return vZDir;

		case QUADRANT_Left_Forward:
			vXDir = -vXDir;
			vXDir.RotateAroundVector(vUp, 0.5236f);
			return vXDir;

		case QUADRANT_Left_Backward:
			vXDir = -vXDir;
			vXDir.RotateAroundVector(vUp, -0.5236f);
			return vXDir;

		case QUADRANT_Right_Forward:
			vXDir.RotateAroundVector(vUp, -0.5236f);
			return vXDir;

		case QUADRANT_Right_Backward:
			vXDir.RotateAroundVector(vUp, 0.5236f);
			return vXDir;

		}
	}

	return TVector(0.0f, 0.0f, 1.0f);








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










bool TAITools::ShouldAttack(TAI* pAI, unsigned int hObject, bool bCheckCinematic) // FUNCTION: SHH 0x10613f30
{
	IObject* pObj = TAITools::GetObject(hObject);
	if (!pObj)
	{
		return false;
	}

	if (hObject == pAI->GetBrain()->Get_ScriptedTargetObject())
	{
		return true;
	}

	if (bCheckCinematic && TGO::Cine_IsCutsceneRunning() && !ICutscene::IsCurrentAllowCombat())
	{
		return false;
	}

	if (IStandard->base.pIF->pDynamicParams->armageddon)
	{
		return true;
	}

	ICharacter* pTargetChar = TAITools::FastCharacterCast(pObj);
	if (pTargetChar && pTargetChar->GetAI())
	{
		if (!pTargetChar->GetAI()->GetBrain()->Get_IsHostile())
		{
			return false;
		}

		EAICharClass eEnemyClass = pTargetChar->GetAI()->GetAttributes()->Get_CharClass();
		if (eEnemyClass == CHARCLASS_INVALID)
		{
			return false;
		}

		EAICharClass eMyClass = pAI->GetAttributes()->Get_CharClass();
		EAIStance eStance = pAI->GetAttributes()->Get_CharacterStance(eEnemyClass);
		if (eStance == STANCE_Hate)
		{
			return true;
		}

		if (pTargetChar->GetAI()->GetAttributes()->Get_CharacterStance(eMyClass) == STANCE_Hate
			|| (pTargetChar->GetAI()->GetBrain()->Get_TargetObject() == TAITools::GetAIObjectID(pAI) && eStance >= STANCE_Neutral))
		{
			if (pAI->m_pCharacter == TGO::GetPlayer())
			{
				return true;
			}

			TAIWMFact factQuery;
			factQuery.SetFactType(FACT_Damage, 1.0f);
			factQuery.SetTargetObject(hObject, 1.0f);
			factQuery.SetSourceObject(TAITools::GetAIObjectID(pAI), 1.0f);
			if (pAI->GetWorkingMemory()->FindWMFact(factQuery))
			{
				return true;
			}
		}

		unsigned int hLeader = pAI->GetBrain()->Get_Leader();
		if (hLeader)
		{
			TAIWMFact factQuery;
			factQuery.SetFactType(FACT_Damage, 1.0f);
			factQuery.SetTargetObject(hObject, 1.0f);
			factQuery.SetSourceObject(hLeader, 1.0f);
			if (pAI->GetWorkingMemory()->FindWMFact(factQuery))
			{
				return true;
			}
		}
	}

	return false;
}










































void TAITools::FindHints(TAI* pAI, EAIHintType eHintType, TArray<IInstancePtr<IAIHint> >& dHints, TAIHintValidatorStruct* pValidator, float fMaxDist) // FUNCTION: SHH 0x106143b0
{





























	ASSERTMSG(pAI, "Invalid AI ptr passed to TAITools::FindHints().");

	if (eHintType == HINTTYPE_INVALID)
	{
		if (fMaxDist == 0.0)
			fMaxDist = pAI->GetAttributes()->Get_HintSenseDistance_Other();
		TGO::List_GetNearObject((TArray<IInstancePtr<IObject> >&)dHints, TProximity(pAI->GetPosition(), fMaxDist), IAIHint::GetClassScriptDef(), true, (unsigned int)-1, false);
	}
	else
	{
		if ((eHintType & HINTTYPE_CoverPoint) > 0)
		{
			if (fMaxDist == 0.0)
				fMaxDist = pAI->GetAttributes()->Get_HintSenseDistance_Cover();
			TGO::List_GetNearObject((TArray<IInstancePtr<IObject> >&)dHints, TProximity(pAI->GetPosition(), fMaxDist), ICoverHint::GetClassScriptDef(), true, (unsigned int)-1, false);
		}
		if ((eHintType & HINTTYPE_InterestPoint) > 0)
		{
			if (fMaxDist == 0.0)
				fMaxDist = pAI->GetAttributes()->Get_HintSenseDistance_InterestPoints();
			TGO::List_GetNearObject((TArray<IInstancePtr<IObject> >&)dHints, TProximity(pAI->GetPosition(), fMaxDist), IInterestPoint::GetClassScriptDef(), true, (unsigned int)-1, false);
		}
		if ((eHintType & HINTTYPE_Search) > 0 && pAI->GetBrain()->Get_TargetPosition().IsNonZero())
		{
			if (fMaxDist == 0.0)
				fMaxDist = pAI->GetAttributes()->Get_HintSenseDistance_Other();
			TGO::List_GetNearObject((TArray<IInstancePtr<IObject> >&)dHints, TProximity(pAI->GetBrain()->Get_TargetPosition(), fMaxDist), ISearchHint::GetClassScriptDef(), true, (unsigned int)-1, false);
		}
		if ((eHintType & HINTTYPE_GenericRegion) > 0)
		{
			if (fMaxDist == 0.0)
				fMaxDist = pAI->GetAttributes()->Get_HintSenseDistance_Other();
			TGO::List_GetNearObject((TArray<IInstancePtr<IObject> >&)dHints, TProximity(pAI->GetPosition(), fMaxDist), IAIHintRegion::GetClassScriptDef(), true, (unsigned int)-1, false);
		}
		else if ((eHintType & HINTTYPE_FleeToRegion) > 0)
		{
			if (fMaxDist == 0.0)
				fMaxDist = pAI->GetAttributes()->Get_HintSenseDistance_Other();
			TGO::List_GetNearObject((TArray<IInstancePtr<IObject> >&)dHints, TProximity(), IFleeToRegion::GetClassScriptDef(), true, (unsigned int)-1, false);
		}
	}

	if (pValidator && pValidator->pSensor && pValidator->validatorCallback)
	{
		IAIHint* pTestHint = 0;
		for (IInstancePtr<IAIHint>* it = dHints.Begin(); it != dHints.End(); ++it)
		{
			pTestHint = *it;
			if (pTestHint && !pTestHint->Ghosted() && !pValidator->validatorCallback(pValidator->pAI, pValidator->pSensor, pTestHint))
				dHints.Erase(it--);
		}
	}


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









TVector TAITools::GetDistanceDelta(TAI* pAI, const TVector& vA, const TVector& vB) // FUNCTION: SHH 0x10614b00
{
	const TPlane& plane = pAI->GetOrientationPlane();
	TVector vDelta = vB - vA;
	TVector vVert = vDelta * TVector(plane.n);
	float fMax = pAI->GetAttributes()->Get_VerticalDisregardDistance();
	fMax *= fMax;
	if (vVert.LengthSquared() < fMax)
	{
		TVector vProjA = vA;
		TVector vProjB = vB;
		plane.ProjectPoint(vProjA);
		plane.ProjectPoint(vProjB);
		return vProjB - vProjA;
	}
	return vDelta;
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

void TAITools::HandleDeadAI(TAI* pAI, bool bCharacterDeleted) // FUNCTION: SHH 0x10614d90
{
	if (!pAI)
		return;
	if (!pAI->m_pCharacter)
		return;

	if (pAI->m_pCharacter->Inventory() && TGO::GetPlayer() != pAI->m_pCharacter)
		pAI->m_pCharacter->Inventory()->DropAll();

	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(pAI);
	if (squadID != -1)
	{
		TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);
		if (pSquad)
			pSquad->HandleDeath(pAI);
	}

	pAI->GetWorkingMemory()->ResetWorkingMemory();

	TAIWMFact factTarget;
	factTarget.SetTargetObject(GetAIObjectID(pAI), 1.0f);
	TAIMgr::GetWorkingMemoryCentral()->ClearWMFacts(factTarget);

	TAIWMFact factSource;
	factSource.SetSourceObject(GetAIObjectID(pAI), 1.0f);
	TAIMgr::GetWorkingMemoryCentral()->ClearWMFacts(factSource);

	TAIMgr::GetStimulusMgr()->RemoveSensingObject(pAI);
	pAI->m_bHandledDeath = true;
	TAIMgr::UnregisterAI(pAI);

	if (bCharacterDeleted)
		pAI->m_pCharacter = 0;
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

TVector TAITools::ClosestPointOnLineToPosition(const TVector& vStart, const TVector& vEnd, const TVector& vPos) // FUNCTION: SHH 0x10615160
{
	float fLenSq = (vEnd - vStart).LengthSquared();
	float u = ((vPos.x - vStart.x) * (vEnd.x - vStart.x) + (vPos.y - vStart.y) * (vEnd.y - vStart.y) + (vPos.z - vStart.z) * (vEnd.z - vStart.z)) / fLenSq;
	TVector vResult;
	vResult.x = vStart.x + u * (vEnd.x - vStart.x);
	vResult.y = vStart.y + u * (vEnd.y - vStart.y);
	vResult.z = vStart.z + u * (vEnd.z - vStart.z);
	return vResult;
}




















bool TAITools::GetObjectExtents(unsigned int hObject, TArray<TVector>& dExtents, const TVector& vFromPos) // FUNCTION: SHH 0x106152f0
{
	IObject* pObject = TGO::GetObject(hObject, false);
	ICharacter* pChar = FastCharacterCast(pObject);

	if (pObject && pObject->m_physicsRep)
	{
		if (pChar)
		{
			TVector vEyePosition = TGO::GetEyeLocation(pChar);
			TVector vChestPosition = TGO::GetChestLocation(pChar);
			TVector vFootPosition(pChar->Mtx_GetPosition());
			vFootPosition += TVector(pChar->GetAI()->GetOrientationPlane().n * 4.0f);
			dExtents.Add(vEyePosition);
			dExtents.Add(vChestPosition);
			dExtents.Add(vFootPosition);
		}
		else
		{
			TArray<physics::TRigidBody*>& dRigidBodies = pObject->m_physicsRep->GetRigidBodies();
			for (unsigned int iBody = 0; iBody < dRigidBodies.Length(); ++iBody)
			{
				physics::TRigidBody* pBody = dRigidBodies.At(iBody);
				TMatrix4 mWorld = pBody->GetWorldTransform();
				hkTransform hkWorldMtx = physics::ToHavokTransform(mWorld);
				hkAabb AABB;
				pBody->GetShape()->getAabb(hkWorldMtx, 0.0f, AABB);
				TVector vMin = physics::ToSlayerVector(AABB.m_min);
				TVector vMax = physics::ToSlayerVector(AABB.m_max);
				TVector vAABBCenter = vMin + (vMax - vMin) * 0.5f;
				TVector vForward = (vAABBCenter - vFromPos).Normal();
				TVector vRight = vForward % TVector::UNITY;
				dExtents.Add(vAABBCenter);

				unsigned int nNumIterations = (unsigned int)(Ceil((vMax - vMin).Length() * 0.5) / 60.0);
				TVector vDirection = vRight * 5.0f;
				for (int iIter = 1; iIter <= nNumIterations; ++iIter)
				{
					TVector vCenter(vAABBCenter);
					dExtents.Add(vCenter + vDirection * iIter);
					dExtents.Add(vCenter + vDirection * -iIter);
				}
			}
		}
		return true;
	}
	else if (pObject && pObject->Mesh())
	{
		TBoundBox bbox;
		pObject->Mesh()->GetLocalBounds(pObject->Mesh()->m_baseMesh, bbox);
		TVector vMin(bbox.m_vMin);
		TVector vMax(bbox.m_vMax);
		vMin = pObject->Mtx_GetWorld() * vMin;
		vMax = pObject->Mtx_GetWorld() * vMax;
		TVector vAverage = vMin + (vMax - vMin) * 0.5f;
		dExtents.Add(vAverage);
		dExtents.Add(TVector(vMin.x, vMin.y, vMin.z));
		dExtents.Add(TVector(vMin.x, vMin.y, vMax.z));
		dExtents.Add(TVector(vMax.x, vMin.y, vMax.z));
		dExtents.Add(TVector(vMax.x, vMin.y, vMin.z));
		dExtents.Add(TVector(vMin.x, vMax.y, vMin.z));
		dExtents.Add(TVector(vMin.x, vMax.y, vMax.z));
		dExtents.Add(TVector(vMax.x, vMax.y, vMax.z));
		dExtents.Add(TVector(vMax.x, vMax.y, vMin.z));
		return true;
	}

	return false;








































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

ICharacter* TAITools::GetClosestSquadMember(TAI* pAI, const TVector& direction, float angle, float range) // FUNCTION: SHH 0x10615f30
{
	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(pAI);

	if (squadID != -1)
	{
		TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);

		if (pSquad)
		{
			ICharacter* pMe = pAI->m_pCharacter;
			ICharacter* pSquadChar = 0;

			for (int i = 0; i < pSquad->GetNumSquadMembers(); ++i)
			{
				float rangeSq = range * range;
				TAI* pSquadAI = pSquad->GetSquadMembers()[i];

				if (pSquadAI == pAI)
					continue;



				if (pSquadChar)

				{
					ICharacter* newChar = pSquadAI->m_pCharacter;
					TVector newDist = newChar->Mtx_GetPosition() - pMe->Mtx_GetPosition();
					TVector oldDist = pSquadChar->Mtx_GetPosition() - pMe->Mtx_GetPosition();

					if (newDist.LengthSquared() < rangeSq && newDist.LengthSquared() < oldDist.LengthSquared())
					{
						float cos = direction ^ newDist.Normal();
						TRotation rotation(pMe->Mtx_GetWorld().ry, (float)(angle * 0.5));
						TVector angleVector = rotation.ToMatrix() * direction;

						if (cos >= (direction ^ angleVector))

							pSquadChar = newChar;
					}

				}
				else
				{
					TVector dist = pSquadAI->m_pCharacter->Mtx_GetPosition() - pMe->Mtx_GetPosition();

					if (dist.LengthSquared() < rangeSq)
					{
						float cos = direction ^ dist.Normal();
						TRotation rotation(pMe->Mtx_GetWorld().ry, (float)(angle * 0.5));
						TVector angleVector = rotation.ToMatrix() * direction;

						if (cos >= (direction ^ angleVector))

							pSquadChar = pSquadAI->m_pCharacter;
					}
				}

			}

			return pSquadChar;
		}
	}

	return 0;
}

void TAITools::OfferDialog(TAI* pAI, char* dialogType) // FUNCTION: SHH 0x10616380
{
	TDialogueEngine* pDE = TGO::Interface_DialogueEngine();
	if (pDE && pAI->m_pCharacter->Stun_GetCurrent() > 0.0f)
		pAI->m_pCharacter->PlayDialogLine(dialogType, 0, false, false, 0);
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

bool TAITools::AllowCover(TAI* pAI) // FUNCTION: SHH 0x10616710
{
	static const TIDString s_idAggressive = TIDStringLiteral("Aggressive");
	if (pAI->GetBrain()->Get_AggressionLevelName() == s_idAggressive && (pAI->GetBrain()->Get_Confidence()) > 180.0)
		return false;
	return true;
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

bool TAITools::TargetVisibleFrom(TAI* pAI, const TVector* pvFromPos, const TVector* pvTargetPos, const TVector* pvContactPos, unsigned int hOverrideTarget) // FUNCTION: SHH 0x106168d0
{
	if (pAI->GetAttributes()->Get_AlwaysSeeEnemy())
		return true;

	unsigned int hTarget = hOverrideTarget ? hOverrideTarget : pAI->GetBrain()->Get_TargetObject();
	IObject* pTargetObj = 0;
	TVector vTarget;
	if (pvTargetPos)
	{
		vTarget = *pvTargetPos;
	}
	else
	{
		pTargetObj = TGO::GetObject(hTarget, false);
		if (!pTargetObj)
			return false;
		vTarget = TGO::GetEyeLocation(pTargetObj);
	}

	TVector vFrom = pvFromPos ? *pvFromPos : TGO::GetEyeLocation(pAI->m_pCharacter);

	TCollision coll;
	IObject* pHitObject = 0;
	static TArray<IObject*> s_dIgnore;
	s_dIgnore.Clear();
	s_dIgnore.Add(pAI->m_pCharacter);
	s_dIgnore.Add((IObject*)pAI->m_pCharacter->pCapsules);
	if (pTargetObj)
		s_dIgnore.Add(pTargetObj);

	if (TGO::TestCollision_LineTrace(coll, vFrom, vTarget, 2.0f, 0x20000c, &pHitObject, &s_dIgnore))
	{
		if (!pHitObject || pHitObject->GetID() != hTarget)
			return false;
	}

	return true;
}

























EAIAggressionLevel TAITools::GetAggressionIndex(const TIDString& aggrName) // FUNCTION: SHH 0x10616bb0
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










void TBezierCurve::GetPointAtT(float t, TVector& vPoint) const // FUNCTION: SHH 0x10616c80
{


	ASSERTMSG(t >= 0.f && t <= 1.01f, TErrorString("TBezierCurve::GetPointAtT(): T must be between 0 and 1, t=%.2f.", t));
	float t2 = t * t;
	float oneMinusT = 1.0f - t;
	float oneMinusT2 = oneMinusT * oneMinusT;
	float oneMinusT3 = oneMinusT2 * oneMinusT;
	vPoint = m_aEndPoints[0] * oneMinusT3 + m_aTanPoints[0] * (3.0f * t * oneMinusT2) + m_aTanPoints[1] * (3.0f * t2 * oneMinusT) + m_aEndPoints[1] * (t2 * t);







}












float TBezierCurve::GetClosestT(const TVector& vP, float* pfDistSq, const TPlane* pProjectionPlane, float fStartAtT, unsigned int nSamples) const // FUNCTION: SHH 0x106172a0
{
	float fStep = 1.0f / (float)nSamples;
	float fBestT = 0.0f;
	float fBestDistSq = FLT_MAX;
	float fEndDistSq = (vP - m_aEndPoints[1]).LengthSquared();
	for (float t = fStartAtT; t <= 1.0f; t += fStep)
	{
		TVector vPt;
		GetPointAtT(t, vPt);
		float fPtEndDistSq = (vPt - m_aEndPoints[1]).LengthSquared();
		TVector vDelta = vPt - vP;
		if (pProjectionPlane)
			pProjectionPlane->ProjectVector(vDelta, vDelta);
		float fDistSq = vDelta.LengthSquared();
		if (fDistSq < fBestDistSq)
		{
			fBestDistSq = fDistSq;
			fBestT = t;
		}
	}
	if (pfDistSq)
		*pfDistSq = fBestDistSq;
	return fBestT;
}

bool TAITools::CanMoveToHint(TAI* pAI, IAIHint* pHint, float fRadius) // FUNCTION: SHH 0x106163f0
{
	if (!pHint)
		return false;

	TVector vPos = pHint->GetHintUsePosition(pAI);

	TAIWMFact fact;
	fact.SetFactType(FACT_Task, 1.0f);
	fact.SetTaskType(TASK_UseHint, 1.0f);
	fact.SetTargetObject(pHint->GetID(), 1.0f);
	fact.SetFactFlags(1, 1.0f);
	if (pAI->GetWorkingMemory()->FindWMFact(fact))
		return true;

	TAIStateUseHint* pUseHint = (TAIStateUseHint*)pAI->GetActiveState(STATE_UseHint);
	if (pUseHint && pUseHint->GetHint() != pHint && pUseHint->IsPaused())
		return false;

	if (pAI->GetBrain()->Get_ContainmentRegion() && !pAI->GetBrain()->Get_ContainmentRegion()->PointInRegion(vPos, fRadius))
		return false;

	return true;
}

bool TAITools::CanMoveTo(TAI* pAI, const TVector& vLocation, float fBloat) // FUNCTION: SHH 0x10616620
{
	TAIStateUseHint* pUseHint = (TAIStateUseHint*)pAI->GetActiveState(STATE_UseHint);
	if (pUseHint && pUseHint->IsPaused())
		return false;

	if (pAI->GetBrain()->Get_ContainmentRegion())
	{
		IContainmentRegion* pRegion = pAI->GetBrain()->Get_ContainmentRegion();
		if (!pRegion->PointInRegion(vLocation, fBloat))
			return false;
	}

	return true;
}

// FUNCTION: SHH 0x10618cd0 ??0hkMatrix3@@QAE@ABV0@@Z
