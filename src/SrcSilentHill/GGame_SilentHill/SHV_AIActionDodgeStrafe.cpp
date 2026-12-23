#include "SHV_AIActionDodgeStrafe.h"
#include "AI.h"
#include "SHV_AIEnumValues.h"
#include "SHV_AISensorSafeFirePosition.h"
#include "../../SrcCore/GCore/AIWeaponTools.h"
#include "../../SrcCore/GCore/AISensorMgr.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AIStateGoto.h"
#include "SHV_CharClassNames.h"















TAIActionDodgeStrafe::TAIActionDodgeStrafe() // FUNCTION: SHH 0x10e00b80
{

}

TAIActionDodgeStrafe::~TAIActionDodgeStrafe() // FUNCTION: SHH 0x10e00ba0
{

}

void TAIActionDodgeStrafe::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e00bc0
{
	Parent::InitAction(pActionRecord);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponLoaded, 0, WST_Bool, 1);
	m_worldStatePreconditions.SetWSProp(WSK_WeaponArmed, 0, WST_Bool, 1);
	m_worldStateEffects.SetWSProp(WSK_TargetIsAimingAtMe, 0, WST_Bool, 0);
	m_worldStateEffects.SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 0);
	m_worldStateEffects.SetWSProp(WSK_ReactedToWorldStateEvent, 0, WST_WorldStateEvent, WSE_FriendlyInWay);










}

bool TAIActionDodgeStrafe::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e00c40
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (!TAIWeaponTools::CanShoot(pAI))
		return false;

	if (pAI->GetCurrentHint(false))
		return false;

	if (!pAI->GetBrain()->Get_TargetVisibleFromWeapon())
		return false;

	TAISensorSafeFirePosition* pSensor = (TAISensorSafeFirePosition*)pAI->GetSensorMgr()->FindSensor(static_cast<EAISensorType>(SENSORTYPE_SafeFirePosition));
	if (!pSensor || !pSensor->IsPositionValid() || TAITools::DistanceWithinThreshold(pAI, pAI->GetPosition(), pSensor->GetSafeFirePosition(), 12.0f))
		return false;

	TAIWMFact factHintQuery;
	factHintQuery.SetFactType(FACT_Task, 1.0f);
	TAIWMFact* pFactTask = pAI->GetWorkingMemory()->FindWMFact(factHintQuery);
	if (pFactTask)
		return false;

	return true;


























}

void TAIActionDodgeStrafe::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e00e10
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (!pState || pState->GetStatus() != STATESTATUS_Ready)
	{
		TAISensorSafeFirePosition* pSensor = (TAISensorSafeFirePosition*)pAI->GetSensorMgr()->FindSensor(static_cast<EAISensorType>(SENSORTYPE_SafeFirePosition));
		if (pSensor && pSensor->IsPositionValid())
		{
			pAI->LayerState(STATE_Goto);
			TAIStateGoto* pStateGoto = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
			if (pStateGoto)
			{
				pStateGoto->SetDestPosition(pSensor->GetSafeFirePosition(), TVector::ZERO, false);
				pStateGoto->SetDistanceThreshold(10.0f);
				pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Jog);
			}
		}
	}
	else
	{
		pAI->GetBrain()->Set_NavStatus(NAV_Unset);
	}
	Parent::ActivateAction(pAI, worldState);







}

bool TAIActionDodgeStrafe::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e00f00
{
	if (StateFailed(pAI, STATE_Goto) || StateComplete(pAI, STATE_Goto))
	{
		pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, pAI->GetHOBJECT(), WST_Bool, 0);
		return true;
	}
	return false;



}

bool TAIActionDodgeStrafe::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e00f70
{
	if (!TAIWeaponTools::CanShoot(pAI))
		return false;

	TAIWMFact factHintQuery;
	factHintQuery.SetFactType(FACT_Task, 1.0f);
	TAIWMFact* pFactTask = pAI->GetWorkingMemory()->FindWMFact(factHintQuery);
	if (pFactTask)
		return false;

	return true;






}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e01180 ??_ETAIActionDodgeStrafe@@UAEPAXI@Z
