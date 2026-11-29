#ifndef HAVOKMAPPER_H
#define HAVOKMAPPER_H

class hkaSkeleton;
class hkaPose;
class hkQsTransform;
class hkaSkeletonMapper;
class hkaSkeletonMapperData;

namespace physics
{
struct TRagdollMapper
{
	TRagdollMapper(hkaSkeleton* pSkeletonA, hkaSkeleton* pSkeletonB);
	~TRagdollMapper();
	void MapPoseStoR(const hkaPose* InPose, hkaPose* OutPose);
	void MapPoseStoR(const hkQsTransform* poseAModel, const hkQsTransform* poseBOriginalLocal, hkQsTransform* poseBModelInOut);
	void MapPoseRtoS(const hkaPose* InPose, hkaPose* OutPose);
	void MapPoseRtoS(const hkQsTransform* poseAModel, const hkQsTransform* poseBOriginalLocal, hkQsTransform* poseBModelInOut);
	unsigned int MapSkelBoneToRagdollBone(unsigned int skelbone);

	hkaSkeletonMapper* m_pSkeletonMapperSkelToRag;
	hkaSkeletonMapper* m_pSkeletonMapperRagToSkel;

private:
	hkaSkeletonMapperData* m_SkelToRag;
};

int boneNameStringCompare(const char* _strA, const char* _strB);
}

#endif
