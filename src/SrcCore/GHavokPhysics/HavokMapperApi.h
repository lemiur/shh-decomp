#ifndef HAVOKMAPPERAPI_H
#define HAVOKMAPPERAPI_H

#include "../../Slayer/Tools/HavokTools/HavokReflection.h"
#include "../../Slayer/Tools/HavokTools/HavokSerialization.h"

class hkaPose;
class hkQsTransform;
class hkaSkeletonMapperData;

// Havok declarations for mapping poses supplied by the animation system.
class hkaSkeletonMapper : public hkReferencedObject
{
public:
	enum ConstraintSource
	{
		NO_CONSTRAINTS = 0,
		REFERENCE_POSE,
		CURRENT_POSE
	};

	void __cdecl mapPose(const hkQsTransform* poseAModelSpace, const hkQsTransform* originalPoseBLocalSpace,
		hkQsTransform* poseBModelSpace, ConstraintSource source) const;
	void __cdecl mapPose(const hkaPose& poseAIn, hkaPose& poseBInOut, ConstraintSource source) const;
};

class hkaSkeletonMapperData
{
public:
	struct SimpleMapping; struct ChainMapping;
};

class hkaSkeletonMapperUtils
{
public:
	static const hkaSkeletonMapperData::SimpleMapping* findSimpleMapping(short boneA, const hkaSkeletonMapperData& mapperdata); struct UserChain; struct UserMapping;
};

#include "HavokRigidBodyApi.h"

struct hkaSkeletonMapperData::SimpleMapping
{
	SimpleMapping();

	short m_boneA;
	short m_boneB;
	hkQsTransform m_aFromBTransform;
};

struct hkaSkeletonMapperData::ChainMapping
{
	ChainMapping();

	short m_startBoneA;
	short m_endBoneA;
	short m_startBoneB;
	short m_endBoneB;
	hkQsTransform m_startAFromBTransform;
	hkQsTransform m_endAFromBTransform;
};

struct hkaSkeletonMapperUtils::UserChain
{
	const char* m_start;
	const char* m_end;
};

struct hkaSkeletonMapperUtils::UserMapping
{
	const char* m_boneIn;
	const char* m_boneOut;
};

#endif
