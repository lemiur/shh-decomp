#include "TPoseBlendViewMapper.h"
#include "ICharacter.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"









TPoseBlendViewMapper::TPoseBlendViewMapper(ICharacter* pChar, int nBoneId, int nPoseCountX, int nPoseCountY) : m_PoseCountX(nPoseCountX), m_PoseCountY(nPoseCountY), m_pChar(pChar), m_nBoneId(nBoneId) // FUNCTION: SHH 0x10714130
{
	int nPoseCount = nPoseCountX * nPoseCountY;
	m_dPoseViewData.Reserve(nPoseCount);
	m_dPoseViewData.SetLength(nPoseCount, TPoseInformation());
	m_pMesh = static_cast<TGMAnimMeshAHO*>(pChar->Mesh());


}

void TPoseBlendViewMapper::SampleBonePosition(int x, int y) // FUNCTION: SHH 0x10714210
{

	int unk1 = m_PoseCountX * y + x;
	TAnimationAPI::Skel_GetBoneTransformInModelSpace(m_pMesh->GetSkelInst(), m_nBoneId, m_dPoseViewData[unk1].mMat);
}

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


void TPoseBlendViewMapper::GetWorldMtxAtPose(int nPose, TMatrix4& mat) // FUNCTION: SHH 0x10714510
{
	TMatrix4 matWorld(m_pChar->Mtx_GetWorld());
	mat = m_dPoseViewData.At(nPose).mMat * matWorld;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10714ac0 ??_E?$TArray@UTPoseInformation@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107146c0 ??0?$TArray@UTPoseInformation@@@@QAE@XZ
template TArray<TPoseInformation>::TArray();
// FUNCTION: SHH 0x10714740 ??1?$TArray@UTPoseInformation@@@@UAE@XZ
template TArray<TPoseInformation>::~TArray();
// FUNCTION: SHH 0x10714850 ?OnHeapSwitch@?$TArray@UTPoseInformation@@@@UAEXXZ
template void TArray<TPoseInformation>::OnHeapSwitch();
// FUNCTION: SHH 0x10714890 ?OnHeapReset@?$TArray@UTPoseInformation@@@@UAEXXZ
template void TArray<TPoseInformation>::OnHeapReset();
// FUNCTION: SHH 0x10714970 ?SetLength@?$TArray@UTPoseInformation@@@@QAEXHABUTPoseInformation@@@Z
template void TArray<TPoseInformation>::SetLength(int, TPoseInformation const&);
// FUNCTION: SHH 0x10714b00 ?At@?$TArray@UTPoseInformation@@@@QAEAAUTPoseInformation@@H@Z
template TPoseInformation& TArray<TPoseInformation>::At(int);
// FUNCTION: SHH 0x10714bf0 ?Erase@?$TArray@UTPoseInformation@@@@QAEXPAUTPoseInformation@@0@Z
template void TArray<TPoseInformation>::Erase(TPoseInformation*, TPoseInformation*);
// FUNCTION: SHH 0x10714cf0 ?SetAllocLength@?$TArray@UTPoseInformation@@@@QAEXH@Z // Needs the pose sampling and interpolation, or the original array helper emission.
template void TArray<TPoseInformation>::SetAllocLength(int);
// FUNCTION: SHH 0x10714ea0 ?Expand@?$TArray@UTPoseInformation@@@@AAEXH@Z
template void TArray<TPoseInformation>::Expand(int);
// FUNCTION: SHH 0x10714f40 ?Allocate@?$TArray@UTPoseInformation@@@@CAPAUTPoseInformation@@H@Z
template TPoseInformation* TArray<TPoseInformation>::Allocate(int);

// FUNCTION: SHH 0x10714f90 ??$UninitializedCopy@PAUTPoseInformation@@PAU1@@opt@@YAXPAUTPoseInformation@@00@Z
// FUNCTION: SHH 0x10715050 ??$Move@PAUTPoseInformation@@PAU1@@opt@@YAXPAUTPoseInformation@@00@Z
