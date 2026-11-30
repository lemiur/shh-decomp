#include "StdDynArray.hpp"

namespace TBoneNameSerializer { struct TBoneGroup; }

// FUNCTION: SHH 0x10c00100 ?Clear@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Clear();
// FUNCTION: SHH 0x10c00180 ?Add@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEHABQBUTBoneGroup@TBoneNameSerializer@@@Z
template int TArray<TBoneNameSerializer::TBoneGroup const*>::Add(TBoneNameSerializer::TBoneGroup const* const&);
// FUNCTION: SHH 0x10c01950 ?At@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QBEABQBUTBoneGroup@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneGroup const* const& TArray<TBoneNameSerializer::TBoneGroup const*>::At(int)const ;
// FUNCTION: SHH 0x10c01a40 ?Expand@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@AAEXH@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Expand(int);
// FUNCTION: SHH 0x10c01ae0 ?MoveToNewBuffer@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@AAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10c02750 ??0?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAE@XZ
template TArray<TBoneNameSerializer::TBoneGroup const*>::TArray();
// FUNCTION: SHH 0x10c027d0 ?OnHeapSwitch@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::OnHeapSwitch();
// FUNCTION: SHH 0x10c02810 ?OnHeapReset@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::OnHeapReset();
// FUNCTION: SHH 0x10c02950 ??1?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAE@XZ
template TArray<TBoneNameSerializer::TBoneGroup const*>::~TArray();
// FUNCTION: SHH 0x10c03a40 ?SetAllocLength@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXH@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::SetAllocLength(int);
// FUNCTION: SHH 0x10c03bf0 ?Allocate@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@CAPAPBUTBoneGroup@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneGroup const** TArray<TBoneNameSerializer::TBoneGroup const*>::Allocate(int);
// FUNCTION: SHH 0x10c049c0 ??0?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAE@ABU0@@Z
template TArray<TBoneNameSerializer::TBoneGroup const*>::TArray(TArray<TBoneNameSerializer::TBoneGroup const*> const&);
// FUNCTION: SHH 0x10c04a90 ?Erase@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXPAPBUTBoneGroup@TBoneNameSerializer@@0@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Erase(TBoneNameSerializer::TBoneGroup const**, TBoneNameSerializer::TBoneGroup const**);
// FUNCTION: SHH 0x10c05f60 ?Reset@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Reset();
// FUNCTION: SHH 0x10c06010 ??$Add@PBQBUTBoneGroup@TBoneNameSerializer@@@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXPBQBUTBoneGroup@TBoneNameSerializer@@0@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Add<TBoneNameSerializer::TBoneGroup const* const*>(TBoneNameSerializer::TBoneGroup const* const*, TBoneNameSerializer::TBoneGroup const* const*);

// FUNCTION: SHH 0x10c02910 ??_G?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c058c0 ?Add@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXABU1@@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Add(TArray<TBoneNameSerializer::TBoneGroup const*> const&);
// FUNCTION: SHH 0x10c057e0 ??4?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEAAU0@ABU0@@Z
template TArray<TBoneNameSerializer::TBoneGroup const*>& TArray<TBoneNameSerializer::TBoneGroup const*>::operator=(TArray<TBoneNameSerializer::TBoneGroup const*> const&);
