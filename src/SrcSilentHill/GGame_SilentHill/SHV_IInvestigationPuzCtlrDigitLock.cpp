#include "SHV_IInvestigationPuzCtlrDigitLock.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "StdDynArray.hpp"
INSTANCE_IMPLEMENT(IInvestigationPuzzle_DigitLock, IInvestigationPuzzleController) // FUNCTION: SHH 0x10e81070 // FUNCTION: SHH 0x10e81080 // FUNCTION: SHH 0x10e81090 // FUNCTION: SHH 0x10e810a0 // FUNCTION: SHH 0x10e810b0











void IInvestigationPuzzle_DigitLock::Tick() // FUNCTION: SHH 0x10e81170
{
}























bool IInvestigationPuzzle_DigitLock::ProcessInterrupt() // FUNCTION: SHH 0x10e81260
{
	return true;
}

bool IInvestigationPuzzle_DigitLock::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e81270
{
	return false;
}



// FUNCTION: SHH 0x10e82590 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e82710 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e82740 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@MAEPAUIInstance@@XZ // Open. The declined default object constructor reserves a different frame in retail.
// FUNCTION: SHH 0x10e82ad0 ??_GIInvestigationPuzzle_DigitLock@@UAEPAXI@Z
// FUNCTION: SHH 0x10e82b70 ??_E?$TScriptDefTemplate@UIInvestigationPuzzle_DigitLock@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10e81bf0 ?Add@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEHABU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@Z
template int TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Add(IInstancePtr<IInvestigationPuzzle_DigitLock> const&);
// FUNCTION: SHH 0x10e820d0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@AAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10e821b0 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::SetAllocLength(int);

// FUNCTION: SHH 0x10e81b30 ?Clear@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Clear();
// FUNCTION: SHH 0x10e81e50 ??1?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@QAE@XZ
template IInstancePtr<IInvestigationPuzzle_DigitLock>::~IInstancePtr();
// FUNCTION: SHH 0x10e81f40 ?At@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEAAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@H@Z
template IInstancePtr<IInvestigationPuzzle_DigitLock>& TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::At(int);
// FUNCTION: SHH 0x10e82030 ?Expand@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Expand(int);
// FUNCTION: SHH 0x10e82380 ?Allocate@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@CAPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@H@Z
template IInstancePtr<IInvestigationPuzzle_DigitLock>* TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Allocate(int);
// FUNCTION: SHH 0x10e823d0 ?Erase@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAEXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@0@Z
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::Erase(IInstancePtr<IInvestigationPuzzle_DigitLock>*, IInstancePtr<IInvestigationPuzzle_DigitLock>*);
// FUNCTION: SHH 0x10e82bc0 ??0?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@QAE@XZ
template TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::TArray();
// FUNCTION: SHH 0x10e82c40 ??1?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAE@XZ
template TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::~TArray();
// FUNCTION: SHH 0x10e82d70 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::OnHeapSwitch();
// FUNCTION: SHH 0x10e82db0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> >::OnHeapReset();
// FUNCTION: SHH 0x10e82eb0 ??_E?$TArray@U?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@@@UAEPAXI@Z


// FUNCTION: SHH 0x10e824f0 ??$Move@PAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInvestigationPuzzle_DigitLock@@@@00@Z

#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "StdRTTI.h"

// FUNCTION: SHH 0x10e81e60 ??$rtti_cast@UTPuzzleDigitLockStateMachineMessage@@@@YAPAUTPuzzleDigitLockStateMachineMessage@@PAUTRTTI@@@Z
template TPuzzleDigitLockStateMachineMessage* rtti_cast<TPuzzleDigitLockStateMachineMessage>(TRTTI*);
// FUNCTION: SHH 0x10e81ed0 ??$rtti_cast@UTPuzzleDigitLockStateMachineMessageRequestID@@@@YAPAUTPuzzleDigitLockStateMachineMessageRequestID@@PAUTRTTI@@@Z
template TPuzzleDigitLockStateMachineMessageRequestID* rtti_cast<TPuzzleDigitLockStateMachineMessageRequestID>(TRTTI*);
