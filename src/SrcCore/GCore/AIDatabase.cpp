#include "StdHash.h"
#include "StdDynArray.hpp"

struct TAIDB_ActivitySetRecord;
struct TAIDB_ActivityRecord;
struct TAIDB_ActionRecord;
struct TAIDB_StimulusRecord;
struct TAIDB_SensorRecord;
struct TAIDB_ActionSetRecord;
struct TAIDB_GoalSetRecord;
struct TAIDB_GoalRecord;
struct TAIDB_AttributeSetRecord;
struct TAIObjectBase;
struct TBaseProperty;
struct TBasePropertyGroup;

// FUNCTION: SHH 0x10631350 ??Eiterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x106313c0 ??Eiterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631430 ??Eiterator@?$THash@PAUTAIDB_ActionRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x106314a0 ??Eiterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631510 ??Eiterator@?$THash@PAUTAIDB_SensorRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631580 ??Eiterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x106315f0 ??Eiterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631660 ??Eiterator@?$THash@PAUTAIDB_GoalRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x106316d0 ??Eiterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631790 ??Eiterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x106318b0 ??Eiterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x106319d0 ??Eiterator@?$THash@PAUTAIDB_ActionRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631af0 ??Eiterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631c10 ??Eiterator@?$THash@PAUTAIDB_SensorRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631d30 ??Eiterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631e50 ??Eiterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631f70 ??Eiterator@?$THash@PAUTAIDB_GoalRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10632090 ??Eiterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10632160 ?Clear@?$TArray@PAUTAIObjectBase@@@@QAEXXZ
// FUNCTION: SHH 0x106321e0 ?Add@?$TArray@PAUTAIObjectBase@@@@QAEHABQAUTAIObjectBase@@@Z
// FUNCTION: SHH 0x10632340 ?Contains@?$TArray@PAUTAIObjectBase@@@@QBE_NABQAUTAIObjectBase@@@Z
// FUNCTION: SHH 0x106323a0 ?FindItem@?$TArray@PAUTAIObjectBase@@@@QBE_NABQAUTAIObjectBase@@AAH@Z
// FUNCTION: SHH 0x106385d0 ?At@?$TArray@PAUTAIObjectBase@@@@QAEAAPAUTAIObjectBase@@H@Z
// FUNCTION: SHH 0x106386c0 ?Erase@?$TArray@PAUTAIObjectBase@@@@QAEXPAPAUTAIObjectBase@@0@Z
// FUNCTION: SHH 0x106387a0 ?Expand@?$TArray@PAUTAIObjectBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10638840 ?MoveToNewBuffer@?$TArray@PAUTAIObjectBase@@@@AAEXXZ
// FUNCTION: SHH 0x1063a870 ?At@?$TArray@PAUTBaseProperty@@@@QBEABQAUTBaseProperty@@H@Z
// FUNCTION: SHH 0x1063a960 ?At@?$TArray@PAUTBasePropertyGroup@@@@QBEABQAUTBasePropertyGroup@@H@Z
// FUNCTION: SHH 0x10645d00 ?SetAllocLength@?$TArray@PAUTAIObjectBase@@@@QAEXH@Z
// FUNCTION: SHH 0x10645eb0 ?Allocate@?$TArray@PAUTAIObjectBase@@@@CAPAPAUTAIObjectBase@@H@Z
// FUNCTION: SHH 0x1066d460 ??0?$TArray@PAUTAIObjectBase@@@@QAE@XZ
// FUNCTION: SHH 0x1066d4e0 ?OnHeapSwitch@?$TArray@PAUTAIObjectBase@@@@UAEXXZ
// FUNCTION: SHH 0x1066d520 ?OnHeapReset@?$TArray@PAUTAIObjectBase@@@@UAEXXZ
// FUNCTION: SHH 0x1066d5e0 ??_G?$TArray@PAUTAIObjectBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1066d620 ??1?$TArray@PAUTAIObjectBase@@@@UAE@XZ

template THash<TAIDB_ActivitySetRecord*>::iterator THash<TAIDB_ActivitySetRecord*>::iterator::operator++(int);
template THash<TAIDB_ActivityRecord*>::iterator THash<TAIDB_ActivityRecord*>::iterator::operator++(int);
template THash<TAIDB_ActionRecord*>::iterator THash<TAIDB_ActionRecord*>::iterator::operator++(int);
template THash<TAIDB_StimulusRecord*>::iterator THash<TAIDB_StimulusRecord*>::iterator::operator++(int);
template THash<TAIDB_SensorRecord*>::iterator THash<TAIDB_SensorRecord*>::iterator::operator++(int);
template THash<TAIDB_ActionSetRecord*>::iterator THash<TAIDB_ActionSetRecord*>::iterator::operator++(int);
template THash<TAIDB_GoalSetRecord*>::iterator THash<TAIDB_GoalSetRecord*>::iterator::operator++(int);
template THash<TAIDB_GoalRecord*>::iterator THash<TAIDB_GoalRecord*>::iterator::operator++(int);
template THash<TAIDB_AttributeSetRecord*>::iterator THash<TAIDB_AttributeSetRecord*>::iterator::operator++(int);
template THash<TAIDB_ActivitySetRecord*>::iterator& THash<TAIDB_ActivitySetRecord*>::iterator::operator++();
template THash<TAIDB_ActivityRecord*>::iterator& THash<TAIDB_ActivityRecord*>::iterator::operator++();
template THash<TAIDB_ActionRecord*>::iterator& THash<TAIDB_ActionRecord*>::iterator::operator++();
template THash<TAIDB_StimulusRecord*>::iterator& THash<TAIDB_StimulusRecord*>::iterator::operator++();
template THash<TAIDB_SensorRecord*>::iterator& THash<TAIDB_SensorRecord*>::iterator::operator++();
template THash<TAIDB_ActionSetRecord*>::iterator& THash<TAIDB_ActionSetRecord*>::iterator::operator++();
template THash<TAIDB_GoalSetRecord*>::iterator& THash<TAIDB_GoalSetRecord*>::iterator::operator++();
template THash<TAIDB_GoalRecord*>::iterator& THash<TAIDB_GoalRecord*>::iterator::operator++();
template THash<TAIDB_AttributeSetRecord*>::iterator& THash<TAIDB_AttributeSetRecord*>::iterator::operator++();
template void TArray<TAIObjectBase*>::Clear();
template int TArray<TAIObjectBase*>::Add(TAIObjectBase* const&);
template bool TArray<TAIObjectBase*>::Contains(TAIObjectBase* const&)const ;
template bool TArray<TAIObjectBase*>::FindItem(TAIObjectBase* const&, int&)const ;
template TAIObjectBase*& TArray<TAIObjectBase*>::At(int);
template void TArray<TAIObjectBase*>::Erase(TAIObjectBase**, TAIObjectBase**);
template void TArray<TAIObjectBase*>::Expand(int);
template void TArray<TAIObjectBase*>::MoveToNewBuffer();
template TBaseProperty* const& TArray<TBaseProperty*>::At(int)const ;
template TBasePropertyGroup* const& TArray<TBasePropertyGroup*>::At(int)const ;
template void TArray<TAIObjectBase*>::SetAllocLength(int);
template TAIObjectBase** TArray<TAIObjectBase*>::Allocate(int);
template TArray<TAIObjectBase*>::TArray();
template void TArray<TAIObjectBase*>::OnHeapSwitch();
template void TArray<TAIObjectBase*>::OnHeapReset();
template TArray<TAIObjectBase*>::~TArray();
