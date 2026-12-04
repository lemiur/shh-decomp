#ifndef CHUNKSYSTEMHELPERS_H
#define CHUNKSYSTEMHELPERS_H

struct ICharacter;
struct TIDString;

namespace ChunkSystem
{
struct TChunk;

struct THelpers
{
	static void AlignChunkToBone(TChunk* chunk, ICharacter* pCharacter, const TIDString& boneName);
};
}

#endif
