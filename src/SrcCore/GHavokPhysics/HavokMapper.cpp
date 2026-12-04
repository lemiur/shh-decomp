#include "HavokMapper.h"
#include "HavokMapperApi.h"
#include "../../Slayer/Standard/StdString.h"

using namespace physics;







int physics::boneNameStringCompare(const char* _strA, const char* _strB) // FUNCTION: SHH 0x10f91330
{
	TString strA(_strA);
	TString strB(_strB);

	strA.ReplaceAll(TString("ragdoll_"), TString(""), false);
	strB.ReplaceAll(TString("ragdoll_"), TString(""), false);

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

unsigned int TRagdollMapper::MapSkelBoneToRagdollBone(unsigned int skelbone) // FUNCTION: SHH 0x10f91a90
{
	const hkaSkeletonMapperData::SimpleMapping* mapping = hkaSkeletonMapperUtils::findSimpleMapping(static_cast<short>(skelbone), *m_SkelToRag);
	if (!mapping)
		return -1;
	return mapping->m_boneB;
}
