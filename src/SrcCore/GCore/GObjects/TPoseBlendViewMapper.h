#ifndef TPOSEBLENDVIEWMAPPER_H
#define TPOSEBLENDVIEWMAPPER_H
#include "VariableOperationNames.h"
#include "StdDynArray.h"
#include "StdMathMatrix.h"

struct ICharacter;
struct TGMAnimMeshAHO;

struct TPoseInformation
{
	TMatrix4 mMat;
};

struct TPoseBlendViewMapper
{
	TPoseBlendViewMapper(ICharacter* pChar, int nBoneId, int nPoseCountX, int nPoseCountY);
	void SampleBonePosition(int x, int y);
	void GetNearestPoseFromTargetWorldPos(float& x, float& y, const TVector& TargetWorldPos);
	int GetNumberOfPositions();
	void GetWorldMtxAtPose(int nPose, TMatrix4& mat);

	int m_PoseCountX;
	int m_PoseCountY;
	ICharacter* m_pChar;
	TGMAnimMeshAHO* m_pMesh;
	int m_nBoneId;
	TArray<TPoseInformation> m_dPoseViewData;
};

#endif
