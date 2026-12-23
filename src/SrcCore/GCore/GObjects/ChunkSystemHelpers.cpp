#include "ChunkSystemHelpers.h"
#include "Chunk.h"
#include "ICharacter.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "SceneBoneAnimAPI.h"
#include "StdMathMatrix.h"
#include "VariableOperationNames.h"









// Places a chunk at a character's bone, with the bone's rotation. Leaves the chunk alone if the bone doesn't
// exist.
void ChunkSystem::THelpers::AlignChunkToBone(ChunkSystem::TChunk* chunk, ICharacter* pCharacter, const TIDString& boneName) // FUNCTION: SHH 0x1050cfb0
{
	short boneIndex = -1;
	if (pCharacter->GetBoneIndex(boneName, boneIndex))
	{
		TMatrix4 M; TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pCharacter->m_pMesh->GetSkelInst(), boneIndex, M);
		chunk->m_position = M.rl;
		chunk->m_orientation.Set(M);
	}
}
