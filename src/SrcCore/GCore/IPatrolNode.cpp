#include "XMLHeader.h"
#include "IPatrolNode.h"
#include "InstanceManager.h"
#include "AI.h"












INSTANCE_IMPLEMENT(IPatrolNode, IAIHint) // FUNCTION: SHH 0x106d0650 // FUNCTION: SHH 0x106d0660 // FUNCTION: SHH 0x106d0670 // FUNCTION: SHH 0x106d0680 // FUNCTION: SHH 0x106d0690





IPatrolNode::IPatrolNode() // FUNCTION: SHH 0x106d06d0
{





	m_taskFlags |= TASKFLAG_AllowAttacking | TASKFLAG_CancelIfEnemyDetected | TASKFLAG_CancelIfEnemySpotted | TASKFLAG_CancelIfEnemyHeard;

	m_eHintType = HINTTYPE_PatrolNode;
}

IPatrolNode::~IPatrolNode() // FUNCTION: SHH 0x106d0720
{

}

bool IPatrolNode::Init() // FUNCTION: SHH 0x106d0740
{
	return Parent::Init();
}

void IPatrolNode::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106d0760
{
	Parent::HandleArrival(pAI);
}

void IPatrolNode::HandleDeparture(TAI* pAI) // FUNCTION: SHH 0x106d0780
{
	Parent::HandleDeparture(pAI);
}

void IPatrolNode::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106d07a0
{
	Parent::HandleUseComplete(pAI);
	pAI->GetBrain()->Set_SelectAction(true);



}

void IPatrolNode::Prop_Serialize() // FUNCTION: SHH 0x106d07d0
{
	Parent::Prop_Serialize();
}

void IPatrolNode::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106d07f0
{
	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* IPatrolNode::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106d0810
{
	return "patrol_node";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106d09d0 ??_GIPatrolNode@@UAEPAXI@Z
// FUNCTION: SHH 0x106d0d60 ??_G?$TScriptDefTemplate@UIPatrolNode@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106d0a10 ?CreateInstance@?$TScriptDefTemplate@UIPatrolNode@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106d0b90 ?GetTypeInfo@?$TScriptDefTemplate@UIPatrolNode@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106d0bc0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPatrolNode@@@@MAEPAUIInstance@@XZ
