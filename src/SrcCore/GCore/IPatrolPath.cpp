#include "IPatrolPath.h"
#include "GObjects/InstanceManager.h"
#include "GObjects/ICharacter.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"














INSTANCE_IMPLEMENT(IPatrolPath, IEntity) // FUNCTION: SHH 0x106d0db0 // FUNCTION: SHH 0x106d0dc0 // FUNCTION: SHH 0x106d0dd0 // FUNCTION: SHH 0x106d0de0 // FUNCTION: SHH 0x106d0df0














IPatrolPath::IPatrolPath() : m_iRecentNode(-1), m_eOnCompleteAction(Reverse), m_pTriggerPatroller(0), m_pCurrentPatroller(0) // FUNCTION: SHH 0x106d0e30
{


	m_dPatrolNodes.Reserve(8);
}

IPatrolPath::~IPatrolPath() // FUNCTION: SHH 0x106d0f10
{

}

void IPatrolPath::Trigger() // STUB: SHH 0x106d0f90
{
	// The condition reads a float at +0x170 of the patroller, which no header names yet.



}

void IPatrolPath::UnTrigger() // STUB: SHH 0x106d1010
{
	// Mirrors Trigger, calling CancelPatrol (vtable slot 150).



}

void IPatrolPath::OrderPatrol(ICharacter* pCharacter) // STUB: SHH 0x106d1090
{
	ASSERTMSG(pCharacter, TErrorString("IPatrolPath::OrderPatrol() Requires a valid AI character."));
	// The rest reads the character chain at +0x9d8 and +0x74 and the vtable slot at +0x90; not yet reconstructed.

}

void IPatrolPath::CancelPatrol(ICharacter* pCharacter) // STUB: SHH 0x106d11a0
{
	// Not yet reconstructed.


}

void IPatrolPath::NotifyStartPatrol(ICharacter* pCharacter, unsigned int iDestNode) // STUB: SHH 0x106d12b0
{
	// Not yet reconstructed.


}

void IPatrolPath::NotifyEndPatrol(ICharacter* pCharacter) // STUB: SHH 0x106d1390
{
	ASSERTMSG(pCharacter, TErrorString("IPatrolPath::NotifyEndPatrol() Requires a valid AI character."));
	m_pCurrentPatroller = 0;
}

void IPatrolPath::NotifyPatrolComplete() // FUNCTION: SHH 0x106d1470
{
	for (int unk1 = 0; unk1 < m_dTriggerWhenDone.Length(); unk1++)
	{
		SendTrigger(m_dTriggerWhenDone.At(unk1), false);
	}
}
void IPatrolPath::Prop_Serialize() // STUB: SHH 0x106d14f0
{
	// Not yet reconstructed.








}

void IPatrolPath::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x106d1650
{
	// Editor build only; not yet reconstructed.























}

const char* IPatrolPath::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106d1b40
{
	return "patrol_path";
}



// Compiler-generated in this object:
// FUNCTION: SHH 0x106d1fe0 ??_GIPatrolPath@@UAEPAXI@Z
// FUNCTION: SHH 0x106d2a80 ??_G?$TScriptDefTemplate@UIPatrolPath@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106d2020 ??0?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAE@XZ
template TArray<IInstancePtr<IPatrolNode> >::TArray();
// FUNCTION: SHH 0x106d20a0 ??1?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAE@XZ
template TArray<IInstancePtr<IPatrolNode> >::~TArray();
// FUNCTION: SHH 0x106d21d0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPatrolNode> >::OnHeapSwitch();
// FUNCTION: SHH 0x106d2210 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPatrolNode> >::OnHeapReset();
// FUNCTION: SHH 0x106d2310 ??_E?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106d2350 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IPatrolNode> >::SetAllocLength(int);
// FUNCTION: SHH 0x106d2520 ?Erase@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAEXPAU?$IInstancePtr@UIPatrolNode@@@@0@Z
template void TArray<IInstancePtr<IPatrolNode> >::Erase(IInstancePtr<IPatrolNode>*, IInstancePtr<IPatrolNode>*);
// FUNCTION: SHH 0x106d2640 ?Allocate@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@CAPAU?$IInstancePtr@UIPatrolNode@@@@H@Z
template IInstancePtr<IPatrolNode>* TArray<IInstancePtr<IPatrolNode> >::Allocate(int);
// FUNCTION: SHH 0x106d2690 ??$Move@PAU?$IInstancePtr@UIPatrolNode@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIPatrolNode@@@@00@Z
template void opt::Move<IInstancePtr<IPatrolNode>*, IInstancePtr<IPatrolNode>*>(IInstancePtr<IPatrolNode>*, IInstancePtr<IPatrolNode>*, IInstancePtr<IPatrolNode>*);
