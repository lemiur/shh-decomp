#ifndef HAVOKMAPPERAPI_H
#define HAVOKMAPPERAPI_H

#include "../../Slayer/Tools/HavokTools/HavokReflection.h"
#include "../../Slayer/Tools/HavokTools/HavokSerialization.h"
#include "HavokRigidBodyApi.h"

class hkaPose;
class hkaSkeleton;
class hkaSkeletonMapperData;

class hkaSkeletonMapperData
{
public:
	struct SimpleMapping
	{
		SimpleMapping();

		short m_boneA;
		short m_boneB;
		hkQsTransform m_aFromBTransform;
	};

	struct ChainMapping
	{
		ChainMapping();

		short m_startBoneA;
		short m_endBoneA;
		short m_startBoneB;
		short m_endBoneB;
		hkQsTransform m_startAFromBTransform;
		hkQsTransform m_endAFromBTransform;
	};

	static void* operator new(unsigned int nbytes) { hkThreadMemory& mem = hkThreadMemory::getInstance(); return mem.allocateChunkConstSize(static_cast<int>(nbytes), (HK_MEMORY_CLASS)0x3a); }
	static void operator delete(void* p) { if (p) { hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunkConstSize(p, sizeof(hkaSkeletonMapperData), (HK_MEMORY_CLASS)0x3a); } }

	hkaSkeletonMapperData() { m_skeletonA = 0; m_skeletonB = 0; m_keepUnmappedLocal = true; }

	const hkaSkeleton* m_skeletonA;
	const hkaSkeleton* m_skeletonB;
	hkArray<SimpleMapping> m_simpleMappings;
	hkArray<ChainMapping> m_chainMappings;
	hkArray<short> m_unmappedBones;
	hkBool m_keepUnmappedLocal;
};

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

	static void* operator new(unsigned int nbytes) { hkThreadMemory& mem = hkThreadMemory::getInstance(); hkReferencedObject* b = static_cast<hkReferencedObject*>(mem.allocateChunk(static_cast<int>(nbytes), (HK_MEMORY_CLASS)0x3a)); b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes); return b; }
	static void operator delete(void* p) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunk(p, b->m_memSizeAndFlags, (HK_MEMORY_CLASS)0x3a); }

	hkaSkeletonMapper(const hkaSkeletonMapperData& mapping);
	virtual ~hkaSkeletonMapper();

	void __cdecl mapPose(const hkQsTransform* poseAModelSpace, const hkQsTransform* originalPoseBLocalSpace,
		hkQsTransform* poseBModelSpace, ConstraintSource source) const;
	void __cdecl mapPose(const hkaPose& poseAIn, hkaPose& poseBInOut, ConstraintSource source) const;

	hkaSkeletonMapperData m_mapping;
};

class hkaSkeletonMapperUtils
{
public:
	struct UserChain
	{
		const char* m_start;
		const char* m_end;
	};

	struct UserMapping
	{
		const char* m_boneIn;
		const char* m_boneOut;
	};

	struct Params
	{
		const hkaSkeleton* m_skeletonA;
		const hkaSkeleton* m_skeletonB;
		int (*m_compareNames)(const char*, const char*);
		float m_positionMatchTolerance;
		hkArray<UserChain> m_userChains;
		hkArray<UserMapping> m_userMappingsAtoB;
		hkArray<UserMapping> m_userMappingsBtoA;
		hkBool m_autodetectSimple;
		hkBool m_autodetectChains;

		Params() : m_skeletonA(0), m_skeletonB(0), m_compareNames(0), m_positionMatchTolerance(0.0f), m_autodetectSimple(true), m_autodetectChains(true) {}
	};

	static const hkaSkeletonMapperData::SimpleMapping* findSimpleMapping(short boneA, const hkaSkeletonMapperData& mapperdata);
	static void __cdecl createMapping(const Params& params, hkaSkeletonMapperData& aToB, hkaSkeletonMapperData& bToA);
	static hkResult __cdecl lockTranslationsAutomatically(const hkaSkeletonMapperData& mapping);
};

#endif
