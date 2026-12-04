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
	struct SimpleMapping;
};

class hkaSkeletonMapperUtils
{
public:
	static const hkaSkeletonMapperData::SimpleMapping* findSimpleMapping(short boneA, const hkaSkeletonMapperData& mapperdata);
};

#include "HavokRigidBodyApi.h"

struct hkaSkeletonMapperData::SimpleMapping
{
	SimpleMapping();

	short m_boneA;
	short m_boneB;
	hkQsTransform m_aFromBTransform;
};

#endif
