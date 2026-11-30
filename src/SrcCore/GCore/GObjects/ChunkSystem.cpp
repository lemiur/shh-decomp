#include "StdDynArray.hpp"

namespace ChunkSystem { struct TCachedChunkMesh; }
namespace ChunkSystem { struct TChunk; }

// FUNCTION: SHH 0x1050b6d0 ??0?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAE@XZ
// FUNCTION: SHH 0x1050b750 ??1?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@UAE@XZ
// FUNCTION: SHH 0x1050b840 ?OnHeapSwitch@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@UAEXXZ
// FUNCTION: SHH 0x1050b880 ?OnHeapReset@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@UAEXXZ
// FUNCTION: SHH 0x1050b940 ?Add@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAEHABQAUTCachedChunkMesh@ChunkSystem@@@Z
// FUNCTION: SHH 0x1050baa0 ?Remove@?$TArray@PAUTChunk@ChunkSystem@@@@QAE_NH@Z
// FUNCTION: SHH 0x1050bf10 ?At@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAEAAPAUTCachedChunkMesh@ChunkSystem@@H@Z
// FUNCTION: SHH 0x1050c000 ?Expand@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x1050c0a0 ?MoveToNewBuffer@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@AAEXXZ
// FUNCTION: SHH 0x1050c930 ?SetAllocLength@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAEXH@Z
// FUNCTION: SHH 0x1050cae0 ?Allocate@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@CAPAPAUTCachedChunkMesh@ChunkSystem@@H@Z
// FUNCTION: SHH 0x1050cb30 ?Erase@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAEXPAPAUTCachedChunkMesh@ChunkSystem@@0@Z

template TArray<ChunkSystem::TCachedChunkMesh*>::TArray();
template TArray<ChunkSystem::TCachedChunkMesh*>::~TArray();
template void TArray<ChunkSystem::TCachedChunkMesh*>::OnHeapSwitch();
template void TArray<ChunkSystem::TCachedChunkMesh*>::OnHeapReset();
template int TArray<ChunkSystem::TCachedChunkMesh*>::Add(ChunkSystem::TCachedChunkMesh* const&);
template bool TArray<ChunkSystem::TChunk*>::Remove(int);
template ChunkSystem::TCachedChunkMesh*& TArray<ChunkSystem::TCachedChunkMesh*>::At(int);
template void TArray<ChunkSystem::TCachedChunkMesh*>::Expand(int);
template void TArray<ChunkSystem::TCachedChunkMesh*>::MoveToNewBuffer();
template void TArray<ChunkSystem::TCachedChunkMesh*>::SetAllocLength(int);
template ChunkSystem::TCachedChunkMesh** TArray<ChunkSystem::TCachedChunkMesh*>::Allocate(int);
template void TArray<ChunkSystem::TCachedChunkMesh*>::Erase(ChunkSystem::TCachedChunkMesh**, ChunkSystem::TCachedChunkMesh**);
// FUNCTION: SHH 0x1050bed0 ??_E?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@UAEPAXI@Z
