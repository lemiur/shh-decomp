#include "ITrigger.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
struct TCinematicTriggerData;

// FUNCTION: SHH 0x104ebee0 ?CreateInstance@?$TScriptDefTemplate@UITrigger@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec060 ?GetTypeInfo@?$TScriptDefTemplate@UITrigger@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec090 ?CreateDefaultInstance@?$TScriptDefTemplate@UITrigger@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec7b0 ?CreateInstance@?$TScriptDefTemplate@UITriggerBound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec930 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerBound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec960 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerBound@@@@MAEPAUIInstance@@XZ

template IInstance* TScriptDefTemplate<ITrigger>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<ITrigger>::GetTypeInfo();
template IInstance* TScriptDefTemplate<ITrigger>::CreateDefaultInstance();
template IInstance* TScriptDefTemplate<ITriggerBound>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<ITriggerBound>::GetTypeInfo();
template IInstance* TScriptDefTemplate<ITriggerBound>::CreateDefaultInstance();
// FUNCTION: SHH 0x104ea000 ??0?$TArray@UTCinematicTriggerData@@@@QAE@XZ
template TArray<TCinematicTriggerData>::TArray();
// FUNCTION: SHH 0x104ea080 ??1?$TArray@UTCinematicTriggerData@@@@UAE@XZ
template TArray<TCinematicTriggerData>::~TArray();
// FUNCTION: SHH 0x104ea180 ?OnHeapSwitch@?$TArray@UTCinematicTriggerData@@@@UAEXXZ
template void TArray<TCinematicTriggerData>::OnHeapSwitch();
// FUNCTION: SHH 0x104ea1c0 ?OnHeapReset@?$TArray@UTCinematicTriggerData@@@@UAEXXZ
template void TArray<TCinematicTriggerData>::OnHeapReset();
// FUNCTION: SHH 0x104ea2d0 ?At@?$TArray@UTCinematicTriggerData@@@@QAEAAUTCinematicTriggerData@@H@Z
template TCinematicTriggerData& TArray<TCinematicTriggerData>::At(int);
// FUNCTION: SHH 0x104ea3c0 ??$Destroy@PAUTCinematicTriggerData@@@opt@@YAXPAUTCinematicTriggerData@@0@Z
template void opt::Destroy<TCinematicTriggerData*>(TCinematicTriggerData*, TCinematicTriggerData*);
// FUNCTION: SHH 0x104eb430 ?SetLength@?$TArray@UTCinematicTriggerData@@@@QAEXHABUTCinematicTriggerData@@@Z
template void TArray<TCinematicTriggerData>::SetLength(int, TCinematicTriggerData const&);
// FUNCTION: SHH 0x104eb570 ?Add@?$TArray@UTCinematicTriggerData@@@@QAEHABUTCinematicTriggerData@@@Z
template int TArray<TCinematicTriggerData>::Add(TCinematicTriggerData const&);
// FUNCTION: SHH 0x104eb7a0 ?Remove@?$TArray@UTCinematicTriggerData@@@@QAE_NH@Z
template bool TArray<TCinematicTriggerData>::Remove(int);
// FUNCTION: SHH 0x104eb960 ?Erase@?$TArray@UTCinematicTriggerData@@@@QAEXPAUTCinematicTriggerData@@0@Z
template void TArray<TCinematicTriggerData>::Erase(TCinematicTriggerData*, TCinematicTriggerData*);
// FUNCTION: SHH 0x104eba50 ?Expand@?$TArray@UTCinematicTriggerData@@@@AAEXH@Z
template void TArray<TCinematicTriggerData>::Expand(int);
// FUNCTION: SHH 0x104ebaf0 ?MoveToNewBuffer@?$TArray@UTCinematicTriggerData@@@@AAEXXZ
template void TArray<TCinematicTriggerData>::MoveToNewBuffer();
// FUNCTION: SHH 0x104ebb70 ?SetAllocLength@?$TArray@UTCinematicTriggerData@@@@QAEXH@Z
template void TArray<TCinematicTriggerData>::SetAllocLength(int);
// FUNCTION: SHH 0x104ebce0 ?Allocate@?$TArray@UTCinematicTriggerData@@@@CAPAUTCinematicTriggerData@@H@Z
template TCinematicTriggerData* TArray<TCinematicTriggerData>::Allocate(int);
// FUNCTION: SHH 0x104ea290 ??_G?$TArray@UTCinematicTriggerData@@@@UAEPAXI@Z
