// include: c:\slayer\PC
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_AIActionGotoEnemyVisiblePosition.h"
#include "SrcCore\GCore\GObjects\AI.h"
#include "SHV_AIEnumValues.h"
#include "SHV_AISensorEnemyVisiblePosition.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AISensorMgr.h"
#include "../../SrcCore/GCore/AITools.h"
#include "AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include "../../SrcCore/GCore/AITriggers.h"
#include "../../SrcCore/GCore/AIEvents.h"
#include "../../SrcCore/GCore/AIStateGoto.h"










// Sets nothing up beyond the base action. InitAction() adds the "target found" effect.
TAIActionGotoEnemyVisiblePosition::TAIActionGotoEnemyVisiblePosition() // FUNCTION: SHH 0x10e01d50
{

}
// Has nothing to release beyond the base action.
TAIActionGotoEnemyVisiblePosition::~TAIActionGotoEnemyVisiblePosition() // FUNCTION: SHH 0x10e01d70
{

}
// Declares that the action ends with the target found. There are no preconditions in the world state.
void TAIActionGotoEnemyVisiblePosition::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e01d90
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_TargetFound, 0, WST_Bool, 1);










}
// Requires a reachable spot with a view of the enemy, and no task or hint. If so, raises "can't path to enemy".
bool TAIActionGotoEnemyVisiblePosition::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e01dc0
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	if (pAI->GetWorkingMemory()->FindWMFact(factQuery))
		return false;

	IAIHint* pCurrentHint = pAI->GetCurrentHint(false);
	if (pCurrentHint)
		return false;

	TAISensorEnemyVisiblePosition* pSensor = (TAISensorEnemyVisiblePosition*)pAI->GetSensorMgr()->FindSensor(static_cast<EAISensorType>(SENSORTYPE_EnemyVisiblePosition));
	if (pSensor && pSensor->IsPositionValid())
	{
		if (TAITools::CanMoveTo(pAI, pSensor->GetEnemyVisibleFromPosition(), 6.0f))
		{
			if (pSensor->GetEnemyVisibleFromPosition() != pAI->GetPosition())
			{
				if (TAIMgr::GetPathFinder()->HasPath(pAI, pSensor->GetEnemyVisibleFromPosition(), PATHTYPE_INVALID))
				{
					pAI->GetEvents()->HandleEvent(AIEVENT_CantPathToEnemy, 0);
					return true;
				}
			}
		}
	}

	return false;















}
// Runs to the spot from which the enemy can be seen, with the head turned to the target. Uses the spot up.
void TAIActionGotoEnemyVisiblePosition::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e02070
{
	TAISensorEnemyVisiblePosition* pSensor = (TAISensorEnemyVisiblePosition*)pAI->GetSensorMgr()->FindSensor(static_cast<EAISensorType>(SENSORTYPE_EnemyVisiblePosition));
	if (pSensor && pSensor->IsPositionValid())
	{
		pAI->LayerState(STATE_Goto);
		TAIStateGoto* pStateGoto = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
		if (pStateGoto)
		{
			pSensor->ResetPosition();
			pStateGoto->SetDestPosition(pSensor->GetEnemyVisibleFromPosition(), TVector::ZERO, false);
			pStateGoto->SetDistanceThreshold(12.0f);

			pAI->GetBrain()->Set_HeadTrackTarget(true);
			pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
		}
	}

	Parent::ActivateAction(pAI, worldState);

}
// Adds no checks of its own: the action stays valid as long as the AI exists.
bool TAIActionGotoEnemyVisiblePosition::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e02140
{
	if (!Parent::ValidateAction(pAI))
		return false;
	return true;



}
// Returns true once the move has ended, whether it reached the spot or failed.
bool TAIActionGotoEnemyVisiblePosition::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e02170
{
	if (StateFailed(pAI, STATE_Goto) || StateComplete(pAI, STATE_Goto))
		return true;
	return false;
}





// Compiler-generated in this object:
// FUNCTION: SHH 0x10e022d0 ??_GTAIActionGotoEnemyVisiblePosition@@UAEPAXI@Z
