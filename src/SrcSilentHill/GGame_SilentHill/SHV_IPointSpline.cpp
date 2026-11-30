#include "StdDynArray.hpp"

struct TControlPoint;
struct TSplineCR;
struct TStrippedIPointSpline;

// FUNCTION: SHH 0x10ebcfa0 ??0?$TArray@PAUTControlPoint@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10ebd070 ??0?$TArray@PAUTControlPoint@@@@QAE@XZ
// FUNCTION: SHH 0x10ebd0f0 ??1?$TArray@PAUTControlPoint@@@@UAE@XZ
// FUNCTION: SHH 0x10ebd1e0 ?Clear@?$TArray@PAUTControlPoint@@@@QAEXXZ
// FUNCTION: SHH 0x10ebd260 ?Reset@?$TArray@PAUTControlPoint@@@@QAEXXZ
// FUNCTION: SHH 0x10ebd310 ?OnHeapSwitch@?$TArray@PAUTControlPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10ebd350 ?OnHeapReset@?$TArray@PAUTControlPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10ebd410 ?Add@?$TArray@PAUTControlPoint@@@@QAEHABQAUTControlPoint@@@Z
// FUNCTION: SHH 0x10ebd830 ?Remove@?$TArray@PAUTControlPoint@@@@QAE_NH@Z
// FUNCTION: SHH 0x10ebde60 ??0?$TArray@PAUTSplineCR@@@@QAE@XZ
// FUNCTION: SHH 0x10ebdee0 ??1?$TArray@PAUTSplineCR@@@@UAE@XZ
// FUNCTION: SHH 0x10ebdfd0 ?OnHeapSwitch@?$TArray@PAUTSplineCR@@@@UAEXXZ
// FUNCTION: SHH 0x10ebe010 ?OnHeapReset@?$TArray@PAUTSplineCR@@@@UAEXXZ
// FUNCTION: SHH 0x10ebe0d0 ?Add@?$TArray@PAUTSplineCR@@@@QAEHABQAUTSplineCR@@@Z
// FUNCTION: SHH 0x10ebe230 ?Remove@?$TArray@PAUTSplineCR@@@@QAE_NH@Z
// FUNCTION: SHH 0x10ebe2a0 ?Contains@?$TArray@PAUTSplineCR@@@@QBE_NABQAUTSplineCR@@@Z
// FUNCTION: SHH 0x10ebe3c0 ??0?$TArray@PAUTStrippedIPointSpline@@@@QAE@XZ
// FUNCTION: SHH 0x10ebe440 ??1?$TArray@PAUTStrippedIPointSpline@@@@UAE@XZ
// FUNCTION: SHH 0x10ebe530 ?OnHeapSwitch@?$TArray@PAUTStrippedIPointSpline@@@@UAEXXZ
// FUNCTION: SHH 0x10ebe570 ?OnHeapReset@?$TArray@PAUTStrippedIPointSpline@@@@UAEXXZ
// FUNCTION: SHH 0x10ebe630 ?Add@?$TArray@PAUTStrippedIPointSpline@@@@QAEHABQAUTStrippedIPointSpline@@@Z
// FUNCTION: SHH 0x10ebe790 ?Contains@?$TArray@PAUTStrippedIPointSpline@@@@QBE_NABQAUTStrippedIPointSpline@@@Z
// FUNCTION: SHH 0x10ebe890 ??_G?$TArray@PAUTControlPoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ebea30 ??_E?$TArray@PAUTSplineCR@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ebea70 ??_G?$TArray@PAUTStrippedIPointSpline@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ebeab0 ?At@?$TArray@PAUTControlPoint@@@@QAEAAPAUTControlPoint@@H@Z
// FUNCTION: SHH 0x10ebeba0 ?At@?$TArray@PAUTControlPoint@@@@QBEABQAUTControlPoint@@H@Z
// FUNCTION: SHH 0x10ebed20 ?Erase@?$TArray@PAUTControlPoint@@@@QAEXPAPAUTControlPoint@@0@Z
// FUNCTION: SHH 0x10ebee00 ?Expand@?$TArray@PAUTControlPoint@@@@AAEXH@Z
// FUNCTION: SHH 0x10ebeea0 ?MoveToNewBuffer@?$TArray@PAUTControlPoint@@@@AAEXXZ
// FUNCTION: SHH 0x10ebf160 ?At@?$TArray@PAUTSplineCR@@@@QAEAAPAUTSplineCR@@H@Z
// FUNCTION: SHH 0x10ebf250 ?Erase@?$TArray@PAUTSplineCR@@@@QAEXPAPAUTSplineCR@@0@Z
// FUNCTION: SHH 0x10ebf330 ?Expand@?$TArray@PAUTSplineCR@@@@AAEXH@Z
// FUNCTION: SHH 0x10ebf3d0 ?MoveToNewBuffer@?$TArray@PAUTSplineCR@@@@AAEXXZ
// FUNCTION: SHH 0x10ebf7d0 ?Expand@?$TArray@PAUTStrippedIPointSpline@@@@AAEXH@Z
// FUNCTION: SHH 0x10ebf870 ?MoveToNewBuffer@?$TArray@PAUTStrippedIPointSpline@@@@AAEXXZ
// FUNCTION: SHH 0x10ec0370 ?SetAllocLength@?$TArray@PAUTControlPoint@@@@QAEXH@Z
// FUNCTION: SHH 0x10ec0520 ?Allocate@?$TArray@PAUTControlPoint@@@@CAPAPAUTControlPoint@@H@Z
// FUNCTION: SHH 0x10ec0570 ??$Add@PBQAUTControlPoint@@@?$TArray@PAUTControlPoint@@@@QAEXPBQAUTControlPoint@@0@Z
// FUNCTION: SHH 0x10ec09d0 ?SetAllocLength@?$TArray@PAUTSplineCR@@@@QAEXH@Z
// FUNCTION: SHH 0x10ec0b80 ?Allocate@?$TArray@PAUTSplineCR@@@@CAPAPAUTSplineCR@@H@Z
// FUNCTION: SHH 0x10ec0bd0 ?SetAllocLength@?$TArray@PAUTStrippedIPointSpline@@@@QAEXH@Z
// FUNCTION: SHH 0x10ec0d80 ?Allocate@?$TArray@PAUTStrippedIPointSpline@@@@CAPAPAUTStrippedIPointSpline@@H@Z
// FUNCTION: SHH 0x10ec1010 ?Erase@?$TArray@PAUTStrippedIPointSpline@@@@QAEXPAPAUTStrippedIPointSpline@@0@Z

template TArray<TControlPoint*>::TArray(TArray<TControlPoint*> const&);
template TArray<TControlPoint*>::TArray();
template TArray<TControlPoint*>::~TArray();
template void TArray<TControlPoint*>::Clear();
template void TArray<TControlPoint*>::Reset();
template void TArray<TControlPoint*>::OnHeapSwitch();
template void TArray<TControlPoint*>::OnHeapReset();
template int TArray<TControlPoint*>::Add(TControlPoint* const&);
template bool TArray<TControlPoint*>::Remove(int);
template TArray<TSplineCR*>::TArray();
template TArray<TSplineCR*>::~TArray();
template void TArray<TSplineCR*>::OnHeapSwitch();
template void TArray<TSplineCR*>::OnHeapReset();
template int TArray<TSplineCR*>::Add(TSplineCR* const&);
template bool TArray<TSplineCR*>::Remove(int);
template bool TArray<TSplineCR*>::Contains(TSplineCR* const&)const ;
template TArray<TStrippedIPointSpline*>::TArray();
template TArray<TStrippedIPointSpline*>::~TArray();
template void TArray<TStrippedIPointSpline*>::OnHeapSwitch();
template void TArray<TStrippedIPointSpline*>::OnHeapReset();
template int TArray<TStrippedIPointSpline*>::Add(TStrippedIPointSpline* const&);
template bool TArray<TStrippedIPointSpline*>::Contains(TStrippedIPointSpline* const&)const ;
template TControlPoint*& TArray<TControlPoint*>::At(int);
template TControlPoint* const& TArray<TControlPoint*>::At(int)const ;
template void TArray<TControlPoint*>::Erase(TControlPoint**, TControlPoint**);
template void TArray<TControlPoint*>::Expand(int);
template void TArray<TControlPoint*>::MoveToNewBuffer();
template TSplineCR*& TArray<TSplineCR*>::At(int);
template void TArray<TSplineCR*>::Erase(TSplineCR**, TSplineCR**);
template void TArray<TSplineCR*>::Expand(int);
template void TArray<TSplineCR*>::MoveToNewBuffer();
template void TArray<TStrippedIPointSpline*>::Expand(int);
template void TArray<TStrippedIPointSpline*>::MoveToNewBuffer();
template void TArray<TControlPoint*>::SetAllocLength(int);
template TControlPoint** TArray<TControlPoint*>::Allocate(int);
template void TArray<TControlPoint*>::Add<TControlPoint* const*>(TControlPoint* const*, TControlPoint* const*);
template void TArray<TSplineCR*>::SetAllocLength(int);
template TSplineCR** TArray<TSplineCR*>::Allocate(int);
template void TArray<TStrippedIPointSpline*>::SetAllocLength(int);
template TStrippedIPointSpline** TArray<TStrippedIPointSpline*>::Allocate(int);
template void TArray<TStrippedIPointSpline*>::Erase(TStrippedIPointSpline**, TStrippedIPointSpline**);
// FUNCTION: SHH 0x10ebec90 ?Add@?$TArray@PAUTControlPoint@@@@QAEXABU1@@Z
template void TArray<TControlPoint*>::Add(TArray<TControlPoint*> const&);
