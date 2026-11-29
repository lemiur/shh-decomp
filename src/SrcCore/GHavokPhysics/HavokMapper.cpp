#include "HavokMapper.h"
#include "HavokMapperApi.h"
#include "../../Slayer/Standard/StdString.h"

using namespace physics;







int physics::boneNameStringCompare(const char* _strA, const char* _strB) // STUB: SHH 0x10f91330
{
	TString strA(_strA);
	TString strB(_strB);

	strA.ReplaceAll("ragdoll_", "", false);
	strB.ReplaceAll("ragdoll_", "", false);

	if (strA == strB)
	{
		return 0;
	}
	return StrCmp(*strA, *strB);
}



















































void TRagdollMapper::MapPoseStoR(const hkaPose* InPose, hkaPose* OutPose) // FUNCTION: SHH 0x10f919d0
{
	m_pSkeletonMapperSkelToRag->mapPose(*InPose, *OutPose, hkaSkeletonMapper::CURRENT_POSE);
}

void TRagdollMapper::MapPoseStoR(const hkQsTransform* poseAModel, const hkQsTransform* poseBOriginalLocal, hkQsTransform* poseBModelInOut) // FUNCTION: SHH 0x10f91a00
{
	m_pSkeletonMapperSkelToRag->mapPose(poseAModel, poseBOriginalLocal, poseBModelInOut, hkaSkeletonMapper::NO_CONSTRAINTS);
}

void TRagdollMapper::MapPoseRtoS(const hkaPose* InPose, hkaPose* OutPose) // FUNCTION: SHH 0x10f91a30
{
	m_pSkeletonMapperRagToSkel->mapPose(*InPose, *OutPose, hkaSkeletonMapper::CURRENT_POSE);
}

void TRagdollMapper::MapPoseRtoS(const hkQsTransform* poseAModel, const hkQsTransform* poseBOriginalLocal, hkQsTransform* poseBModelInOut) // FUNCTION: SHH 0x10f91a60
{
	m_pSkeletonMapperRagToSkel->mapPose(poseAModel, poseBOriginalLocal, poseBModelInOut, hkaSkeletonMapper::NO_CONSTRAINTS);
}
