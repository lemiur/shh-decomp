#include "HavokMapper.h"
#include "HavokMapperApi.h"
#include "../../Slayer/Standard/StdString.h"
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"

using namespace physics;






// Compares two bone names without any "ragdoll_" in them, so that a ragdoll bone is paired with the skeleton
// bone it stands for. Returns 0 if the names are the same.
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
TRagdollMapper::TRagdollMapper(hkaSkeleton* pSkeletonA, hkaSkeleton* pSkeletonB) // FUNCTION: SHH 0x10f914e0
{
	hkaSkeletonMapperUtils::Params params;
	params.m_skeletonA = pSkeletonA;
	params.m_skeletonB = pSkeletonB;
	params.m_autodetectSimple = true;
	params.m_autodetectChains = true;
	params.m_compareNames = boneNameStringCompare;

	m_SkelToRag = new hkaSkeletonMapperData;
	hkaSkeletonMapperData RagToSkel;

	for (int i = 0; i < pSkeletonA->m_numBones; ++i)
	{
		pSkeletonA->m_referencePose[i].m_translation(0) *= INCH_TO_METER;
		pSkeletonA->m_referencePose[i].m_translation(1) *= INCH_TO_METER;
		pSkeletonA->m_referencePose[i].m_translation(2) *= INCH_TO_METER;
	}

	hkaSkeletonMapperUtils::createMapping(params, *m_SkelToRag, RagToSkel);
	hkaSkeletonMapperUtils::lockTranslationsAutomatically(*m_SkelToRag);
	hkaSkeletonMapperUtils::lockTranslationsAutomatically(RagToSkel);

	m_pSkeletonMapperSkelToRag = new hkaSkeletonMapper(*m_SkelToRag);
	m_pSkeletonMapperRagToSkel = new hkaSkeletonMapper(RagToSkel);

	for (int i = 0; i < pSkeletonA->m_numBones; ++i)
	{
		pSkeletonA->m_referencePose[i].m_translation(0) *= METER_TO_INCH;
		pSkeletonA->m_referencePose[i].m_translation(1) *= METER_TO_INCH;
		pSkeletonA->m_referencePose[i].m_translation(2) *= METER_TO_INCH;
	}
}
// Deletes both mappers and the mapping data.
TRagdollMapper::~TRagdollMapper() // FUNCTION: SHH 0x10f91920
{
	if (m_pSkeletonMapperSkelToRag)
		delete m_pSkeletonMapperSkelToRag;

	if (m_pSkeletonMapperRagToSkel)
		delete m_pSkeletonMapperRagToSkel;

	delete m_SkelToRag;
}

// Converts a pose of the animated skeleton to the ragdoll's bones.
void TRagdollMapper::MapPoseStoR(const hkaPose* InPose, hkaPose* OutPose) // FUNCTION: SHH 0x10f919d0
{
	m_pSkeletonMapperSkelToRag->mapPose(*InPose, *OutPose, hkaSkeletonMapper::CURRENT_POSE);
}
// Converts a skeleton pose, given as model space transforms, to the ragdoll without applying constraints.
void TRagdollMapper::MapPoseStoR(const hkQsTransform* poseAModel, const hkQsTransform* poseBOriginalLocal, hkQsTransform* poseBModelInOut) // FUNCTION: SHH 0x10f91a00
{
	m_pSkeletonMapperSkelToRag->mapPose(poseAModel, poseBOriginalLocal, poseBModelInOut, hkaSkeletonMapper::NO_CONSTRAINTS);
}
// Converts a pose of the ragdoll to the bones of the animated skeleton.
void TRagdollMapper::MapPoseRtoS(const hkaPose* InPose, hkaPose* OutPose) // FUNCTION: SHH 0x10f91a30
{
	m_pSkeletonMapperRagToSkel->mapPose(*InPose, *OutPose, hkaSkeletonMapper::CURRENT_POSE);
}
// Converts a ragdoll pose, given as model space transforms, to the skeleton without applying constraints.
void TRagdollMapper::MapPoseRtoS(const hkQsTransform* poseAModel, const hkQsTransform* poseBOriginalLocal, hkQsTransform* poseBModelInOut) // FUNCTION: SHH 0x10f91a60
{
	m_pSkeletonMapperRagToSkel->mapPose(poseAModel, poseBOriginalLocal, poseBModelInOut, hkaSkeletonMapper::NO_CONSTRAINTS);
}
// Returns the ragdoll bone that directly matches a skeleton bone, or -1 (unsigned) if there is none.
unsigned int TRagdollMapper::MapSkelBoneToRagdollBone(unsigned int skelbone) // FUNCTION: SHH 0x10f91a90
{
	const hkaSkeletonMapperData::SimpleMapping* mapping = hkaSkeletonMapperUtils::findSimpleMapping(static_cast<short>(skelbone), *m_SkelToRag);
	if (!mapping)
		return -1;
	return mapping->m_boneB;
}

// FUNCTION: SHH 0x10f921a0 ??1?$hkArray@USimpleMapping@hkaSkeletonMapperData@@@@QAE@XZ

// FUNCTION: SHH 0x10f921c0 ??1?$hkArray@UChainMapping@hkaSkeletonMapperData@@@@QAE@XZ

// FUNCTION: SHH 0x10f921e0 ??1?$hkArray@UUserChain@hkaSkeletonMapperUtils@@@@QAE@XZ

// FUNCTION: SHH 0x10f92200 ??1?$hkArray@UUserMapping@hkaSkeletonMapperUtils@@@@QAE@XZ

// FUNCTION: SHH 0x10f92220 ?releaseMemory@?$hkArray@USimpleMapping@hkaSkeletonMapperData@@@@IAEXXZ

// FUNCTION: SHH 0x10f92290 ?releaseMemory@?$hkArray@UChainMapping@hkaSkeletonMapperData@@@@IAEXXZ

// FUNCTION: SHH 0x10f92300 ?releaseMemory@?$hkArray@F@@IAEXXZ

// FUNCTION: SHH 0x10f92370 ?releaseMemory@?$hkArray@UUserChain@hkaSkeletonMapperUtils@@@@IAEXXZ

// FUNCTION: SHH 0x10f923e0 ?releaseMemory@?$hkArray@UUserMapping@hkaSkeletonMapperUtils@@@@IAEXXZ

// FUNCTION: SHH 0x10f91cb0 ??2hkaSkeletonMapperData@@SAPAXI@Z
// FUNCTION: SHH 0x10f91ce0 ?allocateChunkConstSize@hkThreadMemory@@QAEPAXHW4HK_MEMORY_CLASS@@@Z
// FUNCTION: SHH 0x10f91d80 ??3hkaSkeletonMapperData@@SAXPAX@Z
// FUNCTION: SHH 0x10f91dc0 ??0hkaSkeletonMapperData@@QAE@XZ
// FUNCTION: SHH 0x10f91e90 ??0Params@hkaSkeletonMapperUtils@@QAE@XZ
// FUNCTION: SHH 0x10f91f90 ??3hkaSkeletonMapper@@SAXPAX@Z
// FUNCTION: SHH 0x10f91fe0 ??1hkaSkeletonMapperData@@QAE@XZ
// FUNCTION: SHH 0x10f92060 ??1Params@hkaSkeletonMapperUtils@@QAE@XZ
// FUNCTION: SHH 0x10f920e0 ??_GhkaSkeletonMapperData@@QAEPAXI@Z
