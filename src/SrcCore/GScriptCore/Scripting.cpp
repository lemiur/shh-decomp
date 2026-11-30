#include "Scripting.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x111a9b30 ??0?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAE@XZ
// FUNCTION: SHH 0x111a9bb0 ?Add@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAEHABU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@Z
// FUNCTION: SHH 0x111a9d00 ??0?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAE@XZ
// FUNCTION: SHH 0x111a9d80 ?Add@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAEHABU?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@Z
// FUNCTION: SHH 0x111a9ee0 ??0?$TArray@UTLinkedSequence@scripting@@@@QAE@XZ
// FUNCTION: SHH 0x111aa140 ?At@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAEAAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aa230 ?At@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QBEABU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aa320 ?Expand@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@AAEXH@Z
// FUNCTION: SHH 0x111aa3c0 ?MoveToNewBuffer@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@AAEXXZ
// FUNCTION: SHH 0x111aa4a0 ?At@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAEAAU?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aa590 ?Expand@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@AAEXH@Z
// FUNCTION: SHH 0x111aa630 ?MoveToNewBuffer@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@AAEXXZ
// FUNCTION: SHH 0x111aa710 ?SetAllocLength@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAEXH@Z
// FUNCTION: SHH 0x111aa940 ?Allocate@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@CAPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aa990 ?SetAllocLength@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAEXH@Z
// FUNCTION: SHH 0x111aabc0 ?Allocate@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@CAPAU?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aada0 ?Erase@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAEXPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@0@Z
// FUNCTION: SHH 0x111aaeb0 ?Erase@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAEXPAU?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@0@Z

template TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::TArray();
template int TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::Add(scripting::TSequenceEvent<scripting::TFrameRangeCondition> const&);
template TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::TArray();
template int TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::Add(scripting::TSequenceEvent<scripting::TAnimEventCondition> const&);
template TArray<scripting::TLinkedSequence>::TArray();
template scripting::TSequenceEvent<scripting::TFrameRangeCondition>& TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::At(int);
template scripting::TSequenceEvent<scripting::TFrameRangeCondition> const& TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::At(int)const ;
template void TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::Expand(int);
template void TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::MoveToNewBuffer();
template scripting::TSequenceEvent<scripting::TAnimEventCondition>& TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::At(int);
template void TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::Expand(int);
template void TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::MoveToNewBuffer();
template void TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::SetAllocLength(int);
template scripting::TSequenceEvent<scripting::TFrameRangeCondition>* TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::Allocate(int);
template void TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::SetAllocLength(int);
template scripting::TSequenceEvent<scripting::TAnimEventCondition>* TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::Allocate(int);
template void TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> >::Erase(scripting::TSequenceEvent<scripting::TFrameRangeCondition>*, scripting::TSequenceEvent<scripting::TFrameRangeCondition>*);
template void TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> >::Erase(scripting::TSequenceEvent<scripting::TAnimEventCondition>*, scripting::TSequenceEvent<scripting::TAnimEventCondition>*);
