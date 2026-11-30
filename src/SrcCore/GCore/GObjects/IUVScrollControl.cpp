#include "StdDynArray.hpp"
#include "IUVScrollControl.h"
#include "StdSequenceOptimizers.hpp"

struct TRndMeshStatic;
struct TCinematic;
struct TUVScrollMesh;

// FUNCTION: SHH 0x102bb310 ??0?$TArray@PAUTRndMeshStatic@@@@QAE@XZ
// FUNCTION: SHH 0x102bb390 ??1?$TArray@PAUTRndMeshStatic@@@@UAE@XZ
// FUNCTION: SHH 0x102bb480 ?OnHeapSwitch@?$TArray@PAUTRndMeshStatic@@@@UAEXXZ
// FUNCTION: SHH 0x102bb4c0 ?OnHeapReset@?$TArray@PAUTRndMeshStatic@@@@UAEXXZ
// FUNCTION: SHH 0x102bb580 ?SetLength@?$TArray@PAUTRndMeshStatic@@@@QAEXHABQAUTRndMeshStatic@@@Z
// FUNCTION: SHH 0x102bb980 ??_G?$TArray@PAUTRndMeshStatic@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102bba00 ?At@?$TArray@PAUTRndMeshStatic@@@@QAEAAPAUTRndMeshStatic@@H@Z
// FUNCTION: SHH 0x102bbaf0 ?Erase@?$TArray@PAUTRndMeshStatic@@@@QAEXPAPAUTRndMeshStatic@@0@Z
// FUNCTION: SHH 0x102bbbd0 ?Expand@?$TArray@PAUTRndMeshStatic@@@@AAEXH@Z
// FUNCTION: SHH 0x102bbdc0 ?At@?$TArray@PAUTCinematic@@@@QAEAAPAUTCinematic@@H@Z
// FUNCTION: SHH 0x102bcfc0 ?SetAllocLength@?$TArray@PAUTRndMeshStatic@@@@QAEXH@Z
// FUNCTION: SHH 0x102bd710 ??0?$TArray@PAUTRndMeshStatic@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x102bd7e0 ?Reset@?$TArray@PAUTRndMeshStatic@@@@QAEXXZ
// FUNCTION: SHH 0x102bd920 ?Add@?$TArray@PAUTRndMeshStatic@@@@QAEHABQAUTRndMeshStatic@@@Z
// FUNCTION: SHH 0x102bda80 ?Allocate@?$TArray@PAUTRndMeshStatic@@@@CAPAPAUTRndMeshStatic@@H@Z
// FUNCTION: SHH 0x102bdce0 ?MoveToNewBuffer@?$TArray@PAUTRndMeshStatic@@@@AAEXXZ
// FUNCTION: SHH 0x102bdd90 ??$Add@PBQAUTRndMeshStatic@@@?$TArray@PAUTRndMeshStatic@@@@QAEXPBQAUTRndMeshStatic@@0@Z

template TArray<TRndMeshStatic*>::TArray();
template TArray<TRndMeshStatic*>::~TArray();
template void TArray<TRndMeshStatic*>::OnHeapSwitch();
template void TArray<TRndMeshStatic*>::OnHeapReset();
template void TArray<TRndMeshStatic*>::SetLength(int, TRndMeshStatic* const&);
template TRndMeshStatic*& TArray<TRndMeshStatic*>::At(int);
template void TArray<TRndMeshStatic*>::Erase(TRndMeshStatic**, TRndMeshStatic**);
template void TArray<TRndMeshStatic*>::Expand(int);
template TCinematic*& TArray<TCinematic*>::At(int);
template void TArray<TRndMeshStatic*>::SetAllocLength(int);
template TArray<TRndMeshStatic*>::TArray(TArray<TRndMeshStatic*> const&);
template void TArray<TRndMeshStatic*>::Reset();
template int TArray<TRndMeshStatic*>::Add(TRndMeshStatic* const&);
template TRndMeshStatic** TArray<TRndMeshStatic*>::Allocate(int);
template void TArray<TRndMeshStatic*>::MoveToNewBuffer();
template void TArray<TRndMeshStatic*>::Add<TRndMeshStatic* const*>(TRndMeshStatic* const*, TRndMeshStatic* const*);
// FUNCTION: SHH 0x102bb680 ??0?$TArray@UTUVScrollMesh@@@@QAE@XZ
template TArray<TUVScrollMesh>::TArray();
// FUNCTION: SHH 0x102bb700 ??1?$TArray@UTUVScrollMesh@@@@UAE@XZ
template TArray<TUVScrollMesh>::~TArray();
// FUNCTION: SHH 0x102bb800 ?OnHeapSwitch@?$TArray@UTUVScrollMesh@@@@UAEXXZ
template void TArray<TUVScrollMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x102bb840 ?OnHeapReset@?$TArray@UTUVScrollMesh@@@@UAEXXZ
template void TArray<TUVScrollMesh>::OnHeapReset();
// FUNCTION: SHH 0x102bbc70 ?At@?$TArray@UTUVScrollMesh@@@@QAEAAUTUVScrollMesh@@H@Z
template TUVScrollMesh& TArray<TUVScrollMesh>::At(int);
// FUNCTION: SHH 0x102bbd60 ??$Destroy@PAUTUVScrollMesh@@@opt@@YAXPAUTUVScrollMesh@@0@Z
template void opt::Destroy<TUVScrollMesh*>(TUVScrollMesh*, TUVScrollMesh*);
// FUNCTION: SHH 0x102bd170 ?SetLength@?$TArray@UTUVScrollMesh@@@@QAEXHABUTUVScrollMesh@@@Z
template void TArray<TUVScrollMesh>::SetLength(int, TUVScrollMesh const&);
// FUNCTION: SHH 0x102bd2b0 ?Add@?$TArray@UTUVScrollMesh@@@@QAEHABUTUVScrollMesh@@@Z
template int TArray<TUVScrollMesh>::Add(TUVScrollMesh const&);
// FUNCTION: SHH 0x102bd510 ?Remove@?$TArray@UTUVScrollMesh@@@@QAE_NH@Z
template bool TArray<TUVScrollMesh>::Remove(int);
// FUNCTION: SHH 0x102bdad0 ?Erase@?$TArray@UTUVScrollMesh@@@@QAEXPAUTUVScrollMesh@@0@Z
template void TArray<TUVScrollMesh>::Erase(TUVScrollMesh*, TUVScrollMesh*);
// FUNCTION: SHH 0x102bdbc0 ?Expand@?$TArray@UTUVScrollMesh@@@@AAEXH@Z
template void TArray<TUVScrollMesh>::Expand(int);
// FUNCTION: SHH 0x102bdc60 ?MoveToNewBuffer@?$TArray@UTUVScrollMesh@@@@AAEXXZ
template void TArray<TUVScrollMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x102bddd0 ?SetAllocLength@?$TArray@UTUVScrollMesh@@@@QAEXH@Z
template void TArray<TUVScrollMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x102bdf40 ?Allocate@?$TArray@UTUVScrollMesh@@@@CAPAUTUVScrollMesh@@H@Z
template TUVScrollMesh* TArray<TUVScrollMesh>::Allocate(int);
// FUNCTION: SHH 0x102bb9c0 ??_G?$TArray@UTUVScrollMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102bd890 ?Add@?$TArray@PAUTRndMeshStatic@@@@QAEXABU1@@Z
template void TArray<TRndMeshStatic*>::Add(TArray<TRndMeshStatic*> const&);
// FUNCTION: SHH 0x102bcee0 ??4?$TArray@PAUTRndMeshStatic@@@@QAEAAU0@ABU0@@Z
template TArray<TRndMeshStatic*>& TArray<TRndMeshStatic*>::operator=(TArray<TRndMeshStatic*> const&);
