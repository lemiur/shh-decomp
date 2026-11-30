#include "StdDynArray.hpp"
#include "StdFileName.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXInstance.h"
#include "StdRTTI.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/Engine/eGraphics/material/RndMaterial.h"
#include "StdIDString.hpp"

namespace ChunkSystem { struct TChunk; }
struct TRTTI;

// FUNCTION: SHH 0x102e2a00 ??0?$TArray@_N@@QAE@XZ
template TArray<bool>::TArray();
// FUNCTION: SHH 0x102e2c30 ??0?$TArray@PAUTChunk@ChunkSystem@@@@QAE@XZ
template TArray<ChunkSystem::TChunk*>::TArray();
// FUNCTION: SHH 0x102e2cb0 ??1?$TArray@PAUTChunk@ChunkSystem@@@@UAE@XZ
template TArray<ChunkSystem::TChunk*>::~TArray();
// FUNCTION: SHH 0x102e2da0 ?OnHeapSwitch@?$TArray@PAUTChunk@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TChunk*>::OnHeapSwitch();
// FUNCTION: SHH 0x102e2de0 ?OnHeapReset@?$TArray@PAUTChunk@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TChunk*>::OnHeapReset();
// FUNCTION: SHH 0x102e2ea0 ?Add@?$TArray@PAUTChunk@ChunkSystem@@@@QAEHABQAUTChunk@ChunkSystem@@@Z
template int TArray<ChunkSystem::TChunk*>::Add(ChunkSystem::TChunk* const&);
// FUNCTION: SHH 0x102e3000 ?Contains@?$TArray@PAUTChunk@ChunkSystem@@@@QBE_NABQAUTChunk@ChunkSystem@@@Z
template bool TArray<ChunkSystem::TChunk*>::Contains(ChunkSystem::TChunk* const&)const ;
// FUNCTION: SHH 0x102e9ca0 ??0?$TArray@UTFileName@@@@QAE@XZ
template TArray<TFileName>::TArray();
// FUNCTION: SHH 0x102edc30 ?At@?$TArray@PAUTChunk@ChunkSystem@@@@QAEAAPAUTChunk@ChunkSystem@@H@Z
template ChunkSystem::TChunk*& TArray<ChunkSystem::TChunk*>::At(int);
// FUNCTION: SHH 0x102edd20 ?Expand@?$TArray@PAUTChunk@ChunkSystem@@@@AAEXH@Z
template void TArray<ChunkSystem::TChunk*>::Expand(int);
// FUNCTION: SHH 0x102eddc0 ?MoveToNewBuffer@?$TArray@PAUTChunk@ChunkSystem@@@@AAEXXZ
template void TArray<ChunkSystem::TChunk*>::MoveToNewBuffer();
// FUNCTION: SHH 0x102ede70 ?At@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEAAU?$TResource@UTRndMaterial@@@@H@Z
template TResource<TRndMaterial>& TArray<TResource<TRndMaterial> >::At(int);
// FUNCTION: SHH 0x102f7780 ?SetAllocLength@?$TArray@PAUTChunk@ChunkSystem@@@@QAEXH@Z
template void TArray<ChunkSystem::TChunk*>::SetAllocLength(int);
// FUNCTION: SHH 0x102f7930 ?Allocate@?$TArray@PAUTChunk@ChunkSystem@@@@CAPAPAUTChunk@ChunkSystem@@H@Z
template ChunkSystem::TChunk** TArray<ChunkSystem::TChunk*>::Allocate(int);
// FUNCTION: SHH 0x102f7980 ??0?$TArray@UTIDString@@@@QAE@ABU0@@Z
template TArray<TIDString>::TArray(TArray<TIDString> const&);
// FUNCTION: SHH 0x102fc390 ?Erase@?$TArray@PAUTChunk@ChunkSystem@@@@QAEXPAPAUTChunk@ChunkSystem@@0@Z
template void TArray<ChunkSystem::TChunk*>::Erase(ChunkSystem::TChunk**, ChunkSystem::TChunk**);
// FUNCTION: SHH 0x102fc470 ??0?$TArray@U?$TResource@UTRndMaterial@@@@@@QAE@ABU0@@Z
template TArray<TResource<TRndMaterial> >::TArray(TArray<TResource<TRndMaterial> > const&);
// FUNCTION: SHH 0x103068d0 ?Reset@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXXZ
template void TArray<TResource<TRndMaterial> >::Reset();
// FUNCTION: SHH 0x103069a0 ??$Add@PBU?$TResource@UTRndMaterial@@@@@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXPBU?$TResource@UTRndMaterial@@@@0@Z
template void TArray<TResource<TRndMaterial> >::Add<TResource<TRndMaterial> const*>(TResource<TRndMaterial> const*, TResource<TRndMaterial> const*);
// FUNCTION: SHH 0x102ecbd0 ??_G?$TArray@PAUTChunk@ChunkSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10303ce0 ?Add@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXABU1@@Z
template void TArray<TResource<TRndMaterial> >::Add(TArray<TResource<TRndMaterial> > const&);
// FUNCTION: SHH 0x10303c00 ??4?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEAAU0@ABU0@@Z
template TArray<TResource<TRndMaterial> >& TArray<TResource<TRndMaterial> >::operator=(TArray<TResource<TRndMaterial> > const&);
