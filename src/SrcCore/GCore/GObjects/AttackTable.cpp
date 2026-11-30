#include "StdDynArray.hpp"
#include "AttackTable.h"

struct TItemBase;
struct TTableField;

// FUNCTION: SHH 0x106fdb30 ??0?$TArray@PAUTItemBase@@@@QAE@XZ
// FUNCTION: SHH 0x106fdbb0 ??1?$TArray@PAUTItemBase@@@@UAE@XZ
// FUNCTION: SHH 0x106fdca0 ?OnHeapSwitch@?$TArray@PAUTItemBase@@@@UAEXXZ
// FUNCTION: SHH 0x106fdce0 ?OnHeapReset@?$TArray@PAUTItemBase@@@@UAEXXZ
// FUNCTION: SHH 0x106fdda0 ?Add@?$TArray@PAUTItemBase@@@@QAEHABQAUTItemBase@@@Z
// FUNCTION: SHH 0x106fdfa0 ??1?$TArray@PAUTTableField@@@@UAE@XZ
// FUNCTION: SHH 0x106fe090 ?OnHeapSwitch@?$TArray@PAUTTableField@@@@UAEXXZ
// FUNCTION: SHH 0x106fe0d0 ?OnHeapReset@?$TArray@PAUTTableField@@@@UAEXXZ
// FUNCTION: SHH 0x106fe190 ?Add@?$TArray@PAUTTableField@@@@QAEHABQAUTTableField@@@Z
// FUNCTION: SHH 0x106fea20 ??_G?$TArray@PAUTItemBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106fea60 ??_G?$TArray@PAUTTableField@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106fee90 ?Clear@?$TArray@PAUTItemBase@@@@QAEXXZ
// FUNCTION: SHH 0x106fef10 ?At@?$TArray@PAUTItemBase@@@@QAEAAPAUTItemBase@@H@Z
// FUNCTION: SHH 0x106ff000 ?Expand@?$TArray@PAUTItemBase@@@@AAEXH@Z
// FUNCTION: SHH 0x106ff0a0 ?MoveToNewBuffer@?$TArray@PAUTItemBase@@@@AAEXXZ
// FUNCTION: SHH 0x106ff150 ?Clear@?$TArray@PAUTTableField@@@@QAEXXZ
// FUNCTION: SHH 0x106ff1d0 ?At@?$TArray@PAUTTableField@@@@QAEAAPAUTTableField@@H@Z
// FUNCTION: SHH 0x106ff2c0 ?Expand@?$TArray@PAUTTableField@@@@AAEXH@Z
// FUNCTION: SHH 0x106ff360 ?MoveToNewBuffer@?$TArray@PAUTTableField@@@@AAEXXZ
// FUNCTION: SHH 0x106ff690 ?SetAllocLength@?$TArray@PAUTItemBase@@@@QAEXH@Z
// FUNCTION: SHH 0x106ff840 ?Allocate@?$TArray@PAUTItemBase@@@@CAPAPAUTItemBase@@H@Z
// FUNCTION: SHH 0x106ff890 ?SetAllocLength@?$TArray@PAUTTableField@@@@QAEXH@Z
// FUNCTION: SHH 0x106ffa40 ?Allocate@?$TArray@PAUTTableField@@@@CAPAPAUTTableField@@H@Z
// FUNCTION: SHH 0x106ffd30 ?Erase@?$TArray@PAUTItemBase@@@@QAEXPAPAUTItemBase@@0@Z
// FUNCTION: SHH 0x106ffe10 ?Erase@?$TArray@PAUTTableField@@@@QAEXPAPAUTTableField@@0@Z

template TArray<TItemBase*>::TArray();
template TArray<TItemBase*>::~TArray();
template void TArray<TItemBase*>::OnHeapSwitch();
template void TArray<TItemBase*>::OnHeapReset();
template int TArray<TItemBase*>::Add(TItemBase* const&);
template TArray<TTableField*>::~TArray();
template void TArray<TTableField*>::OnHeapSwitch();
template void TArray<TTableField*>::OnHeapReset();
template int TArray<TTableField*>::Add(TTableField* const&);
template void TArray<TItemBase*>::Clear();
template TItemBase*& TArray<TItemBase*>::At(int);
template void TArray<TItemBase*>::Expand(int);
template void TArray<TItemBase*>::MoveToNewBuffer();
template void TArray<TTableField*>::Clear();
template TTableField*& TArray<TTableField*>::At(int);
template void TArray<TTableField*>::Expand(int);
template void TArray<TTableField*>::MoveToNewBuffer();
template void TArray<TItemBase*>::SetAllocLength(int);
template TItemBase** TArray<TItemBase*>::Allocate(int);
template void TArray<TTableField*>::SetAllocLength(int);
template TTableField** TArray<TTableField*>::Allocate(int);
template void TArray<TItemBase*>::Erase(TItemBase**, TItemBase**);
template void TArray<TTableField*>::Erase(TTableField**, TTableField**);
// FUNCTION: SHH 0x106fe960 ??$ClearAndDelete@U?$TArray@PAUTItemBase@@@@@@YAXAAU?$TArray@PAUTItemBase@@@@@Z
template void ClearAndDelete<TArray<TItemBase*> >(TArray<TItemBase*>&);
