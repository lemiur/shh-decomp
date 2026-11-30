#include "StdDynArray.hpp"
#include "IInstance.h"
#include "IInstancePtr.hpp"
#include "ICharacter.h"
#include "StdRTTI.h"

struct TInstRenderData;
struct TRumble;
struct TRTTI;
struct TTypeInfoPrim;
struct TInputDevice;

// FUNCTION: SHH 0x10114700 ?Add@?$TArray@PAUTInstRenderData@@@@QAEHABQAUTInstRenderData@@@Z
// FUNCTION: SHH 0x10114860 ??1?$IInstancePtr@UIInstance@@@@QAE@XZ
// FUNCTION: SHH 0x10114c70 ??0?$TArray@PAUTRumble@@@@QAE@XZ
// FUNCTION: SHH 0x10114cf0 ??1?$TArray@PAUTRumble@@@@UAE@XZ
// FUNCTION: SHH 0x10114de0 ?OnHeapSwitch@?$TArray@PAUTRumble@@@@UAEXXZ
// FUNCTION: SHH 0x10114e20 ?OnHeapReset@?$TArray@PAUTRumble@@@@UAEXXZ
// FUNCTION: SHH 0x10114ee0 ?Add@?$TArray@PAUTRumble@@@@QAEHABQAUTRumble@@@Z
// FUNCTION: SHH 0x10115040 ?Remove@?$TArray@PAUTRumble@@@@QAE_NH@Z
// FUNCTION: SHH 0x101150b0 ?Sort@?$TArray@PAUTRumble@@@@QAEXP6AHPBQAUTRumble@@0@Z@Z
// FUNCTION: SHH 0x10115510 ??$rtti_cast@UICharacter@@@@YAPAUICharacter@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10115720 ??1?$TArray@UTTypeInfoPrim@@@@UAE@XZ
// FUNCTION: SHH 0x10115830 ?OnHeapSwitch@?$TArray@UTTypeInfoPrim@@@@UAEXXZ
// FUNCTION: SHH 0x10115870 ?OnHeapReset@?$TArray@UTTypeInfoPrim@@@@UAEXXZ
// FUNCTION: SHH 0x10115950 ?Add@?$TArray@UTTypeInfoPrim@@@@QAEHABUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10115b00 ??_E?$TArray@UTTypeInfoPrim@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10115b80 ??_G?$TArray@PAUTRumble@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10115c00 ??0?$TArray@UTTypeInfoPrim@@@@QAE@XZ
// FUNCTION: SHH 0x10115c80 ?Expand@?$TArray@UTTypeInfoPrim@@@@AAEXH@Z
// FUNCTION: SHH 0x10115d20 ?MoveToNewBuffer@?$TArray@UTTypeInfoPrim@@@@AAEXXZ
// FUNCTION: SHH 0x10115da0 ?Expand@?$TArray@PAUTInstRenderData@@@@AAEXH@Z
// FUNCTION: SHH 0x10115e40 ?MoveToNewBuffer@?$TArray@PAUTInstRenderData@@@@AAEXXZ
// FUNCTION: SHH 0x10115fe0 ?At@?$TArray@PAUTInputDevice@@@@QAEAAPAUTInputDevice@@H@Z
// FUNCTION: SHH 0x10116340 ?Clear@?$TArray@PAUTRumble@@@@QAEXXZ
// FUNCTION: SHH 0x101163c0 ?At@?$TArray@PAUTRumble@@@@QAEAAPAUTRumble@@H@Z
// FUNCTION: SHH 0x101164b0 ?Erase@?$TArray@PAUTRumble@@@@QAEXPAPAUTRumble@@0@Z
// FUNCTION: SHH 0x10116590 ?Sort@?$TArray@PAUTRumble@@@@QAEXHHP6AHPBQAUTRumble@@0@Z@Z
// FUNCTION: SHH 0x101166a0 ?Expand@?$TArray@PAUTRumble@@@@AAEXH@Z
// FUNCTION: SHH 0x10116740 ?MoveToNewBuffer@?$TArray@PAUTRumble@@@@AAEXXZ
// FUNCTION: SHH 0x10116a70 ?SetAllocLength@?$TArray@UTTypeInfoPrim@@@@QAEXH@Z
// FUNCTION: SHH 0x10116bd0 ?Allocate@?$TArray@UTTypeInfoPrim@@@@CAPAUTTypeInfoPrim@@H@Z
// FUNCTION: SHH 0x10116ce0 ?SetAllocLength@?$TArray@PAUTInstRenderData@@@@QAEXH@Z
// FUNCTION: SHH 0x10116e90 ?Allocate@?$TArray@PAUTInstRenderData@@@@CAPAPAUTInstRenderData@@H@Z
// FUNCTION: SHH 0x10117160 ?SetAllocLength@?$TArray@PAUTRumble@@@@QAEXH@Z
// FUNCTION: SHH 0x10117310 ?Allocate@?$TArray@PAUTRumble@@@@CAPAPAUTRumble@@H@Z
// FUNCTION: SHH 0x10117600 ?Erase@?$TArray@UTTypeInfoPrim@@@@QAEXPAUTTypeInfoPrim@@0@Z
// FUNCTION: SHH 0x101177d0 ?Erase@?$TArray@PAUTInstRenderData@@@@QAEXPAPAUTInstRenderData@@0@Z

template int TArray<TInstRenderData*>::Add(TInstRenderData* const&);
template IInstancePtr<IInstance>::~IInstancePtr();
template TArray<TRumble*>::TArray();
template TArray<TRumble*>::~TArray();
template void TArray<TRumble*>::OnHeapSwitch();
template void TArray<TRumble*>::OnHeapReset();
template int TArray<TRumble*>::Add(TRumble* const&);
template bool TArray<TRumble*>::Remove(int);
template void TArray<TRumble*>::Sort(int (__cdecl*)(TRumble* const*, TRumble* const*));
template ICharacter* rtti_cast<ICharacter>(TRTTI*);
template TArray<TTypeInfoPrim>::~TArray();
template void TArray<TTypeInfoPrim>::OnHeapSwitch();
template void TArray<TTypeInfoPrim>::OnHeapReset();
template int TArray<TTypeInfoPrim>::Add(TTypeInfoPrim const&);
template TArray<TTypeInfoPrim>::TArray();
template void TArray<TTypeInfoPrim>::Expand(int);
template void TArray<TTypeInfoPrim>::MoveToNewBuffer();
template void TArray<TInstRenderData*>::Expand(int);
template void TArray<TInstRenderData*>::MoveToNewBuffer();
template TInputDevice*& TArray<TInputDevice*>::At(int);
template void TArray<TRumble*>::Clear();
template TRumble*& TArray<TRumble*>::At(int);
template void TArray<TRumble*>::Erase(TRumble**, TRumble**);
template void TArray<TRumble*>::Sort(int, int, int (__cdecl*)(TRumble* const*, TRumble* const*));
template void TArray<TRumble*>::Expand(int);
template void TArray<TRumble*>::MoveToNewBuffer();
template void TArray<TTypeInfoPrim>::SetAllocLength(int);
template TTypeInfoPrim* TArray<TTypeInfoPrim>::Allocate(int);
template void TArray<TInstRenderData*>::SetAllocLength(int);
template TInstRenderData** TArray<TInstRenderData*>::Allocate(int);
template void TArray<TRumble*>::SetAllocLength(int);
template TRumble** TArray<TRumble*>::Allocate(int);
template void TArray<TTypeInfoPrim>::Erase(TTypeInfoPrim*, TTypeInfoPrim*);
template void TArray<TInstRenderData*>::Erase(TInstRenderData**, TInstRenderData**);
