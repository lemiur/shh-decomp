#include "StdDynArray.hpp"
#include "StdMathMatrix.h"

class hkaAnimationBinding;
struct TMatrix4;
struct TVector;

// FUNCTION: SHH 0x10fcb550 ??0?$TArray@PAVhkaAnimationBinding@@@@QAE@XZ
// FUNCTION: SHH 0x10fcb5d0 ??1?$TArray@PAVhkaAnimationBinding@@@@UAE@XZ
// FUNCTION: SHH 0x10fcb6c0 ?Clear@?$TArray@PAVhkaAnimationBinding@@@@QAEXXZ
// FUNCTION: SHH 0x10fcb740 ?OnHeapSwitch@?$TArray@PAVhkaAnimationBinding@@@@UAEXXZ
// FUNCTION: SHH 0x10fcb780 ?OnHeapReset@?$TArray@PAVhkaAnimationBinding@@@@UAEXXZ
// FUNCTION: SHH 0x10fcb840 ?Add@?$TArray@PAVhkaAnimationBinding@@@@QAEHABQAVhkaAnimationBinding@@@Z
// FUNCTION: SHH 0x10fcbeb0 ??0?$TArray@UTMatrix4@@@@QAE@XZ
// FUNCTION: SHH 0x10fcc020 ?OnHeapSwitch@?$TArray@UTMatrix4@@@@UAEXXZ
// FUNCTION: SHH 0x10fccb30 ??_G?$TArray@PAVhkaAnimationBinding@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fcd1d0 ?At@?$TArray@PAVhkaAnimationBinding@@@@QAEAAPAVhkaAnimationBinding@@H@Z
// FUNCTION: SHH 0x10fcd2c0 ?Expand@?$TArray@PAVhkaAnimationBinding@@@@AAEXH@Z
// FUNCTION: SHH 0x10fcd360 ?MoveToNewBuffer@?$TArray@PAVhkaAnimationBinding@@@@AAEXXZ
// FUNCTION: SHH 0x10fcd680 ?At@?$TArray@UTMatrix4@@@@QBEABUTMatrix4@@H@Z
// FUNCTION: SHH 0x10fcd940 ?Expand@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@AAEXH@Z
// FUNCTION: SHH 0x10fcde30 ?SetAllocLength@?$TArray@PAVhkaAnimationBinding@@@@QAEXH@Z
// FUNCTION: SHH 0x10fcdfe0 ?Allocate@?$TArray@PAVhkaAnimationBinding@@@@CAPAPAVhkaAnimationBinding@@H@Z
// FUNCTION: SHH 0x10fce2c0 ?SetAllocLength@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@QAEXH@Z
// FUNCTION: SHH 0x10fce570 ?Erase@?$TArray@PAVhkaAnimationBinding@@@@QAEXPAPAVhkaAnimationBinding@@0@Z
// FUNCTION: SHH 0x10fce870 ??0?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@QAE@XZ
// FUNCTION: SHH 0x10fce8f0 ?OnHeapSwitch@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@UAEXXZ
// FUNCTION: SHH 0x10fce930 ?OnHeapReset@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@UAEXXZ
// FUNCTION: SHH 0x10fce9f0 ??_E?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@UAEPAXI@Z
// FUNCTION: SHH 0x10fcea30 ??1?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@UAE@XZ

template TArray<hkaAnimationBinding*>::TArray();
template TArray<hkaAnimationBinding*>::~TArray();
template void TArray<hkaAnimationBinding*>::Clear();
template void TArray<hkaAnimationBinding*>::OnHeapSwitch();
template void TArray<hkaAnimationBinding*>::OnHeapReset();
template int TArray<hkaAnimationBinding*>::Add(hkaAnimationBinding* const&);
template TArray<TMatrix4>::TArray();
template void TArray<TMatrix4>::OnHeapSwitch();
template hkaAnimationBinding*& TArray<hkaAnimationBinding*>::At(int);
template void TArray<hkaAnimationBinding*>::Expand(int);
template void TArray<hkaAnimationBinding*>::MoveToNewBuffer();
template TMatrix4 const& TArray<TMatrix4>::At(int)const ;
template void TArray<void (__cdecl*)(TMatrix4 const&, TVector&)>::Expand(int);
template void TArray<hkaAnimationBinding*>::SetAllocLength(int);
template hkaAnimationBinding** TArray<hkaAnimationBinding*>::Allocate(int);
template void TArray<void (__cdecl*)(TMatrix4 const&, TVector&)>::SetAllocLength(int);
template void TArray<hkaAnimationBinding*>::Erase(hkaAnimationBinding**, hkaAnimationBinding**);
template TArray<void (__cdecl*)(TMatrix4 const&, TVector&)>::TArray();
template void TArray<void (__cdecl*)(TMatrix4 const&, TVector&)>::OnHeapSwitch();
template void TArray<void (__cdecl*)(TMatrix4 const&, TVector&)>::OnHeapReset();
template TArray<void (__cdecl*)(TMatrix4 const&, TVector&)>::~TArray();
