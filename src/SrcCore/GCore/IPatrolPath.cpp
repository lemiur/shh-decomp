#include "XMLHeader.h"
#include "IPatrolPath.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "IPatrolNode.h"
#include "AI.h"
#include "AIBrain.h"
#include "GObjects/TInstRenderData.h"
#include "StdAssert.h"
static const char* s_OnCompleteActions[] = { "End Patrol", "Loop", "Reverse", 0 };
inline void TAIBrain::Set_PatrolPath(IPatrolPath* pPath) { m_pPatrolPath = pPath; }






INSTANCE_IMPLEMENT(IPatrolPath, IEntity) // FUNCTION: SHH 0x106d0db0 // FUNCTION: SHH 0x106d0dc0 // FUNCTION: SHH 0x106d0dd0 // FUNCTION: SHH 0x106d0de0 // FUNCTION: SHH 0x106d0df0













// Starts without nodes and characters. By default, a patrol turns around at the end of the path.
IPatrolPath::IPatrolPath() : m_iRecentNode(-1), m_eOnCompleteAction(Reverse), m_pTriggerPatroller(0), m_pCurrentPatroller(0) // FUNCTION: SHH 0x106d0e30
{


	m_dPatrolNodes.Reserve(8);
}
// Nothing to release beyond the members.
IPatrolPath::~IPatrolPath() // FUNCTION: SHH 0x106d0f10
{

}
// Sends the assigned character on patrol along this path, if he is alive.
void IPatrolPath::Trigger() // FUNCTION: SHH 0x106d0f90
{
	if (m_pTriggerPatroller && m_pTriggerPatroller->m_health.current > 0.0)
	{
		OrderPatrol(m_pTriggerPatroller);
	}
}
// Calls the assigned character off the patrol, if he is alive.
void IPatrolPath::UnTrigger() // FUNCTION: SHH 0x106d1010
{
	if (m_pTriggerPatroller && m_pTriggerPatroller->m_health.current > 0.0)
	{
		CancelPatrol(m_pTriggerPatroller);
	}
}
// Gives a character this path to patrol and makes him choose a new action.
void IPatrolPath::OrderPatrol(ICharacter* pCharacter) // FUNCTION: SHH 0x106d1090
{
	ASSERTMSG(pCharacter, "IPatrolPath::OrderPatrol() Requires a valid AI character.");
	pCharacter->GetAI()->GetBrain()->Set_PatrolPath(this);
	pCharacter->GetAI()->GetBrain()->Set_SelectAction(true);
}
// Takes the patrol path away from a character and makes him choose a new action.
void IPatrolPath::CancelPatrol(ICharacter* pCharacter) // FUNCTION: SHH 0x106d11a0
{
	ASSERTMSG(pCharacter, "IPatrolPath::OrderPatrol() Requires a valid AI character.");
	pCharacter->GetAI()->GetBrain()->Set_PatrolPath(0);
	pCharacter->GetAI()->GetBrain()->Set_SelectAction(true);
}
// Remembers who is walking the path and which node he goes to.
void IPatrolPath::NotifyStartPatrol(ICharacter* pCharacter, unsigned int iDestNode) // FUNCTION: SHH 0x106d12b0
{
	ASSERTMSG(pCharacter, "IPatrolPath::NotifyStartPatrol() Requires a valid AI character.");
	m_pCurrentPatroller = pCharacter;
	m_iRecentNode = iDestNode;
}
// Records that nobody is walking the path any more.
void IPatrolPath::NotifyEndPatrol(ICharacter* pCharacter) // FUNCTION: SHH 0x106d1390
{
	ASSERTMSG(pCharacter, "IPatrolPath::NotifyEndPatrol() Requires a valid AI character.");
	m_pCurrentPatroller = (ICharacter*)0;
}
// Triggers the objects listed for completion, every time the character reaches an end of the path.
void IPatrolPath::NotifyPatrolComplete() // FUNCTION: SHH 0x106d1470
{
	for (int unk1 = 0; unk1 < m_dTriggerWhenDone.Length(); unk1++)
	{
		SendTrigger(m_dTriggerWhenDone.At(unk1), false);
	}
}
void IPatrolPath::Prop_Serialize() // FUNCTION: SHH 0x106d14f0
{
	IObject::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInstPtr("Patrol On Trigger", m_pTriggerPatroller, 0)->SetHelpText("Character will be assigned to this patrol path when IPatrolPath is triggered.");
	GetClassScriptDef()->Prop_AddDrp("On Complete", m_eOnCompleteAction, 0, s_OnCompleteActions, 3)->SetHelpText("What to do when patrol path is complete.");

	TArray<TTypeInfoPrim> focusTypes;
	focusTypes.Add(IPatrolNode::GetRTTI());
	GetClassScriptDef()->Prop_AddInstPtrList("Patrol Nodes", m_dPatrolNodes, 256, 0, focusTypes)->SetHelpText("The patrol nodes to include in this path upon spawning.");
	GetClassScriptDef()->Prop_AddInstPtrList("Trigger When Complete", m_dTriggerWhenDone, 4, 0)->SetHelpText("Triggers when a patrol has been completed. These can trigger multiple times on looping paths.");
}
// Links the nodes in their order, the assigned character and the triggered objects in the editor.
void IPatrolPath::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106d1650
{



	IObject* pFrom = this;

	for (unsigned int iNode = 0; iNode < (unsigned int)m_dPatrolNodes.Length(); ++iNode)
	{
		dList.Add(new TInstRenderDataLink(pFrom, m_dPatrolNodes[iNode], TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
		pFrom = m_dPatrolNodes[iNode];
	}


	if (m_pTriggerPatroller)
	{
		dList.Add(new TInstRenderDataLink(this, m_pTriggerPatroller, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	}




	for (int i = 0; i < m_dTriggerWhenDone.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dTriggerWhenDone[i], TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
	}


	IEntity::SlayEd_QueryDrawInfo(dList);
}
// Uses its own patrol path icon in the editor.
const char* IPatrolPath::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106d1b40
{
	return "patrol_path";
}



// Compiler-generated in this object:
// FUNCTION: SHH 0x106d1fe0 ??_GIPatrolPath@@UAEPAXI@Z
// FUNCTION: SHH 0x106d2a80 ??_G?$TScriptDefTemplate@UIPatrolPath@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106d2020 ??0?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAE@XZ

// FUNCTION: SHH 0x106d20a0 ??1?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAE@XZ

// FUNCTION: SHH 0x106d21d0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEXXZ

// FUNCTION: SHH 0x106d2210 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEXXZ

// FUNCTION: SHH 0x106d2310 ??_E?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106d2350 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAEXH@Z

// FUNCTION: SHH 0x106d2520 ?Erase@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAEXPAU?$IInstancePtr@UIPatrolNode@@@@0@Z

// FUNCTION: SHH 0x106d2640 ?Allocate@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@CAPAU?$IInstancePtr@UIPatrolNode@@@@H@Z

// FUNCTION: SHH 0x106d2690 ??$Move@PAU?$IInstancePtr@UIPatrolNode@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIPatrolNode@@@@00@Z

