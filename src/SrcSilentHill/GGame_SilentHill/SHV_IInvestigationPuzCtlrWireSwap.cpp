#include "StdDynArray.hpp"

struct TGMMesh;

// FUNCTION: SHH 0x10e97e90 ??0?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAE@XZ
// FUNCTION: SHH 0x10e97f10 ??1?$TArray@U?$TArray@PAUTGMMesh@@@@@@UAE@XZ
// FUNCTION: SHH 0x10e98040 ?OnHeapSwitch@?$TArray@U?$TArray@PAUTGMMesh@@@@@@UAEXXZ
// FUNCTION: SHH 0x10e98080 ?OnHeapReset@?$TArray@U?$TArray@PAUTGMMesh@@@@@@UAEXXZ
// FUNCTION: SHH 0x10e98180 ?SetLength@?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAEXHABU?$TArray@PAUTGMMesh@@@@@Z
// FUNCTION: SHH 0x10e992c0 ?Remove@?$TArray@PAUTGMMesh@@@@QAE_NH@Z
// FUNCTION: SHH 0x10e995b0 ??_G?$TArray@U?$TArray@PAUTGMMesh@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e9a170 ?At@?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAEAAU?$TArray@PAUTGMMesh@@@@H@Z
// FUNCTION: SHH 0x10e9a260 ?Erase@?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAEXPAU?$TArray@PAUTGMMesh@@@@0@Z
// FUNCTION: SHH 0x10e9a380 ?Expand@?$TArray@U?$TArray@PAUTGMMesh@@@@@@AAEXH@Z
// FUNCTION: SHH 0x10e9a420 ??0?$TArray@PAUTGMMesh@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e9c7c0 ?SetAllocLength@?$TArray@U?$TArray@PAUTGMMesh@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10e9e170 ?Allocate@?$TArray@U?$TArray@PAUTGMMesh@@@@@@CAPAU?$TArray@PAUTGMMesh@@@@H@Z
// FUNCTION: SHH 0x10e9e350 ?Reset@?$TArray@PAUTGMMesh@@@@QAEXXZ
// FUNCTION: SHH 0x10e9e400 ??$Add@PBQAUTGMMesh@@@?$TArray@PAUTGMMesh@@@@QAEXPBQAUTGMMesh@@0@Z

template TArray<TArray<TGMMesh*> >::TArray();
template TArray<TArray<TGMMesh*> >::~TArray();
template void TArray<TArray<TGMMesh*> >::OnHeapSwitch();
template void TArray<TArray<TGMMesh*> >::OnHeapReset();
template void TArray<TArray<TGMMesh*> >::SetLength(int, TArray<TGMMesh*> const&);
template bool TArray<TGMMesh*>::Remove(int);
template TArray<TGMMesh*>& TArray<TArray<TGMMesh*> >::At(int);
template void TArray<TArray<TGMMesh*> >::Erase(TArray<TGMMesh*>*, TArray<TGMMesh*>*);
template void TArray<TArray<TGMMesh*> >::Expand(int);
template TArray<TGMMesh*>::TArray(TArray<TGMMesh*> const&);
template void TArray<TArray<TGMMesh*> >::SetAllocLength(int);
template TArray<TGMMesh*>* TArray<TArray<TGMMesh*> >::Allocate(int);
template void TArray<TGMMesh*>::Reset();
template void TArray<TGMMesh*>::Add<TGMMesh* const*>(TGMMesh* const*, TGMMesh* const*);
