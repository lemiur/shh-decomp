#include "RenderAPI.h"
#include "XMLHeader.h"
#include "TPoseBlendViewMapper.h"
#include "ICharacter.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "StdDynArray.hpp"
#include "SceneBoneAnimAPI.h"





// Makes room for a grid of nPoseCountX by nPoseCountY poses and remembers whose bone is sampled. The poses are
// filled in one by one with SampleBonePosition().
TPoseBlendViewMapper::TPoseBlendViewMapper(ICharacter* pChar, int nBoneId, int nPoseCountX, int nPoseCountY) : m_PoseCountX(nPoseCountX), m_PoseCountY(nPoseCountY), m_pChar(pChar), m_nBoneId(nBoneId) // FUNCTION: SHH 0x10714130
{
	int nPoseCount = nPoseCountX * nPoseCountY;
	m_dPoseViewData.Reserve(nPoseCount);
	m_dPoseViewData.SetLength(nPoseCount, TPoseInformation());
	m_pMesh = static_cast<TGMAnimMeshAHO*>(pChar->Mesh());


}
// Stores where the bone is right now, relative to the model, as grid pose (x, y).
void TPoseBlendViewMapper::SampleBonePosition(int x, int y) // FUNCTION: SHH 0x10714210
{

	int unk1 = m_PoseCountX * y + x;
	TAnimationAPI::Skel_GetBoneTransformInModelSpace(m_pMesh->GetSkelInst(), m_nBoneId, m_dPoseViewData[unk1].mMat);
}
// Finds the pose whose bone points best at the target. x and y are -1 to 1, or lower if no pose faces it.
void TPoseBlendViewMapper::GetNearestPoseFromTargetWorldPos(float& x, float& y, const TVector& TargetWorldPos) // FUNCTION: SHH 0x10714270
{
	int centerIdx_x = (m_PoseCountX - 1) / 2;
	int centerIdx_y = (m_PoseCountY - 1) / 2;

	TMatrix4 charMat(m_pChar->Mtx_GetWorld());

	float fNearestDot = 0.0f;

	int nNearestIdx_x = -1;
	int nNearestIdx_y = -1;
	int nNearestIndex = -1;
	int yIndex;
	for (yIndex = 0; yIndex < m_PoseCountY; yIndex++)
	{
		for (int xIndex = 0; xIndex < m_PoseCountX; xIndex++)
		{

			int nIdx = m_PoseCountX * yIndex + xIndex;


			TMatrix4 poseMatWrld(m_dPoseViewData.At(nIdx).mMat * charMat);
			poseMatWrld.rz.Normalize();

			TVector vecToTarget = TargetWorldPos - poseMatWrld.rl;
			vecToTarget.Normalize();

			float fDotProd = vecToTarget ^ poseMatWrld.rz;
			if (fDotProd > fNearestDot)
			{
				nNearestIndex = nIdx;
				fNearestDot = fDotProd;
				nNearestIdx_x = xIndex;
				nNearestIdx_y = yIndex;
			}
		}
	}

	float fNearestPose_x = ((float)nNearestIdx_x / ((float)m_PoseCountX - 1.0f)) * 2.0f - 1.0f;
	float fNearestPose_y = ((float)nNearestIdx_y / ((float)m_PoseCountY - 1.0f)) * 2.0f - 1.0f;





















































































	x = fNearestPose_x;
	y = fNearestPose_y;
}

// Gets the bone's sampled matrix for a pose, moved to where the character stands now.
void TPoseBlendViewMapper::GetWorldMtxAtPose(int nPose, TMatrix4& mat) // FUNCTION: SHH 0x10714510
{
	TMatrix4 matWorld(m_pChar->Mtx_GetWorld());
	mat = m_dPoseViewData.At(nPose).mMat * matWorld;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10714ac0 ??_E?$TArray@UTPoseInformation@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107146c0 ??0?$TArray@UTPoseInformation@@@@QAE@XZ

// FUNCTION: SHH 0x10714740 ??1?$TArray@UTPoseInformation@@@@UAE@XZ

// FUNCTION: SHH 0x10714850 ?OnHeapSwitch@?$TArray@UTPoseInformation@@@@UAEXXZ

// FUNCTION: SHH 0x10714890 ?OnHeapReset@?$TArray@UTPoseInformation@@@@UAEXXZ

// FUNCTION: SHH 0x10714970 ?SetLength@?$TArray@UTPoseInformation@@@@QAEXHABUTPoseInformation@@@Z

// FUNCTION: SHH 0x10714b00 ?At@?$TArray@UTPoseInformation@@@@QAEAAUTPoseInformation@@H@Z

// FUNCTION: SHH 0x10714bf0 ?Erase@?$TArray@UTPoseInformation@@@@QAEXPAUTPoseInformation@@0@Z

// FUNCTION: SHH 0x10714cf0 ?SetAllocLength@?$TArray@UTPoseInformation@@@@QAEXH@Z // Needs the pose sampling and interpolation, or the original array helper emission.

// FUNCTION: SHH 0x10714ea0 ?Expand@?$TArray@UTPoseInformation@@@@AAEXH@Z

// FUNCTION: SHH 0x10714f40 ?Allocate@?$TArray@UTPoseInformation@@@@CAPAUTPoseInformation@@H@Z


// FUNCTION: SHH 0x10714f90 ??$UninitializedCopy@PAUTPoseInformation@@PAU1@@opt@@YAXPAUTPoseInformation@@00@Z
// FUNCTION: SHH 0x10715050 ??$Move@PAUTPoseInformation@@PAU1@@opt@@YAXPAUTPoseInformation@@00@Z
