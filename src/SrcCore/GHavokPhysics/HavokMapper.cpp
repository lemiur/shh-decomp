#include "HavokMapper.h"
#include "HavokMapperApi.h"
#include "../../Slayer/Standard/StdString.h"
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"

using namespace physics;
static const float INCHES_PER_METER = 1.0f / METERS_PER_INCH;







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
		pSkeletonA->m_referencePose[i].m_translation(0) *= METERS_PER_INCH;
		pSkeletonA->m_referencePose[i].m_translation(1) *= METERS_PER_INCH;
		pSkeletonA->m_referencePose[i].m_translation(2) *= METERS_PER_INCH;
	}

	hkaSkeletonMapperUtils::createMapping(params, *m_SkelToRag, RagToSkel);
	hkaSkeletonMapperUtils::lockTranslationsAutomatically(*m_SkelToRag);
	hkaSkeletonMapperUtils::lockTranslationsAutomatically(RagToSkel);

	m_pSkeletonMapperSkelToRag = new hkaSkeletonMapper(*m_SkelToRag);
	m_pSkeletonMapperRagToSkel = new hkaSkeletonMapper(RagToSkel);

	for (int i = 0; i < pSkeletonA->m_numBones; ++i)
	{
		pSkeletonA->m_referencePose[i].m_translation(0) *= INCHES_PER_METER;
		pSkeletonA->m_referencePose[i].m_translation(1) *= INCHES_PER_METER;
		pSkeletonA->m_referencePose[i].m_translation(2) *= INCHES_PER_METER;
	}
}

TRagdollMapper::~TRagdollMapper() // FUNCTION: SHH 0x10f91920
{
	if (m_pSkeletonMapperSkelToRag)
		delete m_pSkeletonMapperSkelToRag;

	if (m_pSkeletonMapperRagToSkel)
		delete m_pSkeletonMapperRagToSkel;

	delete m_SkelToRag;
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

// FUNCTION: SHH 0x10f921a0 ??1?$hkArray@USimpleMapping@hkaSkeletonMapperData@@@@QAE@XZ
template hkArray<hkaSkeletonMapperData::SimpleMapping>::~hkArray();
// FUNCTION: SHH 0x10f921c0 ??1?$hkArray@UChainMapping@hkaSkeletonMapperData@@@@QAE@XZ
template hkArray<hkaSkeletonMapperData::ChainMapping>::~hkArray();
// FUNCTION: SHH 0x10f921e0 ??1?$hkArray@UUserChain@hkaSkeletonMapperUtils@@@@QAE@XZ
template hkArray<hkaSkeletonMapperUtils::UserChain>::~hkArray();
// FUNCTION: SHH 0x10f92200 ??1?$hkArray@UUserMapping@hkaSkeletonMapperUtils@@@@QAE@XZ
template hkArray<hkaSkeletonMapperUtils::UserMapping>::~hkArray();
// FUNCTION: SHH 0x10f92220 ?releaseMemory@?$hkArray@USimpleMapping@hkaSkeletonMapperData@@@@IAEXXZ
template void hkArray<hkaSkeletonMapperData::SimpleMapping>::releaseMemory();
// FUNCTION: SHH 0x10f92290 ?releaseMemory@?$hkArray@UChainMapping@hkaSkeletonMapperData@@@@IAEXXZ
template void hkArray<hkaSkeletonMapperData::ChainMapping>::releaseMemory();
// FUNCTION: SHH 0x10f92300 ?releaseMemory@?$hkArray@F@@IAEXXZ
template void hkArray<short>::releaseMemory();
// FUNCTION: SHH 0x10f92370 ?releaseMemory@?$hkArray@UUserChain@hkaSkeletonMapperUtils@@@@IAEXXZ
template void hkArray<hkaSkeletonMapperUtils::UserChain>::releaseMemory();
// FUNCTION: SHH 0x10f923e0 ?releaseMemory@?$hkArray@UUserMapping@hkaSkeletonMapperUtils@@@@IAEXXZ
template void hkArray<hkaSkeletonMapperUtils::UserMapping>::releaseMemory();
// FUNCTION: SHH 0x10f91cb0 ??2hkaSkeletonMapperData@@SAPAXI@Z
// FUNCTION: SHH 0x10f91ce0 ?allocateChunkConstSize@hkThreadMemory@@QAEPAXHW4HK_MEMORY_CLASS@@@Z
// FUNCTION: SHH 0x10f91d80 ??3hkaSkeletonMapperData@@SAXPAX@Z
// FUNCTION: SHH 0x10f91dc0 ??0hkaSkeletonMapperData@@QAE@XZ
// FUNCTION: SHH 0x10f91e90 ??0Params@hkaSkeletonMapperUtils@@QAE@XZ
// FUNCTION: SHH 0x10f91f90 ??3hkaSkeletonMapper@@SAXPAX@Z
// FUNCTION: SHH 0x10f91fe0 ??1hkaSkeletonMapperData@@QAE@XZ
// FUNCTION: SHH 0x10f92060 ??1Params@hkaSkeletonMapperUtils@@QAE@XZ
// FUNCTION: SHH 0x10f920e0 ??_GhkaSkeletonMapperData@@QAEPAXI@Z
