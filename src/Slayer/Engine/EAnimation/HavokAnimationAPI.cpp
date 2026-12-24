// include: c:\slayer\pc\slayer\engine\eanimation
#include "RenderAPI.h"
#include "../../Tools/HavokTools/BoneGroupFileNames.h"
#include <BoneGroup.hpp>
#include "HavokAnimationAPI.h"
#include "SceneBoneAnimAPI.h"
#include "StdSequenceOptimizers.hpp"
#include "StdDynArray.hpp"
#include "StdMathMatrix.h"
#include "StdAssert.h"
#include "StdTimer.h"
#include "../../StdGlobal/EGInterface.h"
#include "StdOperatorNew.h"
#include "CineCameraNode.h"
#include "StdFile.h"
inline int* HavokAnimationAPI::THavokSkeletonData::GetParentIndices() const
{
	// The legacy animation API exposes the Havok short array through an int pointer.
	return reinterpret_cast<int*>(m_pHKSkeleton->m_parentIndices);
}
inline int* HavokAnimationAPI::THavokSkeletonInst::GetParentIndices() const
{
	return m_pSkeletonData->GetParentIndices();
}
class hkaAnimationBinding;
#include "StdMathQuat.h"
#include "../../../SrcCore/GHavokPhysics/HavokRigidBodyApi.h"























#include "../../StdGlobal/StdGlobalParams.h"







#include "Geometry/rndModel.h"



























































#include "StdTrivialMemoryPool.h"
#include "StdMem_util.h"




enum { MAX_BONE_COUNT = 512 };






























using HavokAnimationAPI::THavokSkeletonInst;















































































































TArray<float> HavokAnimationAPI::THavokSkeletonInst::s_TempWeights; static hkaDefaultChunkCache* spHavokCache;
static hkQsTransform s_worldPoses[512]; static TMatrix4 MayaToSlayerTM(TVector(-1.0f, 0.0f, 0.0f), TVector(0.0f, 1.0f, 0.0f), TVector(0.0f, 0.0f, 1.0f), TVector(0.0f, 0.0f, 0.0f));
static TArray<void (*)(const TMatrix4&, TVector&)> sExtractEulerFunc;
template <typename T>
inline void hkDeallocateChunk(T* p, int n, HK_MEMORY_CLASS cl)
{
	hkThreadMemory& memory = hkThreadMemory::getInstance();
	memory.deallocateChunk(p, n * static_cast<int>(sizeof(T)), cl);
}
// Returns a bone's transform relative to its parent, recalculating it first if it is out of date.
inline const hkQsTransform& hkaPose::getBoneLocalSpace(int boneIdx) const // FUNCTION: SHH 0x10fca010
{
	if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
	{
		return m_localPose[boneIdx];
	}
	else
	{
		const hkQsTransform& boneMS = m_modelPose[boneIdx];
		const short parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransform& parentMS = getBoneModelSpace(parentIdx);
			hkQsTransform& boneLS = m_localPose[boneIdx];
			boneLS.setMulInverseMul(parentMS, boneMS);


		}
		else
		{
			m_localPose[boneIdx] = boneMS;
		}
		setFlagOff(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}
}
// Fixes the local transforms of all bones below this one, so that they follow when it is moved.
inline void hkaPose::makeAllChildrenLocalSpace(int boneIdx) const // FUNCTION: SHH 0x10fca1a0
{
	const int numBones = m_skeleton->m_numBones;
	setFlagOn(boneIdx, F_BONE_INTERNAL_FLAG1);
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		const short parentIdx = m_skeleton->m_parentIndices[i];
		if (isFlagOn(parentIdx, F_BONE_INTERNAL_FLAG1))
		{
			getBoneLocalSpace(i);
			setFlagOn(i, F_BONE_INTERNAL_FLAG1);
			m_modelInSync = false;
		}
	}
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		if (isFlagOn(i, F_BONE_INTERNAL_FLAG1))
		{
			setFlagOn(i, F_BONE_MODEL_DIRTY);
			setFlagOff(i, F_BONE_INTERNAL_FLAG1);
		}
	}
}
// Sets a bone's transform relative to its parent. All bones below it move along.
inline void hkaPose::setBoneLocalSpace(int boneIdx, const hkQsTransform& transform) { makeAllChildrenLocalSpace(boneIdx); m_localPose[boneIdx] = transform; m_boneFlags[boneIdx] = F_BONE_MODEL_DIRTY; m_modelInSync = false; }
namespace HavokAnimationAPI { bool g_bHackMakeAllTrackWeights1 = false; }

// Blends the playing animations into a local-space pose. Normal ones are averaged by weight, with the reference
// pose filling in for low ones and a first track that moves the head left out; additive ones go on top.
void CustomAnimatedSkeleton::customSampleAndCombineAnimations(hkQsTransform* poseOut, hkaChunkCache* cache) const // FUNCTION: SHH 0x10fbaf70
{
	const unsigned short numBones = static_cast<unsigned short>(getSkeleton()->m_numBones);

	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_ANIMENGINE);
	TTimerManager::PushTimer(__FILE__, __LINE__, "SampleCombineAnim");







	hkLocalArray<hkQsTransform> animPose(512);
	animPose.setSize(512);

	hkLocalArray<float> perBoneWeight(numBones);
	perBoneWeight.setSize(numBones);


	for (unsigned int i = 0; i < numBones; ++i)
	{

		poseOut[i].setZero();
		perBoneWeight[i] = 0.0f;
	}







	int numAnimControls = getNumAnimationControls();

	int numAdditives = 0;








	hkLocalArray<const hkaAnimationControl*> additiveCtrls(numAnimControls);
	additiveCtrls.setSize(numAnimControls);

	for (int ac = 0; ac < numAnimControls; ++ac)
	{
		const hkaAnimationControl* control = getAnimationControl(ac);

		const hkaAnimationBinding* binding = control->getAnimationBinding();
		if (!binding)

			continue;




		const float controlWeight = control->getWeight();
		if (controlWeight < 1.192092896e-07f)

			continue;



		if (binding->m_blendHint == 1)
		{
			additiveCtrls[numAdditives++] = control;
			continue;
		}

		const hkaSkeletalAnimation* animation = binding->m_animation;

		TTimerManager::SetTimer("sampleTracks");




		float sampleTime = control->getLocalTime();

		if (false)
		{


			const float dt = animation->m_duration / static_cast<float>(animation->getNumOriginalFrames() - 1);

			const float timeSlice = animation->m_duration / static_cast<float>(animation->getNumOriginalFrames() - 1);
			const float frameFloat = sampleTime / timeSlice;
			int frame = static_cast<int>(frameFloat);
			float delta = frameFloat - static_cast<float>(frame);
			float t0 = static_cast<float>(frame) * dt;
			float t1 = static_cast<float>(frame + 1) * dt;

			hkLocalArray<hkQsTransform> poseLocal0(animation->m_numberOfTracks);
			poseLocal0.setSizeUnchecked(animation->m_numberOfTracks);
			animation->sampleTracks(t0, poseLocal0.begin(), 0);

			hkLocalArray<hkQsTransform> poseLocal1(animation->m_numberOfTracks);
			poseLocal1.setSizeUnchecked(animation->m_numberOfTracks);
			animation->sampleTracks(t1, poseLocal1.begin(), 0);


			hkArray<hkQsTransform> tmpPoseArray(getSkeleton()->m_referencePose, getSkeleton()->m_numBones, getSkeleton()->m_numBones);

			hkaPose poseLocal(hkaPose::LOCAL_SPACE, getSkeleton(), tmpPoseArray);
			hkaPose pose0(hkaPose::LOCAL_SPACE, getSkeleton(), tmpPoseArray);
			hkaPose pose1(hkaPose::LOCAL_SPACE, getSkeleton(), tmpPoseArray);

			for (int i = 0; i < animation->m_numberOfTracks; ++i)
			{
				short boneIdx = binding->m_animationTrackToBoneIndices[i];

				pose0.setBoneLocalSpace(boneIdx, poseLocal0[i]);
				pose1.setBoneLocalSpace(boneIdx, poseLocal1[i]);
			}


			hkArray<hkQsTransform> poseModified;
			poseModified = poseLocal.getPoseModelSpace();

			for (int i = 0; i < animation->m_numberOfTracks; ++i)
			{
				short boneIdx = binding->m_animationTrackToBoneIndices[i];

				hkQsTransform t0 = pose0.getBoneModelSpace(boneIdx);
				hkQsTransform t1 = pose1.getBoneModelSpace(boneIdx);


				hkQsTransform tInterp;
				tInterp.setInterpolate4(t0, t1, delta);
				poseModified[boneIdx] = tInterp;
			}
			poseLocal.setPoseModelSpace(poseModified);

			for (int q = 0; q < animation->m_numberOfTracks; ++q)
			{
				short boneIdx = binding->m_animationTrackToBoneIndices[q];

				animPose[q] = poseLocal.getBoneLocalSpace(boneIdx);
			}
		}
		else
		{


			animation->sampleTracks(sampleTime, animPose.begin(), cache);



		}






		TTimerManager::SetTimer("CombinePose");




		for (int trackIdx = 0; trackIdx < animation->m_numberOfTracks; ++trackIdx)
		{

			short boneIdx = binding->m_animationTrackToBoneIndices[trackIdx];


			if (boneIdx < 0 || boneIdx >= numBones)

				continue;



			float trackMask = static_cast<float>(control->getTrackWeight(trackIdx)) * (1.0f / 255.0f);




			if (HavokAnimationAPI::g_bHackMakeAllTrackWeights1)

				trackMask = 1.0f;



			float maskedWeight = controlWeight * trackMask;




			const char* name = getSkeleton()->m_bones[boneIdx]->m_name;




			if (trackIdx == 0 && name[5] == 'h' && name[6] == 'e' && name[7] == 'a' && name[8] == 'd')



				maskedWeight = 0.0f;








			const hkQsTransform& animTransform = animPose[trackIdx];








			poseOut[boneIdx].blendAddMul(animTransform, maskedWeight);




			perBoneWeight[boneIdx] += maskedWeight;
		}
	}


	TTimerManager::SetTimer("NormalizePose");


	float poseWeightThreshold = getReferencePoseWeightThreshold();
	if (poseWeightThreshold > 0.0f)
	{
		for (unsigned int i = 0; i < numBones; ++i)
		{
			if (perBoneWeight[i] <= poseWeightThreshold)
			{

				float weight = poseWeightThreshold - perBoneWeight[i];






				poseOut[i].blendAddMul(getSkeleton()->m_referencePose[i], weight);




				perBoneWeight[i] += weight;
			}
		}
	}





	for (unsigned int i = 0; i < numBones; ++i)
	{
		poseOut[i].fastRenormalize(perBoneWeight[i]);
	}


	if (numAdditives > 0)
	{
		TTimerManager::SetTimer("Additive_Anims");

		for (int ac = 0; ac < numAdditives; ++ac)
		{
			const hkaAnimationControl* control = additiveCtrls[ac];
			const hkaAnimationBinding* binding = control->getAnimationBinding();
			const hkaSkeletalAnimation* animation = binding->m_animation;

			TTimerManager::SetTimer("Additive_Sample");

			animation->sampleTracks(control->getLocalTime(), animPose.begin(), cache);

			TTimerManager::SetTimer("Additive_Combine");


			for (int tId = 0; tId < animation->m_numberOfTracks; ++tId)
			{

				short boneIdx = binding->m_animationTrackToBoneIndices[tId];


				if (boneIdx < 0 || boneIdx >= numBones)

					continue;



				const float trackMask = static_cast<float>(control->getTrackWeight(tId)) * (1.0f / 255.0f);


				float maskedWeight = control->getWeight() * trackMask;




				if (!animPose[tId].getRotation().isOk())
				{
					hkQuaternion q = animPose[tId].getRotation();

					q.normalize();
					animPose[tId].setRotation(q.m_vec);
				}

				hkQsTransform additiveResult;
				additiveResult.setMul(animPose[tId], poseOut[boneIdx]);

				poseOut[boneIdx].setInterpolate4(poseOut[boneIdx], additiveResult, maskedWeight);
			}
		}
	}


	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_ANIMENGINE);
}


class hkTypeInfoRegistry; namespace hkNativePackfileUtils { int getRequiredBufferSize(const void* packfileData, int dataSize); void* load(const void* packfileData, int dataSize, void* outBuffer, int outBufferSize, const hkTypeInfoRegistry* userRegistry = 0); void unload(void* outBuffer, int outBufferSize); } 
void* TAnimationAPI::CreateNativeSkeletonData(TArchive& archive, int archiveLength, const TFileName& file) // FUNCTION: SHH 0x10fbc230
{
	Mem_PushCategory("Skeleton Data", MEMORYGROUP_CHARACTER_ART);


	int AnimationDataSize = archiveLength;
	char* pAnimationData = new char[AnimationDataSize];


	archive.Serialize(pAnimationData, AnimationDataSize);



	int ContainerBufferSize = hkNativePackfileUtils::getRequiredBufferSize(pAnimationData, AnimationDataSize);
	char* pContainerBuffer = new char[ContainerBufferSize];

	hkaAnimationContainer* pHKAnimContainer = static_cast<hkaAnimationContainer*>(hkNativePackfileUtils::load(pAnimationData, AnimationDataSize, pContainerBuffer, ContainerBufferSize));

	delete[] pAnimationData;

	if (!pHKAnimContainer || pHKAnimContainer->m_numSkeletons <= 0)
	{
		Error(TErrorString("ERROR => failed to load hkaSkeleton node!"));
		Mem_PopCategory("Skeleton Data");
		return NULL;
	}

	HavokAnimationAPI::THavokSkeletonData* skelData = new HavokAnimationAPI::THavokSkeletonData(file.GetFile(REMOVE_EXT), pHKAnimContainer->m_skeletons[0], pContainerBuffer, ContainerBufferSize);
	ASSERT(skelData != NULL);

	Mem_PopCategory("Skeleton Data");

	return skelData;
}

// Loads a skeleton from a generic Havok file and upgrades it to the current version. NULL on failure.
void* TAnimationAPI::CreateNonNativeSkeletonData(TArchive& archive, int archiveLength, const TFileName& file) // FUNCTION: SHH 0x10fbc460
{
	Mem_PushCategory("Skeleton Data", MEMORYGROUP_CHARACTER_ART);


	char* pSkeletonData = new char[archiveLength];


	archive.Serialize(pSkeletonData, archiveLength);

	hkBinaryPackfileReader reader;
	reader.loadEntireFileInplace(pSkeletonData, archiveLength);

	if (hkVersionUtil::updateToCurrentVersion(reader, hkVersionRegistry::getInstance()) != HK_SUCCESS)
	{
		Abort(TErrorString("Couldn't update version of Havok skeleton %s.", archive.GetName()));
		return NULL;
	}

	hkPackfileData* pPackfileData = reader.getPackfileData();
	pPackfileData->addReference();

	hkRootLevelContainer* container = static_cast<hkRootLevelContainer*>(reader.getContents(hkRootLevelContainerClass.getName()));
	if (!container)
	{
		Abort(TErrorString("Skeleton file %s doesn't contain any valid Havok data in it!", archive.GetName()));
		return NULL;
	}

	hkaAnimationContainer* ac = static_cast<hkaAnimationContainer*>(container->findObjectByType(hkaAnimationContainerClass.getName()));
	if (!ac)
		ac = static_cast<hkaAnimationContainer*>(container->findObjectByName("Animation Container"));
	if (!ac || ac->m_numSkeletons <= 0)
	{
		Error(TErrorString("ERROR => failed to load hkaSkeleton node!"));
		Mem_PopCategory("Skeleton Data");
		return NULL;
	}


	HavokAnimationAPI::THavokSkeletonData* skelData = new HavokAnimationAPI::THavokSkeletonData(file.GetFile(REMOVE_EXT), ac->m_skeletons[0], NULL, 0);
	ASSERT(skelData != NULL);

	skelData->m_pPackfileData = pPackfileData;
	skelData->m_pSkeletonData = pSkeletonData;

	Mem_PopCategory("Skeleton Data");

	return skelData;
}

// Loads a skeleton by file name and creates an instance that is animated by pState. NULL on failure.
void* TAnimationAPI::CreateSkeletonInstance(const TFileName& filename, TAnimationAPI::TSkeletonState* pState) // FUNCTION: SHH 0x10fbc8a0
{
	TFileName fileName(filename, LOWERCASE);
	TResource<HavokAnimationAPI::THavokSkeletonData> skelData;
	IStandard->base.pIF->Res()->GetResource(skelData, fileName, RESOURCETYPE_SKELETON_MODEL);
	IStandard->base.pIF->Res()->Lock(skelData);


	if (!skelData.IsPtrValid())
	{
		Error(TErrorString("ERROR => failed to create a THavokSkeletonInst node from %s!", filename.GetFile(REMOVE_EXT)));
		return NULL;
	}
	skelData->RegisterSkeletonWithBoneGroupManager(filename.GetFile(REMOVE_EXT));

	HavokAnimationAPI::THavokSkeletonInst* myInst = new HavokAnimationAPI::THavokSkeletonInst(skelData);
	ASSERT(pState);
	myInst->m_pSkeletonState = pState;

	return myInst;
}
// Creates an instance of a loaded skeleton. The file name is only used to find its bone groups.
void* TAnimationAPI::CreateSkeletonInstance(TResource<HavokAnimationAPI::THavokSkeletonData>& skelData, TAnimationAPI::TSkeletonState* pState, TFileName filename) // FUNCTION: SHH 0x10fbcaa0
{
	if (!skelData.IsPtrValid())
	{
		Error(TErrorString("ERROR => failed to create a THavokSkeletonInst node from Skeleton Data!"));
		return NULL;
	}

	if (filename.GetFileLen() == 0)
	{
		Error(TErrorString("ERROR => failed to Register Skeleton with Bone Group Manager"));
	}
	else
	{
		skelData->RegisterSkeletonWithBoneGroupManager(filename.GetFile(REMOVE_EXT));
	}

	HavokAnimationAPI::THavokSkeletonInst* myInst = new HavokAnimationAPI::THavokSkeletonInst(skelData);
	ASSERT(pState);
	myInst->m_pSkeletonState = pState;

	return myInst;
}


// Deletes a skeleton instance made by CreateSkeletonInstance(). NULL is allowed.
void TAnimationAPI::ReleaseSkeletonInstance(void* hAnim) // FUNCTION: SHH 0x10fbcc60
{
	if (hAnim)
	{
		THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
		delete hInst;
		// The original clears its local copy of the handle.
		hAnim = 0;
	}
}
// Returns the name of the skeleton, which is its file name without the extension.
TString TAnimationAPI::Skel_GetSkelName(void* hAnim) // FUNCTION: SHH 0x10fbccc0 // Verify the const resource lookup and the return object's construction.
{
	const THavokSkeletonInst* instance = static_cast<const THavokSkeletonInst*>(hAnim);
	return instance->GetModelName();
}
// Returns the name of the bone at this index as an id string.
TIDString TAnimationAPI::Skel_GetBoneName(void* hAnim, int boneIndex) // FUNCTION: SHH 0x10fbcd00
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	return TIDString(hInst->GetBoneName(boneIndex));
}

// Finds a bone by name, ignoring case. Returns -1 if the skeleton has no such bone.
int TAnimationAPI::Skel_GetBoneIndex(void* hAnim, const char* name) // FUNCTION: SHH 0x10fbcd40 // Open. The skeleton and resource calls agree. Retail reserves an additional temporary in the wrapper.
{
	THavokSkeletonInst* instance = static_cast<THavokSkeletonInst*>(hAnim);
	return instance->GetBoneIndex(name);
}

// Finds a bone by its id string. Returns -1 if the skeleton has no such bone.
int TAnimationAPI::Skel_GetBoneIndex(void* hAnim, const TIDString& name) // FUNCTION: SHH 0x10fbcd70 // Open. The skeleton and resource calls agree. Retail reserves an additional temporary in the wrapper.
{
	THavokSkeletonInst* instance = static_cast<THavokSkeletonInst*>(hAnim);
	return instance->GetBoneIndex(name);
}

// Returns the number of bones in the skeleton.
int TAnimationAPI::Skel_GetBoneCount(void* hAnim) // FUNCTION: SHH 0x10fbcda0 // Open. The const resource lookup and bone-count field agree. The inline temporaries occupy different stack slots.
{
	const THavokSkeletonInst* instance = static_cast<const THavokSkeletonInst*>(hAnim);
	return instance->GetNumBones();
}

// Returns the index of a bone's parent, or -1 for a root bone.
int TAnimationAPI::Skel_GetBoneParent(void* hAnim, int boneIndex) // FUNCTION: SHH 0x10fbcdd0
{
	THavokSkeletonInst* instance = static_cast<THavokSkeletonInst*>(hAnim);
	return instance->GetBoneParentIndex(boneIndex);
}
// Returns the parent index of every bone. The data are really shorts, despite the int pointer.
int* TAnimationAPI::Skel_GetParentIndices(void* hAnim) // FUNCTION: SHH 0x10fbcdf0
{
	const THavokSkeletonInst* hInst = static_cast<const THavokSkeletonInst*>(hAnim);
	return hInst->GetParentIndices();
}

namespace TAnimationAPI
{
// Creates a mask with one weight (0 to 1) for an animation on the named bones. Others keep full weight.
void* Skel_DefineBoneGroup(void* hAnim, const TArray<TIDString>& boneNames, float weight) // FUNCTION: SHH 0x10fbce20
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	return hInst->CreateTrackMask(boneNames, weight);
}

// Creates a mask with a weight from 0 to 1 for each named bone; others keep full weight. It only works if the
// names follow the skeleton's order from bone 0 on. The last parameter is ignored.
void* Skel_DefineBoneGroup(void* hAnim, const TArray<TIDString>& boneNames, const TArray<float>& weights, float) // FUNCTION: SHH 0x10fbce70
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	return hInst->CreateTrackMask(boneNames, weights);
}
// Creates an animation mask from bone indices and as many weights. The indices must be 0, 1, 2 and so on.
void* Skel_DefineBoneGroup(void* hAnim, const TArray<int>& boneIndices, const TArray<float>& boneWeights) // FUNCTION: SHH 0x10fbcec0
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);


	ASSERT(hInst != NULL);

	int boneCount = boneIndices.Length();
	ASSERT(boneCount == boneWeights.Length());
	return hInst->CreateTrackMask(boneCount, boneIndices.Begin(), boneWeights.Begin());
}
}

// Creates an animation mask with one entry per skeleton bone. Free it with ReleaseBoneGroup().
void* TAnimationAPI::Skel_DefineBoneGroup(void* hAnim, const int* boneIndices, const float* weights) // FUNCTION: SHH 0x10fbcf70 // Verify the retail assertion and track-mask call.
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);

	ASSERT(hInst != NULL);
	return hInst->CreateTrackMask(boneIndices, weights);
}


// Replaces all weights of an animation mask. The weights must be in the order of the mask's entries, which are
// sorted by bone index.
void TAnimationAPI::Skel_UpdateBoneGroup(void* hAnim, void* hBoneGroup, const float* weights) // FUNCTION: SHH 0x10fbcfc0 // Verify the retail assertion and track-mask call.
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);

	ASSERT(hInst != NULL);
	hInst->UpdateTrackMask(hBoneGroup, weights);
}





// Multiplies the weights of the listed bones by a factor. The bone index is used directly as the position in
// the mask, so this only suits masks whose entries start at bone 0 and have no gaps.
void TAnimationAPI::Skel_UpdateBoneGroup(void* hAnim, void* hBoneGroup, int boneCount, const int* boneIndices, float weight) // FUNCTION: SHH 0x10fbd010
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);

	ASSERT(hInst != NULL);
	hInst->UpdateTrackMask(hBoneGroup, boneCount, boneIndices, weight);
}

// Links the skeleton to a skinned mesh's bones and blend shapes, once only unless the override is set.
void TAnimationAPI::Skel_MapBones(void* instance, TResource<TRndModel>& meshModel, bool bOverrideShortcutExit) // FUNCTION: SHH 0x10fbd070
{
	ASSERTMSG(meshModel->IsSkinned(), TString("You are attepting to map bones on model %s, but this model isn't skinned!", meshModel->GetName()));

	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(instance);
	ASSERT(hInst != NULL);

	if (hInst->IsSkeletonMapped() && !meshModel.CanBeStreamed() && !bOverrideShortcutExit)
		return;

	TRndBoneData* pData = meshModel->GetBoneData();

	int numNames = pData->m_numBones;
	ASSERT(numNames <= MAX_BONE_COUNT);
	const char* names[MAX_BONE_COUNT];
	for (int i = 0; i < numNames; ++i)
	{
		names[i] = pData->m_pBoneNames[i];
	}
	TRndBlendShapeData* blendShapeData = meshModel->GetBlendShapeData();
	if (blendShapeData)
		hInst->MapHavokBones(numNames, names, blendShapeData->m_numBlendShapes, const_cast<const char**>(blendShapeData->m_pBlendShapeNames), meshModel->GetName(), bOverrideShortcutExit);
	else
		hInst->MapHavokBones(numNames, names, 0, NULL, meshModel->GetName(), bOverrideShortcutExit);





	if (meshModel->GetNumPSDEntries() > 0)
		hInst->MapPSDDriverBones(pData, meshModel);


}


// Deletes an animation mask made by Skel_DefineBoneGroup(). NULL is allowed.
void TAnimationAPI::ReleaseBoneGroup(void* hBoneGroup) // FUNCTION: SHH 0x10fbd420
{
	if (hBoneGroup)
	{
		HavokAnimationAPI::THavokTrackMask* pTrackMask = static_cast<HavokAnimationAPI::THavokTrackMask*>(hBoneGroup);
		delete pTrackMask;
	}
	// The original clears its local copy of the handle.
	hBoneGroup = 0;
}






// Loads an animation from the archive and counts its memory as cinematic or script animation data. The last two
// parameters are ignored.
HavokAnimationAPI::THavokAnimData* TAnimationAPI::GetAnimation(TArchive& archive, int bytes, int, int) // FUNCTION: SHH 0x10fbd480
{
	if (Mem_GetCategory() == MEMORYGROUP_CINEMATIC)
		Mem_PushCategory("Animation Data (Slayer Cinematic)", MEMORYGROUP_CINEMATIC);
	else
		Mem_PushCategory("Animation Data (Slayer)", MEMORYGROUP_SCRIPT_ANIMATION);

	HavokAnimationAPI::THavokAnimData* pAnim = new HavokAnimationAPI::THavokAnimData(archive, bytes);

	if (Mem_GetCategory() == MEMORYGROUP_CINEMATIC)
		Mem_PopCategory("Animation Data (Slayer Cinematic)");
	else
		Mem_PopCategory("Animation Data (Slayer)");
	return pAnim;
}















// Deletes an animation. The memory category is switched as in GetAnimation(), so that the bookkeeping matches.
// NULL is allowed.
void TAnimationAPI::ReleaseAnimation(HavokAnimationAPI::THavokAnimData* pAnim) // FUNCTION: SHH 0x10fbd560
{
	if (Mem_GetCategory() == MEMORYGROUP_CINEMATIC)
		Mem_PushCategory("Animation Data (Slayer Cinematic)", MEMORYGROUP_CINEMATIC);
	else
		Mem_PushCategory("Animation Data (Slayer)", MEMORYGROUP_SCRIPT_ANIMATION);

	if (pAnim)
		delete pAnim;
	// The original clears its local copy of the pointer.
	pAnim = 0;

	if (Mem_GetCategory() == MEMORYGROUP_CINEMATIC)
		Mem_PopCategory("Animation Data (Slayer Cinematic)");
	else
		Mem_PopCategory("Animation Data (Slayer)");
}














namespace TAnimationAPI
{
const char* Anim_GetName(TResource<HavokAnimationAPI::THavokAnimData> animHandle) // FUNCTION: SHH 0x10fbd610 // Verify the asserted handle and inline animation name.
{
	ASSERT(animHandle.IsPtrValid());
	return animHandle->GetAnimationName();
}
// Returns the length of the animation in seconds.
float Anim_GetLength(TResource<HavokAnimationAPI::THavokAnimData> animHandle) // FUNCTION: SHH 0x10fbd680 // Verify the asserted handle and length call.
{
	ASSERT(animHandle.IsPtrValid());
	return animHandle->GetAnimationLength();
}
// Returns the number of tracks in the main animation. Each track animates one bone.
int Anim_GetNumTracks(TResource<HavokAnimationAPI::THavokAnimData> animHandle) // FUNCTION: SHH 0x10fbd6f0 // Verify the asserted handle and track-count call.
{
	ASSERT(animHandle.IsPtrValid());
	return animHandle->GetAnimationTrackCount();
}
// Returns the number of animations in the file. In a camera animation, each one is a camera path.
int Anim_GetNumCameraPaths(TResource<HavokAnimationAPI::THavokAnimData> animHandle) // FUNCTION: SHH 0x10fbd760
{
	ASSERT(animHandle.IsPtrValid());
	return animHandle->GetNumAnimations();
}
// Returns the name of the bone that a track animates. The next call overwrites the returned text.
const char* Anim_GetTrackName(TResource<HavokAnimationAPI::THavokAnimData> animHandle, int trackIndex) // FUNCTION: SHH 0x10fbd7e0 // Verify the asserted handle and bone-name call.
{
	ASSERT(animHandle.IsPtrValid());
	return animHandle->GetBoneName(trackIndex);
}
}
bool TAnimationAPI::Anim_HasAHOData(TResource<HavokAnimationAPI::THavokAnimData> animHandle) // FUNCTION: SHH 0x10fbd850 // Open. The handle assertion and lookup calls agree. The result of the inline AHO data test still uses different temporaries.
{
	ASSERT(animHandle.IsPtrValid());
	return animHandle->HasAHOData();
}
namespace TAnimationAPI {
void Anim_GetAHOTransformTM(TResource<HavokAnimationAPI::THavokAnimData> animHandle, TMatrix4& transform) // FUNCTION: SHH 0x10fbd8d0 // Verify the asserted handle and transform call.
{
	ASSERT(animHandle.IsPtrValid());
	animHandle->GetAHOTransformTM(transform);
}
}
// Returns true if the file contains a separate animation for the face.
bool TAnimationAPI::Anim_HasFacialAnimData(TResource<HavokAnimationAPI::THavokAnimData> animHandle) // FUNCTION: SHH 0x10fbd940 // Open. The handle assertion and lookup calls agree. The result of the inline facial-data test still uses different temporaries.
{
	ASSERT(animHandle.IsPtrValid());
	return animHandle->HasFacialAnimData();
}
// Returns the name from the "hkCharacter_<name>" note at time 0, or an empty string if there is none.
TString TAnimationAPI::Anim_GetDefaultCharacter(TResource<HavokAnimationAPI::THavokAnimData> handle) // FUNCTION: SHH 0x10fbd9c0
{
	ASSERT(handle.IsPtrValid());
	const hkaSkeletalAnimation* pAnim = handle->GetHKAnimation(0);
	const char* pName = NULL;
	if (pAnim->m_numberOfTracks > 0)
	{
		hkaAnnotationTrack* pTrack = pAnim->m_annotationTracks[0];
		for (int i = 0; i < pTrack->m_numAnnotations; ++i)
		{
			if (pTrack->m_annotations[i].m_time == 0.0)
			{
				if (StrNCmp(pTrack->m_annotations[i].m_text, "hkCharacter_", 12) == 0)
				{
					pName = pTrack->m_annotations[i].m_text + 12;
					break;
				}
			}
		}
	}
	return TString(pName);
}





// Creates the animation state of a skeleton instance. If an animation is given, it starts at time 0 with this
// weight and bone mask. Returns NULL without an instance.
TAnimationAPI::TSkeletonState* TAnimationAPI::CreateSkeletonState(void* inst, TResource<HavokAnimationAPI::THavokAnimData> anim, float weight, void* group) // FUNCTION: SHH 0x10fbdb00
{
	if (!inst)
		return NULL;

	TSkeletonState* state = new TSkeletonState;
	ASSERT(state != NULL);
	state->SetInstanceData(inst);


	if (anim != NULL)
	{
		TAnimationRep animRep(anim, group, 0.0f, weight);
		state->AddRep(animRep);
	}

	return state;
}


// Blends the state's animations into the skeleton's current pose and marks the state as clean. The bone
// matrices are updated separately.
void TAnimationAPI::Skel_Update(TSkeletonState& state) // FUNCTION: SHH 0x10fbdc50
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(state.GetInstanceData());
	ASSERT(hInst);
	hInst->Update(state);
	state.SetClean();
}
















// Puts the eye bones back at their reference positions after the animations have been blended.
void TAnimationAPI::Skel_PostAnimUpdate(TSkeletonState& state) // FUNCTION: SHH 0x10fbdcb0
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(state.GetInstanceData());
	ASSERT(hInst);
	hInst->PostAnimUpdate(state);
}

// Stores where the skeleton stands in the world. The bone matrices are not updated yet.
void TAnimationAPI::Skel_SetModelToWorldMatrix(void* hAnim, const TMatrix4& transform) // FUNCTION: SHH 0x10fbdd00
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->SetModelToWorldTM(transform);
}
// Returns the skeleton's position and orientation in the world, as last set.
void TAnimationAPI::Skel_GetModelToWorldMatrix(void* hAnim, TMatrix4& transform) // FUNCTION: SHH 0x10fbdd60
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	transform = hInst->GetModelToWorldTM();
}
// Moves the skeleton to a new place in the world and recalculates the world matrix of every bone.
void TAnimationAPI::Skel_UpdateWorldMatrices(void* hAnim, const TMatrix4& transform) // FUNCTION: SHH 0x10fbddc0
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->SetModelToWorldTM(transform);
	hInst->UpdateWorldMatrices();
}
// Returns the world matrices, one per bone, as of the last update.
const TMatrix4* TAnimationAPI::Skel_GetWorldMatrices(void* hAnim) // FUNCTION: SHH 0x10fbde20
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	ASSERT(hInst->GetGameplayMatrices());
	return hInst->GetGameplayMatrices();
}

// Moves the skeleton in the world and fills in the skinning matrices for the renderer.
void TAnimationAPI::Skel_UpdateMatrixArray(void* hAnim, const TMatrix4& transform, TMatrix4* renderTransforms) // FUNCTION: SHH 0x10fbdeb0
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->SetModelToWorldTM(transform);
	hInst->UpdateRenderMatrices(renderTransforms);
}


// Overrides the world matrix of one bone, together with its skinning matrix if the mesh uses that bone.
void TAnimationAPI::Skel_SetBoneRenderTransform(void* hAnim, int boneIndex, const TMatrix4& transform, TMatrix4* renderTransforms) // FUNCTION: SHH 0x10fbdf10
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->SetBoneRenderMatrix(boneIndex, transform, renderTransforms);
}
// Finds the skeleton bone that drives a bone of the render mesh. Returns -1 if there is none.
int TAnimationAPI::Skel_GetBoneIndexFromRenderIndex(void* inst, int renderMatrixIndex) // FUNCTION: SHH 0x10fbdf70
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(inst);
	ASSERT(hInst != NULL);
	HavokAnimationAPI::THavokSkeletonData* data = hInst->GetSkeletonData().GetPtr();
	for (int i = 0; i < data->GetNumBones(); i++)
	{
		if (data->GetMappedId(i) == renderMatrixIndex)
			return i;
	}
	return -1;
}
// Returns a bone's current transform relative to its parent.
void TAnimationAPI::Skel_GetBoneTransformInLocalSpace(void* hAnim, int boneIndex, TMatrix4& transform) // FUNCTION: SHH 0x10fbe050
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->GetBoneLocalTM(boneIndex, transform);
}
// Returns a bone's current transform relative to the skeleton's origin.
void TAnimationAPI::Skel_GetBoneTransformInModelSpace(void* hAnim, int boneIndex, TMatrix4& transform) // FUNCTION: SHH 0x10fbe0a0
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->GetBoneModelTM(boneIndex, transform);
}
// Returns a bone's world matrix as of the last update.
void TAnimationAPI::Skel_GetBoneTransformInWorldSpace(void* hAnim, int boneIndex, TMatrix4& transform) // FUNCTION: SHH 0x10fbe0f0
{
	transform = Skel_GetWorldMatrices(hAnim)[boneIndex];
}
// Drops the current animation result and puts every bone in the reference pose.
void TAnimationAPI::Skel_SetToRefPose(void* hAnim) // FUNCTION: SHH 0x10fbe120
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst);
	hInst->GetCurrentPose()->setToReferencePose();
}
// Sets a bone's position and rotation relative to its parent. The scale is reset to 1.
void TAnimationAPI::Skel_SetBoneTransformInLocalSpace(void* inst, int index, const TMatrix4& tm) // FUNCTION: SHH 0x10fbe170
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(inst);
	ASSERT(hInst);
	hkQsTransform transform = hInst->GetCurrentPose()->getBoneLocalSpace(index);
	transform.m_translation.set(tm.rl.x, tm.rl.y, tm.rl.z);
	TQuat rot(tm);
	transform.m_rotation.m_vec.set(rot.x, rot.y, rot.z, -rot.w);
	transform.m_scale.set(1.0f, 1.0f, 1.0f);
	hInst->GetCurrentPose()->setBoneLocalSpace(index, transform);
}
// Same in model space. With propagate, the bones below it move along; otherwise they stay in place.
void TAnimationAPI::Skel_SetBoneTransformInModelSpace(void* inst, int index, const TMatrix4& tm, bool propagate) // FUNCTION: SHH 0x10fbe340
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(inst);
	ASSERT(hInst);
	hkQsTransform transform = hInst->GetCurrentPose()->getBoneModelSpace(index);
	transform.m_translation.set(tm.rl.x, tm.rl.y, tm.rl.z);
	TQuat rot(tm);
	transform.m_rotation.m_vec.set(rot.x, rot.y, rot.z, -rot.w);
	transform.m_scale.set(1.0f, 1.0f, 1.0f);
	hInst->GetCurrentPose()->setBoneModelSpace(index, transform, propagate ? hkaPose::PROPAGATE : hkaPose::DONT_PROPAGATE);
}
// Copies a bone's transform, relative to its parent, from one skeleton to another.
void TAnimationAPI::Skel_CopyBoneLocalSpaceTransform(void* srcSkel, int srcIndex, void* dstSkel, int dstIndex) // FUNCTION: SHH 0x10fbe510
{
	THavokSkeletonInst* srcInst = static_cast<THavokSkeletonInst*>(srcSkel);
	THavokSkeletonInst* dstInst = static_cast<THavokSkeletonInst*>(dstSkel);
	ASSERT(srcInst && dstInst);
	const hkQsTransform& tm = srcInst->GetCurrentPose()->getBoneLocalSpace(srcIndex);
	dstInst->GetCurrentPose()->setBoneLocalSpace(dstIndex, tm);
}
// Copies a bone's model-space transform to another skeleton. The bones below it stay where they are.
void TAnimationAPI::Skel_CopyBoneModelSpaceTransform(void* hAnimSrc, int boneIndexSrc, void* hAnimDst, int boneIndexDst) // FUNCTION: SHH 0x10fbe5c0
{
	THavokSkeletonInst* srcInst = static_cast<THavokSkeletonInst*>(hAnimSrc);
	THavokSkeletonInst* dstInst = static_cast<THavokSkeletonInst*>(hAnimDst);
	ASSERT(srcInst && dstInst);
	hkQsTransform srcTM = srcInst->GetCurrentPose()->getBoneModelSpace(boneIndexSrc);
	dstInst->GetCurrentPose()->setBoneModelSpace(boneIndexDst, srcTM, hkaPose::DONT_PROPAGATE);
}
// Sets a bone's position, rotation and scale relative to its parent.
void TAnimationAPI::Skel_SetBoneTRSInLocalSpace(void* hAnim, int boneIndex, const TVector& translation, const TQuat& rotation, const TVector& scale) // FUNCTION: SHH 0x10fbe690
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->SetBoneTRSLocalSpace(boneIndex, translation, rotation, scale);
}
// Sets a bone's position, rotation and scale in model space. The bones below it move along.
void TAnimationAPI::Skel_SetBoneTRSInModelSpace(void* hAnim, int boneIndex, const TVector& translation, const TQuat& rotation, const TVector& scale) // FUNCTION: SHH 0x10fbe6f0
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->SetBoneTRSModelSpace(boneIndex, translation, rotation, scale);
}

// Returns a bone's scale in the reference pose.
void TAnimationAPI::Skel_GetBoneRefPoseS(void* hAnim, int boneIndex, TVector& transform) // FUNCTION: SHH 0x10fbe750 // The compiled body has a different extent from retail.
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->GetBoneRefPoseS(boneIndex, transform);
}
// Returns a bone's rotation in the reference pose, relative to its parent.
void TAnimationAPI::Skel_GetBoneRefPoseR(void* hAnim, int boneIndex, TQuat& transform) // FUNCTION: SHH 0x10fbe7b0 // The compiled body has a different extent from retail.
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->GetBoneRefPoseR(boneIndex, transform);
}
// Returns a bone's position in the reference pose, relative to its parent.
void TAnimationAPI::Skel_GetBoneRefPoseT(void* hAnim, int boneIndex, TVector& transform) // FUNCTION: SHH 0x10fbe810 // The compiled body has a different extent from retail.
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->GetBoneRefPoseT(boneIndex, transform);
}
// Returns a bone's reference pose transform as a matrix, relative to its parent.
void TAnimationAPI::Skel_GetBoneRefPoseM(void* hAnim, int boneIndex, TMatrix4& transform) // FUNCTION: SHH 0x10fbe870 // The compiled body has a different extent from retail.
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->GetBoneRefPoseM(boneIndex, transform);
}
// Stops the game if an animation does not have exactly one track per bone, in the skeleton's order.
void TAnimationAPI::Skel_VerifyAnimSet(void* instance, TResource<HavokAnimationAPI::THavokAnimData>* dAnimation, int nAnimation) // FUNCTION: SHH 0x10fbe8d0
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(instance);
	TString errorString;
	for (int i = 0; i < nAnimation; ++i)
	{
		if (!dAnimation[i].IsPtrValid())
			continue;
		TResource<HavokAnimationAPI::THavokAnimData> pData = dAnimation[i];
		if (hInst->GetNumBones() != pData->GetHKAnimationBinding(0)->m_numAnimationTrackToBoneIndices)
		{
			errorString.Append(TString("  %d bones: %s\n", pData->GetHKAnimationBinding(0)->m_numAnimationTrackToBoneIndices, pData->GetAnimationName()));
		}
		else
		{
			for (int j = 0; j < pData->GetHKAnimationBinding(0)->m_numAnimationTrackToBoneIndices; ++j)
			{
				if (pData->GetHKAnimationBinding(0)->m_animationTrackToBoneIndices[j] != j)
				{
					errorString.Append(TString("  <out-of-order>: %s\n", pData->GetAnimationName()));
					break;
				}
			}
		}
	}
	if (errorString.Length())
	{
		Abort(TErrorString("Skeleton model %s (%d bones) is being bound to mismatched animations!\n%s", hInst->GetModelName().GetBufPtr(), hInst->GetNumBones(), errorString.GetBufPtr()));
	}
}


// Returns the current weights, from 0 to 1, of the face mesh's blend shapes. They are read from the special
// facial bones that the animation moves.
void TAnimationAPI::Skel_GetFacialBlendWeights(void* hAnim, int numWeights, float* weights) // FUNCTION: SHH 0x10fbec50
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->GetFacialBlendWeights(numWeights, weights);
}

// Stores the current values of the driver bones in psdData. They control the pose space deformation of the
// mesh.
void TAnimationAPI::Skel_GetPSDDriverBoneEulerAngles(void* hAnim, const TRndBoneData* bones, TRndPSDData* psdData) // FUNCTION: SHH 0x10fbeca0
{
	THavokSkeletonInst* hInst = static_cast<THavokSkeletonInst*>(hAnim);
	ASSERT(hInst != NULL);
	hInst->GetPSDDriverBoneEulerAngles(bones, psdData);
}

// Returns how far the animation has moved the character by the given time (its extracted motion). The outputs
// are left unchanged if the animation has none.
void TAnimationAPI::Skel_GetOriginTRForAnimInModelSpace(TResource<HavokAnimationAPI::THavokAnimData> animHandle, float time, TVector& trans, TQuat& rot) // FUNCTION: SHH 0x10fbecf0
{
	const hkaSkeletalAnimation* pAnim = animHandle->GetHKAnimation(0);
	if (pAnim->hasExtractedMotion())
	{
		hkQsTransform motionOut;
		pAnim->getExtractedMotionReferenceFrame(time, motionOut);
		hkVector4 t(motionOut.m_translation);
		hkVector4 q(motionOut.getRotation().m_vec);
		trans.Set(t(0), t(1), t(2));
		rot.Set(q(0), q(1), q(2), -q(3));
	}
}

// Descriptive name for the file-local Havok matrix conversion.
static void HavokMatrixToSlayer(const float* matrix, TMatrix4& transform) // FUNCTION: SHH 0x10fbf240 static HavokMatrixToSlayer
{
	transform.rx.Set(matrix[0], matrix[1], matrix[2]);
	transform.ry.Set(matrix[4], matrix[5], matrix[6]);
	transform.rz.Set(matrix[8], matrix[9], matrix[10]);
	transform.rl.Set(matrix[12], matrix[13], matrix[14]);
}
// Converts a Havok transform to a rotation and a position. The two engines use opposite signs for w.
static void HavokQsTransformToSlayerTR(TQuat& rot, TVector& trans, const hkQsTransform& qst) // FUNCTION: SHH 0x10fc47e0 static HavokQsTransformToSlayerTR
{
	hkVector4 t(qst.m_translation);
	hkVector4 q(qst.m_rotation.m_vec);
	rot.Set(q(0), q(1), q(2), -q(3));
	trans.Set(t(0), t(1), t(2));
}
// Returns the animation's extracted motion at a time, optionally combined with the origin bone (track 0).
void TAnimationAPI::Skel_GetOriginTransformForAnimInModelSpace(TResource<HavokAnimationAPI::THavokAnimData> animHandle, float time, TMatrix4& transform, bool bIncludeOriginBone) // FUNCTION: SHH 0x10fbef10
{
	const hkaSkeletalAnimation* pAnim = animHandle->GetHKAnimation(0);
	if (pAnim->hasExtractedMotion())
	{
		hkQsTransform motionOut;
		pAnim->getExtractedMotionReferenceFrame(time, motionOut);
		float matrix[16];
		motionOut.get4x4ColumnMajor(matrix);
		HavokMatrixToSlayer(matrix, transform);
	}
	if (bIncludeOriginBone)
	{
		hkLocalArray<hkQsTransform> poseOut(animHandle->GetHKAnimation(0)->m_numberOfTracks);
		poseOut.setSizeUnchecked(animHandle->GetHKAnimation(0)->m_numberOfTracks);
		animHandle->GetHKAnimation(0)->sampleTracks(time, poseOut.begin(), NULL);

		hkQuaternion q = poseOut[0].getRotation();
		q.normalize();
		poseOut[0].setRotation(q);


		TMatrix4 originTM;
		float matrix[16];
		poseOut[0].get4x4ColumnMajor(matrix);
		HavokMatrixToSlayer(matrix, originTM);
		transform = originTM * transform;
	}
}
// Samples a camera animation: position, rotation and field of view (stored as scale). False if unusable.
bool TAnimationAPI::Anim_GetCameraData(TResource<HavokAnimationAPI::THavokAnimData> anim, float time, TCineCameraNode& camNode, int path) // FUNCTION: SHH 0x10fbf3a0
{
	const hkaSkeletalAnimation* hkAnim = anim->GetHKAnimation(static_cast<unsigned char>(path));
	if (hkAnim == NULL) { Warning(WARNING_Animation, "Camera animation is NULL."); return false; }
	if (hkAnim->m_numberOfTracks > 3) { Warning(WARNING_Animation, TString("Camera animation should have 1, 2, or 3 tracks. This has %d tracks.", hkAnim->m_numberOfTracks)); return false; }
	hkLocalArray<hkQsTransform> pose(hkAnim->m_numberOfTracks);
	pose.setSizeUnchecked(hkAnim->m_numberOfTracks);
	hkAnim->sampleTracks(time, pose.begin(), NULL);
	int ndxT = 0;
	int ndxQ = 0;
	int ndxS = 0;
	switch (hkAnim->m_numberOfTracks)
	{



	case 1:
		ASSERT(path == 0);
		ndxT = 0;
		ndxQ = 0;
		ndxS = 0;
		break;



	case 2:
		ASSERT(path == 0);
		ndxT = 0;
		ndxQ = 0;
		ndxS = 1;
		break;



	case 3:
		ndxT = 1;
		ndxQ = 1;
		ndxS = 2;
		break;

	default:
		ASSERT(FALSE);
		break;
	}



	const hkVector4& hkT0 = pose[ndxT].getTranslation();
	const hkQuaternion& hkQ0 = pose[ndxQ].getRotation();
	const hkVector4& hkS0 = pose[ndxS].getScale();

	camNode.translation.Set(hkT0(0), hkT0(1), hkT0(2));
	camNode.rotation.Set(hkQ0.m_vec(0), hkQ0.m_vec(1), hkQ0.m_vec(2), -hkQ0.m_vec(3));
	camNode.fov = hkS0(0);





	return true;
}









// Returns the number of game cameras in the animation and points *nodes at the list, which the animation owns.
// Returns 0 and leaves *nodes alone if the handle is invalid.
int TAnimationAPI::Anim_GetCameraInfoNodes(TResource<HavokAnimationAPI::THavokAnimData> animHandle, const TAnimCameraInfo** nodes) // FUNCTION: SHH 0x10fbf810 // Open. The validity check and two camera-array accessors still differ in the returned temporaries.
{
	int count = 0;
	if (!animHandle.IsPtrValid())
	{
		return count;
	}
	count = animHandle->GetNumCameraData();
	*nodes = animHandle->GetAnimCameraInfoNodes();
	return count;
}
// Returns the path number of the named game camera, for Anim_GetCameraData(), or -1 if there is none.
int TAnimationAPI::Anim_GetCameraDataIndex(TResource<HavokAnimationAPI::THavokAnimData> animHandle, const char* name) // FUNCTION: SHH 0x10fbf890
{
	if (!animHandle.IsPtrValid())
	{
		Warning(WARNING_Animation, TString("Invalid HND_ANIMATION."));
		return -1;
	}
	return animHandle->GetAnimCameraDataIndex(name);
}


























































// Same as below for plain character strings.
void TAnimationAPI::AttachBoneGroup(const char* name, void* skeleton, const char* skeletonName) // FUNCTION: SHH 0x10fbf990
{
	AttachBoneGroup(TIDString(name), skeleton, TString(skeletonName));
}
// Same as below, with the group name converted to an id string.
void TAnimationAPI::AttachBoneGroup(const TString& name, void* skeleton, const TString& skeletonName) // FUNCTION: SHH 0x10fbfa20
{
	AttachBoneGroup(TIDString(name), skeleton, skeletonName);
}
// Makes a named bone group available on this skeleton. skeletonName selects the bone group file.
void TAnimationAPI::AttachBoneGroup(const TIDString& name, void* skeleton, const TString& skeletonName) // FUNCTION: SHH 0x10fbfa90
{
	ASSERT(skeleton);
	THavokSkeletonInst* instance = static_cast<THavokSkeletonInst*>(skeleton);
	instance->GetSkeletonData()->AttachBoneGroup(name, skeletonName);
}
// Same as the id string version, for a plain character string.
bool TAnimationAPI::GetBoneGroupTCBoneAnimTarget(const char* name, void* skeleton, TCBoneAnimTarget& target) // FUNCTION: SHH 0x10fbfaf0
{
	return GetBoneGroupTCBoneAnimTarget(TIDString(name), skeleton, target);
}
// Same as the id string version, for a TString.
bool TAnimationAPI::GetBoneGroupTCBoneAnimTarget(const TString& name, void* skeleton, TCBoneAnimTarget& target) // FUNCTION: SHH 0x10fbfb60
{
	return GetBoneGroupTCBoneAnimTarget(TIDString(name), skeleton, target);
}
// Returns the list of bones in a group, to limit an animation to them. False if it was not attached.
bool TAnimationAPI::GetBoneGroupTCBoneAnimTarget(const TIDString& name, void* skeleton, TCBoneAnimTarget& target) // FUNCTION: SHH 0x10fbfbd0
{
	ASSERT(skeleton);
	THavokSkeletonInst* instance = static_cast<THavokSkeletonInst*>(skeleton);
	return instance->GetSkeletonData()->GetBoneGroupTCBAnimTarget(name, target);
}
// Same as the id string version, for a plain character string.
bool TAnimationAPI::BoneGroupExists(const char* name, void* skeleton) // FUNCTION: SHH 0x10fbfc30
{
	return BoneGroupExists(TIDString(name), skeleton);
}
// Same as the id string version, for a TString.
bool TAnimationAPI::BoneGroupExists(const TString& name, void* skeleton) // FUNCTION: SHH 0x10fbfca0
{
	return BoneGroupExists(TIDString(name), skeleton);
}
// Returns true if the named bone group has been attached to this skeleton.
bool TAnimationAPI::BoneGroupExists(const TIDString& name, void* skeleton) // FUNCTION: SHH 0x10fbfd10
{
	ASSERT(skeleton);
	THavokSkeletonInst* instance = static_cast<THavokSkeletonInst*>(skeleton);
	return TBoneGroupManager::Instance()->GetBoneGroupInstanceHandle(name, instance->GetSkeletonData().GetPtr()) != -1;
}
// Lists the files that a skeleton's bone group file includes, and the skeleton's name instead of that file.
void TAnimationAPI::Resource_GetDependencies(TArchiveReadFile& file, TArray<TFileDependency>& deps) // FUNCTION: SHH 0x10fbfdb0
{
	TArray<TString> fileNames;
	TBoneGroupManager::Instance()->GetAllBoneGroupFileNames(file.GetName(), fileNames);
	for (int i = fileNames.Length() - 1; i >= 0; --i)
	{
		TFileDependency& dep = deps.AddAndGet(TFileDependency());
		dep.m_iStreamGroup = static_cast<short>(IStandard->base.pIF->pRes->QueryStreamingGroup());
		dep.m_strFileName = TIDString(fileNames[i]);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(fileNames[i], RESOURCETYPE_BINARY_XML))
		{
			dep.m_iFileType = RESOURCETYPE_BINARY_XML;
		}
		else
		{
			dep.m_iFileType = RESOURCETYPE_XML;
		}
	}
}



// Lists all bone groups in use, by skeleton, for the debug display.
void TAnimationAPI::GetBoneGroupDebugInfo(TArray<TSkeletonBoneGroupsDebugInfo>& debugInfo) // FUNCTION: SHH 0x10fbffe0
{
	TBoneGroupManager::Instance()->GetBoneGroupDebugInfo(debugInfo);
}





// Converts a rotation from the engine's axes to Maya's by mirroring it along the X axis. The position is left
// unchanged.
void HavokAnimationAPI::SlayerTM2MayaTM(TMatrix4& transform) // FUNCTION: SHH 0x10fc0000
{
	transform.rx.y *= -1.0;
	transform.rx.z *= -1.0;
	transform.ry.x *= -1.0;
	transform.rz.x *= -1.0;
}




// Splits a rotation matrix into X, Y and Z angles, in radians, for the given rotation order.
void HavokAnimationAPI::ExtractEulerFunc(TEulerRotationOrder eRotOrder, const TMatrix4& iM, TVector& E) // FUNCTION: SHH 0x10fc0080
{
	sExtractEulerFunc.At(eRotOrder)(iM, E);
}
// Same for a Havok rotation, which is first converted to Maya's axes.
void HavokAnimationAPI::ExtractEulerFunc(TEulerRotationOrder eRotOrder, const hkQuaternion& q, TVector& E) // FUNCTION: SHH 0x10fc00b0
{
	hkVector4 zero(0.0f, 0.0f, 0.0f, 0.0f);
	hkTransform tm(q, zero);
	float matrix[16];
	tm.get4x4ColumnMajor(matrix);
	TMatrix4 slayerTM;
	HavokMatrixToSlayer(matrix, slayerTM);
	SlayerTM2MayaTM(slayerTM);
	sExtractEulerFunc.At(eRotOrder)(slayerTM, E);
}
// Splits a rotation matrix into angles in radians, for the rotation order X, Y, Z.
static void ExtractEuler_XYZ(const TMatrix4& iM, TVector& E) // FUNCTION: SHH 0x10fc0340 static ExtractEuler_XYZ
{
	E.x = atan2f(iM.ry.z, iM.rz.z);
	E.y = asinf(-iM.rx.z);
	E.z = atan2f(iM.rx.y, iM.rx.x);
}
// Splits a rotation matrix into angles in radians, for the rotation order Y, Z, X.
static void ExtractEuler_YZX(const TMatrix4& iM, TVector& E) // FUNCTION: SHH 0x10fc03e0 static ExtractEuler_YZX
{
	E.x = atan2f(iM.ry.z, iM.ry.y);
	E.y = atan2f(iM.rz.x, iM.rx.x);
	E.z = asinf(-iM.ry.x);
}
// Splits a rotation matrix into angles in radians, for the rotation order Z, X, Y.
static void ExtractEuler_ZXY(const TMatrix4& iM, TVector& E) // FUNCTION: SHH 0x10fc0480 static ExtractEuler_ZXY
{
	E.x = asinf(-iM.rz.y);
	E.y = atan2f(iM.rz.x, iM.rz.z);
	E.z = atan2f(iM.rx.y, iM.ry.y);
}
// Splits a rotation matrix into angles in radians, for the rotation order X, Z, Y.
static void ExtractEuler_XZY(const TMatrix4& iM, TVector& E) // FUNCTION: SHH 0x10fc0520 static ExtractEuler_XZY
{
	E.x = atan2f(-iM.rz.y, iM.ry.y);
	E.y = atan2f(-iM.rx.z, iM.rx.x);
	E.z = asinf(iM.rx.y);
}
// Splits a rotation matrix into angles in radians, for the rotation order Y, X, Z.
static void ExtractEuler_YXZ(const TMatrix4& iM, TVector& E) // FUNCTION: SHH 0x10fc05c0 static ExtractEuler_YXZ
{
	E.x = asinf(iM.ry.z);
	E.y = atan2f(-iM.rx.z, iM.rz.z);
	E.z = atan2f(-iM.ry.x, iM.ry.y);
}
// Splits a rotation matrix into angles in radians, for the rotation order Z, Y, X.
static void ExtractEuler_ZYX(const TMatrix4& iM, TVector& E) // FUNCTION: SHH 0x10fc0660 static ExtractEuler_ZYX
{
	E.x = atan2f(-iM.rz.y, iM.rz.z);
	E.y = asinf(iM.rz.x);
	E.z = atan2f(-iM.ry.x, iM.rx.x);
}
// Creates the cache for animation data and fills the table of angle functions, one per rotation order.
void HavokAnimationAPI::Init() // FUNCTION: SHH 0x10fc0170
{
	hkaChunkPoolCinfo cpCinfo[3];
	cpCinfo[0].m_buckets = 11;
	cpCinfo[0].m_slots = 7;
	cpCinfo[0].m_chunkSize = 0x2000;
	cpCinfo[1].m_buckets = 5;
	cpCinfo[1].m_slots = 3;
	cpCinfo[1].m_chunkSize = 0x4000;
	cpCinfo[2].m_buckets = 3;
	cpCinfo[2].m_slots = 3;
	cpCinfo[2].m_chunkSize = 0xa000;
// FUNCTION: SHH 0x10fcc850 ??1?$hkArray@C@@QAE@XZ
	hkaDefaultChunkCacheCinfo cacheCinfo;
	cacheCinfo.m_numberOfCachePools = 3;
	cacheCinfo.m_cachePools.reserve(3);
	cacheCinfo.m_cachePools.setSizeUnchecked(3);
	cacheCinfo.m_cachePools[0] = cpCinfo[0];
	cacheCinfo.m_cachePools[1] = cpCinfo[1];
	cacheCinfo.m_cachePools[2] = cpCinfo[2];
// FUNCTION: SHH 0x10fcc870 ?setSize@?$hkArray@C@@QAEXH@Z
	Mem_PushCategory("HavokAnimationAPI Cache", static_cast<TMemoryGroup>(7));
	physics::SetAllocationMark(4);
	spHavokCache = operator_new::Instantiate<hkaDefaultChunkCache>(cacheCinfo);
	physics::ClearAllocationMark();
	Mem_PopCategory("HavokAnimationAPI Cache");
// FUNCTION: SHH 0x10fcaa90 ??0?$hkLocalArray@VhkQsTransform@@@@QAE@H@Z
	sExtractEulerFunc.SetLength(kEulerRotationOrder_TOTAL, NULL);
	sExtractEulerFunc[kEulerRotationOrder_XYZ] = ExtractEuler_XYZ;
	sExtractEulerFunc[kEulerRotationOrder_YZX] = ExtractEuler_YZX;
	sExtractEulerFunc[kEulerRotationOrder_ZXY] = ExtractEuler_ZXY;
	sExtractEulerFunc[kEulerRotationOrder_XZY] = ExtractEuler_XZY;
	sExtractEulerFunc[kEulerRotationOrder_YXZ] = ExtractEuler_YXZ;
	sExtractEulerFunc[kEulerRotationOrder_ZYX] = ExtractEuler_ZYX;
}
// Deletes the animation data cache.
void HavokAnimationAPI::Shutdown() // FUNCTION: SHH 0x10fc0700
{
	operator_new::Delete(spHavokCache);
	spHavokCache = NULL;
}
// Does nothing.
void HavokAnimationAPI::OnMapUnload() // FUNCTION: SHH 0x10fc0720
{
}
// Loads an animation: converted data in pack mode, otherwise a generic Havok file.
HavokAnimationAPI::THavokAnimData::THavokAnimData(TArchive& archive, int size) // FUNCTION: SHH 0x10fc0730
	: m_AnimationName(archive.GetName()),
	  m_pHKAnimContainer(NULL),
	  m_ahoSkelIndex(-1),
	  m_facialAnimIndex(-1),
	  m_pPackfileData(NULL),
	  m_pAnimationData(NULL),
	  m_pContainerBuffer(NULL),
	  m_ContainerBufferSize(0)
{
	m_AnimationName.Path_StripPath();
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
	{
		GetNativeAnimation(archive, size);
	}
	else
	{
		GetNonNativeAnimation(archive, size);
	}
	Init();
}
// Frees the animation data. The resource entry of the same name is cleared, so that it cannot be used.
HavokAnimationAPI::THavokAnimData::~THavokAnimData() // FUNCTION: SHH 0x10fc0890
{
	CleanupBindings();
	m_pHKAnimContainer = NULL;
	TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(*m_AnimationName, RESOURCETYPE_SKELETON_ANIM);
	if (pRes && pRes->m_pData)
	{
		pRes->m_pData = NULL;
	}
	if (m_pPackfileData)
	{
		m_pPackfileData->removeReference();
		m_pPackfileData = NULL;
	}
	if (m_pAnimationData)
	{
		delete[] m_pAnimationData;
		m_pAnimationData = NULL;
	}
	if (m_pContainerBuffer)
	{
		hkNativePackfileUtils::unload(m_pContainerBuffer, m_ContainerBufferSize);
		delete[] m_pContainerBuffer;
		m_pContainerBuffer = NULL;
		m_ContainerBufferSize = 0;
	}
}
// Loads an animation that is already in this platform's format. The memory counters are not used.
void HavokAnimationAPI::THavokAnimData::GetNativeAnimation(TArchive& archive, int archiveLength) // FUNCTION: SHH 0x10fc0ae0
{
	const TMemoryCategory* memCategory = Mem_QueryCurrentCategory();
	int beforeallocation = memCategory->current;
	int AnimationDataSize = archiveLength;
	char* pAnimationData = new char[AnimationDataSize];
	archive.Serialize(pAnimationData, AnimationDataSize);
	int afterAllocation = memCategory->current;
	m_ContainerBufferSize = hkNativePackfileUtils::getRequiredBufferSize(pAnimationData, AnimationDataSize);
	m_pContainerBuffer = array_pool_new<char>(m_ContainerBufferSize);
	int beforeLoad = memCategory->current;
	m_pHKAnimContainer = static_cast<const hkaAnimationContainer*>(hkNativePackfileUtils::load(pAnimationData, AnimationDataSize, m_pContainerBuffer, m_ContainerBufferSize, NULL));
	int afterLoad = memCategory->current;
	delete[] pAnimationData;
	int afterDeallocation = memCategory->current;
	int diff = memCategory->current - beforeallocation;
}






























// Loads an animation from a generic Havok file and upgrades it to the current version. Stops the game if the
// file has no animation in it.
void HavokAnimationAPI::THavokAnimData::GetNonNativeAnimation(TArchive& archive, int archiveLength) // FUNCTION: SHH 0x10fc0c00
{

	const TMemoryCategory* memCategory = Mem_QueryCurrentCategory();
	int size = memCategory->current;



	m_pAnimationData = array_pool_new<char>(archiveLength);


	archive.Serialize(m_pAnimationData, archiveLength);


	int afterAllocate = memCategory->current;


	hkBinaryPackfileReader reader;
	reader.loadEntireFileInplace(m_pAnimationData, archiveLength);

	if (hkVersionUtil::updateToCurrentVersion(reader, hkVersionRegistry::getInstance()) != HK_SUCCESS)
	{
		Abort(TErrorString("Couldn't update version of Havok animation %s.", m_AnimationName.GetBufPtr()));
		return;
	}

	m_pPackfileData = reader.getPackfileData();
	m_pPackfileData->addReference();


	int afterReader = memCategory->current;


	hkRootLevelContainer* container = static_cast<hkRootLevelContainer*>(reader.getContents(hkRootLevelContainerClass.getName()));
	if (!container)
	{
		Abort(TErrorString("Animation file %s doesn't contain any valid Havok data in it!", archive.GetName()));
		return;
	}

	m_pHKAnimContainer = static_cast<const hkaAnimationContainer*>(container->findObjectByType(hkaAnimationContainerClass.getName()));
	if (!m_pHKAnimContainer)
		m_pHKAnimContainer = static_cast<const hkaAnimationContainer*>(container->findObjectByName("Animation Container"));
	if (!m_pHKAnimContainer || m_pHKAnimContainer->m_numAnimations <= 0)
	{
		Abort(TErrorString("Animation file %s contains no animation data in it!", archive.GetName()));
		return;
	}


	int afterLoad = memCategory->current;

}

// Lists the game cameras and finds the facial animation and the animation helper object (AHO), if any.
void HavokAnimationAPI::THavokAnimData::Init() // FUNCTION: SHH 0x10fc0f90
{
	if (!m_pHKAnimContainer || m_pHKAnimContainer->m_numAnimations <= 0)
	{
		Abort(TErrorString("Animation file %s contains no animation data in it!", m_AnimationName.GetBufPtr()));
		return;
	}
	m_dCameraInfoList.Clear();
	for (int i = 0; i < m_pHKAnimContainer->m_numAnimations; ++i)
	{
		if (m_pHKAnimContainer->m_animations[i]->m_numberOfTracks > 0)
		{
			const char* pName = m_pHKAnimContainer->m_animations[i]->m_annotationTracks[0]->m_name;
			const char* pColon = StrIStr(pName, ":");
			if (pColon)
			{
				pColon++;
				const char* pCam = StrIStr(pColon, "gameCamera");
				if (pCam)
				{
					TAnimCameraInfo info;
					info.m_name = TString(pName);
					info.m_dataIndex = i;
					m_dCameraInfoList.Add(info);
				}
			}
		}
	}
	m_facialAnimIndex = -1;
	for (int i = 0; i < m_pHKAnimContainer->m_numAnimations; ++i)
	{
		if (m_pHKAnimContainer->m_animations[i]->m_numberOfTracks > 0)
		{
			const char* pName = m_pHKAnimContainer->m_animations[i]->m_annotationTracks[0]->m_name;
			const char* pStart = StrStr(pName, ":");
			if (pStart)
				pName = pStart + 1;
			const char* pSkull = StrIStr(pName, "skull");
			if (pSkull)
			{
				m_facialAnimIndex = i;
			}
			else
			{
				const char* pHead = StrIStr(pName, "bind_head");
				if (pHead)
				{
					m_facialAnimIndex = i;
				}
				else
				{
					const char* pNeck = StrIStr(pName, "bind_neck1");
					if (pNeck)
					{
						m_facialAnimIndex = i;
					}
				}
			}
		}
	}
	m_ahoSkelIndex = -1;
	for (int i = 0; i < m_pHKAnimContainer->m_numSkeletons; ++i)
	{
		ASSERT(m_pHKAnimContainer->m_skeletons[i]->m_numBones > 0);
		const char* pAho = StrIStr(m_pHKAnimContainer->m_skeletons[i]->m_bones[0]->m_name, "AHO");
		if (pAho)
		{
			m_ahoSkelIndex = i;
			break;
		}
	}
}
// Returns a track's bone name without its "name:" prefix and "_AnimationTrack" suffix, in a static buffer.
const char* HavokAnimationAPI::THavokAnimData::GetBoneName(int iBone, const hkaSkeletalAnimation* hkAnim) const // FUNCTION: SHH 0x10fc12e0
{
	ASSERTMSG(hkAnim->m_annotationTracks && hkAnim->m_annotationTracks[0], TString("No annotation tracks in hkAnim %s!  We need this for bone names", m_AnimationName.GetBufPtr()));
	ASSERT(iBone < hkAnim->m_numberOfTracks);
	const char* pName = hkAnim->m_annotationTracks[iBone]->m_name;
	const char* pStart = StrStr(pName, ":");
	if (pStart)
		pName = pStart + 1;
	static char sBoneName[256];
	StrCpy(sBoneName, pName);
	char* pSuffix = StrIStr(sBoneName, "_AnimationTrack");
	if (pSuffix)
		*pSuffix = 0;
	return sBoneName;
}




// Returns the name of the bone that a track of the main animation moves. The text is in a static buffer, which
// the next call overwrites.
const char* HavokAnimationAPI::THavokAnimData::GetBoneName(int boneIndex) const // FUNCTION: SHH 0x10fc1470
{
	return GetBoneName(boneIndex, m_pHKAnimContainer->m_animations[0]);
}

// Same for the facial animation. Returns NULL if the file has none.
const char* HavokAnimationAPI::THavokAnimData::GetFacialBoneName(int boneIndex) const // FUNCTION: SHH 0x10fc14a0
{
	if (m_facialAnimIndex == -1)
		return 0;
	return GetBoneName(boneIndex, m_pHKAnimContainer->m_animations[m_facialAnimIndex]);
}

// Frees the tables that link the main animation's tracks to skeleton bones. The facial tables are only removed
// from their list, not freed.
void HavokAnimationAPI::THavokAnimData::CleanupBindings() // FUNCTION: SHH 0x10fc14e0
{
	for (int i = 0; i < m_dSkeletonBindingData.Length(); ++i)
	{
		hkaAnimationBinding* pBinding = m_dSkeletonBindingData.At(i);
		if (pBinding)
		{
			if (pBinding->m_animationTrackToBoneIndices)
			{
				hkDeallocateChunk(pBinding->m_animationTrackToBoneIndices, pBinding->m_numAnimationTrackToBoneIndices, HK_MEMORY_CLASS_ANIM_RUNTIME);
				pBinding->m_animationTrackToBoneIndices = 0;
			}
			operator_new::Delete(pBinding);
		}
	}
	m_dSkeletonBindingDataFacial.Clear();
	m_dSkeletonToBindFacial.Clear();
}
// Allocates an uninitialized array of n elements from Havok's own memory system.
template <typename T>
inline T* hkAllocateChunk(int n, HK_MEMORY_CLASS cl)
{
	hkThreadMemory& memory = hkThreadMemory::getInstance();
	return static_cast<T*>(memory.allocateChunk(n * static_cast<int>(sizeof(T)), cl));
}
// Returns the link between tracks and bones. It is built on first use; tracks without a bone get -1.
hkaAnimationBinding* HavokAnimationAPI::THavokAnimData::BindToSkeletonForPlay(TResource<const HavokAnimationAPI::THavokSkeletonData>& skeleton) // FUNCTION: SHH 0x10fc15a0
{
	for (int i = 0; i < m_dMatchesSkeleton.Length(); ++i)
	{
		if (m_dMatchesSkeleton[i] == skeleton)
			return m_pHKAnimContainer->m_bindings[0];
	}

	for (int i = 0; i < m_dSkeletonToBind.Length(); ++i)
	{
		if (skeleton == m_dSkeletonToBind[i])
			return m_dSkeletonBindingData[i];
	}

	if (skeleton->GetNumBones() == m_pHKAnimContainer->m_animations[0]->m_numberOfTracks)
	{
		bool exactMatch = true;
		for (int i = 0; i < skeleton->GetNumBones(); ++i)
		{
			if (StrICmp(skeleton->GetBoneName(i), GetBoneName(i)) != 0)
			{
				exactMatch = false;
				break;
			}
		}
		if (exactMatch)
		{
			m_dMatchesSkeleton.Add(skeleton);
			return m_pHKAnimContainer->m_bindings[0];
		}
	}

	hkaAnimationBinding* pBinding = operator_new::Instantiate<hkaAnimationBinding>();
	pBinding->m_animation = m_pHKAnimContainer->m_animations[0];
	pBinding->m_numAnimationTrackToBoneIndices = m_pHKAnimContainer->m_animations[0]->m_numberOfTracks;
	pBinding->m_animationTrackToBoneIndices = hkAllocateChunk<short>(pBinding->m_numAnimationTrackToBoneIndices, HK_MEMORY_CLASS_ANIM_RUNTIME);
	pBinding->m_blendHint = m_pHKAnimContainer->m_bindings[0]->m_blendHint;

	for (int i = 0; i < pBinding->m_numAnimationTrackToBoneIndices; ++i)
	{
		pBinding->m_animationTrackToBoneIndices[i] = -1;
		for (int j = 0; j < skeleton->GetNumBones(); ++j)
		{
			if (StrICmp(skeleton->GetBoneName(j), GetBoneName(i)) == 0)
			{
				pBinding->m_animationTrackToBoneIndices[i] = static_cast<short>(j);
				break;
			}
		}
	}

	m_dSkeletonToBind.Add(skeleton);
	m_dSkeletonBindingData.Add(pBinding);
	return pBinding;
}
// Same for the facial animation, matched by bone name. Returns NULL if the file has none.
hkaAnimationBinding* HavokAnimationAPI::THavokAnimData::BindToSkeletonForPlayFacial(TResource<const HavokAnimationAPI::THavokSkeletonData>& skeleton) // FUNCTION: SHH 0x10fc1900
{
	if (m_facialAnimIndex == -1)
		return NULL;

	for (int i = 0; i < m_dSkeletonToBindFacial.Length(); ++i)
	{
		if (skeleton == m_dSkeletonToBindFacial.At(i))
			return m_dSkeletonBindingDataFacial.At(i);
	}

	hkaAnimationBinding* pBinding = operator_new::Instantiate<hkaAnimationBinding>();
	pBinding->m_animation = m_pHKAnimContainer->m_animations[m_facialAnimIndex];
	pBinding->m_numAnimationTrackToBoneIndices = m_pHKAnimContainer->m_animations[m_facialAnimIndex]->m_numberOfTracks;
	pBinding->m_animationTrackToBoneIndices = hkAllocateChunk<short>(pBinding->m_numAnimationTrackToBoneIndices, HK_MEMORY_CLASS_ANIM_RUNTIME);
	pBinding->m_blendHint = m_pHKAnimContainer->m_bindings[m_facialAnimIndex]->m_blendHint;

	for (int i = 0; i < pBinding->m_numAnimationTrackToBoneIndices; ++i)
	{
		pBinding->m_animationTrackToBoneIndices[i] = -1;
		for (int j = 0; j < skeleton->GetNumBones(); ++j)
		{
			if (StrICmp(skeleton->GetBoneName(j), GetFacialBoneName(i)) == 0)
			{
				pBinding->m_animationTrackToBoneIndices[i] = static_cast<short>(j);
				break;
			}
		}
	}

	m_dSkeletonToBindFacial.Add(skeleton);
	m_dSkeletonBindingDataFacial.Add(pBinding);
	return pBinding;
}





// Returns the length of the main animation in seconds, or 0 if there is none.
float HavokAnimationAPI::THavokAnimData::GetAnimationLength() const // FUNCTION: SHH 0x10fc1b30
{
	if (m_pHKAnimContainer->m_animations[0])
		return m_pHKAnimContainer->m_animations[0]->m_duration;
	return 0.0f;
}
// Returns the number of tracks in the main animation, or 0 if there is none.
int HavokAnimationAPI::THavokAnimData::GetAnimationTrackCount() const // FUNCTION: SHH 0x10fc1b60
{
	if (m_pHKAnimContainer->m_animations[0])
		return m_pHKAnimContainer->m_animations[0]->m_numberOfTracks;
	return 0;
}

// Meant to return the name of the camera with this data index. In fact the index is ignored: it returns the
// first camera whose data index is not 0, or NULL.
const char* HavokAnimationAPI::THavokAnimData::GetAnimCameraName(int index) const // FUNCTION: SHH 0x10fc1b90
{
	int numCameras = m_dCameraInfoList.Length();
	for (int i = 0; i < numCameras; ++i)
	{
		// BUG: the original overwrites the requested index and returns the first nonzero entry.
		if (index = m_dCameraInfoList.At(i).m_dataIndex)
		{
			return m_dCameraInfoList.At(i).m_name.GetBufPtr();
		}
	}
	return 0;
}
// Returns the index of the animation that moves the named camera, or -1 if there is none.
int HavokAnimationAPI::THavokAnimData::GetAnimCameraDataIndex(const char* name) const // FUNCTION: SHH 0x10fc1c10
{
	int result = -1;
	int numCameras = m_dCameraInfoList.Length();
	TString cameraName(name);
	for (int i = 0; i < numCameras; ++i)
	{
		if (cameraName == m_dCameraInfoList[i].m_name)
		{
			result = m_dCameraInfoList.At(i).m_dataIndex;
			break;
		}
	}
	return result;
}
// Returns the character's place relative to the animation helper object; unchanged without one.
void HavokAnimationAPI::THavokAnimData::GetAHOTransformTM(TMatrix4& transform) // FUNCTION: SHH 0x10fc1d10
{
	if (m_ahoSkelIndex == -1)
		return;

	float matrix[16];
	if (m_pHKAnimContainer->m_skeletons[m_ahoSkelIndex]->m_numBones > 1)
		m_pHKAnimContainer->m_skeletons[m_ahoSkelIndex]->m_referencePose[1].get4x4ColumnMajor(matrix);
	else
		m_pHKAnimContainer->m_skeletons[m_ahoSkelIndex]->m_referencePose[0].get4x4ColumnMajor(matrix);
	HavokMatrixToSlayer(matrix, transform);
}
// Starts with numTracks entries that name no bone yet, all with the same weight (255 is full).
HavokAnimationAPI::THavokTrackMask::THavokTrackMask(int numTracks, unsigned char weight) // FUNCTION: SHH 0x10fc1d90
{
	m_NumTracks = numTracks;
	m_BoneIndices.SetLength(m_NumTracks, 0);
	m_TrackWeights.SetLength(m_NumTracks, 0);
	for (int i = 0; i < m_NumTracks; ++i)
	{
		m_BoneIndices.At(i) = -1;
		m_TrackWeights.At(i) = weight;
	}
}

// Nothing to release beyond the two lists.
HavokAnimationAPI::THavokTrackMask::~THavokTrackMask() // FUNCTION: SHH 0x10fc1e70
{
	m_BoneIndices.Clear();
	m_TrackWeights.Clear();
}

// Creates an empty skeleton with no bones.
HavokAnimationAPI::THavokSkeletonData::THavokSkeletonData() // FUNCTION: SHH 0x10fc1ee0
	: m_pPackfileData(NULL), m_pSkeletonData(NULL)
{
	m_mapped = false;
	m_numBones = 0;
	m_skeletonName = "Havok_Skeleton";
	m_pHKSkeleton = NULL;
	m_facialWeightBoneIndices.Clear();
	m_eyeBoneIndices.Clear();
	m_blendShapeIndices.Clear();
	m_PSDDriverBoneIndices.Clear();
	m_dBoneGroups.Clear();
	m_pContainerBuffer = NULL;
	m_ContainerBufferSize = 0;
}
// Wraps a loaded Havok skeleton and takes ownership of pContainerBuf. No mesh is linked to it yet.
HavokAnimationAPI::THavokSkeletonData::THavokSkeletonData(const TString& name, hkaSkeleton* pSkel, char* pContainerBuf, int containerBufSize) // FUNCTION: SHH 0x10fc2050
	: m_pPackfileData(NULL), m_pSkeletonData(NULL)
{
	m_pContainerBuffer = pContainerBuf;
	m_ContainerBufferSize = containerBufSize;
	m_dBoneGroups.Clear();
	m_mapped = false;
	m_numBones = pSkel->m_numBones;
	m_skeletonName = name;
	m_pHKSkeleton = pSkel;
	m_facialWeightBoneIndices.Clear();
	m_eyeBoneIndices.Clear();
	m_blendShapeIndices.Clear();
	m_PSDDriverBoneIndices.Clear();
	m_mapIndices.SetLength(m_numBones, 0);
	for (int i = 0; i < m_numBones; ++i)
	{
		m_mapIndices.At(i) = 0xFFFF;
	}
	InitBindPoseInverseTMs();
}
// Deletes the bone groups of the level and frees the skeleton's data.
HavokAnimationAPI::THavokSkeletonData::~THavokSkeletonData() // FUNCTION: SHH 0x10fc2210
{
	TBoneGroupManager::Instance()->HandleSkeletonDestruction(this);
	if (m_pContainerBuffer)
	{
		hkNativePackfileUtils::unload(m_pContainerBuffer, m_ContainerBufferSize);
		delete[] m_pContainerBuffer;
		m_pContainerBuffer = NULL;
		m_ContainerBufferSize = 0;
	}
	if (m_pPackfileData)
	{
		m_pPackfileData->removeReference();
		m_pPackfileData = NULL;
	}
	if (m_pSkeletonData)
	{
		delete[] m_pSkeletonData;
		m_pSkeletonData = NULL;
	}
}
// Finds a bone by name, ignoring case. Returns -1 if there is none.
int HavokAnimationAPI::THavokSkeletonData::GetBoneIndex(const char* boneName) // FUNCTION: SHH 0x10fc23c0
{
	for (int boneIndex = 0; boneIndex < m_numBones; ++boneIndex)
	{
		if (StrICmp(boneName, m_pHKSkeleton->m_bones[boneIndex]->m_name) == 0)
			return boneIndex;
	}
	return -1;
}
// Finds a bone by its id string, or returns -1. The list of names is built on the first call.
int HavokAnimationAPI::THavokSkeletonData::GetBoneIndex(const TIDString& boneName) // FUNCTION: SHH 0x10fc2420
{
	if (m_didsBoneName.IsEmpty())
	{
		m_didsBoneName.SetLength(m_numBones, TIDString());
		for (int i = 0; i < m_numBones; ++i)
		{
			m_didsBoneName.At(i) = TIDString(m_pHKSkeleton->m_bones[i]->m_name);
		}
	}
	for (int i = 0; i < m_numBones; ++i)
	{
		if (boneName == m_didsBoneName[i])
			return i;
	}
	return -1;
}
// Same as the id string version, for plain character strings.
void HavokAnimationAPI::THavokSkeletonData::AttachBoneGroup(const char* name, const char* skeletonName) // FUNCTION: SHH 0x10fc25f0
{
	AttachBoneGroup(TIDString(name), TString(skeletonName));
}
// Same as the id string version, for a TString.
void HavokAnimationAPI::THavokSkeletonData::AttachBoneGroup(const TString& name, const TString& skeletonName) // FUNCTION: SHH 0x10fc2680
{
	AttachBoneGroup(TIDString(name), skeletonName);
}
// Creates the named bone group for this skeleton, unless it already exists.
void HavokAnimationAPI::THavokSkeletonData::AttachBoneGroup(const TIDString& name, const TString& skeletonName) // FUNCTION: SHH 0x10fc26f0
{
	TBoneGroupManager::Instance()->RegisterBoneGroupInstance(name, this, skeletonName);
}
// Same as the id string version, for a plain character string.
bool HavokAnimationAPI::THavokSkeletonData::GetBoneGroupTCBAnimTarget(const char* name, TCBoneAnimTarget& target) // FUNCTION: SHH 0x10fc2720
{
	return GetBoneGroupTCBAnimTarget(TIDString(name), target);
}
// Same as the id string version, for a TString.
bool HavokAnimationAPI::THavokSkeletonData::GetBoneGroupTCBAnimTarget(const TString& name, TCBoneAnimTarget& target) // FUNCTION: SHH 0x10fc2790
{
	return GetBoneGroupTCBAnimTarget(TIDString(name), target);
}
// Copies the bone list of an attached group into target. Returns false if the group is not attached.
bool HavokAnimationAPI::THavokSkeletonData::GetBoneGroupTCBAnimTarget(const TIDString& name, TCBoneAnimTarget& target) // FUNCTION: SHH 0x10fc2800
{
	const int handle = TBoneGroupManager::Instance()->GetBoneGroupInstanceHandle(name, this);
	if (handle != -1)
	{
		TBoneGroupInstance* instance = TBoneGroupManager::Instance()->GetBoneGroupInstance(handle);
		target = instance->GetTCBoneAnimTarget();
		return true;
	}
	return false;
}

static const char* sBlendShapeNames[28] = { "LSmile", "RSmile", "LNarrow", "RNarrow", "LFrown", "RFrown", "LSneer", "RSneer", "LUprLip_Up", "RUprLip_Up", "LUprLip_Dn", "RUprLip_Dn", "LLwrLip_Up", "RLwrLip_Up", "LLwrLip_Dn", "RLwrLip_Dn", "LMouth", "RMouth", "LBrowOut_Up", "RBrowOut_Up", "LBrows_Dn", "RBrows_Dn", "LSquint", "RSquint", "BrowsMid_Up", "BrowsMid_Dn", "BrowsSqueeze", 0 };
static const char* sFacialWeightBonePrefix = "faceAnimJoint";
static const char* sEyeBonePrefix = "eye";






// Same as below for a plain character string.
void HavokAnimationAPI::THavokSkeletonData::RegisterSkeletonWithBoneGroupManager(const char* skeletonName) // FUNCTION: SHH 0x10fc2860
{
	RegisterSkeletonWithBoneGroupManager(TString(skeletonName));
}
// Loads the bone group definitions of this skeleton, if they have not been loaded yet.
void HavokAnimationAPI::THavokSkeletonData::RegisterSkeletonWithBoneGroupManager(const TString& name) // FUNCTION: SHH 0x10fc28d0
{
	TBoneGroupManager::Instance()->AddSkeleton(name);
}
// Links bones and blend shapes to those of a mesh, and lists the eye bones and the facial weight bones.
void HavokAnimationAPI::THavokSkeletonData::MapHavokBones(int nRenderableNames, const char** renderableBoneNames, int numBlendShapes, const char** blendShapeNames, const char* pMeshName) // FUNCTION: SHH 0x10fc28f0
{
	ASSERT(m_pHKSkeleton != NULL);
	m_mapIndices.SetLength(m_numBones, 0);


	ASSERT(nRenderableNames <= MAX_BONE_COUNT);
	bool renderBonesFound[MAX_BONE_COUNT];
	MemSet(renderBonesFound, 0, sizeof(renderBonesFound));

	m_facialWeightBoneIndices.Clear();
	m_eyeBoneIndices.Clear();
	for (int i = 0; i < m_pHKSkeleton->m_numBones; ++i)
	{
		m_mapIndices.At(i) = 0xffff;
		for (int j = 0; j < nRenderableNames; ++j)
		{
			if (StrICmp(m_pHKSkeleton->m_bones[i]->m_name, renderableBoneNames[j]) == 0)
			{
				m_mapIndices.At(i) = static_cast<unsigned short>(j);
				renderBonesFound[j] = true;
				break;
			}
		}


		if (StrStr(m_pHKSkeleton->m_bones[i]->m_name, sFacialWeightBonePrefix))
		{
			m_facialWeightBoneIndices.Add(static_cast<unsigned char>(i));
		}



		if (StrStr(m_pHKSkeleton->m_bones[i]->m_name, sEyeBonePrefix))
		{
			m_eyeBoneIndices.Add(static_cast<unsigned char>(i));
		}
	}



	m_blendShapeIndices.SetLength(numBlendShapes, 0);
	for (int i = 0; i < numBlendShapes; ++i)
	{
		m_blendShapeIndices.At(i) = 0xffff;
		for (int j = 0; j < 27; ++j)
		{
			if (StrICmp(sBlendShapeNames[j], blendShapeNames[i]) == 0)
			{
				m_blendShapeIndices.At(i) = static_cast<unsigned char>(j);
				break;
			}
		}
	}

	TString warning;
	for (int i = 0; i < nRenderableNames; ++i)
	{
		if (!renderBonesFound[i])
		{
			warning.Append(TString("  %s\n", renderableBoneNames[i]));
		}
	}
	if (warning.Length())
	{
		Warning(WARNING_CharacterArt, TString("Skinned mesh %s has bones that aren't found in the skeleton, and won't be updated:\n%s", pMeshName, warning.GetBufPtr()));
	}
	if (m_mapIndices.Length() > 0)
		m_mapped = true;
}
// Finds the skeleton bones that drive the mesh's pose space deformation. All of them must exist.
void HavokAnimationAPI::THavokSkeletonData::MapPSDDriverBones(const TRndBoneData* boneData, TResource<TRndModel>& meshModel) // FUNCTION: SHH 0x10fc2e00
{
	ASSERT(boneData != NULL && meshModel != NULL && meshModel->GetPSDData() != NULL);

	const TRndPSDData* psdData = meshModel->GetPSDData();

	unsigned int entryCount = psdData->m_numDriverBoneEntries;
	m_PSDDriverBoneIndices.SetLength(entryCount, 0);

	for (unsigned int i = 0; i < entryCount; ++i)
	{
		unsigned int psdId = psdData->m_pDriverBoneEntries[i].m_driverBoneID;
		int hksId = GetBoneIndex(boneData->m_pBoneNames[psdId]);
		ASSERTMSG(( ( hksId >= 0 ) && ( hksId < m_numBones ) ), TString("Skinned mesh %s is trying to map PSD Driver Bone %s that isn't found in the skeleton.", meshModel->GetName(), boneData->m_pBoneNames[psdId]));
		m_PSDDriverBoneIndices.At(i) = static_cast<unsigned char>(hksId);
	}
}





















// Returns the bone's scale in the reference pose.
void HavokAnimationAPI::THavokSkeletonData::GetBoneRefPoseS(int boneIndex, TVector& scale) // FUNCTION: SHH 0x10fc3020
{
	hkVector4& boneScale = m_pHKSkeleton->m_referencePose[boneIndex].m_scale;
	scale.Set(boneScale(0), boneScale(1), boneScale(2));
}
// Returns the bone's rotation in the reference pose, relative to its parent.
void HavokAnimationAPI::THavokSkeletonData::GetBoneRefPoseR(int boneIndex, TQuat& rotation) // FUNCTION: SHH 0x10fc30b0
{
	hkVector4& boneRotation = m_pHKSkeleton->m_referencePose[boneIndex].m_rotation.m_vec;
	rotation.Set(boneRotation(0), boneRotation(1), boneRotation(2), -boneRotation(3));
}
// Returns the bone's position in the reference pose, relative to its parent.
void HavokAnimationAPI::THavokSkeletonData::GetBoneRefPoseT(int boneIndex, TVector& translation) // FUNCTION: SHH 0x10fc3170
{
	hkVector4& boneTranslation = m_pHKSkeleton->m_referencePose[boneIndex].m_translation;
	translation.Set(boneTranslation(0), boneTranslation(1), boneTranslation(2));
}
// Returns the bone's reference transform as a matrix, relative to its parent.
void HavokAnimationAPI::THavokSkeletonData::GetBoneRefPoseM(int boneIndex, TMatrix4& transform) // FUNCTION: SHH 0x10fc3200
{
	float matrix[16];
	m_pHKSkeleton->m_referencePose[boneIndex].get4x4ColumnMajor(matrix);
	HavokMatrixToSlayer(matrix, transform);
}





















// Calculates the inverse of each bone's matrix in the reference pose, which skinning needs. The pose comes from
// a temporary skeleton that plays no animations.
void HavokAnimationAPI::THavokSkeletonData::InitBindPoseInverseTMs() // FUNCTION: SHH 0x10fc3240
{
	hkaAnimatedSkeleton* pAnimSkel = operator_new::Instantiate<hkaAnimatedSkeleton>(m_pHKSkeleton);
	pAnimSkel->setReferencePoseWeightThreshold(0.05f);
	hkaPose* pPose = operator_new::Instantiate<hkaPose>(m_pHKSkeleton);
	hkArray<hkQsTransform>& localPose = pPose->writeAccessPoseLocalSpace();
	hkQsTransform* localData = localPose.begin();
	static_cast<CustomAnimatedSkeleton*>(pAnimSkel)->customSampleAndCombineAnimations(localData, NULL);
	const hkArray<hkQsTransform>& modelPose = pPose->getPoseModelSpace();
	int poseCount = modelPose.getSize();
	ASSERT(m_numBones == poseCount);
	m_bindPoseInverseTMs.SetLength(poseCount, TMatrix4());
	for (int i = 0; i < poseCount; ++i)
	{
		float matrix[16];
		modelPose[i].get4x4ColumnMajor(matrix);
		TMatrix4 tm;
		HavokMatrixToSlayer(matrix, tm);
		Matrix4Inverse(&m_bindPoseInverseTMs.At(i), &tm);
	}
	pAnimSkel->removeReference();
	operator_new::Delete(pPose);
}




























// Starts in the reference pose at the world origin, with no animations and no callbacks.
HavokAnimationAPI::THavokSkeletonInst::THavokSkeletonInst(TResource<HavokAnimationAPI::THavokSkeletonData>& skelData) // FUNCTION: SHH 0x10fc3400
	: m_pSkeletonState(NULL), m_pSkeletonData(skelData), m_pAnimationCallbackHead(NULL)
{
	const hkaSkeleton* pSkel = skelData->GetHKSkeleton();
	m_pHKAnimatedSkeleton = operator_new::Instantiate<hkaAnimatedSkeleton>(pSkel);
	m_pHKAnimatedSkeleton->setReferencePoseWeightThreshold(0.05f);
	m_modelToWorldTM = m4Identity;
	const hkaSkeleton* pAnimSkel = m_pHKAnimatedSkeleton->getSkeleton();
	m_pHKPose = operator_new::Instantiate<hkaPose>(pAnimSkel);
	m_pHKPose->setToReferencePose();
	m_pHKPose->syncModelSpace();
	m_dGameplayTransforms.SetLength(m_pSkeletonData->GetNumBones(), TMatrix4());
	for (int i = 0; i < m_dGameplayTransforms.Length(); ++i)
	{
		m_dGameplayTransforms.At(i).Identity();
	}
}





// Releases the pose and the Havok skeleton, and deletes all callbacks that are still registered.
HavokAnimationAPI::THavokSkeletonInst::~THavokSkeletonInst() // FUNCTION: SHH 0x10fc35b0
{

	if (m_pHKAnimatedSkeleton)
	{
		m_pHKAnimatedSkeleton->removeReference();
		m_pHKAnimatedSkeleton = NULL;
	}

	if (m_pHKPose)
	{
		operator_new::Delete(m_pHKPose);
	}


	if (m_pAnimationCallbackHead)
	{
		TAnimationAPI::TAnimationCallback* pNode = m_pAnimationCallbackHead;
		m_pAnimationCallbackHead = NULL;
		while (pNode)
		{
			TAnimationAPI::TAnimationCallback* pDelete = pNode;
			pNode = pNode->m_pNext;
			delete pDelete;
		}
	}

}
// Links the skeleton to a mesh, if that was not done yet or if forced. The "render" pair holds blend shapes.
void HavokAnimationAPI::THavokSkeletonInst::MapHavokBones(int numBones, const char** boneNames, int numRenderBones, const char** renderBoneNames, const char* modelName, bool forceRemap) // FUNCTION: SHH 0x10fc3690
{
	if (forceRemap || !m_pSkeletonData->IsMapped())
		m_pSkeletonData->MapHavokBones(numBones, boneNames, numRenderBones, renderBoneNames, modelName);
}
// Finds the skeleton bones that drive the mesh's pose space deformation.
void HavokAnimationAPI::THavokSkeletonInst::MapPSDDriverBones(const TRndBoneData* bones, TResource<TRndModel>& model) // FUNCTION: SHH 0x10fc36f0 // Open. The PSD driver mapping call agrees. The resource access still produces a different stack frame.
{
	m_pSkeletonData->MapPSDDriverBones(bones, model);
}
// Blends the animations of the state into the current pose. Does nothing if the state has none.
void HavokAnimationAPI::THavokSkeletonInst::Update(const TAnimationAPI::TSkeletonState& state) // FUNCTION: SHH 0x10fc3720
{
	const int numAnimations = state.GetNumAnimation();
	if (numAnimations == 0)
		return;
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_ANIMENGINE);
	TTimerManager::PushTimer(__FILE__, __LINE__, "AnimControlUpdate");

	if (state.GetDirtyFlag())
		UpdateAnimControls(state);


	TTimerManager::SetTimer("HavokSampleAnim");
	UpdateAnimation();



	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_ANIMENGINE);
}
// Moves the eye bones back to their reference positions. Their rotation stays as animated.
void HavokAnimationAPI::THavokSkeletonInst::PostAnimUpdate(const TAnimationAPI::TSkeletonState&) // FUNCTION: SHH 0x10fc37c0
{
	const int numEyes = m_pSkeletonData->GetNumEyeBones();
	if (numEyes > 0)
	{
		for (int i = 0; i < numEyes; ++i)
		{
			const int boneID = m_pSkeletonData->GetEyeBoneId(i);
			TVector translation;
			GetBoneRefPoseT(boneID, translation);
			const hkVector4 havokTranslation(translation.x, translation.y, translation.z, 0.0f);
			m_pHKPose->accessBoneLocalSpace(boneID).m_translation = havokTranslation;
		}
		m_pHKPose->syncModelSpace();
	}
}





// Makes Havok's list of playing animations match the state: updates the weight and time of those that go on,
// removes the others and adds the new ones. At most 64 animations fit. The check compares with the size in
// bytes, so it only fails above 256.
void HavokAnimationAPI::THavokSkeletonInst::UpdateAnimControls(const TAnimationAPI::TSkeletonState& state) // FUNCTION: SHH 0x10fc3930
{
	int oldControls = m_pHKAnimatedSkeleton->getNumAnimationControls();
	int animCount = state.GetNumAnimation();

	if (oldControls == 0)
	{
		for (int j = 0; j < animCount; ++j)
		{
			CreateAnimControl(state[j]);
		}

	}

	else
	{

		int notMatchedCount = animCount;
		int animMatched[64];

		ASSERTMSG(animCount <= sizeof(animMatched), TString("This skeleton state has too many animations!  The limit should be increased to at least %d.", animCount));
		MemSet(animMatched, 0, sizeof(animMatched));

		for (int i = oldControls; --i >= 0;)
		{
			bool matched = false;
			hkaDefaultAnimationControl* ctrl = static_cast<hkaDefaultAnimationControl*>(m_pHKAnimatedSkeleton->getAnimationControl(i));
			const hkaAnimationBinding* ctrlBinding = ctrl->getAnimationBinding();

			if (ctrlBinding != NULL)
			{
				for (int j = 0; j < animCount; ++j)
				{
					const TAnimationAPI::TAnimationRep& animRep = state[j];
					TResource<THavokAnimData> animData = animRep.GetAnimation();

					const hkaSkeletalAnimation* hkSkelAnim = animData->GetHKAnimation(0);
					if (animRep.GetIsFacialFlag())
						hkSkelAnim = animData->GetHKAnimationFacial();


					if (!animMatched[j] && ctrlBinding->m_animation == hkSkelAnim)
					{

						if (animRep.GetUpdateTrackMaskFlag())
							UpdateTrackMask(ctrl, animRep.GetBoneGroup());

						ctrl->setMasterWeight(animRep.GetWeight());
						ctrl->setPlaybackSpeed(0.0f);
						ctrl->setLocalTime(animRep.GetTime());

						matched = true;
						--notMatchedCount;
						animMatched[j] = 1;
						break;
					}
				}
			}


			if (!matched)
				m_pHKAnimatedSkeleton->removeAnimationControl(ctrl);
		}


		if (notMatchedCount > 0)
		{
			for (int j = 0; j < animCount; ++j)
			{
				if (!animMatched[j])
				{
					CreateAnimControl(state[j]);
				}
			}
		}
	}



	m_pHKAnimatedSkeleton->stepDeltaTime(0.0001f);
}

// Starts playing one animation. A facial one without face data plays the main animation instead.
void HavokAnimationAPI::THavokSkeletonInst::CreateAnimControl(const TAnimationAPI::TAnimationRep& animRep) // FUNCTION: SHH 0x10fc3dc0
{
	ASSERT(animRep.GetAnimation().IsPtrValid());

	TTimerManager::PushTimer(__FILE__, __LINE__, "CreateAnimControl");
	TResource<THavokAnimData> hndAnim = animRep.GetAnimation();
	hkaAnimationBinding* pBinding = NULL;














	TTimerManager::PushTimer(__FILE__, __LINE__, "BindToSkeleton");
	if (animRep.GetIsFacialFlag())
		pBinding = hndAnim->BindToSkeletonForPlayFacial(reinterpret_cast<TResource<const THavokSkeletonData>&>(m_pSkeletonData));
	else
		pBinding = hndAnim->BindToSkeletonForPlay(reinterpret_cast<TResource<const THavokSkeletonData>&>(m_pSkeletonData));
	if (!pBinding)
	{
		Log(TString("  THavokSkeletonInst::CreateAnimControls: anim=%s animRep is set to facial, but no m_facialAnimIndex is found in the animation.", hndAnim->GetAnimationName()));
		pBinding = hndAnim->BindToSkeletonForPlay(reinterpret_cast<TResource<const THavokSkeletonData>&>(m_pSkeletonData));
	}




	TTimerManager::PopTimer(__FILE__, __LINE__);
	hkaDefaultAnimationControl* ctrl = operator_new::Instantiate<hkaDefaultAnimationControl>(pBinding);
	if (ctrl)
	{
		UpdateTrackMask(ctrl, animRep.GetBoneGroup());
		ctrl->setMasterWeight(animRep.GetWeight());
		ctrl->setPlaybackSpeed(0.0f);
		ctrl->setLocalTime(animRep.GetTime());
		m_pHKAnimatedSkeleton->addAnimationControl(ctrl);
		ctrl->removeReference();
	}












	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Copies the weights of a bone mask to the animation. Tracks of bones outside the mask are left as they are.
void HavokAnimationAPI::THavokSkeletonInst::UpdateTrackMask(hkaDefaultAnimationControl* ctrl, void* group) // FUNCTION: SHH 0x10fc4030
{
	THavokTrackMask* mask = static_cast<THavokTrackMask*>(group);
	if (!mask)
		return;
	const hkaAnimationBinding* hkBinding = ctrl->getAnimationBinding();
	int lastIndex = 0;
	int numTracks = mask->m_NumTracks; // never read: the original keeps this dead store
	for (int i = 0; i < hkBinding->m_animation->m_numberOfTracks; ++i)
	{
		bool bFound = false;
		for (int j = lastIndex; j < mask->m_NumTracks; ++j)
		{
			if (hkBinding->m_animationTrackToBoneIndices[i] == mask->m_BoneIndices[j])
			{
				ctrl->setTrackWeight(i, mask->m_TrackWeights[j]);
				lastIndex = j;
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			for (int j = 0; j < lastIndex; ++j)
			{
				if (hkBinding->m_animationTrackToBoneIndices[i] == mask->m_BoneIndices[j])
				{
					ctrl->setTrackWeight(i, mask->m_TrackWeights[j]);
					lastIndex = j;
					bFound = true;
					break;
				}
			}
		}
	}
}






































// Samples and blends the playing animations into the local-space pose.
void HavokAnimationAPI::THavokSkeletonInst::UpdateAnimation() // FUNCTION: SHH 0x10fc4190
{
	hkArray<hkQsTransform>& poseArray = m_pHKPose->writeAccessPoseLocalSpace();
	hkQsTransform* transforms = poseArray.begin();
	static_cast<CustomAnimatedSkeleton*>(m_pHKAnimatedSkeleton)->customSampleAndCombineAnimations(transforms, spHavokCache);
}













// Recalculates the local transforms that are out of date after changes in model space.
void HavokAnimationAPI::THavokSkeletonInst::UpdateLocalPose() // FUNCTION: SHH 0x10fc41d0
{
	m_pHKPose->syncLocalSpace();
}
// Recalculates the model-space transforms that are out of date after changes in local space.
void HavokAnimationAPI::THavokSkeletonInst::UpdateModelPose() // FUNCTION: SHH 0x10fc41f0
{
	m_pHKPose->syncModelSpace();
}
// Overrides a bone's world matrix, and its skinning matrix if the mesh uses that bone.
void HavokAnimationAPI::THavokSkeletonInst::SetBoneRenderMatrix(int boneIndex, const TMatrix4& tm, TMatrix4* renderTMs) // FUNCTION: SHH 0x10fc4210
{
	m_dGameplayTransforms[boneIndex] = tm;
	unsigned short mappedId = m_pSkeletonData->GetMappedId(boneIndex);
	if (mappedId != 0xffff)
	{
		renderTMs[mappedId] = m_pSkeletonData->GetBindPoseInverseTM(boneIndex) * m_dGameplayTransforms[boneIndex];
	}
}


// Calculates the world matrix of every bone from the current pose and the skeleton's place in the world.
void HavokAnimationAPI::THavokSkeletonInst::UpdateWorldMatrices() // FUNCTION: SHH 0x10fc4330
{
	hkQsTransform worldTM;
	worldTM.set4x4ColumnMajor(&m_modelToWorldTM.rx.x);
	int numBones = GetNumBones();
	const hkQsTransform* localPose = m_pHKPose->getPoseLocalSpace().begin();
	const hkaSkeleton* pSkel = m_pSkeletonData->GetHKSkeleton();
	hkaSkeletonUtils::transformLocalPoseToWorldPose(numBones, pSkel->m_parentIndices, worldTM, localPose, s_worldPoses);


	ASSERT(m_dGameplayTransforms.Length() == numBones);
	for (int i = 0; i < numBones; ++i)
	{
		s_worldPoses[i].get4x4ColumnMajor(&m_dGameplayTransforms.At(i).rx.x);
	}
}


// Calculates the world matrices and, for the bones that the mesh uses, the skinning matrices in outTMs. If the
// skeleton is not linked to a mesh, neither of them is updated.
void HavokAnimationAPI::THavokSkeletonInst::UpdateRenderMatrices(TMatrix4* outTMs) // FUNCTION: SHH 0x10fc4460
{
	hkQsTransform worldFromModel;
	worldFromModel.set4x4ColumnMajor(&m_modelToWorldTM.rx.x);

	int numBones = GetNumBones();
	const hkArray<hkQsTransform>& localPoses = m_pHKPose->getPoseLocalSpace();
	hkaSkeletonUtils::transformLocalPoseToWorldPose(numBones, m_pSkeletonData->GetHKSkeleton()->m_parentIndices, worldFromModel, localPoses.begin(), s_worldPoses);
	ASSERT(m_dGameplayTransforms.Length() == numBones);


	if (!m_pSkeletonData->IsMapped())
		return;




	for (int i = 0; i < numBones; ++i)
	{
		s_worldPoses[i].get4x4ColumnMajor(&m_dGameplayTransforms[i].rx.x);
		unsigned short mappedId = m_pSkeletonData->GetMappedId(i);
		if (mappedId != 0xffff)
		{
			outTMs[mappedId] = m_pSkeletonData->GetBindPoseInverseTM(i) * m_dGameplayTransforms[i];
		}
	}

}
// Returns the extracted motion of the first animation at its current time. It is no delta; dt is ignored.
void HavokAnimationAPI::THavokSkeletonInst::GetOriginDeltaTRInModelSpace(float dt, TVector& outV, TQuat& outQ) // FUNCTION: SHH 0x10fc4720
{
	TAnimationAPI::TAnimationRep& rep = (*m_pSkeletonState)[0];
	TResource<THavokAnimData> animData = rep.GetAnimation();
	hkQsTransform transform;
	animData->GetHKAnimation(0)->getExtractedMotionReferenceFrame(rep.GetTime(), transform);
	HavokQsTransformToSlayerTR(outQ, outV, transform);
}
// Returns the character's motion in deltaTime seconds, which is always none: every playback speed is 0.
void HavokAnimationAPI::THavokSkeletonInst::GetOriginDeltaTMInModelSpace(float deltaTime, TMatrix4& deltaTM) // FUNCTION: SHH 0x10fc4960
{
	hkQsTransform delta;
	delta.setIdentity();
	m_pHKAnimatedSkeleton->getDeltaReferenceFrame(deltaTime, delta);
	float matrix[16];
	delta.get4x4ColumnMajor(matrix);
	HavokMatrixToSlayer(matrix, deltaTM);
}

// Returns a bone's current transform relative to the skeleton's origin.
void HavokAnimationAPI::THavokSkeletonInst::GetBoneModelTM(int boneID, TMatrix4& transform) // FUNCTION: SHH 0x10fc49c0
{
	const hkArray<hkQsTransform>& poseArray = m_pHKPose->getPoseModelSpace();
	int poseCount = poseArray.getSize();
	float transformMatrix[16];
	ASSERT(boneID < poseCount);
	poseArray[boneID].get4x4ColumnMajor(transformMatrix);
	HavokMatrixToSlayer(transformMatrix, transform);
}

// Returns a bone's current transform relative to its parent.
void HavokAnimationAPI::THavokSkeletonInst::GetBoneLocalTM(int boneID, TMatrix4& transform) // FUNCTION: SHH 0x10fc4a40
{
	const hkArray<hkQsTransform>& poseArray = m_pHKPose->getPoseLocalSpace();
	int poseCount = poseArray.getSize();
	float transformMatrix[16];
	ASSERT(boneID < poseCount);
	poseArray[boneID].get4x4ColumnMajor(transformMatrix);
	HavokMatrixToSlayer(transformMatrix, transform);
}

// Returns a bone's current position relative to its parent.
void HavokAnimationAPI::THavokSkeletonInst::GetBoneLocalTranslation(int boneID, TVector& translation) // FUNCTION: SHH 0x10fc4ac0
{
	const hkArray<hkQsTransform>& poses = m_pHKPose->getPoseLocalSpace();
	int poseCount = poses.getSize();

	ASSERT(boneID < poseCount);
	const hkQsTransform& hkTransform = poses[boneID];
	const hkVector4& boneVector = hkTransform.m_translation;
	translation.Set(boneVector(0), boneVector(1), boneVector(2));
}
void HavokAnimationAPI::THavokSkeletonInst::GetBoneLocalRotation(int boneID, TQuat& rotation) // FUNCTION: SHH 0x10fc4b90
{
	const hkArray<hkQsTransform>& poses = m_pHKPose->getPoseLocalSpace();
	int poseCount = poses.getSize();

	ASSERT(boneID < poseCount);
	const hkQuaternion& Q = poses[boneID].getRotation();
	rotation.Set(Q(0), Q(1), Q(2), -Q(3));

}
void HavokAnimationAPI::THavokSkeletonInst::GetBoneLocalScale(int boneID, TVector& scale) // FUNCTION: SHH 0x10fc4c90
{
	const hkArray<hkQsTransform>& poses = m_pHKPose->getPoseLocalSpace();
	int poseCount = poses.getSize();

	ASSERT(boneID < poseCount);
	const hkQsTransform& hkTransform = poses[boneID];
	const hkVector4& boneVector = hkTransform.m_scale;
	scale.Set(boneVector(0), boneVector(1), boneVector(2));
}
void HavokAnimationAPI::THavokSkeletonInst::GetBoneModelSpaceTranslation(int boneID, TVector& translation) // FUNCTION: SHH 0x10fc4d60
{
	const hkArray<hkQsTransform>& poses = m_pHKPose->getPoseModelSpace();
	int poseCount = poses.getSize();

	ASSERT(boneID < poseCount);
	const hkQsTransform& hkTransform = poses[boneID];
	const hkVector4& boneVector = hkTransform.m_translation;
	translation.Set(boneVector(0), boneVector(1), boneVector(2));
}
void HavokAnimationAPI::THavokSkeletonInst::GetBoneModelSpaceRotation(int boneID, TQuat& rotation) // FUNCTION: SHH 0x10fc4e30
{
	const hkArray<hkQsTransform>& poses = m_pHKPose->getPoseModelSpace();
	int poseCount = poses.getSize();

	ASSERT(boneID < poseCount);
	const hkQuaternion& Q = poses[boneID].getRotation();
	rotation.Set(Q(0), Q(1), Q(2), -Q(3));

}
void HavokAnimationAPI::THavokSkeletonInst::GetBoneModelSpaceScale(int boneID, TVector& scale) // FUNCTION: SHH 0x10fc4f30
{
	const hkArray<hkQsTransform>& poses = m_pHKPose->getPoseModelSpace();
	int poseCount = poses.getSize();

	ASSERT(boneID < poseCount);
	const hkQsTransform& hkTransform = poses[boneID];
	const hkVector4& boneVector = hkTransform.m_scale;
	scale.Set(boneVector(0), boneVector(1), boneVector(2));
}




// Updates every registered callback, such as foot IK, in the order of registration.
void HavokAnimationAPI::THavokSkeletonInst::ProcessCallbacks(float elapsed) // FUNCTION: SHH 0x10fc5000
{
	TAnimationAPI::TAnimationCallback* callback = m_pAnimationCallbackHead;
	while (callback)
	{
		callback->Update(elapsed);
		callback = callback->m_pNext;
	}
}



// Adds a callback that runs with every ProcessCallbacks(). The skeleton instance takes ownership and deletes it
// in its destructor.
void HavokAnimationAPI::THavokSkeletonInst::RegisterCallback(TAnimationAPI::TAnimationCallback* callback) // FUNCTION: SHH 0x10fc5040
{
	if (!m_pAnimationCallbackHead)
	{
		m_pAnimationCallbackHead = callback;
	}
	else
	{
		TAnimationAPI::TAnimationCallback* tail = m_pAnimationCallbackHead;
		while (tail->m_pNext)
		{
			tail = tail->m_pNext;
		}
		tail->m_pNext = callback;
	}
}


// Takes a callback off the list without deleting it. Only works if it is the first one in the list; any other
// stays registered.
void HavokAnimationAPI::THavokSkeletonInst::UnregisterCallback(TAnimationAPI::TAnimationCallback* callback) // FUNCTION: SHH 0x10fc5090
{
	if (m_pAnimationCallbackHead == callback)
	{
		m_pAnimationCallbackHead = m_pAnimationCallbackHead->m_pNext;
	}
	else
	{
		TAnimationAPI::TAnimationCallback* previous;
		TAnimationAPI::TAnimationCallback* current = m_pAnimationCallbackHead;
		previous = m_pAnimationCallbackHead;
		while (current)
		{
			if (current == callback)
			{
				// BUG: only the local pointer is updated, leaving the callback linked.
				previous = current->m_pNext; // RULE-EXCEPTION: R17, the original stores the successor in the local pointer.
				break;
			}
			previous = current;
			current = current->m_pNext;
		}
	}
}

// Reads the face's blend shape weights, nine per facial bone, from the bones' position, rotation and scale.
void HavokAnimationAPI::THavokSkeletonInst::GetFacialBlendWeights(int numBlendShapes, float* weights) // FUNCTION: SHH 0x10fc5100
{
	const hkArray<hkQsTransform>& poses = m_pHKPose->getPoseLocalSpace();



	int numMappedBlendShapes = m_pSkeletonData->GetNumBlendShapes();

	ASSERT(numMappedBlendShapes == numBlendShapes);
	s_TempWeights.SetLength(numBlendShapes, 0.0f);

	int weightIndex = 0;
	int numFacialWeightBones = m_pSkeletonData->GetNumFacialWeightBones();
	for (int i = 0; i < numFacialWeightBones; ++i)
	{
		unsigned short boneId = m_pSkeletonData->GetFacialWeightBoneId(i);
		const hkVector4& T = poses[boneId].getTranslation();
		const hkVector4& S = poses[boneId].getScale();
		float Tx = -T(0);
		float Sx = static_cast<float>(S(0) - 1.0);
		float Sy = static_cast<float>(S(1) - 1.0);
		float Sz = static_cast<float>(S(2) - 1.0);

		hkQuaternion hkQ; hkQ = poses[boneId].getRotation();
		TVector E; ExtractEulerFunc(kEulerRotationOrder_XYZ, hkQ, E);

		s_TempWeights.At(weightIndex++) = (Tx < 0.0) ? 0.0f : ((Tx > 1.0) ? 1.0f : Tx);
		s_TempWeights.At(weightIndex++) = (T(1) < 0.0) ? 0.0f : ((T(1) > 1.0) ? 1.0f : T(1));
		s_TempWeights.At(weightIndex++) = (T(2) < 0.0) ? 0.0f : ((T(2) > 1.0) ? 1.0f : T(2));
		s_TempWeights.At(weightIndex++) = (E.x < 0.0) ? 0.0f : ((E.x > 1.0) ? 1.0f : E.x);
		s_TempWeights.At(weightIndex++) = (E.y < 0.0) ? 0.0f : ((E.y > 1.0) ? 1.0f : E.y);
		s_TempWeights.At(weightIndex++) = (E.z < 0.0) ? 0.0f : ((E.z > 1.0) ? 1.0f : E.z);



		s_TempWeights.At(weightIndex++) = (Sx < 0.0) ? 0.0f : ((Sx > 1.0) ? 1.0f : Sx);
		s_TempWeights.At(weightIndex++) = (Sy < 0.0) ? 0.0f : ((Sy > 1.0) ? 1.0f : Sy);
		s_TempWeights.At(weightIndex++) = (Sz < 0.0) ? 0.0f : ((Sz > 1.0) ? 1.0f : Sz);

	}



	// Original quirk: clears numBlendShapes bytes rather than numBlendShapes floats.
	MemSet(weights, 0, numBlendShapes);
	for (int i = 0; i < numBlendShapes; ++i)
	{
		unsigned short mappedId = m_pSkeletonData->GetBlendShapeId(i);
		if (mappedId != 0xffff)
			weights[i] = s_TempWeights.At(mappedId);
	}
}
// Stores how each driver bone is rotated from its reference pose, scaled or moved, as the entry asks.
void HavokAnimationAPI::THavokSkeletonInst::GetPSDDriverBoneEulerAngles(const TRndBoneData* boneData, TRndPSDData* psdData) // FUNCTION: SHH 0x10fc59f0
{
	ASSERT(boneData != NULL && psdData != NULL);

	const hkArray<hkQsTransform>& poses = m_pHKPose->getPoseLocalSpace();

	unsigned int currentId = 0xffff;
	TVector euler(0.0f, 0.0f, 0.0f);

	for (int i = 0; i < psdData->m_numDriverBoneEntries; ++i)
	{
		float psdValue = 0.0f;
		if (m_pSkeletonData->GetNumMappedPSDDrivers() <= i)
		{
			psdData->SetPSDDriverBoneAngle(i, 0.0f);
			continue;
		}

		unsigned int driverId = psdData->m_pDriverBoneEntries[i].m_driverBoneID;
		TRndEulerRotOrder driverRotOrder = boneData->m_pBoneEulerRotOrders[driverId];
		unsigned char axisId = static_cast<unsigned char>(psdData->m_pDriverBoneEntries[i].m_axis);
		int hksId = m_pSkeletonData->GetMappedPSDDriverId(i);



		hkQuaternion refR;
		refR = m_pSkeletonData->GetHKSkeleton()->m_referencePose[hksId].getRotation();
		if (axisId <= RND_PSD_DRIVER_ROTATE_Z)
		{
			hkQuaternion curR;
			curR = poses[hksId].getRotation();


			hkQuaternion R;
			R.setInverseMul(refR, curR);

			ExtractEulerFunc(static_cast<TEulerRotationOrder>(driverRotOrder), R, euler);
			psdValue = euler[axisId];

		}
		else if (axisId <= RND_PSD_DRIVER_SCALE_Z)
		{
			const hkVector4& S = poses[hksId].getScale();
			psdValue = static_cast<float>(S(axisId - 3) - 1.0);


		}
		else if (axisId <= RND_PSD_DRIVER_TRANSLATE_Z)
		{
			const hkVector4& T = poses[hksId].getTranslation();
			psdValue = T(axisId - 6);

			if (axisId == RND_PSD_DRIVER_TRANSLATE_X)
				psdValue = -psdValue;


		}


		currentId = hksId;
		psdData->SetPSDDriverBoneAngle(i, psdValue);
	}
}














































// Sets a bone's position, rotation and scale relative to its parent. The bones below it move along.
void HavokAnimationAPI::THavokSkeletonInst::SetBoneTRSLocalSpace(int boneID, const TVector& T, const TQuat& R, const TVector& S) // FUNCTION: SHH 0x10fc5d40
{
	hkVector4 hkT(T.x, T.y, T.z, 0.0f);
	hkVector4 hkQ(R.x, R.y, R.z, -R.w);
	hkVector4 hkS(S.x, S.y, S.z, 0.0f);

	hkQsTransform hkQsT = m_pHKPose->getBoneLocalSpace(boneID);
	hkQsT.setTranslation(hkT);
	hkQsT.setRotation(hkQ);
	hkQsT.setScale(hkS);
	m_pHKPose->setBoneLocalSpace(boneID, hkQsT);
}
// Sets a bone's position, rotation and scale in model space. The bones below it move along.
void HavokAnimationAPI::THavokSkeletonInst::SetBoneTRSModelSpace(int boneID, const TVector& T, const TQuat& R, const TVector& S) // FUNCTION: SHH 0x10fc5fd0
{
	hkVector4 hkT(T.x, T.y, T.z, 0.0f);
	hkVector4 hkQ(R.x, R.y, R.z, -R.w);
	hkVector4 hkS(S.x, S.y, S.z, 0.0f);

	hkQsTransform hkQsT = m_pHKPose->getBoneModelSpace(boneID);
	hkQsT.setTranslation(hkT);
	hkQsT.setRotation(hkQ);
	hkQsT.setScale(hkS);
	m_pHKPose->setBoneModelSpace(boneID, hkQsT, hkaPose::PROPAGATE);
}

// Creates a mask with the named bones, all with the same weight from 0 to 1. The caller owns the mask.
HavokAnimationAPI::THavokTrackMask* HavokAnimationAPI::THavokSkeletonInst::CreateTrackMask(const TArray<TIDString>& boneNames, float weight) // FUNCTION: SHH 0x10fc6280
{
	int nameCount = boneNames.Length();
	THavokTrackMask* mask = new THavokTrackMask(nameCount, static_cast<unsigned char>(weight * 255.0));
	for (int i = 0; i < nameCount; ++i)
	{
		int boneIndex = GetBoneIndex(boneNames[i]);
		mask->m_BoneIndices[i] = boneIndex;
	}
	BubbleUpSortTrackMask(mask);
	return mask;
}




// Creates a mask with the named bones, each with its own weight. A weight is stored at the position of its bone
// index, not of its entry, so this only works if the names follow the skeleton's order from bone 0 on.
HavokAnimationAPI::THavokTrackMask* HavokAnimationAPI::THavokSkeletonInst::CreateTrackMask(const TArray<TIDString>& boneNames, const TArray<float>& boneWeights) // FUNCTION: SHH 0x10fc6380
{
	int nameCount = boneNames.Length();
	int weightCount = boneWeights.Length();

	ASSERT(nameCount == weightCount);

	THavokTrackMask* mask = new THavokTrackMask(nameCount, 0);
	for (int i = 0; i < nameCount; ++i)
	{
		int boneIndex = GetBoneIndex(boneNames[i]);
		mask->m_BoneIndices[i] = boneIndex;
		mask->m_TrackWeights[boneIndex] = static_cast<unsigned char>(boneWeights[i] * 255.0);
	}
	BubbleUpSortTrackMask(mask);
	return mask;
}



// Creates a mask from bone indices and their weights. As above, the weights are stored by bone index, so the
// list should hold all bones in order.
HavokAnimationAPI::THavokTrackMask* HavokAnimationAPI::THavokSkeletonInst::CreateTrackMask(int numTracks, const int* boneIndices, const float* blendWeights) // FUNCTION: SHH 0x10fc64f0
{
	THavokTrackMask* pTrackMask = new THavokTrackMask(numTracks, 0);
	for (int i = 0; i < numTracks; ++i)
	{
		pTrackMask->m_BoneIndices[i] = boneIndices[i];
		pTrackMask->m_TrackWeights[boneIndices[i]] = static_cast<unsigned char>(blendWeights[i] * 255.0);
	}
	BubbleUpSortTrackMask(pTrackMask);
	return pTrackMask;
}




// Creates a mask with one entry per bone of the skeleton. The weights are stored by bone index, so boneIndices
// should be in order.
HavokAnimationAPI::THavokTrackMask* HavokAnimationAPI::THavokSkeletonInst::CreateTrackMask(const int* boneIndices, const float* blendWeights) // FUNCTION: SHH 0x10fc65f0
{
	int numTracks = GetNumBones();
	THavokTrackMask* mask = new THavokTrackMask(numTracks, 0);
	for (int i = 0; i < numTracks; ++i)
	{
		mask->m_BoneIndices[i] = boneIndices[i];
		mask->m_TrackWeights[boneIndices[i]] = static_cast<unsigned char>(blendWeights[i] * 255.0);
	}
	BubbleUpSortTrackMask(mask);
	return mask;
}


// Replaces all weights of a mask. They must be in the order of the mask's entries, which are sorted by bone
// index.
void HavokAnimationAPI::THavokSkeletonInst::UpdateTrackMask(void* hTrackMask, const float* blendWeights) // FUNCTION: SHH 0x10fc6710
{
	THavokTrackMask* mask = static_cast<THavokTrackMask*>(hTrackMask);
	ASSERT(mask != NULL);
	for (int i = 0; i < mask->m_NumTracks; ++i)
		mask->m_TrackWeights[i] = static_cast<unsigned char>(blendWeights[i] * 255.0);
}




// Multiplies the weights of the listed bones by a factor. The bone index is used directly as the position in
// the mask.
void HavokAnimationAPI::THavokSkeletonInst::UpdateTrackMask(void* hTrackMask, int numBones, const int* boneIndices, float weight) // FUNCTION: SHH 0x10fc67a0
{
	THavokTrackMask* mask = static_cast<THavokTrackMask*>(hTrackMask);

	ASSERT(mask != NULL);
	ASSERT(numBones <= mask->m_NumTracks);
	for (int i = 0; i < numBones; ++i)
	{
		mask->m_TrackWeights[boneIndices[i]] *= weight;
	}
}



// Returns a bone's current transform relative to its parent, for reading only.
const hkQsTransform& HavokAnimationAPI::THavokSkeletonInst::GetBonePoseLocalSpace(int boneIndex) const // FUNCTION: SHH 0x10fc6870
{
	return m_pHKPose->getBoneLocalSpace(boneIndex);
}
// Returns a bone's current transform in model space, for reading only.
const hkQsTransform& HavokAnimationAPI::THavokSkeletonInst::GetBonePoseModelSpace(int boneIndex) const // FUNCTION: SHH 0x10fc6890
{
	return m_pHKPose->getBoneModelSpace(boneIndex);
}
// Returns a bone's local transform for changing it in place. The bones below it move along.
hkQsTransform& HavokAnimationAPI::THavokSkeletonInst::AccessBonePoseLocalSpace(int boneIndex) // FUNCTION: SHH 0x10fc68f0
{
	return m_pHKPose->accessBoneLocalSpace(boneIndex);
}





// Returns a bone's model-space transform for changing it in place. propagateOrNot decides whether the bones
// below it move along.
hkQsTransform& HavokAnimationAPI::THavokSkeletonInst::AccessBonePoseModelSpace(int boneIndex, int propagateOrNot) // FUNCTION: SHH 0x10fc6910
{
	return m_pHKPose->accessBoneModelSpace(boneIndex, static_cast<hkaPose::PropagateOrNot>(propagateOrNot));
}
// Replaces a bone's transform relative to its parent. The bones below it move along.
void HavokAnimationAPI::THavokSkeletonInst::SetBonePoseLocalSpace(int boneIndex, const hkQsTransform& transform) // FUNCTION: SHH 0x10fc6930
{
	m_pHKPose->setBoneLocalSpace(boneIndex, transform);
}





// Replaces a bone's transform in model space. propagateOrNot decides whether the bones below it move along.
void HavokAnimationAPI::THavokSkeletonInst::SetBonePoseModelSpace(int boneIndex, const hkQsTransform& transform, int propagateOrNot) // FUNCTION: SHH 0x10fc6990
{
	m_pHKPose->setBoneModelSpace(boneIndex, transform, static_cast<hkaPose::PropagateOrNot>(propagateOrNot));
}























// Fixes the model-space transforms of the direct children, so that they stay in place when this bone is moved.
inline void hkaPose::makeFirstChildrenModelSpace(int boneIdx) const // FUNCTION: SHH 0x10fca4b0
{
	const int numBones = m_skeleton->m_numBones;
	for (int childIdx = boneIdx + 1; childIdx < numBones; ++childIdx)
	{
		const short parentIdx = m_skeleton->m_parentIndices[childIdx];
		if (parentIdx == boneIdx)
		{
			getBoneModelSpace(childIdx);
			m_boneFlags[childIdx] = F_BONE_LOCAL_DIRTY;
			m_localInSync = false;
		}
	}
}



















// Sets a bone's transform in model space. With PROPAGATE, all bones below it move along; with DONT_PROPAGATE,
// they stay where they are.
inline void hkaPose::setBoneModelSpace(int boneIdx, const hkQsTransform& transform, PropagateOrNot propagateOrNot) { if (propagateOrNot == DONT_PROPAGATE) makeFirstChildrenModelSpace(boneIdx); else makeAllChildrenLocalSpace(boneIdx); m_modelPose[boneIdx] = transform; m_boneFlags[boneIdx] = F_BONE_LOCAL_DIRTY; m_localInSync = false; } // FUNCTION: SHH 0x10fca430






class hkaAnimationControl;











































// Allocates a pose for the skeleton. The transforms are not set, and neither local nor model space counts as up
// to date.
inline hkaPose::hkaPose(const hkaSkeleton* skeleton) // FUNCTION: SHH 0x10fcc670
	: m_skeleton(skeleton), m_modelInSync(false), m_localInSync(false)
{
	int numBones = m_skeleton->m_numBones;
	m_modelPose.setSize(numBones);
	m_localPose.setSize(numBones);
	m_boneFlags.setSize(numBones);
}
// Sorts the entries of a mask by bone index. UpdateTrackMask() searches such a list faster.
void HavokAnimationAPI::THavokSkeletonInst::BubbleUpSortTrackMask(THavokTrackMask* pTrackMask) // FUNCTION: SHH 0x10fc69c0
{
	for (int i = 0; i < pTrackMask->m_NumTracks - 1; ++i)
	{
		for (int j = i + 1; j < pTrackMask->m_NumTracks; ++j)
		{
			if (pTrackMask->m_BoneIndices[i] > pTrackMask->m_BoneIndices[j])
			{
				int trackIndex = pTrackMask->m_BoneIndices[i];
				pTrackMask->m_BoneIndices[i] = pTrackMask->m_BoneIndices[j];
				pTrackMask->m_BoneIndices[j] = trackIndex;
// FUNCTION: SHH 0x10fcae50 ??C?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@QAEPBUTHavokSkeletonData@HavokAnimationAPI@@XZ
				unsigned char trackWeight = pTrackMask->m_TrackWeights[i];
				pTrackMask->m_TrackWeights[i] = pTrackMask->m_TrackWeights[j];
				pTrackMask->m_TrackWeights[j] = trackWeight;
			}
		}
	}
}


// FUNCTION: SHH 0x10fcb550 ??0?$TArray@PAVhkaAnimationBinding@@@@QAE@XZ
// FUNCTION: SHH 0x10fcb5d0 ??1?$TArray@PAVhkaAnimationBinding@@@@UAE@XZ
// FUNCTION: SHH 0x10fcb6c0 ?Clear@?$TArray@PAVhkaAnimationBinding@@@@QAEXXZ
// FUNCTION: SHH 0x10fcb740 ?OnHeapSwitch@?$TArray@PAVhkaAnimationBinding@@@@UAEXXZ
// FUNCTION: SHH 0x10fcb780 ?OnHeapReset@?$TArray@PAVhkaAnimationBinding@@@@UAEXXZ
// FUNCTION: SHH 0x10fcb840 ?Add@?$TArray@PAVhkaAnimationBinding@@@@QAEHABQAVhkaAnimationBinding@@@Z
// FUNCTION: SHH 0x10fcbeb0 ??0?$TArray@UTMatrix4@@@@QAE@XZ
// FUNCTION: SHH 0x10fcc020 ?OnHeapSwitch@?$TArray@UTMatrix4@@@@UAEXXZ
// FUNCTION: SHH 0x10fccb30 ??_G?$TArray@PAVhkaAnimationBinding@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fcd1d0 ?At@?$TArray@PAVhkaAnimationBinding@@@@QAEAAPAVhkaAnimationBinding@@H@Z
// FUNCTION: SHH 0x10fcd2c0 ?Expand@?$TArray@PAVhkaAnimationBinding@@@@AAEXH@Z
// FUNCTION: SHH 0x10fcd360 ?MoveToNewBuffer@?$TArray@PAVhkaAnimationBinding@@@@AAEXXZ
// FUNCTION: SHH 0x10fcd680 ?At@?$TArray@UTMatrix4@@@@QBEABUTMatrix4@@H@Z
// FUNCTION: SHH 0x10fcd940 ?Expand@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@AAEXH@Z
// FUNCTION: SHH 0x10fcde30 ?SetAllocLength@?$TArray@PAVhkaAnimationBinding@@@@QAEXH@Z
// FUNCTION: SHH 0x10fcdfe0 ?Allocate@?$TArray@PAVhkaAnimationBinding@@@@CAPAPAVhkaAnimationBinding@@H@Z
// FUNCTION: SHH 0x10fce2c0 ?SetAllocLength@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@QAEXH@Z
// FUNCTION: SHH 0x10fce570 ?Erase@?$TArray@PAVhkaAnimationBinding@@@@QAEXPAPAVhkaAnimationBinding@@0@Z
// FUNCTION: SHH 0x10fce870 ??0?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@QAE@XZ
// FUNCTION: SHH 0x10fce8f0 ?OnHeapSwitch@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@UAEXXZ
// FUNCTION: SHH 0x10fce930 ?OnHeapReset@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@UAEXXZ
// FUNCTION: SHH 0x10fce9f0 ??_E?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@UAEPAXI@Z
// FUNCTION: SHH 0x10fcea30 ??1?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@UAE@XZ
// FUNCTION: SHH 0x10fcb0b0 ??0?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@QAE@XZ
// FUNCTION: SHH 0x10fcb130 ??1?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@UAE@XZ
// FUNCTION: SHH 0x10fcb240 ?Clear@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@QAEXXZ
// FUNCTION: SHH 0x10fcb2e0 ?OnHeapSwitch@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@UAEXXZ
// FUNCTION: SHH 0x10fcb320 ?OnHeapReset@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@UAEXXZ
// FUNCTION: SHH 0x10fcb400 ?Add@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@QAEHABU?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@Z
// FUNCTION: SHH 0x10fcb9a0 ??0?$TArray@UTAnimCameraInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10fcba20 ??1?$TArray@UTAnimCameraInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10fcbb20 ?Clear@?$TArray@UTAnimCameraInfo@@@@QAEXXZ
// FUNCTION: SHH 0x10fcbbb0 ?OnHeapSwitch@?$TArray@UTAnimCameraInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10fcbbf0 ?OnHeapReset@?$TArray@UTAnimCameraInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10fcbcc0 ?Add@?$TArray@UTAnimCameraInfo@@@@QAEHABUTAnimCameraInfo@@@Z
// FUNCTION: SHH 0x10fcbf30 ??1?$TArray@UTMatrix4@@@@UAE@XZ
// FUNCTION: SHH 0x10fcc060 ?OnHeapReset@?$TArray@UTMatrix4@@@@UAEXXZ
// FUNCTION: SHH 0x10fccaf0 ??_G?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fccb70 ??_E?$TArray@UTAnimCameraInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fccbb0 ??_E?$TArray@UTMatrix4@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fcce80 ?At@?$TArray@UTAnimationRep@TAnimationAPI@@@@QBEABUTAnimationRep@TAnimationAPI@@H@Z
// FUNCTION: SHH 0x10fccf70 ?At@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@QAEAAU?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@H@Z
// FUNCTION: SHH 0x10fcd060 ?Expand@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@AAEXH@Z
// FUNCTION: SHH 0x10fcd100 ?MoveToNewBuffer@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@AAEXXZ
// FUNCTION: SHH 0x10fcd410 ?At@?$TArray@UTAnimCameraInfo@@@@QBEABUTAnimCameraInfo@@H@Z
// FUNCTION: SHH 0x10fcd500 ?Expand@?$TArray@UTAnimCameraInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10fcd5a0 ?MoveToNewBuffer@?$TArray@UTAnimCameraInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10fcd620 ??$Destroy@PAUTAnimCameraInfo@@@opt@@YAXPAUTAnimCameraInfo@@0@Z
// FUNCTION: SHH 0x10fcdbc0 ?SetAllocLength@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10fcdde0 ?Allocate@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@CAPAU?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@H@Z
// FUNCTION: SHH 0x10fce030 ?SetAllocLength@?$TArray@UTAnimCameraInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10fce1a0 ?Allocate@?$TArray@UTAnimCameraInfo@@@@CAPAUTAnimCameraInfo@@H@Z
// FUNCTION: SHH 0x10fce470 ?Erase@?$TArray@U?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@@@QAEXPAU?$TResource@$$CBUTHavokSkeletonData@HavokAnimationAPI@@@@0@Z
// FUNCTION: SHH 0x10fce650 ?Erase@?$TArray@UTAnimCameraInfo@@@@QAEXPAUTAnimCameraInfo@@0@Z
// FUNCTION: SHH 0x10fca5e0 ??1TAnimCameraInfo@@QAE@XZ
// FUNCTION: SHH 0x10fcd860 ?Erase@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@QAEXPAP6AXABUTMatrix4@@AAUTVector@@@Z2@Z
// FUNCTION: SHH 0x10fce1f0 ??$UninitializedCopy@PAUTAnimCameraInfo@@PAU1@@opt@@YAXPAUTAnimCameraInfo@@00@Z
// FUNCTION: SHH 0x10fce740 ?Allocate@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@CAPAP6AXABUTMatrix4@@AAUTVector@@@ZH@Z
// FUNCTION: SHH 0x10fce790 ??$MoveOpt@PAUTAnimCameraInfo@@PAU1@@detail@opt@@YAXPAUTAnimCameraInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10fcc120 ?SetLength@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@QAEXHABQ6AXABUTMatrix4@@AAUTVector@@@Z@Z
// FUNCTION: SHH 0x10fcd770 ?At@?$TArray@P6AXABUTMatrix4@@AAUTVector@@@Z@@QAEAAP6AXABUTMatrix4@@AAUTVector@@@ZH@Z
// FUNCTION: SHH 0x10fc9c90 ?setMul4@hkVector4@@QAEXMABV1@@Z
// FUNCTION: SHH 0x10fc9d40 ?setInterpolate4@hkVector4@@QAEXABV1@0M@Z
// FUNCTION: SHH 0x10fc9ef0 ?dot4@hkVector4@@QBEMABV1@@Z
// FUNCTION: SHH 0x10fca840 ?subMul4@hkVector4@@QAEXMABV1@@Z
// FUNCTION: SHH 0x10fca320 ??1hkaPose@@QAE@XZ
// FUNCTION: SHH 0x10fc99e0 ?setZero@hkQsTransform@@QAEXXZ // FUNCTION: SHH 0x10fc9b00 ?setInterpolate4@hkQsTransform@@QAEXABV1@0M@Z // FUNCTION: SHH 0x10fc9f50 ?blendAddMul@hkQsTransform@@QAEXABV1@M@Z // FUNCTION: SHH 0x10fcafb0 ??4?$hkArray@VhkQsTransform@@@@QAEAAV0@ABV0@@Z // FUNCTION: SHH 0x10fccbf0 ??_GhkaPose@@QAEPAXI@Z
// FUNCTION: SHH 0x10fca5c0 ??1hkaDefaultChunkCacheCinfo@@QAE@XZ
// FUNCTION: SHH 0x10fcc220 ??1?$hkArray@M@@QAE@XZ
// FUNCTION: SHH 0x10fcc240 ??1?$hkArray@PBVhkaAnimationControl@@@@QAE@XZ
// FUNCTION: SHH 0x10fcc7d0 ?setSize@?$hkArray@VhkQsTransform@@@@QAEXH@Z
// FUNCTION: SHH 0x10fcab60 ??1?$hkLocalArray@VhkQsTransform@@@@QAE@XZ
// FUNCTION: SHH 0x10fcabd0 ??0?$hkLocalArray@M@@QAE@H@Z
// FUNCTION: SHH 0x10fcaca0 ??1?$hkLocalArray@M@@QAE@XZ
// FUNCTION: SHH 0x10fcad10 ??0?$hkLocalArray@PBVhkaAnimationControl@@@@QAE@H@Z
// FUNCTION: SHH 0x10fcade0 ??1?$hkLocalArray@PBVhkaAnimationControl@@@@QAE@XZ
// FUNCTION: SHH 0x10fcca50 ??$hkDeallocateStack@M@@YAXPAM@Z
// FUNCTION: SHH 0x10fccaa0 ??$hkDeallocateStack@PBVhkaAnimationControl@@@@YAXPAPBVhkaAnimationControl@@@Z
// FUNCTION: SHH 0x10fcccb0 ?reserve@?$hkArray@UhkaChunkPoolCinfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10fccd30 ?releaseMemory@?$hkArray@UhkaChunkPoolCinfo@@@@IAEXXZ
// FUNCTION: SHH 0x10fcce20 ?releaseMemory@?$hkArray@C@@IAEXXZ
// FUNCTION: SHH 0x10fccda0 ?reserve@?$hkArray@VhkQsTransform@@@@QAEXH@Z
// FUNCTION: SHH 0x10fcd9e0 ?reserve@?$hkArray@M@@QAEXH@Z
// FUNCTION: SHH 0x10fcda60 ?releaseMemory@?$hkArray@M@@IAEXXZ
// FUNCTION: SHH 0x10fcdad0 ?reserve@?$hkArray@PBVhkaAnimationControl@@@@QAEXH@Z
// FUNCTION: SHH 0x10fcdb50 ?releaseMemory@?$hkArray@PBVhkaAnimationControl@@@@IAEXXZ
// FUNCTION: SHH 0x10fcc3b0 ??$Delete@VhkaAnimationBinding@@@operator_new@@YAXPAVhkaAnimationBinding@@@Z
// FUNCTION: SHH 0x10fcc490 ??$Instantiate@VhkaAnimatedSkeleton@@PBVhkaSkeleton@@@operator_new@@YAPAVhkaAnimatedSkeleton@@AAPBVhkaSkeleton@@@Z
// FUNCTION: SHH 0x10fcc540 ??3hkaAnimatedSkeleton@@SAXPAX@Z
// FUNCTION: SHH 0x10fcc590 ??$Instantiate@VhkaPose@@PBVhkaSkeleton@@@operator_new@@YAPAVhkaPose@@AAPBVhkaSkeleton@@@Z
// FUNCTION: SHH 0x10fcc630 ??3hkaPose@@SAXPAX@Z
// FUNCTION: SHH 0x10fcc8f0 ??$Delete@VhkaPose@@@operator_new@@YAXPAVhkaPose@@@Z
// FUNCTION: SHH 0x10fcc400 ??$Instantiate@VhkaAnimationBinding@@@operator_new@@YAPAVhkaAnimationBinding@@XZ
// FUNCTION: SHH 0x10fcca00 ??3hkaAnimationControl@@SAXPAX@Z
// FUNCTION: SHH 0x10fcc930 ??$Instantiate@VhkaDefaultAnimationControl@@PAVhkaAnimationBinding@@@operator_new@@YAPAVhkaDefaultAnimationControl@@AAPAVhkaAnimationBinding@@@Z
// FUNCTION: SHH 0x10fca790 ?setInverseMul@hkQuaternion@@QAEXABV1@0@Z
// FUNCTION: SHH 0x10fcc260 ??$Instantiate@VhkaDefaultChunkCache@@UhkaDefaultChunkCacheCinfo@@@operator_new@@YAPAVhkaDefaultChunkCache@@AAUhkaDefaultChunkCacheCinfo@@@Z
// FUNCTION: SHH 0x10fcc310 ??3hkaChunkCache@@SAXPAX@Z
// FUNCTION: SHH 0x10fcc360 ??$Delete@VhkaDefaultChunkCache@@@operator_new@@YAXPAVhkaDefaultChunkCache@@@Z
// FUNCTION: SHH 0x10fca930 ??C?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@QAEPAUTHavokAnimData@HavokAnimationAPI@@XZ
