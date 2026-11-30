#include "SHV_ISilentHillTextMessageBound.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

struct TTextMessageBoundData;
struct TTextMessageBoundHull;
struct TTextMessageBoundSector;
struct TTextMessageBound;

// FUNCTION: SHH 0x10d61a30 ??0?$TArray@UTTextMessageBoundData@@@@QAE@XZ
template TArray<TTextMessageBoundData>::TArray();
// FUNCTION: SHH 0x10d61ab0 ??1?$TArray@UTTextMessageBoundData@@@@UAE@XZ
template TArray<TTextMessageBoundData>::~TArray();
// FUNCTION: SHH 0x10d61bb0 ?Clear@?$TArray@UTTextMessageBoundData@@@@QAEXXZ
template void TArray<TTextMessageBoundData>::Clear();
// FUNCTION: SHH 0x10d61c40 ?OnHeapSwitch@?$TArray@UTTextMessageBoundData@@@@UAEXXZ
template void TArray<TTextMessageBoundData>::OnHeapSwitch();
// FUNCTION: SHH 0x10d61c80 ?OnHeapReset@?$TArray@UTTextMessageBoundData@@@@UAEXXZ
template void TArray<TTextMessageBoundData>::OnHeapReset();
// FUNCTION: SHH 0x10d61d50 ?Add@?$TArray@UTTextMessageBoundData@@@@QAEHABUTTextMessageBoundData@@@Z
template int TArray<TTextMessageBoundData>::Add(TTextMessageBoundData const&);
// FUNCTION: SHH 0x10d61f00 ??0?$TArray@UTTextMessageBoundHull@@@@QAE@XZ
template TArray<TTextMessageBoundHull>::TArray();
// FUNCTION: SHH 0x10d61f80 ??1?$TArray@UTTextMessageBoundHull@@@@UAE@XZ
template TArray<TTextMessageBoundHull>::~TArray();
// FUNCTION: SHH 0x10d62080 ?Clear@?$TArray@UTTextMessageBoundHull@@@@QAEXXZ
template void TArray<TTextMessageBoundHull>::Clear();
// FUNCTION: SHH 0x10d62110 ?OnHeapSwitch@?$TArray@UTTextMessageBoundHull@@@@UAEXXZ
template void TArray<TTextMessageBoundHull>::OnHeapSwitch();
// FUNCTION: SHH 0x10d62150 ?OnHeapReset@?$TArray@UTTextMessageBoundHull@@@@UAEXXZ
template void TArray<TTextMessageBoundHull>::OnHeapReset();
// FUNCTION: SHH 0x10d62220 ?SetLength@?$TArray@UTTextMessageBoundHull@@@@QAEXHABUTTextMessageBoundHull@@@Z
template void TArray<TTextMessageBoundHull>::SetLength(int, TTextMessageBoundHull const&);
// FUNCTION: SHH 0x10d62370 ??0?$TArray@UTTextMessageBoundSector@@@@QAE@XZ
template TArray<TTextMessageBoundSector>::TArray();
// FUNCTION: SHH 0x10d623f0 ??1?$TArray@UTTextMessageBoundSector@@@@UAE@XZ
template TArray<TTextMessageBoundSector>::~TArray();
// FUNCTION: SHH 0x10d624f0 ?Clear@?$TArray@UTTextMessageBoundSector@@@@QAEXXZ
template void TArray<TTextMessageBoundSector>::Clear();
// FUNCTION: SHH 0x10d62580 ?OnHeapSwitch@?$TArray@UTTextMessageBoundSector@@@@UAEXXZ
template void TArray<TTextMessageBoundSector>::OnHeapSwitch();
// FUNCTION: SHH 0x10d625c0 ?OnHeapReset@?$TArray@UTTextMessageBoundSector@@@@UAEXXZ
template void TArray<TTextMessageBoundSector>::OnHeapReset();
// FUNCTION: SHH 0x10d62690 ?SetLength@?$TArray@UTTextMessageBoundSector@@@@QAEXHABUTTextMessageBoundSector@@@Z
template void TArray<TTextMessageBoundSector>::SetLength(int, TTextMessageBoundSector const&);
// FUNCTION: SHH 0x10d63160 ?At@?$TArray@UTTextMessageBoundData@@@@QAEAAUTTextMessageBoundData@@H@Z
template TTextMessageBoundData& TArray<TTextMessageBoundData>::At(int);
// FUNCTION: SHH 0x10d63250 ?Expand@?$TArray@UTTextMessageBoundData@@@@AAEXH@Z
template void TArray<TTextMessageBoundData>::Expand(int);
// FUNCTION: SHH 0x10d632f0 ?MoveToNewBuffer@?$TArray@UTTextMessageBoundData@@@@AAEXXZ
template void TArray<TTextMessageBoundData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d633d0 ??$Destroy@PAUTTextMessageBoundData@@@opt@@YAXPAUTTextMessageBoundData@@0@Z
template void opt::Destroy<TTextMessageBoundData*>(TTextMessageBoundData*, TTextMessageBoundData*);
// FUNCTION: SHH 0x10d63480 ??0?$TArray@UTTextMessageBoundHull@@@@QAE@ABU0@@Z
template TArray<TTextMessageBoundHull>::TArray(TArray<TTextMessageBoundHull> const&);
// FUNCTION: SHH 0x10d63550 ?At@?$TArray@UTTextMessageBoundHull@@@@QAEAAUTTextMessageBoundHull@@H@Z
template TTextMessageBoundHull& TArray<TTextMessageBoundHull>::At(int);
// FUNCTION: SHH 0x10d63640 ?Erase@?$TArray@UTTextMessageBoundHull@@@@QAEXPAUTTextMessageBoundHull@@0@Z
template void TArray<TTextMessageBoundHull>::Erase(TTextMessageBoundHull*, TTextMessageBoundHull*);
// FUNCTION: SHH 0x10d63720 ?Expand@?$TArray@UTTextMessageBoundHull@@@@AAEXH@Z
template void TArray<TTextMessageBoundHull>::Expand(int);
// FUNCTION: SHH 0x10d637c0 ??$Destroy@PAUTTextMessageBoundHull@@@opt@@YAXPAUTTextMessageBoundHull@@0@Z
template void opt::Destroy<TTextMessageBoundHull*>(TTextMessageBoundHull*, TTextMessageBoundHull*);
// FUNCTION: SHH 0x10d63820 ?At@?$TArray@UTTextMessageBoundSector@@@@QAEAAUTTextMessageBoundSector@@H@Z
template TTextMessageBoundSector& TArray<TTextMessageBoundSector>::At(int);
// FUNCTION: SHH 0x10d63910 ?Erase@?$TArray@UTTextMessageBoundSector@@@@QAEXPAUTTextMessageBoundSector@@0@Z
template void TArray<TTextMessageBoundSector>::Erase(TTextMessageBoundSector*, TTextMessageBoundSector*);
// FUNCTION: SHH 0x10d639f0 ?Expand@?$TArray@UTTextMessageBoundSector@@@@AAEXH@Z
template void TArray<TTextMessageBoundSector>::Expand(int);
// FUNCTION: SHH 0x10d63a90 ??$Destroy@PAUTTextMessageBoundSector@@@opt@@YAXPAUTTextMessageBoundSector@@0@Z
template void opt::Destroy<TTextMessageBoundSector*>(TTextMessageBoundSector*, TTextMessageBoundSector*);
// FUNCTION: SHH 0x10d683f0 ??0?$TArray@UTTextMessageBoundData@@@@QAE@ABU0@@Z
template TArray<TTextMessageBoundData>::TArray(TArray<TTextMessageBoundData> const&);
// FUNCTION: SHH 0x10d685a0 ?SetLength@?$TArray@UTTextMessageBoundData@@@@QAEXHABUTTextMessageBoundData@@@Z
template void TArray<TTextMessageBoundData>::SetLength(int, TTextMessageBoundData const&);
// FUNCTION: SHH 0x10d686b0 ?Remove@?$TArray@UTTextMessageBoundData@@@@QAE_NH@Z
template bool TArray<TTextMessageBoundData>::Remove(int);
// FUNCTION: SHH 0x10d68720 ?SetAllocLength@?$TArray@UTTextMessageBoundData@@@@QAEXH@Z
template void TArray<TTextMessageBoundData>::SetAllocLength(int);
// FUNCTION: SHH 0x10d688f0 ?Allocate@?$TArray@UTTextMessageBoundData@@@@CAPAUTTextMessageBoundData@@H@Z
template TTextMessageBoundData* TArray<TTextMessageBoundData>::Allocate(int);
// FUNCTION: SHH 0x10d68ab0 ?Add@?$TArray@UTTextMessageBoundHull@@@@QAEHABUTTextMessageBoundHull@@@Z
template int TArray<TTextMessageBoundHull>::Add(TTextMessageBoundHull const&);
// FUNCTION: SHH 0x10d68c80 ?Remove@?$TArray@UTTextMessageBoundHull@@@@QAE_NH@Z
template bool TArray<TTextMessageBoundHull>::Remove(int);
// FUNCTION: SHH 0x10d68cf0 ?SetAllocLength@?$TArray@UTTextMessageBoundHull@@@@QAEXH@Z
template void TArray<TTextMessageBoundHull>::SetAllocLength(int);
// FUNCTION: SHH 0x10d68e60 ?Add@?$TArray@UTTextMessageBoundSector@@@@QAEHABUTTextMessageBoundSector@@@Z
template int TArray<TTextMessageBoundSector>::Add(TTextMessageBoundSector const&);
// FUNCTION: SHH 0x10d69030 ?Remove@?$TArray@UTTextMessageBoundSector@@@@QAE_NH@Z
template bool TArray<TTextMessageBoundSector>::Remove(int);
// FUNCTION: SHH 0x10d690a0 ?SetAllocLength@?$TArray@UTTextMessageBoundSector@@@@QAEXH@Z
template void TArray<TTextMessageBoundSector>::SetAllocLength(int);
// FUNCTION: SHH 0x10d698e0 ?Reset@?$TArray@UTTextMessageBoundData@@@@QAEXXZ
template void TArray<TTextMessageBoundData>::Reset();
// FUNCTION: SHH 0x10d69a30 ?Erase@?$TArray@UTTextMessageBoundData@@@@QAEXPAUTTextMessageBoundData@@0@Z
template void TArray<TTextMessageBoundData>::Erase(TTextMessageBoundData*, TTextMessageBoundData*);
// FUNCTION: SHH 0x10d69c10 ?Reset@?$TArray@UTTextMessageBoundHull@@@@QAEXXZ
template void TArray<TTextMessageBoundHull>::Reset();
// FUNCTION: SHH 0x10d69cd0 ?Allocate@?$TArray@UTTextMessageBoundHull@@@@CAPAUTTextMessageBoundHull@@H@Z
template TTextMessageBoundHull* TArray<TTextMessageBoundHull>::Allocate(int);
// FUNCTION: SHH 0x10d69d20 ?MoveToNewBuffer@?$TArray@UTTextMessageBoundHull@@@@AAEXXZ
template void TArray<TTextMessageBoundHull>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d69da0 ??$Add@PBUTTextMessageBoundHull@@@?$TArray@UTTextMessageBoundHull@@@@QAEXPBUTTextMessageBoundHull@@0@Z
template void TArray<TTextMessageBoundHull>::Add<TTextMessageBoundHull const*>(TTextMessageBoundHull const*, TTextMessageBoundHull const*);
// FUNCTION: SHH 0x10d69ea0 ?Allocate@?$TArray@UTTextMessageBoundSector@@@@CAPAUTTextMessageBoundSector@@H@Z
template TTextMessageBoundSector* TArray<TTextMessageBoundSector>::Allocate(int);
// FUNCTION: SHH 0x10d69ef0 ?MoveToNewBuffer@?$TArray@UTTextMessageBoundSector@@@@AAEXXZ
template void TArray<TTextMessageBoundSector>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d6a580 ??$Add@PBUTTextMessageBoundData@@@?$TArray@UTTextMessageBoundData@@@@QAEXPBUTTextMessageBoundData@@0@Z
template void TArray<TTextMessageBoundData>::Add<TTextMessageBoundData const*>(TTextMessageBoundData const*, TTextMessageBoundData const*);
// FUNCTION: SHH 0x10d62fc0 ??_G?$TArray@UTTextMessageBoundData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d63060 ??_G?$TArray@UTTextMessageBoundHull@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d630a0 ??_G?$TArray@UTTextMessageBoundSector@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d627e0 ??0?$TArray@UTTextMessageBound@@@@QAE@XZ
template TArray<TTextMessageBound>::TArray();
// FUNCTION: SHH 0x10d62860 ??1?$TArray@UTTextMessageBound@@@@UAE@XZ
template TArray<TTextMessageBound>::~TArray();
// FUNCTION: SHH 0x10d62960 ?Clear@?$TArray@UTTextMessageBound@@@@QAEXXZ
template void TArray<TTextMessageBound>::Clear();
// FUNCTION: SHH 0x10d629f0 ?OnHeapSwitch@?$TArray@UTTextMessageBound@@@@UAEXXZ
template void TArray<TTextMessageBound>::OnHeapSwitch();
// FUNCTION: SHH 0x10d62a30 ?OnHeapReset@?$TArray@UTTextMessageBound@@@@UAEXXZ
template void TArray<TTextMessageBound>::OnHeapReset();
// FUNCTION: SHH 0x10d63af0 ?At@?$TArray@UTTextMessageBound@@@@QAEAAUTTextMessageBound@@H@Z
template TTextMessageBound& TArray<TTextMessageBound>::At(int);
// FUNCTION: SHH 0x10d63bf0 ?Add@?$TArray@UTTextMessageBound@@@@QAEHABUTTextMessageBound@@@Z
template int TArray<TTextMessageBound>::Add(TTextMessageBound const&);
// FUNCTION: SHH 0x10d63e90 ??$Destroy@PAUTTextMessageBound@@@opt@@YAXPAUTTextMessageBound@@0@Z
template void opt::Destroy<TTextMessageBound*>(TTextMessageBound*, TTextMessageBound*);
// FUNCTION: SHH 0x10d69360 ?Remove@?$TArray@UTTextMessageBound@@@@QAE_NH@Z
template bool TArray<TTextMessageBound>::Remove(int);
// FUNCTION: SHH 0x10d693d0 ?Expand@?$TArray@UTTextMessageBound@@@@AAEXH@Z
template void TArray<TTextMessageBound>::Expand(int);
// FUNCTION: SHH 0x10d6a030 ?Erase@?$TArray@UTTextMessageBound@@@@QAEXPAUTTextMessageBound@@0@Z
template void TArray<TTextMessageBound>::Erase(TTextMessageBound*, TTextMessageBound*);
// FUNCTION: SHH 0x10d6a130 ?SetAllocLength@?$TArray@UTTextMessageBound@@@@QAEXH@Z
template void TArray<TTextMessageBound>::SetAllocLength(int);
// FUNCTION: SHH 0x10d6a2b0 ?Allocate@?$TArray@UTTextMessageBound@@@@CAPAUTTextMessageBound@@H@Z
template TTextMessageBound* TArray<TTextMessageBound>::Allocate(int);
// FUNCTION: SHH 0x10d630e0 ??_E?$TArray@UTTextMessageBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d68a20 ?Add@?$TArray@UTTextMessageBoundHull@@@@QAEXABU1@@Z
template void TArray<TTextMessageBoundHull>::Add(TArray<TTextMessageBoundHull> const&);
// FUNCTION: SHH 0x10d699a0 ?Add@?$TArray@UTTextMessageBoundData@@@@QAEXABU1@@Z
template void TArray<TTextMessageBoundData>::Add(TArray<TTextMessageBoundData> const&);
// FUNCTION: SHH 0x10d684c0 ??4?$TArray@UTTextMessageBoundData@@@@QAEAAU0@ABU0@@Z
template TArray<TTextMessageBoundData>& TArray<TTextMessageBoundData>::operator=(TArray<TTextMessageBoundData> const&);
// FUNCTION: SHH 0x10d68940 ??4?$TArray@UTTextMessageBoundHull@@@@QAEAAU0@ABU0@@Z
template TArray<TTextMessageBoundHull>& TArray<TTextMessageBoundHull>::operator=(TArray<TTextMessageBoundHull> const&);
