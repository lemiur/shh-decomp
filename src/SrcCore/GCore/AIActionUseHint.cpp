#include "AIActionUseHint.h"
#include "AI.h"
#include "AITools.h"
#include "IAIHint.h"
#include "AIWorldState.h"
#include "AIBrain.h"
#include "AIStateUseHint.h"
#include "AIDatabase.h"
#include "VariableOperationNames.h"





















TAIActionUseHint::TAIActionUseHint() // FUNCTION: SHH 0x10683580
{

}

TAIActionUseHint::~TAIActionUseHint() // FUNCTION: SHH 0x106835a0
{

}

void TAIActionUseHint::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x106835c0
{
	Parent::InitAction(pActionRecord);



	m_worldStatePreconditions.SetWSProp(WSK_AtNode, 0, WST_Variable, WSK_UsingNode);
	m_worldStatePreconditions.SetWSProp(WSK_AtNodeType, 0, WST_EnumNodeType, NODETYPE_Hint);



	m_worldStateEffects.SetWSProp(WSK_UsingNode, 0, WST_Variable, WSK_UsingNode);
}

void TAIActionUseHint::SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10683620
{
	Parent::SetDynPlanWSPreconditions(pAI, worldStateGoal);

	TAIWorldStateProperty* pProp = worldStateGoal.GetWSProp(WSK_AtNode, TAITools::GetAIObjectID(pAI));
	if (pProp && pProp->m_hWSValue)
	{


		IAIHint* pHint = (IAIHint*)TAITools::GetObject(pProp->m_hWSValue);





		if (pHint && pHint->RequiresArmedWeapon())
		{
			m_dynWorldStatePreconditions.SetWSProp(WSK_WeaponArmed, TAITools::GetAIObjectID(pAI), WST_Int, 1);
		}
	}

}

bool TAIActionUseHint::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x106836c0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	TAIWorldStateProperty* pWSProp = worldStateGoal.GetWSProp(WSK_UsingNode);
	if (!pWSProp)
	{
		return false;
	}

	IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(pWSProp->m_hWSValue));
	if (!pHint)
	{
		return false;
	}




	if (m_pActionRecord->eHintType != HINTTYPE_INVALID && pHint->GetHintType() != m_pActionRecord->eHintType)
	{
		return false;
	}



	return true;

}

bool TAIActionUseHint::ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK) // FUNCTION: SHH 0x10683760
{
	if (!Parent::ValidateWSPreconditions(pAI, worldStateCur, worldStateGoal, pFailedWSK))
	{
		return false;
	}



	TAIWorldStateProperty* pProp = worldStateCur.DereferenceWSProp(WSK_AtNode);

	if (pProp)
	{


		IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(pProp->m_hWSValue));
		if (pHint)
		{



			if (pHint->RequiresArmedWeapon())
			{



				TAIWorldStateProperty* pWeaponProp = worldStateCur.GetWSProp(WSK_WeaponArmed);
				if (pWeaponProp && !pWeaponProp->m_nWSValue)
				{
					if (pFailedWSK)
					{
						*pFailedWSK = pWeaponProp->m_eWSKey;

						return false;
					}
				}
			}
		}
	}



	return true;
}

void TAIActionUseHint::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10683810
{



	TAIWorldStateProperty* pProp = worldStateGoal.GetWSProp(WSK_UsingNode);



	IAIHint* pHint = 0;



	if (pProp)
	if (IAIHint* pNode = static_cast<IAIHint*>(TAITools::GetObject(pProp->m_hWSValue)))
	{



		if (!pNode->ValidForCharacter(pAI->m_pCharacter))
			return;





		pAI->SetState(STATE_UseHint);
		TAIStateUseHint* pState = static_cast<TAIStateUseHint*>(pAI->GetActiveState(STATE_UseHint));
		if (pState)
		{
			pState->SetHint(pNode);
			if (pState->GetStatus() == STATESTATUS_Complete)
				return;
		}





		if (pNode->MustObeyFacing())
		{
			pAI->GetBrain()->Set_FaceType(FACETYPE_HintFacing);
			pAI->GetBrain()->Set_FaceObject(pNode->GetID());
		}
	}



	pAI->GetBrain()->Set_NavStatus(NAV_Unset);

	Parent::ActivateAction(pAI, worldStateGoal);

}

void TAIActionUseHint::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10683940
{
	Parent::DeactivateAction(pAI);

	pAI->GetBrain()->Set_FaceType(FACETYPE_None);
	pAI->GetBrain()->Set_FaceObject(0);
}

bool TAIActionUseHint::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10683990
{
	if (StateComplete(pAI, STATE_UseHint))
		return true;
	return false;





}

bool TAIActionUseHint::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x106839c0
{
	if (!Parent::ValidateAction(pAI))
	{
		return false;
	}

	IAIHint* pHint = pAI->GetCurrentHint(false);

	if (StateFailed(pAI, STATE_UseHint))
	{
		return false;
	}



	if (!pHint || !HintIsValid(pAI, pHint, 0, TACTICS_Standard))
	{
		return false;
	}

	return true;
}

void TAIActionUseHint::DebugText(TArray<TString>& debugText, TAI* pAI) const // FUNCTION: SHH 0x10683a40
{
	Parent::DebugText(debugText, pAI);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10683ba0 ??_ETAIActionUseHint@@UAEPAXI@Z
