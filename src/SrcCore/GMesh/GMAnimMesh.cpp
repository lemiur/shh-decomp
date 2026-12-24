// include: c:\slayer\PC\slayer\engine\eanimation
// include: c:\slayer\pc\slayer\engine\egraphics\geometry
#include "RenderAPI.h"
#include "GMMesh.h"
#include "StdDynArray.hpp"
#include <SceneBoneAnimAPI.h>
#include "GMAnimMesh.h"
#include "GMAttachment.h"
#include "GMBoneGroup.h"
#include "StdTimer.h"
#include "StdTime.h"
#include "../../Slayer/Tools/HavokTools/BoneGroupFileNames.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
TAnimPlayState& TAnimPlayState::operator=(const TAnimPlayState& in) // FUNCTION: SHH 0x10bed460
{
	m_numAnimations = in.m_numAnimations;
	m_looping = in.m_looping;
	for (int i = 0; i < m_numAnimations; ++i)
	{
		m_entries[i] = in.m_entries[i];
	}
	return *this;
}
// Empties the list of playing animations and gives each entry normal speed and no weight.
void TAnimPlayState::Reset() // FUNCTION: SHH 0x10bed4e0 // Awaiting byte verification of the resource handle assignment.
{
	enum { MaxAnimations = sizeof(m_entries) / sizeof(m_entries[0]) };

	m_looping = true;
	m_numAnimations = 0;
	for (int i = 0; i < MaxAnimations; ++i)
	{
		m_entries[i].m_time = 0.0f;
		m_entries[i].m_speed = 1.0f;
		m_entries[i].m_weight = 0.0f;
		m_entries[i].m_animation = TResource<HavokAnimationAPI::THavokAnimData>();
		m_entries[i].m_startTime = 0.0f;
		m_entries[i].m_endTime = 0.0f;
		m_entries[i].m_additive = false;
		m_entries[i].m_syncToDriver = false;
	}
}
// Ends all fade-outs at once.
void TAnimFadeOutBuffer::Reset() // FUNCTION: SHH 0x10bed5d0
{
	for (int i = 0; i < 32; ++i)
	{
		m_fadeEntries[i].m_fadeWeight = 0.0f;
	}
	for (int i = 0; i < 32; ++i)
	{
		m_entries[i].m_weight = 0.0f;
	}
}

bool g_bHackForceProceduralFacial = false;



















// The original defines this constructor in StdDynArray.hpp (X360 line 61). Its body there reorders the optimised
// MXML::ReadNodes, so the instance this object owns is defined here.
template <class T>
inline TArray<T>::TArray(int length, const T& initialValueForAllElements) : maxItem(0), nItem(0), pData(0)
{
	SetLength(length, initialValueForAllElements);
}

// Returns the entry to use for a new fade-out: the first free one, or else the one with the least effect.
int TAnimFadeOutBuffer::FindLeastInfluentialIndex() // FUNCTION: SHH 0x10bed650
{
	float fLowestInfluence = 1.0e38f;
	int lowestIndex = -1;
	enum { MaxAnimations = sizeof(m_entries) / sizeof(m_entries[0]) };
	for (int i = 0; i < MaxAnimations; ++i)
	{
		if (!m_fadeEntries[i].IsActive())
		{
			return i;
		}

		float influence = m_fadeEntries[i].m_fadeWeight * m_entries[i].m_weight;
		if (influence < fLowestInfluence)
		{
			fLowestInfluence = influence;
			lowestIndex = i;
		}
	}

	ASSERT(lowestIndex != -1);

	return lowestIndex;
}

// Returns the fading animation with the most effect on the pose, or -1 when nothing is fading.
int TAnimFadeOutBuffer::FindMostInfluentialIndex() // FUNCTION: SHH 0x10bed750 // Retail computes both array indices before loading their weights.
{
	enum { MaxAnimations = sizeof(m_entries) / sizeof(m_entries[0]) };
	float bestWeight = 0.0f;
	int selectedIndex = -1;

	for (int i = 0; i < MaxAnimations; ++i)
	{
		float influence = m_fadeEntries[i].m_fadeWeight * m_entries[i].m_weight;
		if (influence > bestWeight)
		{
			bestWeight = influence;
			selectedIndex = i;
		}
	}
	return selectedIndex;
}
// Stops the slot's animations and fades, frees its bone masks and leaves it inactive.
void TAnimSlot::Reset() // FUNCTION: SHH 0x10bed7e0
{
	enum { FacialBoneGroupCount = sizeof(m_boneGroupFacial) / sizeof(m_boneGroupFacial[0]) };

	m_playstate.Reset();
	m_fadeOutBuffer.Reset();
	m_identityTrackMask = false;
	m_stateIsTweening = false;
	m_stateTweenWeight = 0.0f;
	if (!m_boneGroup)
	{
		m_boneGroup = 0; // The original repeats the null assignment.
		for (int i = 0; i < FacialBoneGroupCount; ++i)
		{
			m_boneGroupFacial[i] = 0;
		}
		m_boneGroupId = -2;
	}
	if (m_boneGroup)
	{
		TAnimationAPI::ReleaseBoneGroup(m_boneGroup);
		m_boneGroup = 0;
	}
	for (int i = 0; i < FacialBoneGroupCount; ++i)
	{
		if (m_boneGroupFacial[i])
		{
			TAnimationAPI::ReleaseBoneGroup(m_boneGroupFacial[i]);
			m_boneGroupFacial[i] = 0;
		}
	}
	m_active = false;
	m_tweenInOutWeight = 0.0f;
}
// Frees the bone masks that are not on the global heap. Without its body mask the slot becomes inactive.
void TAnimSlot::OnMapUnload() // FUNCTION: SHH 0x10bed920 // Awaiting byte verification through the compile junction.
{
	enum { FacialBoneGroupCount = sizeof(m_boneGroupFacial) / sizeof(m_boneGroupFacial[0]) };

	if (m_boneGroup && !Mem_DataIsInGlobalHeap(m_boneGroup))
	{
		TAnimationAPI::ReleaseBoneGroup(m_boneGroup);
		m_boneGroupId = -2;
		m_boneGroup = 0;
		m_active = false;
	}

	for (int i = 0; i < FacialBoneGroupCount; ++i)
	{
		if (m_boneGroupFacial[i] && !Mem_DataIsInGlobalHeap(m_boneGroupFacial[i]))
		{
			TAnimationAPI::ReleaseBoneGroup(m_boneGroupFacial[i]);
			m_boneGroupFacial[i] = 0;
		}
	}
}






#define MAX_BONE_COUNT 512
void TAnimSlot::SetFullBoneGroup(TGMAnimMesh* pMesh, TArray<TAnimSlot>& dSlots) // FUNCTION: SHH 0x10beda00
{
	if (m_boneGroupId == -2)
	{
		m_boneGroupId = 0;

		int boneCount = TAnimationAPI::Skel_GetBoneCount(pMesh->m_pSkeletonState->GetInstanceData());

		TArray<int> boneIndices(boneCount);
		for (int bi = 0; bi < boneCount; ++bi)
		{
			boneIndices[bi] = bi;
		}

		TArray<float> boneWeights(boneCount, 1.0f);

		m_boneGroup = TAnimationAPI::Skel_DefineBoneGroup(pMesh->m_pSkeletonState->GetInstanceData(), boneIndices.Data(), boneWeights.Data());


		m_boneGroupFacial[0] = CreateFullBoneGroupHND(CBG_EYEBALLS, pMesh);
		m_boneGroupFacial[1] = CreateFullBoneGroupHND(CBG_EYEBROWS, pMesh);
		m_boneGroupFacial[2] = CreateFullBoneGroupHND(CBG_EYES, pMesh);
		m_boneGroupFacial[3] = CreateFullBoneGroupHND(CBG_MOUTH, pMesh);
		m_boneGroupFacial[4] = CreateFullBoneGroupHND(CBG_HEAD, pMesh);
	}


	bool containsSecondary = false;
	for (int i = 1; i < dSlots.Length(); ++i)
	{
		if (dSlots[i].m_active)
		{
			containsSecondary = true;
			break;
		}
	}

	if (m_identityTrackMask && !containsSecondary)
		return;

	m_updateTrackMask = false;


	int boneCount = TAnimationAPI::Skel_GetBoneCount(pMesh->m_pSkeletonState->GetInstanceData());
	ASSERT(boneCount < MAX_BONE_COUNT);
	float boneWeights[MAX_BONE_COUNT];
	for (int i = 0; i < boneCount; ++i)
		boneWeights[i] = 1.0f;
	m_updateTrackMask = true;
	TAnimationAPI::Skel_UpdateBoneGroup(pMesh->m_pSkeletonState->GetInstanceData(), m_boneGroup, boneWeights);
}

// Updates the full-body mask: bones that active higher slots animate lose weight to those slots.
void TAnimSlot::SetOrUpdateFullBoneGroup(TGMAnimMesh* pMesh, TArray<TAnimSlot>& dSlots) // FUNCTION: SHH 0x10beddb0
{
	if (m_boneGroupId == -2)
	{
		m_boneGroupId = 0;

		int boneCount = TAnimationAPI::Skel_GetBoneCount(pMesh->m_pSkeletonState->GetInstanceData());
		TArray<int> boneIndices(boneCount);
		for (int bi = 0; bi < boneCount; ++bi)
		{
			boneIndices[bi] = bi;
		}

		TArray<float> boneWeights(boneCount, 1.0f);
		m_boneGroup = TAnimationAPI::Skel_DefineBoneGroup(pMesh->m_pSkeletonState->GetInstanceData(), boneIndices.Data(), boneWeights.Data());


		m_boneGroupFacial[0] = CreatePartialBoneGroupHND(CBG_EYEBALLS, pMesh);
		m_boneGroupFacial[1] = CreatePartialBoneGroupHND(CBG_EYEBROWS, pMesh);
		m_boneGroupFacial[2] = CreatePartialBoneGroupHND(CBG_EYES, pMesh);
		m_boneGroupFacial[3] = CreatePartialBoneGroupHND(CBG_MOUTH, pMesh);
		m_boneGroupFacial[4] = CreatePartialBoneGroupHND(CBG_HEAD, pMesh);
	}



	bool containsSecondary = false;
	for (int i = 1; i < dSlots.Length(); ++i)
	{
		if (dSlots[i].m_active)
		{
			containsSecondary = true;
			break;
		}
	}
	if (m_identityTrackMask && !containsSecondary)
		return;

	m_updateTrackMask = false;



	int boneCount = TAnimationAPI::Skel_GetBoneCount(pMesh->m_pSkeletonState->GetInstanceData());
	ASSERT(boneCount < MAX_BONE_COUNT);
	float boneWeights[MAX_BONE_COUNT];
	for (int i = 0; i < boneCount; ++i)
		boneWeights[i] = 1.0f;
	if (containsSecondary)
	{
		for (int i = 1; i < dSlots.Length(); ++i)
		{

			if (dSlots[i].m_active)
			{
				const TCBoneAnimTarget& secBoneGroup = pMesh->m_pBoneGroups[dSlots[i].GetBoneGroupId()];

				float totalSecondaryNonAdditiveWeight = 0.0f;




				for (int j = 0; j < dSlots[i].GetPlayState().m_numAnimations; ++j)
					if (!dSlots[i].GetPlayState().m_entries[j].m_additive)
						totalSecondaryNonAdditiveWeight += dSlots[i].GetPlayState().m_entries[j].m_weight * (dSlots[i].m_stateTweenWeight) * dSlots[i].m_tweenInOutWeight;

				for (int j = 0; j < MAX_SLOT_ANIM; ++j)
					if (dSlots[i].GetFadeOutBuffer().m_fadeEntries[j].IsActive() && !dSlots[i].GetFadeOutBuffer().m_entries[j].m_additive)
						totalSecondaryNonAdditiveWeight += dSlots[i].GetFadeOutBuffer().m_entries[j].m_weight * dSlots[i].GetFadeOutBuffer().m_fadeEntries[j].m_fadeWeight * dSlots[i].m_tweenInOutWeight;







				for (int j = 0; j < secBoneGroup.m_nBones; ++j)
				{


					ASSERT((secBoneGroup.m_bones[j] >= 0) && (secBoneGroup.m_bones[j] < MAX_BONE_COUNT));
					boneWeights[secBoneGroup.m_bones[j]] = MClamp(boneWeights[secBoneGroup.m_bones[j]] - totalSecondaryNonAdditiveWeight, 0.0f, 1.0f);

				}
			}
		}
		m_identityTrackMask = false;
	}
	else
	{
		m_identityTrackMask = true;
	}

	m_updateTrackMask = true;
	TAnimationAPI::Skel_UpdateBoneGroup(pMesh->m_pSkeletonState->GetInstanceData(), m_boneGroup, boneWeights);
}

// Sets the slot's bone group for good. The masks made here limit no animation, as all their weights are 1.
void TAnimSlot::SetPartialBoneGroup(int id, TGMAnimMesh* pMesh) // FUNCTION: SHH 0x10bee630
{
	ASSERT(pMesh->m_pBoneGroups.Length() > 0);

	ASSERT(m_boneGroupId != -1);
	if (m_boneGroupId != -2)
	{

		ASSERTMSG(m_boneGroupId == id, TString("You can't dynamically change the bone group for a slot!"));
		return;
	}


	m_boneGroupId = id;

	m_boneGroup = CreatePartialBoneGroupHND(id, pMesh);
	m_boneGroupFacial[0] = CreatePartialBoneGroupHND(CBG_EYEBALLS, pMesh);
	m_boneGroupFacial[1] = CreatePartialBoneGroupHND(CBG_EYEBROWS, pMesh);
	m_boneGroupFacial[2] = CreatePartialBoneGroupHND(CBG_EYES, pMesh);
	m_boneGroupFacial[3] = CreatePartialBoneGroupHND(CBG_MOUTH, pMesh);
	m_boneGroupFacial[4] = CreatePartialBoneGroupHND(CBG_HEAD, pMesh);

	m_identityTrackMask = true;
	m_updateTrackMask = false;
}









































































// Moves the slot's current animations to the fade-out buffer and empties its play state. They fade to zero over
// fadeLength seconds, and speedmod scales their speed meanwhile. In a full buffer, an animation takes the place
// of the least visible one, or is dropped if it has no more effect than that one.
void TAnimSlot::FadeOutPlayingAnims(float fadeLength, float speedmod) // FUNCTION: SHH 0x10bee840
{
	float fadeRate = 1.0 / fadeLength;
	for (int i = 0; i < 32; ++i)
	{
		if (m_fadeOutBuffer.m_fadeEntries[i].IsActive())
			m_fadeOutBuffer.m_fadeEntries[i].m_fadeRate = fadeRate;
	}
	m_stateTweenWeight = MMax(m_stateTweenWeight, 0.01f);
	float tweenFadeRate = m_stateTweenWeight * fadeRate;
	for (int j = 0; j < m_playstate.m_numAnimations; ++j)
	{
		int index = m_fadeOutBuffer.FindLeastInfluentialIndex();
		float influence = m_fadeOutBuffer.m_fadeEntries[index].m_fadeWeight * m_fadeOutBuffer.m_entries[index].m_weight;
		if (m_playstate.m_entries[j].m_weight > MMax(0.0f, influence))
		{
			m_fadeOutBuffer.m_entries[index] = m_playstate.m_entries[j];
			m_fadeOutBuffer.m_fadeEntries[index].m_fadeRate = tweenFadeRate;
			m_fadeOutBuffer.m_fadeEntries[index].m_fadeWeight = m_stateTweenWeight;
			m_fadeOutBuffer.m_fadeEntries[index].m_looping = m_playstate.m_looping;
			m_fadeOutBuffer.m_fadeEntries[index].m_speedMod = speedmod;
			m_fadeOutBuffer.m_fadeEntries[index].m_firstFrame = true;
		}
	}
	m_playstate.Reset();
}
// Creates a full-weight mask for the whole skeleton. The group only has to exist; otherwise returns 0.
void* TAnimSlot::CreateFullBoneGroupHND(int boneGroupId, const TGMAnimMesh* pMesh) // FUNCTION: SHH 0x10beea90
{
	if (boneGroupId >= pMesh->m_pBoneGroups.Length())
		return 0;
	const TCBoneAnimTarget& boneGroup = pMesh->m_pBoneGroups[boneGroupId];
	int boneCount = TAnimationAPI::Skel_GetBoneCount(pMesh->m_pSkeletonState->GetInstanceData());
	TArray<int> boneIndices(boneCount);
	for (int bi = 0; bi < boneCount; ++bi)
		boneIndices[bi] = bi;
	TArray<float> boneWeights(boneCount, 1.0f);
	return TAnimationAPI::Skel_DefineBoneGroup(pMesh->m_pSkeletonState->GetInstanceData(), boneIndices.Data(), boneWeights.Data());
}
// Creates a mask for bones 0 to n-1, not for the n bones that the group lists. Returns 0 without the group.
void* TAnimSlot::CreatePartialBoneGroupHND(int boneGroupId, const TGMAnimMesh* pMesh) // FUNCTION: SHH 0x10beebe0
{
	if (boneGroupId >= pMesh->m_pBoneGroups.Length())
		return 0;
	const TCBoneAnimTarget& target = pMesh->m_pBoneGroups.At(boneGroupId);
	int numSkelBones = TAnimationAPI::Skel_GetBoneCount(pMesh->m_pSkeletonState->GetInstanceData());
	TArray<int> boneIndices(target.m_nBones);
	for (int i = 0; i < target.m_nBones; ++i)
		boneIndices.At(i) = i;
	TArray<float> boneWeights(target.m_nBones);
	for (int j = 0; j < target.m_nBones; ++j)
	{
		if (target.m_bones[j] != -1)
			boneWeights.At(j) = 1.0f;
	}
	return TAnimationAPI::Skel_DefineBoneGroup(pMesh->m_pSkeletonState->GetInstanceData(), boneIndices, boneWeights);
}
// Starts without a skeleton or slots, and with an empty bone group for each possible slot.
TGMAnimMesh::TGMAnimMesh() // FUNCTION: SHH 0x10beed60
	: m_updateIK(false)
	, m_bSkipSkeletonUpdate(false)
	, m_bSkipCinematicRenderBoundUpdate(false)
	, m_fadeSpeedMod(1.0f)
{
	m_pSkeletonState = 0;
	m_pBoneGroups.Clear();
	m_cinematicAnim = 0;
	m_cinematicAnimTime = 0.0f;
	m_bIsBlinking = false;
	m_scaleFactor = 1.0f;
	m_PSDDriverBoneGroup.m_nBones = 0;
	m_bIsTalking = false;
	m_bAnimDirty = false;
	m_pBoneGroups.SetLength(34, TCBoneAnimTarget());
}

#include "GMMeshSpec.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/Engine/EAnimation/HavokAnimationAPI.h"










// Deletes the skeleton and frees the bone masks of all slots.
TGMAnimMesh::~TGMAnimMesh() // FUNCTION: SHH 0x10beef60
{
	delete m_pSkeletonState;
	for (int i = 0; i < m_slots.Length(); ++i)
		m_slots.At(i).Reset();
}
// Loads the model, its skeleton and its ragdoll. Fails with a warning if the mesh has no skeleton file.
bool TGMAnimMesh::Load(const TGMMeshSpec& spec) // FUNCTION: SHH 0x10bef0c0
{
	TFileName fileName;
	spec.GetResourceLockName(fileName);

	if (TGMMesh::Load(spec))
	{
		if (IStandard->base.pIF->pRes->QueryResourceExists(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL) != false)
		{
			Mem_PushCategory("Skeleton", MEMORYGROUP_CHARACTER_ART);
			if (LoadSkeletonModel(spec))
			{
				BindAttachmentsToSkeleton();
				if (m_pCollisionFileData.IsPtrValid() && !m_RagdollMgr.m_pRagdoll)
				{
					m_RagdollMgr.Load(m_pCollisionFileData.GetPtr(), const_cast<hkaSkeleton*>(static_cast<HavokAnimationAPI::THavokSkeletonInst*>(GetSkelInst())->GetCurrentPose()->getSkeleton()));
				}
			}
			Mem_PopCategory("Skeleton");
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("A non-skinned mesh is being used by a system meant for animated meshes. This will cause a crash. The mesh name is %s.", spec.m_file.GetFile(REMOVE_EXT)));
			return false;
		}
		return true;
	}
	return false;
}
// Frees the attachments and bone masks that are not on the global heap, and ends a cutscene animation.
void TGMAnimMesh::FreeLevelData() // FUNCTION: SHH 0x10bef3f0 // Awaiting byte verification through the compile junction.
{
	TGMMesh::FreeLevelData();

	for (int i = m_slots.Length() - 1; i >= 0; --i)
	{
		TAnimSlot& slot = m_slots[i];
		slot.OnMapUnload();
	}

	m_cinematicAnim = 0;
	m_cinematicAnimTime = 0.0f;
}

#include "GMMeshSpec.h"
#include "Geometry/rndModel.h"





// Marks the bone matrices as out of date when the model is streamed out. The next update fills them again from
// the skeleton's current pose.
void TGMAnimMesh::HandleStreamingUnload() // FUNCTION: SHH 0x10bef470
{
	TGMMesh::HandleStreamingUnload();
	m_validBoneanimState = false;
}
// Creates the skeleton on the first call and links its bones to the model. The model must be loaded.
bool TGMAnimMesh::LoadSkeletonModel(const TGMMeshSpec& spec) // FUNCTION: SHH 0x10bef490
{
	if (!m_pModel.IsPtrValid())
	{
		Error(TErrorString("ERROR => TGMAnimMesh::LoadSkeletonModel: mesh model has not been loaded!"));
		return false;
	}
	if (!m_pSkeletonState)
	{
		Mem_PushCategory("Havok_Skeleton", MEMORYGROUP_SCRIPT_ANIMATION);
		unsigned int flags = 0; // NOTE: never read; the original keeps the dead store.
		TFileName fileName;
		spec.GetResourceLockName(fileName);
		m_pSkeletonState = new TAnimationAPI::TSkeletonState();
		void* inst = TAnimationAPI::CreateSkeletonInstance(fileName, m_pSkeletonState);
		Mem_PopCategory("Havok_Skeleton");
		if (!inst)
		{
			Abort(TErrorString("ERROR => TGMAnimMesh::LoadSkeletonModel: failed to load skeleton model file %s!", fileName.GetFilePath(REMOVE_EXT)));
			return false;
		}
		m_pSkeletonState->SetInstanceData(inst);
	}
	if (m_pModel.IsResourceValid() && m_pModel->GetBoneData())
	{
		TAnimationAPI::Skel_MapBones(m_pSkeletonState->GetInstanceData(), m_pModel, false);
	}
	return true;
}

#include "Geometry/rndModel.h"






// Tells each attachment point which skeleton to follow, so that it can look up its bone.
void TGMAnimMesh::BindAttachmentsToSkeleton() // FUNCTION: SHH 0x10bef750
{
	if (m_pSkeletonState)
	{
		void* pSkelInst = m_pSkeletonState->GetInstanceData();
		if (pSkelInst)
		{
			for (int i = 0; i < m_dAttachment.Length(); ++i)
				m_dAttachment[i]->SetupBone(pSkelInst);
		}
	}
}





// Makes sure that an animation slot with this index exists. New slots start inactive.
void TGMAnimMesh::AllocateSlots(int slot) // FUNCTION: SHH 0x10bef7d0
{
	if (slot >= m_slots.Length())
	{
		int previousLength = m_slots.Length();
		m_slots.SetLength(slot + 1, TAnimSlot());
		for (int i = previousLength, nSlots = m_slots.Length(); i < nSlots; ++i)
		{
			m_slots[i].m_active = false;
		}
	}
}
// Assigns a named bone group to a slot. The PSD driver slot sets the pose space deformation drivers.
void TGMAnimMesh::RegisterBoneGroup(int slot, const char* boneGroupName) // FUNCTION: SHH 0x10bef880
{
	AllocateSlots(slot);
	TAnimationAPI::AttachBoneGroup(boneGroupName, GetSkelInst(), TString(m_pModel->GetName()));
	TCBoneAnimTarget group;
	if (TAnimationAPI::GetBoneGroupTCBoneAnimTarget(boneGroupName, GetSkelInst(), group))
	{
		switch (slot)
		{
		case CBG_PSD_DRIVERS:
			m_PSDDriverBoneGroup = group;
			break;
		default:
			m_pBoneGroups.At(slot) = group;
			break;
		}
	}
}

#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../GCore/GObjects/GO.h"
void TGMAnimMesh::Update_Base(const TMatrix4& modelToWorld, float elapsed, float scale, const TVector& vRndBoundOffset) // FUNCTION: SHH 0x10befa00
{

	if (TGO::InTimeFreezeMode() && elapsed == 0.0f && !m_cinematicAnim.IsPtrValid())
	{
		Render_Debug();
		return;
	}


	if (!m_pModel.IsPtrValid())
	{

		Render_Debug();

		return;
	}



	if (!m_pModel.IsResourceValid())
	{
		return;
	}



	if (!m_bAnimDirty && m_pModel->GetBoneData())
	{
		const TMatrix4& WorldTransform = m_pModel->GetWorldTransform();
		if (!Matrix4Compare(modelToWorld, WorldTransform, 0.01f))
			m_bAnimDirty = true;
	}

	TGMMesh::Update_Base(modelToWorld, elapsed, 1.0f, vRndBoundOffset);




	if (m_RagdollMgr.GetRenderOffset() != TVector::ZERO)
	{
		TBoundSphere sphere = m_pModel->GetTemplateBoundSphere();
		sphere.m_center = modelToWorld.rl + vRndBoundOffset + m_RagdollMgr.GetRenderOffset();

		sphere.m_radius *= scale;



		m_pModel->SetBoundSphere(sphere);
	}

	if (!m_validBoneanimState && !m_cinematicAnim.IsPtrValid())
	{
		if (m_pModel->GetBoneData())
		{
			TAnimationAPI::Skel_UpdateMatrixArray(m_pSkeletonState->GetInstanceData(), modelToWorld, m_pModel->GetBoneMatrices());
			m_validBoneanimState = true;
		}
		return;
	}

	if (!m_cinematicAnim.IsPtrValid())
	{

		m_facialAnimation.m_bInCinematic = false;
		m_facialAnimation.Tick(elapsed);
		m_facialAnimation.UpdateAnimation();
	}


	if (!m_cinematicAnim.IsPtrValid() && !m_bAnimDirty && m_RagdollMgr.NoRagdollOrAtRest())
	{

		Render_Debug();


		return;
	}

	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_ANIMENGINE);
	TTimerManager::PushTimer(__FILE__, __LINE__, "HavokStateUpdate");
	Mem_PushCategory("GMAnimMeshTick", MEMORYGROUP_PROGRAMMING);

	ASSERT(scale == 1.0f);

	if (m_slots.Length() > 0)
	{
		if (m_cinematicAnim.IsPtrValid())
		{
			m_pModel->VisualHint_SetDisableBlendShapeFade(true);
			m_pSkeletonState->RemoveAllReps();

			m_slots.At(0).SetFullBoneGroup(this, m_slots);

			if (m_slots.Length() >= CBG_HEAD)
			{
				if (m_slots[CBG_EYEBALLS].m_active)
				{
					m_slots[CBG_EYEBALLS].AddAnimReps(m_pSkeletonState, m_bIsBlinking, m_bIsTalking);
				}
				if (m_slots[CBG_EYEBROWS].m_active)
				{
					m_slots[CBG_EYEBROWS].AddAnimReps(m_pSkeletonState, m_bIsBlinking, m_bIsTalking);
				}
				if (m_slots[CBG_HEAD].m_active)
				{
					m_slots[CBG_HEAD].AddAnimReps(m_pSkeletonState, m_bIsBlinking, m_bIsTalking);
				}
				if (m_slots[CBG_EYES].m_active)
				{
					m_slots[CBG_EYES].AddAnimReps(m_pSkeletonState, m_bIsBlinking, m_bIsTalking);
				}
				if (m_slots[CBG_MOUTH].m_active)
				{
					m_slots[CBG_MOUTH].AddAnimReps(m_pSkeletonState, m_bIsBlinking, m_bIsTalking);
				}
			}

			TAnimationAPI::TAnimationRep rep(m_cinematicAnim, m_slots.At(0).GetBoneGroup(), 0.0f, 1.0f);


			float duration = TAnimationAPI::Anim_GetLength(m_cinematicAnim);
			m_cinematicAnimTime = MClamp(m_cinematicAnimTime, 0.0f, duration);

			rep.SetTime(m_cinematicAnimTime);


			rep.SetWeight(1.0f);

			m_pSkeletonState->AddRep(rep);

			if (m_slots.Length() >= CBG_HEAD)
			{

				if (TAnimationAPI::Anim_HasFacialAnimData(m_cinematicAnim))
				{
					TAnimationAPI::TAnimationRep repFacialBrows(m_cinematicAnim, m_slots.At(CBG_EYEBROWS).GetBoneGroup(), 0.0f, 1.0f);
					TAnimationAPI::TAnimationRep repFacialBalls(m_cinematicAnim, m_slots.At(CBG_EYEBALLS).GetBoneGroup(), 0.0f, 1.0f);
					TAnimationAPI::TAnimationRep repFacialEyeLids(m_cinematicAnim, m_slots.At(CBG_EYES).GetBoneGroup(), 0.0f, 1.0f);
					TAnimationAPI::TAnimationRep repFacialMouth(m_cinematicAnim, m_slots.At(CBG_MOUTH).GetBoneGroup(), 0.0f, 1.0f);

					repFacialBrows.SetTime(m_cinematicAnimTime);
					repFacialBalls.SetTime(m_cinematicAnimTime);
					repFacialEyeLids.SetTime(m_cinematicAnimTime);
					repFacialMouth.SetTime(m_cinematicAnimTime);

					repFacialBrows.SetWeight(1.0f - m_slots[CBG_EYEBROWS].m_tweenInOutWeight);
					repFacialBalls.SetWeight(1.0f - m_slots[CBG_EYEBALLS].m_tweenInOutWeight);
					repFacialEyeLids.SetWeight(1.0f - m_slots[CBG_EYES].m_tweenInOutWeight);
					repFacialMouth.SetWeight(1.0f - m_slots[CBG_MOUTH].m_tweenInOutWeight);





					repFacialBrows.SetIsFacialFlag(true);
					repFacialBalls.SetIsFacialFlag(true);
					repFacialEyeLids.SetIsFacialFlag(true);
					repFacialMouth.SetIsFacialFlag(true);

					m_pSkeletonState->AddRep(repFacialBrows);
					m_pSkeletonState->AddRep(repFacialBalls);
					m_pSkeletonState->AddRep(repFacialEyeLids);
					m_pSkeletonState->AddRep(repFacialMouth);
				}
			}
		}
		else
		{

			m_pModel->VisualHint_SetDisableBlendShapeFade(true);


			m_slots.At(0).SetOrUpdateFullBoneGroup(this, m_slots);





			UpdateSkeletonStateAnimReps();
		}
	}

	TTimerManager::SetTimer("HavokAnimUpdate");

	if (!m_bSkipSkeletonUpdate)
	{

		TAnimationAPI::Skel_Update(*m_pSkeletonState);

		TMatrix4 normalModelToWorld(modelToWorld);
		normalModelToWorld.Normalize();


		TAnimationAPI::Skel_SetModelToWorldMatrix(m_pSkeletonState->GetInstanceData(), normalModelToWorld);

		if (m_updateIK)
		{
			TTimerManager::SetTimer("HavokIkFrustrumCheck");

			const TBoundSphere& boundSphere = m_pModel->GetTemplateBoundSphere();

			if (TGO::InViewFrustum(modelToWorld.rl + normalModelToWorld.ry * m_scaleFactor * boundSphere.GetRadius(), boundSphere.GetRadius() * m_scaleFactor))
			{
				TTimerManager::SetTimer("HavokIkUpdate");
				TAnimationAPI::Skel_ProcessCallbacks(GetSkelInst(), elapsed);
			}
		}

		TTimerManager::SetTimer("HavokRagdollUpdate");

		if (m_RagdollMgr.HasRagdoll())
			m_RagdollMgr.Tick(elapsed, normalModelToWorld);

		TMatrix4 m2wTM(normalModelToWorld);
		if (m_scaleFactor != 1.0f)
		{
			m2wTM.rx *= m_scaleFactor;
			m2wTM.ry *= m_scaleFactor;
			m2wTM.rz *= m_scaleFactor;
		}







		TTimerManager::SetTimer("PSDDriverUpdate");


		if (m_PSDDriverBoneGroup.m_nBones > 0)
			UpdatePSDDrivers();


		TTimerManager::SetTimer("HavokMatrixUpdate");


		if (m_pModel->GetBoneData())
		{

			TAnimationAPI::Skel_UpdateMatrixArray(m_pSkeletonState->GetInstanceData(), m2wTM, m_pModel->GetBoneMatrices());
		}

		if (m_cinematicAnim.IsResourceValid() && !m_bSkipCinematicRenderBoundUpdate)
		{

			TMatrix4 rootTM;



			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pSkeletonState->GetInstanceData(), 0, rootTM);
			rootTM.rl += vRndBoundOffset;
			m_pModel->SetWorldTransform(rootTM, TVector::ZERO);
			m_pModel->Update();


			if (m_StopCulling)
				m_pModel->EnableFrustumCulling();
		}

		m_pModel->ClearPSDs();


		if (m_pSkeletonState->GetNumFacialAnimReps() > 0 && m_pModel->GetNumBlendShapes() > 0)
		{
			TAnimationAPI::Skel_GetFacialBlendWeights(m_pSkeletonState->GetInstanceData(), m_pModel->GetNumBlendShapes(), m_pModel->GetBlendShapeWeights());
		}



		if (!IStandard->base.pIF->pStaticParams->disableBlendShapes)
		{
			if (m_pModel->GetNumPSDEntries() > 0)
			{
				TAnimationAPI::Skel_GetPSDDriverBoneEulerAngles(m_pSkeletonState->GetInstanceData(), m_pModel->GetBoneData(), m_pModel->GetPSDData());
				m_pModel->ProcessPSDs();
			}
		}
	}


	Render_Debug();


	m_bAnimDirty = false;

	Mem_PopCategory("GMAnimMeshTick");
	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_ANIMENGINE);
}







#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"


#include "../GCore/GObjects/IObject.h"
#include "../GCore/GObjects/ICameraControl.h"




















// Writes the skeleton's current pose, placed in the world by the given matrix, to the bone matrices the model
// is drawn with. Does nothing if the model or its skeleton is not loaded.
void TGMAnimMesh::UpdateSkeletonMatrixArray(const TMatrix4& World) // FUNCTION: SHH 0x10bf18d0
{ if (m_pSkeletonState && m_pSkeletonState->GetInstanceData() && m_pModel.IsPtrValid() && m_pModel.IsResourceValid() && m_pModel->GetBoneMatrices() && m_pModel->GetBoneData()) TAnimationAPI::Skel_UpdateMatrixArray(m_pSkeletonState->GetInstanceData(), World, m_pModel->GetBoneMatrices());
}
// Runs the skeleton callbacks, such as foot IK, right away with a time step of 0.1 seconds.
void TGMAnimMesh::ForceIKUpdate() // FUNCTION: SHH 0x10bf1a60
{
	TAnimationAPI::Skel_ProcessCallbacks(GetSkelInst(), 0.1f);
}
// Draws debug info when the camera is in range. The "bones" option adds each bone's position and name.
void TGMAnimMesh::Render_Debug() // FUNCTION: SHH 0x10bf1a90
{


	if (!m_pModel.IsPtrValid())
		return;

	TGMMesh::Render_Debug();

	const TMatrix4& WorldMatrix = m_pModel->GetWorldTransform();

	if (TGO::GetCamera() && (WorldMatrix.rl - TGO::GetCamera()->Mtx_GetPosition()).LengthSquared() > IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
		return;


	if (IStandard->base.pIF->pDynamicParams->conRenderOptions.bones)
	{
		const TMatrix4* dMatrix = TAnimationAPI::Skel_GetWorldMatrices(m_pSkeletonState->GetInstanceData());
		int nMatrix = TAnimationAPI::Skel_GetBoneCount(m_pSkeletonState->GetInstanceData());
		for (int i = 0; i < nMatrix; i++)
		{
			TRnd3DPrim::Sphere(dMatrix[i], 1.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 3, 3, true, true, -1);

			if (IStandard->base.pIF->pDynamicParams->conRenderOptions.bones == 2)
			{
				TRnd3DPrim::CoordinateSystem(dMatrix[i], TVector(2.0f, 2.0f, 2.0f), TVector(0.0f, 0.0f, 0.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);

			}

			else
			{

				IObject* camera = TGO::GetCamera();

				if (camera && (dMatrix[i].rl - camera->Mtx_GetPosition()).LengthSquared() < 10000.0)
				{
					TRnd3DPrim::CoordinateSystem(dMatrix[i], TVector(2.0f, 2.0f, 2.0f), TVector(0.0f, 0.0f, 0.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);
				}
			}


			if (TGO::GetCamera())
			{
				ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());

				const char* boneName = TAnimationAPI::Skel_GetBoneName(m_pSkeletonState->GetInstanceData(), i).ToCharPtr();
				if (pCam && pCam->GetRenderCamera())
				{

					TRndFont::DebugText3D(pCam->GetRenderCamera(), 1, &boneName, dMatrix[i].rl, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
				}

			}
		}
		for (int i = 3; i < TAnimationAPI::Skel_GetBoneCount(m_pSkeletonState->GetInstanceData()); i++)
		{
			TRnd3DPrim::Sphere(dMatrix[i], 1.0f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 3, 3, true, true, -1);
		}
	}


}
// Describes what a slot plays and fades out, for the debug display. Returns false if the slot is idle.
bool TGMAnimMesh::QueryDebugState(int slotIndex, float& weight, TString& animName, float& elapsed, float& duration, TString& slotdetails, TString& fadedetails) // FUNCTION: SHH 0x10bf2440
{
	TAnimSlot* slot = &GetSlotState(slotIndex);

	if (!slot->m_active || slot->GetPlayState().m_numAnimations == 0)
		return false;

	weight = slot->m_stateTweenWeight;

	slotdetails.Empty();
	fadedetails.Empty();

	if (slot->m_stateIsTweening)
	{
		int fadeIndex = slot->GetFadeOutBuffer().FindMostInfluentialIndex();

		if (fadeIndex < 0)
			animName.Set("None=>%s[%.2f]", TAnimationAPI::Anim_GetName(slot->GetPlayState().m_entries[0].m_animation), slot->m_stateTweenWeight);
		else
			animName.Set("%s=>%s[%.2f]", TAnimationAPI::Anim_GetName(slot->GetFadeOutBuffer().m_entries[fadeIndex].m_animation), TAnimationAPI::Anim_GetName(slot->GetPlayState().m_entries[0].m_animation), slot->m_stateTweenWeight);
	}
	else
	{
		animName = TAnimationAPI::Anim_GetName(slot->GetPlayState().m_entries[0].m_animation);
	}

	for (int i = 0; i < slot->GetPlayState().m_numAnimations; ++i)
	{
		if (slot->GetPlayState().m_entries[i].m_weight > 0.0f)
			slotdetails.Append(TString("*"));
		else
			slotdetails.Append(TString(" "));

		slotdetails.Append(TString("     %d: %s (%.2f) [%.1f/%d]\n", i, TAnimationAPI::Anim_GetName(slot->GetPlayState().m_entries[i].m_animation), slot->GetPlayState().m_entries[i].m_weight, slot->GetPlayState().m_entries[i].m_time * TTickTime::m_tps, TTickTime::TimeToTicks(TAnimationAPI::Anim_GetLength(slot->GetPlayState().m_entries[i].m_animation))));
	}

	for (int i = 0; i < MAX_SLOT_ANIM; ++i)
	{
		if (!slot->GetFadeOutBuffer().m_fadeEntries[i].IsActive())
			continue;

		if (slot->GetFadeOutBuffer().m_entries[i].m_weight * slot->GetFadeOutBuffer().m_fadeEntries[i].m_fadeWeight > 0.0f)
			fadedetails.Append(TString("*"));
		else
			fadedetails.Append(TString(" "));

		fadedetails.Append(TString("     %d: %s (%.2f) [%.1f/%d]\n", i, TAnimationAPI::Anim_GetName(slot->GetFadeOutBuffer().m_entries[i].m_animation), slot->GetFadeOutBuffer().m_entries[i].m_weight * slot->GetFadeOutBuffer().m_fadeEntries[i].m_fadeWeight, slot->GetFadeOutBuffer().m_entries[i].m_time * TTickTime::m_tps, TTickTime::TimeToTicks(TAnimationAPI::Anim_GetLength(slot->GetFadeOutBuffer().m_entries[i].m_animation))));
	}

	elapsed = slot->GetPlayState().m_entries[0].m_time;
	duration = TAnimationAPI::Anim_GetLength(slot->GetPlayState().m_entries[0].m_animation);

	return true;
}
// Makes a cutscene animation drive the body, frozen at the given time in seconds until the next call.
void TGMAnimMesh::CinematicMode_SetAnimation(TResource<HavokAnimationAPI::THavokAnimData> anim, float time) // FUNCTION: SHH 0x10bf2910
{
	m_cinematicAnim = anim;
	m_cinematicAnimTime = time;
}
// Advances the facial animation during a cutscene, when the normal update does not.
void TGMAnimMesh::CinematicMode_TickFacial(float elapsed) // FUNCTION: SHH 0x10bf2940
{
	m_facialAnimation.m_bInCinematic = true;
	m_facialAnimation.Tick(elapsed);
	m_facialAnimation.UpdateAnimation();
}
// Ends the cutscene animation and gives the body back to its animation slots.
void TGMAnimMesh::CinematicMode_Stop() // FUNCTION: SHH 0x10bf2980
{
	m_facialAnimation.m_bInCinematic = false;
	m_facialAnimation.Tick(0.01f);
	m_cinematicAnim = 0;
	m_cinematicAnimTime = 0.0f;
}
// Returns how many animations the skeleton blends at the moment, or 0 without a skeleton.
int TGMAnimMesh::GetNumAnimations() const // FUNCTION: SHH 0x10bf29e0
{
	TAnimationAPI::TSkeletonState* pState = m_pSkeletonState;
	if (!pState)
	{
		return 0;
	}
	return pState->GetNumAnimation();
}
// Returns one of the animations the skeleton blends, or null if the index is out of range.
TResource<HavokAnimationAPI::THavokAnimData> TGMAnimMesh::GetAnimation(int index) const // FUNCTION: SHH 0x10bf2a10
{
	if (index < 0 || index >= GetNumAnimations())
	{
		return 0;
	}
	return (*m_pSkeletonState)[index].GetAnimation();
}
// Returns the time in seconds of one of the blended animations, or 0 if the index is out of range.
float TGMAnimMesh::GetAnimationTime(int index) const // FUNCTION: SHH 0x10bf2a70
{
	if (index < 0 || index >= GetNumAnimations())
	{
		return 0.0f;
	}
	return (*m_pSkeletonState)[index].GetTime();
}
// Starts an animation in a slot at once. Whatever the slot played or faded out is dropped.
void TGMAnimMesh::InitAnimation(int slot, TResource<HavokAnimationAPI::THavokAnimData> anim, float offsetTicks, float startTime, float endTime, bool looping, float speed) // FUNCTION: SHH 0x10bf2ac0 // Awaiting comparison of the inlined slot accessors.
{
	m_validBoneanimState = true;
	AllocateSlots(slot);
	TAnimSlot& animSlot = GetSlotState(slot);
	if (slot > 0)
	{
		animSlot.SetPartialBoneGroup(slot, this);
	}
	animSlot.GetPlayState().Reset();
	animSlot.GetFadeOutBuffer().Reset();
	AddAnimation(animSlot.GetPlayState(), anim, 1.0f, offsetTicks, startTime, endTime, speed);
	animSlot.m_stateIsTweening = false;
	animSlot.m_stateTweenWeight = 0.0f;
	animSlot.m_tweenInOutWeight = 1.0f;
	animSlot.GetPlayState().m_looping = looping;
	animSlot.m_active = true;
}
// Adds an animation to a play state and returns its entry index, or -1 if there is no animation.
int TGMAnimMesh::AddAnimation(TAnimPlayState& playState, TResource<HavokAnimationAPI::THavokAnimData> anim, float weight, float offsetTicks, float startTime, float endTime, float speed) // FUNCTION: SHH 0x10bf2ba0
{
	if (anim == 0)
		return -1;

	int newindex = playState.m_numAnimations;
	playState.m_numAnimations++;
	ASSERT(playState.m_numAnimations < MAX_SLOT_ANIM);
	ASSERT(newindex < MAX_SLOT_ANIM);
	SetupPlayStateEntry(playState.m_entries[newindex], anim, weight, offsetTicks, startTime, endTime, speed);
	return newindex;
}

// Blends from what a slot plays to a new animation over tweenLength ticks. Starts it at once if the length is 0
// or the slot was idle. A negative end time means the end of the animation.
void TGMAnimMesh::TweenToAnimation(int slot, TResource<HavokAnimationAPI::THavokAnimData> anim, float tweenLength, float offsetTicks, float startTime, float endTime, bool looping, float speed) // FUNCTION: SHH 0x10bf2c80
{
	m_validBoneanimState = true;
	AllocateSlots(slot);
	TAnimSlot& animSlot = GetSlotState(slot);
	if (slot > 0)
	{
		animSlot.SetPartialBoneGroup(slot, this);
	}






	ASSERTMSG(tweenLength >= 0, TString("Negative tween time passed to TweenToPrimaryAnimation"));
	if (tweenLength <= 0.0 || !animSlot.m_active)
	{
		InitAnimation(slot, anim, offsetTicks, startTime, endTime, looping, speed);
		animSlot.m_tweenInOutWeight = 0.0f;
	}
	else
	{



		TTimerManager::PushGroup(__FILE__, __LINE__, (ETimerGroup)8);
		TTimerManager::PushTimer(__FILE__, __LINE__, "HavokAnimMgmt");
		animSlot.FadeOutPlayingAnims(TTickTime::TicksToTime((int)tweenLength), m_fadeSpeedMod);
		animSlot.m_active = true;
		AddAnimation(animSlot.GetPlayState(), anim, 1.0f, offsetTicks, startTime, endTime, speed);
		animSlot.m_stateIsTweening = true;
		animSlot.m_stateTweenWeight = 0.0f;
		animSlot.m_tweenInOutWeight = 1.0f;
		animSlot.GetPlayState().m_looping = looping;












		TTimerManager::PopTimer(__FILE__, __LINE__);
		TTimerManager::PopGroup((ETimerGroup)8);
	}
}

// Advances a slot's animations and collects their root motion. Entries marked for syncing follow the phase of
// the first entry instead of their own time. During a cutscene the times stand still and the collected motion
// is dropped.
void TGMAnimMesh::UpdatePlayState(TAnimPlayState& playState, float elapsed, float matrixDeltaWeight) // FUNCTION: SHH 0x10bf2f00
{
	m_bAnimDirty = true;

	if (m_cinematicAnim == 0)
	{


		UpdatePlayStateEntry(playState.m_entries[0], elapsed, playState.m_looping, matrixDeltaWeight);

		float phase = playState.m_entries[0].m_time / playState.m_entries[0].Length();

		ASSERT(playState.m_numAnimations < MAX_SLOT_ANIM);
		for (int i = 1; i < playState.m_numAnimations; ++i)
		{
			float subSlotElapsed = elapsed;

			if (playState.m_entries[i].m_speed != 0.0f && playState.m_entries[i].m_syncToDriver)
			{

				ASSERT(playState.m_entries[i].m_startTime <= playState.m_entries[i].m_endTime);
				float targetTime = phase * playState.m_entries[i].Length() + playState.m_entries[i].m_startTime;

				subSlotElapsed = targetTime - playState.m_entries[i].m_time;

				if (playState.m_looping)
				{
					float animLength = playState.m_entries[i].Length();

					ASSERT(animLength != 0.0f);

					if (animLength * 0.5 < subSlotElapsed)
						subSlotElapsed -= animLength;
					else if (animLength * -0.5 > subSlotElapsed)
						subSlotElapsed += animLength;
				}


				ASSERT(playState.m_entries[i].m_speed != 0.0f);
				subSlotElapsed /= playState.m_entries[i].m_speed;
			}




			UpdatePlayStateEntry(playState.m_entries[i], subSlotElapsed, playState.m_looping, matrixDeltaWeight);
		}
	}
	else
	{
		m_dAccumulatedMatrixDelta.Clear();
	}
}


// Lowers the weight of all fading animations, keeps them playing and collects their root motion, scaled by
// matrixDeltaWeight. While it collects root motion, an animation that loops more than once ends the update
// before the remaining entries.
void TGMAnimMesh::UpdateFadeOutBuffer(TAnimFadeOutBuffer& fadeBuffer, float elapsed, float matrixDeltaWeight) // FUNCTION: SHH 0x10bf3320
{

	m_bAnimDirty = true;

	for (int i = 0; i < MAX_SLOT_ANIM; ++i)
	{



		if (!fadeBuffer.m_fadeEntries[i].IsActive())
			continue;








		fadeBuffer.m_fadeEntries[i].m_fadeWeight -= fadeBuffer.m_fadeEntries[i].m_fadeRate * elapsed;



		fadeBuffer.m_fadeEntries[i].m_firstFrame = false;


		if (!fadeBuffer.m_fadeEntries[i].IsActive())
			continue;

		float scaledElapsed = fadeBuffer.m_entries[i].m_speed * elapsed * fadeBuffer.m_fadeEntries[i].m_speedMod;

		TResource<HavokAnimationAPI::THavokAnimData> animHandle = fadeBuffer.m_entries[i].m_animation;

		float duration = fadeBuffer.m_entries[i].Length();

		float previousTime = fadeBuffer.m_entries[i].m_time;
		int loops = fadeBuffer.m_entries[i].AdvanceTime(scaledElapsed, fadeBuffer.m_fadeEntries[i].m_looping);

		ASSERT(fadeBuffer.m_entries[i].m_time >= 0 && fadeBuffer.m_entries[i].m_time <= TAnimationAPI::Anim_GetLength(animHandle));




		if (matrixDeltaWeight == 0.0f || duration <= 0.0f)
			continue;


		float delta = MAbs(scaledElapsed);

		if (loops == 0)
		{


			float entryWeight = fadeBuffer.m_entries[i].m_weight * fadeBuffer.m_fadeEntries[i].m_fadeWeight;
			if (entryWeight > 0.0f)
			{


				TAccumulatedMatrixData delta;
				AnimMatrixDelta(delta.m_delta, previousTime, fadeBuffer.m_entries[i].m_time, animHandle, false);
				delta.m_weight = matrixDeltaWeight * entryWeight;


				m_dAccumulatedMatrixDelta.Add(delta);
			}
		}
		else if (loops < 0)
		{



			if (loops != -1)
				return;


			float entryWeight = fadeBuffer.m_entries[i].m_weight * fadeBuffer.m_fadeEntries[i].m_fadeWeight;
			if (entryWeight > 0.0f)
			{



				TAccumulatedMatrixData delta;
				AnimMatrixDelta(delta.m_delta, previousTime, 0.0f, animHandle, false);
				TMatrix4 temp;
				AnimMatrixDelta(temp, duration, fadeBuffer.m_entries[i].m_time, animHandle, false);
				delta.m_delta *= temp;
				delta.m_weight = matrixDeltaWeight * entryWeight;


				m_dAccumulatedMatrixDelta.Add(delta);
			}
		}
		else
		{



			if (loops != 1)
				return;


			float entryWeight = fadeBuffer.m_entries[i].m_weight * fadeBuffer.m_fadeEntries[i].m_fadeWeight;
			if (entryWeight > 0.0f)
			{



				TAccumulatedMatrixData delta;
				AnimMatrixDelta(delta.m_delta, previousTime, duration, animHandle, false);
				TMatrix4 temp;
				AnimMatrixDelta(temp, 0.0f, fadeBuffer.m_entries[i].m_time, animHandle, false);
				delta.m_delta *= temp;
				delta.m_weight = matrixDeltaWeight * entryWeight;


				m_dAccumulatedMatrixDelta.Add(delta);
			}
		}
	}
}
void TGMAnimMesh::UpdateSlotAnimTime(int slot, float ticks, bool isTweening, float tweenWeight, float elapsed) // FUNCTION: SHH 0x10bf39e0
{
	TAnimSlot* curslot = &m_slots[slot];
	ASSERT(curslot->GetPlayState().m_numAnimations < MAX_SLOT_ANIM);

	if (curslot->m_stateIsTweening && !isTweening)
	{
		curslot->m_stateIsTweening = false;
	}

	float deltaWeight = (slot > 0) ? 0.0f : 1.0f;
	curslot->m_stateTweenWeight = tweenWeight;
	curslot->m_tweenInOutWeight = curslot->m_stateIsTweening ? 1.0f : tweenWeight;




























	float animLen = curslot->GetPlayState().m_entries[0].Length();
	float curTime = curslot->GetPlayState().m_entries[0].m_time;
	float elapsedDelta = ticks * TTickTime::m_tickTime - curTime;
	if (curslot->GetPlayState().m_looping)
	{
		if (elapsedDelta > animLen * 0.5f)
			elapsedDelta -= animLen;
		else if (elapsedDelta < animLen * -0.5f)
			elapsedDelta += animLen;
	}
	if (MAbs(elapsedDelta) > 0.001f)
	{
		ASSERT(curslot->GetPlayState().m_numAnimations < MAX_SLOT_ANIM);
		UpdatePlayState(curslot->GetPlayState(), elapsedDelta, deltaWeight * curslot->m_stateTweenWeight);
		ASSERT(curslot->GetPlayState().m_numAnimations < MAX_SLOT_ANIM);
	}
	if (elapsed > 0.001f)
	{
		UpdateFadeOutBuffer(curslot->m_fadeOutBuffer, elapsed, deltaWeight);
	}
}













// Adds the slot's playing and fading animations to the skeleton's blend list. Their weights are scaled to add
// up to the slot's own weight, except those of additive animations. Facial tracks are added separately. In a
// normal slot, playing animations skip the eyes while the character blinks and the mouth while it talks.
void TAnimSlot::AddAnimReps(TAnimationAPI::TSkeletonState* pState, bool bIsBlinking, bool bIsTalking) // FUNCTION: SHH 0x10bf3cd0
{
	float animWeight_src[MAX_SLOT_ANIM];
	float totalWeight = 0.0f;
	float playStateWeight = m_stateIsTweening ? m_stateTweenWeight : 1.0f;
	float fadeOutWeight = 1.0f;
	float animWeight_dst[MAX_SLOT_ANIM];
	TAnimPlayState& AnimPlayState = m_playstate;



	for (int i = 0; i < AnimPlayState.m_numAnimations; ++i)
	{
		if (m_playstate.m_entries[i].m_weight <= 0.0f)
			continue;


		animWeight_src[i] = AnimPlayState.m_entries[i].m_weight * playStateWeight;
		if (!AnimPlayState.m_entries[i].m_additive)
			totalWeight += animWeight_src[i];
	}
	for (int i = 0; i < MAX_SLOT_ANIM; ++i)
	{
		if (!m_fadeOutBuffer.m_fadeEntries[i].IsActive())
			continue;

		animWeight_dst[i] = m_fadeOutBuffer.m_entries[i].m_weight * fadeOutWeight * m_fadeOutBuffer.m_fadeEntries[i].m_fadeWeight;
		if (!m_fadeOutBuffer.m_entries[i].m_additive)
			totalWeight += animWeight_dst[i];
	}

	float normalize = 0.0f;

	if (totalWeight != 0.0f)
		normalize = 1.0f / totalWeight;

	normalize *= m_tweenInOutWeight;

	for (int i = 0; i < AnimPlayState.m_numAnimations; ++i)
	{
		ASSERT(AnimPlayState.m_entries[i].m_animation != NULL);

		if (AnimPlayState.m_entries[i].m_weight <= 0.0f)
		{
			animWeight_src[i] = 0.0f;
			continue;
		}


		if (!AnimPlayState.m_entries[i].m_additive)

			animWeight_src[i] *= normalize;
		else
			animWeight_src[i] *= m_tweenInOutWeight;

		if (!m_bIsProceduralFacial)
		{

			TAnimationAPI::TAnimationRep rep(AnimPlayState.m_entries[i].m_animation, m_boneGroup, 0.0f, 1.0f);





			float duration = TAnimationAPI::Anim_GetLength(AnimPlayState.m_entries[i].m_animation);
			AnimPlayState.m_entries[i].m_time = MClamp(AnimPlayState.m_entries[i].m_time, 0.0f, duration);

			rep.SetTime(AnimPlayState.m_entries[i].m_time);
			rep.SetWeight(animWeight_src[i]);
			rep.SetUpdateTrackMaskFlag(m_updateTrackMask);
			rep.SetIsFacialFlag(false);

			pState->AddRep(rep);



		}
		if (TAnimationAPI::Anim_HasFacialAnimData(AnimPlayState.m_entries[i].m_animation))
		{


			if (m_boneGroupFacial[0] && ((m_bIsProceduralFacial && m_boneGroupId == CBG_EYEBALLS) || !m_bIsProceduralFacial))
			{

				void* pBoneGroup = NULL;
				if (m_bIsProceduralFacial)
					pBoneGroup = m_boneGroup;


				else
					pBoneGroup = m_boneGroupFacial[0];

				TAnimationAPI::TAnimationRep facialRep(AnimPlayState.m_entries[i].m_animation, pBoneGroup, 0.0f, 1.0f);
				facialRep.SetTime(AnimPlayState.m_entries[i].m_time);
				facialRep.SetWeight(animWeight_src[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(true);
				pState->AddRep(facialRep);
			}






			if (m_boneGroupFacial[1] && ((m_bIsProceduralFacial && m_boneGroupId == CBG_EYEBROWS) || !m_bIsProceduralFacial))
			{

				void* pBoneGroup = NULL;
				if (m_bIsProceduralFacial)
					pBoneGroup = m_boneGroup;


				else
					pBoneGroup = m_boneGroupFacial[1];

				TAnimationAPI::TAnimationRep facialRep(AnimPlayState.m_entries[i].m_animation, pBoneGroup, 0.0f, 1.0f);
				facialRep.SetTime(AnimPlayState.m_entries[i].m_time);
				facialRep.SetWeight(animWeight_src[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(true);
				pState->AddRep(facialRep);
			}






			if (m_boneGroupFacial[2] && ((m_bIsProceduralFacial && m_boneGroupId == CBG_EYES) || (!m_bIsProceduralFacial && !bIsBlinking)))
			{

				void* pBoneGroup = NULL;
				if (m_bIsProceduralFacial)
					pBoneGroup = m_boneGroup;


				else
					pBoneGroup = m_boneGroupFacial[2];

				TAnimationAPI::TAnimationRep facialRep(AnimPlayState.m_entries[i].m_animation, pBoneGroup, 0.0f, 1.0f);
				facialRep.SetTime(AnimPlayState.m_entries[i].m_time);
				facialRep.SetWeight(animWeight_src[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(true);
				pState->AddRep(facialRep);
			}






			if (m_boneGroupFacial[3] && ((m_bIsProceduralFacial && m_boneGroupId == CBG_MOUTH) || (!m_bIsProceduralFacial && !bIsTalking)))
			{

				void* pBoneGroup = NULL;
				if (m_bIsProceduralFacial)
					pBoneGroup = m_boneGroup;


				else
					pBoneGroup = m_boneGroupFacial[3];

				TAnimationAPI::TAnimationRep facialRep(AnimPlayState.m_entries[i].m_animation, pBoneGroup, 0.0f, 1.0f);
				facialRep.SetTime(AnimPlayState.m_entries[i].m_time);
				facialRep.SetWeight(animWeight_src[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(true);
				pState->AddRep(facialRep);
			}






			if (m_boneGroupFacial[4] && m_bIsProceduralFacial && m_boneGroupId == CBG_HEAD)
			{

				void* pBoneGroup = NULL;
				pBoneGroup = m_boneGroup;
				TAnimationAPI::TAnimationRep facialRep(AnimPlayState.m_entries[i].m_animation, pBoneGroup, 0.0f, 1.0f);
				facialRep.SetTime(AnimPlayState.m_entries[i].m_time);
				facialRep.SetWeight(animWeight_src[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(true);
				pState->AddRep(facialRep);
			}
		}
	}


	for (int i = 0; i < MAX_SLOT_ANIM; ++i)
	{
		if (!GetFadeOutBuffer().m_fadeEntries[i].IsActive())
			continue;


		if (!GetFadeOutBuffer().m_entries[i].m_additive)


			animWeight_dst[i] *= normalize;



		else

			animWeight_dst[i] *= m_tweenInOutWeight;

		if (!m_bIsProceduralFacial)
		{
			TAnimationAPI::TAnimationRep rep(GetFadeOutBuffer().m_entries[i].m_animation, m_boneGroup, 0.0f, 1.0f);


			float duration = TAnimationAPI::Anim_GetLength(GetFadeOutBuffer().m_entries[i].m_animation);






			ASSERT(GetFadeOutBuffer().m_entries[i].m_time >= 0 && GetFadeOutBuffer().m_entries[i].m_time <= duration);




			rep.SetTime(GetFadeOutBuffer().m_entries[i].m_time);
			rep.SetWeight(animWeight_dst[i]);

			rep.SetUpdateTrackMaskFlag(m_updateTrackMask);

			rep.SetIsFacialFlag(false);

			if (rep.GetWeight() != 0.0f)


				pState->AddRep(rep);

		}

		if (TAnimationAPI::Anim_HasFacialAnimData(GetFadeOutBuffer().m_entries[i].m_animation))
		{
			if (m_boneGroupFacial[0])
			{
				TAnimationAPI::TAnimationRep facialRep(GetFadeOutBuffer().m_entries[i].m_animation, m_boneGroupFacial[0], 0.0f, 1.0f);
				facialRep.SetTime(GetFadeOutBuffer().m_entries[i].m_time);
				facialRep.SetWeight(animWeight_dst[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(true);
				pState->AddRep(facialRep);
			}
			if (m_boneGroupFacial[1])
			{
				TAnimationAPI::TAnimationRep facialRep(GetFadeOutBuffer().m_entries[i].m_animation, m_boneGroupFacial[1], 0.0f, 1.0f);
				facialRep.SetTime(GetFadeOutBuffer().m_entries[i].m_time);
				facialRep.SetWeight(animWeight_dst[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(true);
				pState->AddRep(facialRep);
			}
			if (m_boneGroupFacial[2])
			{
				TAnimationAPI::TAnimationRep facialRep(GetFadeOutBuffer().m_entries[i].m_animation, m_boneGroupFacial[2], 0.0f, 1.0f);
				facialRep.SetTime(GetFadeOutBuffer().m_entries[i].m_time);
				facialRep.SetWeight(animWeight_dst[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(true);
				pState->AddRep(facialRep);
			}
			if (m_boneGroupFacial[3])
			{
				TAnimationAPI::TAnimationRep facialRep(GetFadeOutBuffer().m_entries[i].m_animation, m_boneGroupFacial[3], 0.0f, 1.0f);
				facialRep.SetTime(GetFadeOutBuffer().m_entries[i].m_time);
				facialRep.SetWeight(animWeight_dst[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(true);
				pState->AddRep(facialRep);
			}
			if (m_boneGroupFacial[4])
			{
				TAnimationAPI::TAnimationRep facialRep(GetFadeOutBuffer().m_entries[i].m_animation, m_boneGroupFacial[4], 0.0f, 1.0f);
				facialRep.SetTime(GetFadeOutBuffer().m_entries[i].m_time);
				facialRep.SetWeight(animWeight_dst[i]);
				facialRep.SetUpdateTrackMaskFlag(m_updateTrackMask);
				facialRep.SetIsFacialFlag(false);
				pState->AddRep(facialRep);
			}


		}
	}
}
// Rebuilds the skeleton's blend list from all active slots. The full-body slot always has full weight.
void TGMAnimMesh::UpdateSkeletonStateAnimReps() // FUNCTION: SHH 0x10bf5480
{
	m_pSkeletonState->RemoveAllReps();
	m_slots.At(0).m_tweenInOutWeight = 1.0f;
	for (int i = 0; i < m_slots.Length(); ++i)
	{
		if (GetSlotState(i).m_active)
			GetSlotState(i).AddAnimReps(m_pSkeletonState, m_bIsBlinking, m_bIsTalking);
	}
}
// Points the Y axis of the first PSD driver bone at its target. Further pairs use wrong bones and positions.
void TGMAnimMesh::UpdatePSDDrivers() // FUNCTION: SHH 0x10bf5560
{
	TVector NoScaleVec(1.0f, 1.0f, 1.0f);
	void* pSkelInst = GetSkelInst();
	int psdIndex = m_PSDDriverBoneGroup.m_bones[0];
	int psdTargetIndex;
	TMatrix4 psdMtx;
	TMatrix4 psdTargetMtx;
	TVector xDir, yDir, zDir;
	TMatrix3 aimRotMtx;
	TQuat aimRotQ;
	if (m_PSDDriverBoneGroup.m_nBones > 1)
		TAnimationAPI::Skel_GetBoneTransformInModelSpace(pSkelInst, psdIndex, psdMtx);

	for (int i = 1; i < m_PSDDriverBoneGroup.m_nBones; i += 2)
	{
		psdTargetIndex = m_PSDDriverBoneGroup.m_bones[i];
		TAnimationAPI::Skel_GetBoneTransformInModelSpace(pSkelInst, psdTargetIndex, psdTargetMtx);

		yDir = psdTargetMtx.rl - psdMtx.rl;
		yDir.Normalize();
		xDir = psdTargetMtx.rx;
		zDir = xDir % yDir;
		xDir = yDir % zDir;
		xDir.Normalize();
		zDir.Normalize();

		aimRotMtx.Set(xDir, yDir, zDir);



		aimRotQ = MQuatFromMatrix3(aimRotMtx);
		aimRotQ.Normalize();

		TAnimationAPI::Skel_SetBoneTRSInModelSpace(pSkelInst, psdIndex, psdMtx.rl, aimRotQ, NoScaleVec);

		psdMtx.Set(aimRotMtx, psdMtx.rl);
		psdIndex = psdTargetIndex;
	}
}
// Does nothing.
void TGMAnimMesh::UpdateBoneGroupWeights() // FUNCTION: SHH 0x10bf5960
{
}
// Returns true if the slot is playing the given animation, or any animation when none is given.
bool TGMAnimMesh::SecIsPlaying(int slot, TResource<HavokAnimationAPI::THavokAnimData> anim) // FUNCTION: SHH 0x10bf5970
{
	if (slot >= m_slots.Length())
		return false;
	if (!GetSlotState(slot).m_active)
		return false;
	bool bPlaying = false;
	for (int i = 0; i < GetSlotState(slot).GetPlayState().m_numAnimations; ++i)
	{
		if (!anim.IsPtrValid() || GetSlotState(slot).GetPlayState().m_entries[i].m_animation == anim)
			return true;
	}
	return false;
}
// Sets the time in seconds of one animation in a slot. Neither index is checked.
void TGMAnimMesh::SetAnimTime(int slot, int animslot, float time) // FUNCTION: SHH 0x10bf5a60
{
	GetSlotState(slot).GetPlayState().m_entries[animslot].m_time = time;
}
// Returns the time in seconds of one animation in a slot. Neither index is checked.
float TGMAnimMesh::GetAnimTime(int slot, int animslot) // FUNCTION: SHH 0x10bf5aa0
{
	return GetSlotState(slot).GetPlayState().m_entries[animslot].m_time;
}
// Returns the root motion collected since the last call and clears it. Cutscenes give no root motion.
void TGMAnimMesh::ComputeAccumulatedMatrixDelta(TQuat& dstRot, TVector& dstTrans, const TMatrix4& charMtx, float dt) // FUNCTION: SHH 0x10bf5ae0
{
	if (m_cinematicAnim != 0)
	{
		dstRot.Identity();
		dstTrans.Zero();
		m_dAccumulatedMatrixDelta.Clear();
	}
	else
	{
		TGMMesh::ComputeAccumulatedMatrixDelta(dstRot, dstTrans, charMtx, dt);
	}
}
// Sets up the facial animation with one animation name for each part of the face.
void TGMAnimMesh::FacialAnimation_Setup(const char* EyeBalls, const char* EyeBrows, const char* Eyes, const char* Mouth, const char* Head) // FUNCTION: SHH 0x10bf5bb0
{
	m_facialAnimation.Init(this, EyeBalls, EyeBrows, Eyes, Mouth, Head);
}
// Sets the eye and head bones that head tracking uses. The shoulder bones are looked up but not used.
void TGMAnimMesh::FacialAnimation_SetupHeadTracking(const char* SightJoint, const char* HeadJoint, const char* LeftShoulderJoint, const char* RightShoulderJoint) // FUNCTION: SHH 0x10bf5bf0
{
	int nSightIndex = -1;
	int nHeadIndex = -1;
	int nRightShoulderIndex = -1;
	int nLeftShoulderIndex = -1;

	if (SightJoint)
		nSightIndex = TAnimationAPI::Skel_GetBoneIndex(m_pSkeletonState->GetInstanceData(), SightJoint);
	if (HeadJoint)
		nHeadIndex = TAnimationAPI::Skel_GetBoneIndex(m_pSkeletonState->GetInstanceData(), HeadJoint);
	if (LeftShoulderJoint)
		nLeftShoulderIndex = TAnimationAPI::Skel_GetBoneIndex(m_pSkeletonState->GetInstanceData(), LeftShoulderJoint);
	if (RightShoulderJoint)
		nRightShoulderIndex = TAnimationAPI::Skel_GetBoneIndex(m_pSkeletonState->GetInstanceData(), RightShoulderJoint);

	m_facialAnimation.InitHeadTracking(m_pSkeletonState->GetInstanceData(), nSightIndex, nHeadIndex, nLeftShoulderIndex, nRightShoulderIndex);
}

























// Prepares the five facial slots and loads one animation for each. Each animation gets several entries with
// weight 0, for blending later; their indices are returned through the pointers. Returns false if the mesh has
// fewer than 14 slots, or at the first empty animation name, which leaves the remaining parts without
// animations.
bool TGMAnimMesh::InitFacialAnimation(const char* EyeBalls, const char* EyeBrows, const char* Eyes, const char* Mouth, const char* Head, int* pEyeBallsID, int* pEyeBrowsID, int* pEyesID, int* pMouthID, int* pHeadID, int* pEyeBallsOldID, int* pEyeBrowsOldID, int* pEyesOldID, int* pMouthOldID, int* pHeadOldID, int* pEyeDartID) // FUNCTION: SHH 0x10bf5d10
{
	if (m_slots.Length() < 14)
	{
		return false;
	}

	TAnimSlot* facialSlot_eyeBalls = &m_slots[10];
	TAnimSlot* facialSlot_eyeBrows = &m_slots[11];
	TAnimSlot* facialSlot_eyes = &m_slots[12];
	TAnimSlot* facialSlot_mouth = &m_slots[13];
	TAnimSlot* facialSlot_head = &m_slots[14];

	facialSlot_eyeBalls->GetPlayState().Reset();
	facialSlot_eyeBrows->GetPlayState().Reset();
	facialSlot_eyes->GetPlayState().Reset();
	facialSlot_mouth->GetPlayState().Reset();
	facialSlot_head->GetPlayState().Reset();

	facialSlot_eyeBalls->m_stateIsTweening = false;
	facialSlot_eyeBalls->m_stateTweenWeight = 1.0f;
	facialSlot_eyeBalls->m_tweenInOutWeight = 0.0f;
	facialSlot_eyeBalls->GetPlayState().m_looping = false;
	facialSlot_eyeBalls->m_active = true;
	facialSlot_eyeBalls->m_bIsProceduralFacial = true;

	facialSlot_eyeBrows->m_stateIsTweening = false;
	facialSlot_eyeBrows->m_stateTweenWeight = 1.0f;
	facialSlot_eyeBrows->m_tweenInOutWeight = 0.0f;
	facialSlot_eyeBrows->GetPlayState().m_looping = false;
	facialSlot_eyeBrows->m_active = true;
	facialSlot_eyeBrows->m_bIsProceduralFacial = true;

	facialSlot_eyes->m_stateIsTweening = false;
	facialSlot_eyes->m_stateTweenWeight = 1.0f;
	facialSlot_eyes->m_tweenInOutWeight = 0.0f;
	facialSlot_eyes->GetPlayState().m_looping = false;
	facialSlot_eyes->m_active = true;
	facialSlot_eyes->m_bIsProceduralFacial = true;

	facialSlot_mouth->m_stateIsTweening = false;
	facialSlot_mouth->m_stateTweenWeight = 1.0f;
	facialSlot_mouth->m_tweenInOutWeight = 0.0f;
	facialSlot_mouth->GetPlayState().m_looping = false;
	facialSlot_mouth->m_active = true;
	facialSlot_mouth->m_bIsProceduralFacial = true;

	facialSlot_head->m_stateIsTweening = false;
	facialSlot_head->m_stateTweenWeight = 0.0f;
	facialSlot_head->m_tweenInOutWeight = 0.0f;
	facialSlot_head->GetPlayState().m_looping = false;
	facialSlot_head->m_active = true;
	facialSlot_head->m_bIsProceduralFacial = true;

	facialSlot_eyeBalls->SetPartialBoneGroup(10, this);
	facialSlot_eyeBrows->SetPartialBoneGroup(11, this);
	facialSlot_eyes->SetPartialBoneGroup(12, this);
	facialSlot_mouth->SetPartialBoneGroup(13, this);
	facialSlot_head->SetPartialBoneGroup(14, this);

	float initWeight = 0.0f;
	TResource<HavokAnimationAPI::THavokAnimData> anim;

	*pEyeBallsID = *pEyeBrowsID = *pEyesID = *pMouthID = *pHeadID = -1;
	*pEyeBallsOldID = *pEyeBrowsOldID = *pEyesOldID = *pMouthOldID = *pHeadOldID = -1;

	if (strlen(EyeBalls))
	{
		IStandard->base.pIF->Res()->GetResource(anim, TIDString(EyeBalls), RESOURCETYPE_SKELETON_ANIM);
		IStandard->base.pIF->Res()->Lock(anim.m_pResBase, 0);
		*pEyeBallsID = AddAnimation(facialSlot_eyeBalls->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		*pEyeBallsOldID = AddAnimation(facialSlot_eyeBalls->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		AddAnimation(facialSlot_eyeBalls->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		*pEyeDartID = AddAnimation(facialSlot_eyeBalls->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
	}
	else
	{
		return false;
	}

	if (strlen(EyeBrows))
	{
		IStandard->base.pIF->Res()->GetResource(anim, TIDString(EyeBrows), RESOURCETYPE_SKELETON_ANIM);
		IStandard->base.pIF->Res()->Lock(anim.m_pResBase, 0);
		*pEyeBrowsID = AddAnimation(facialSlot_eyeBrows->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		*pEyeBrowsOldID = AddAnimation(facialSlot_eyeBrows->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		AddAnimation(facialSlot_eyeBrows->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
	}
	else
	{
		return false;
	}

	if (strlen(Eyes))
	{
		IStandard->base.pIF->Res()->GetResource(anim, TIDString(Eyes), RESOURCETYPE_SKELETON_ANIM);
		IStandard->base.pIF->Res()->Lock(anim.m_pResBase, 0);
		*pEyesID = AddAnimation(facialSlot_eyes->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		*pEyesOldID = AddAnimation(facialSlot_eyes->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		AddAnimation(facialSlot_eyes->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
	}
	else
	{
		return false;
	}

	if (strlen(Mouth))
	{
		IStandard->base.pIF->Res()->GetResource(anim, TIDString(Mouth), RESOURCETYPE_SKELETON_ANIM);
		IStandard->base.pIF->Res()->Lock(anim.m_pResBase, 0);
		*pMouthID = AddAnimation(facialSlot_mouth->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		*pMouthOldID = AddAnimation(facialSlot_mouth->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		AddAnimation(facialSlot_mouth->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
	}
	else
	{
		return false;
	}

	if (strlen(Head))
	{
		IStandard->base.pIF->Res()->GetResource(anim, TIDString(Head), RESOURCETYPE_SKELETON_ANIM);
		IStandard->base.pIF->Res()->Lock(anim.m_pResBase, 0);
		*pHeadID = AddAnimation(facialSlot_head->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		*pHeadOldID = AddAnimation(facialSlot_head->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
		AddAnimation(facialSlot_head->GetPlayState(), anim, initWeight, 0.0f, 0.0f, -1.0f, 1.0f);
	}
	else
	{
		return false;
	}

	return true;
}





// Shows a facial animation in one of the slots 10 to 13 (eyeballs, eyebrows, eyes, mouth), blended with the
// previous one. The first frame of the animation takes the rest of the weight. The slot is silenced when the
// body or cutscene animation has its own facial data, and slots 10 to 12 in any cutscene, unless bIsImportant
// or g_bHackForceProceduralFacial is set. A fProceduralTween above 0 sets the weight of the whole slot.
void TGMAnimMesh::PlayFacialAnimation(int slot, int facialAnimId, float time, float weight, int facialAnimOldId, float timeOld, float weightOld, float fProceduralTween, bool bIsImportant) // FUNCTION: SHH 0x10bf67b0
{
	if (m_slots.Length() == 0 || slot >= m_slots.Length() || slot < 10 || slot > 13)
		return;

	bool bHasFacialAnim = false;
	if (m_cinematicAnim.IsPtrValid())
	{
		bHasFacialAnim = TAnimationAPI::Anim_HasFacialAnimData(m_cinematicAnim);
	}
	else
	{
		for (int i = 0; i < m_slots[0].GetPlayState().m_numAnimations; ++i)
		{
			bHasFacialAnim = TAnimationAPI::Anim_HasFacialAnimData(m_slots[0].GetPlayState().m_entries[i].m_animation);
			if (bHasFacialAnim)
				break;
		}
	}

	TAnimSlot* curslot = &m_slots[slot];
	if (fProceduralTween > 0.0f)
		curslot->m_tweenInOutWeight = fProceduralTween;
	curslot->m_stateTweenWeight = 1.0f;
	curslot->m_stateIsTweening = false;







































































































































	if (facialAnimId >= 0)
	{
		TAnimPlayState& playState = curslot->GetPlayState();
		ASSERT(facialAnimId < playState.m_numAnimations);
		playState.m_entries[facialAnimId].m_time = time;
		playState.m_entries[facialAnimId].m_weight = weight;


		if (facialAnimOldId >= 0)
		{
			ASSERT(facialAnimId + 2 < playState.m_numAnimations);

			if ((slot == 10 || slot == 11 || slot == 12) && m_facialAnimation.m_bInCinematic)
				bHasFacialAnim = true;

			if (!g_bHackForceProceduralFacial && bHasFacialAnim && !bIsImportant)
			{
				playState.m_entries[facialAnimId].m_weight = 0.0f;
				playState.m_entries[facialAnimId + 1].m_weight = 0.0f;
				playState.m_entries[facialAnimId + 2].m_weight = 0.0f;
			}
			else
			{
				playState.m_entries[facialAnimId + 1].m_time = timeOld;
				playState.m_entries[facialAnimId + 1].m_weight = weightOld;
				playState.m_entries[facialAnimId + 2].m_time = 0.0f;
				playState.m_entries[facialAnimId + 2].m_weight = 1.0f - (weight + weightOld);
			}
		}
	}
}















































// FUNCTION: SHH 0x10bf9500 ??0TSkeletonState@TAnimationAPI@@QAE@XZ
// FUNCTION: SHH 0x10bf9540 ??0TAnimSlot@@QAE@XZ
// FUNCTION: SHH 0x10bf9610 ??0TAnimPlayState@@QAE@XZ
// FUNCTION: SHH 0x10bf9680 ??0TAnimFadeOutBuffer@@QAE@XZ
// FUNCTION: SHH 0x10bf9720 ?AddRep@TSkeletonState@TAnimationAPI@@QAEXABUTAnimationRep@2@@Z
// FUNCTION: SHH 0x10bf9b90 ?Clear@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@QAEXXZ
// FUNCTION: SHH 0x10bf9c30 ?Add@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@QAEHABUTAccumulatedMatrixData@TGMMesh@@@Z
// FUNCTION: SHH 0x10bf9eb0 ??0?$TArray@UTAnimationRep@TAnimationAPI@@@@QAE@XZ
// FUNCTION: SHH 0x10bf9f30 ?Clear@?$TArray@UTAnimationRep@TAnimationAPI@@@@QAEXXZ
// FUNCTION: SHH 0x10bf9fc0 ?OnHeapSwitch@?$TArray@UTAnimationRep@TAnimationAPI@@@@UAEXXZ
// FUNCTION: SHH 0x10bfa000 ?OnHeapReset@?$TArray@UTAnimationRep@TAnimationAPI@@@@UAEXXZ
// FUNCTION: SHH 0x10bfa0d0 ?Add@?$TArray@UTAnimationRep@TAnimationAPI@@@@QAEHABUTAnimationRep@TAnimationAPI@@@Z
// FUNCTION: SHH 0x10bfa2b0 ??0?$TArray@UTCBoneAnimTarget@@@@QAE@XZ
// FUNCTION: SHH 0x10bfa330 ??1?$TArray@UTCBoneAnimTarget@@@@UAE@XZ
// FUNCTION: SHH 0x10bfa450 ?Clear@?$TArray@UTCBoneAnimTarget@@@@QAEXXZ
// FUNCTION: SHH 0x10bfa500 ?OnHeapSwitch@?$TArray@UTCBoneAnimTarget@@@@UAEXXZ
// FUNCTION: SHH 0x10bfa540 ?OnHeapReset@?$TArray@UTCBoneAnimTarget@@@@UAEXXZ
// FUNCTION: SHH 0x10bfa630 ??0?$TArray@UTAnimSlot@@@@QAE@XZ
// FUNCTION: SHH 0x10bfa6b0 ??1?$TArray@UTAnimSlot@@@@UAE@XZ
// FUNCTION: SHH 0x10bfa7c0 ?OnHeapSwitch@?$TArray@UTAnimSlot@@@@UAEXXZ
// FUNCTION: SHH 0x10bfa800 ?OnHeapReset@?$TArray@UTAnimSlot@@@@UAEXXZ
// FUNCTION: SHH 0x10bfa8e0 ?SetLength@?$TArray@UTAnimSlot@@@@QAEXHABUTAnimSlot@@@Z
// FUNCTION: SHH 0x10bfab10 ??1?$TArray@UTAnimationRep@TAnimationAPI@@@@UAE@XZ
// FUNCTION: SHH 0x10bfac90 ?Expand@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@AAEXH@Z
// FUNCTION: SHH 0x10bfad30 ?MoveToNewBuffer@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@AAEXXZ
// FUNCTION: SHH 0x10bfadb0 ?At@?$TArray@UTAnimationRep@TAnimationAPI@@@@QAEAAUTAnimationRep@TAnimationAPI@@H@Z
// FUNCTION: SHH 0x10bfaea0 ?Expand@?$TArray@UTAnimationRep@TAnimationAPI@@@@AAEXH@Z
// FUNCTION: SHH 0x10bfaf40 ?MoveToNewBuffer@?$TArray@UTAnimationRep@TAnimationAPI@@@@AAEXXZ
// FUNCTION: SHH 0x10bfb030 ??$Destroy@PAUTAnimationRep@TAnimationAPI@@@opt@@YAXPAUTAnimationRep@TAnimationAPI@@0@Z
// FUNCTION: SHH 0x10bfb090 ?At@?$TArray@UTCBoneAnimTarget@@@@QBEABUTCBoneAnimTarget@@H@Z
// FUNCTION: SHH 0x10bfb180 ?Erase@?$TArray@UTAnimSlot@@@@QAEXPAUTAnimSlot@@0@Z
// FUNCTION: SHH 0x10bfb290 ?Expand@?$TArray@UTAnimSlot@@@@AAEXH@Z
// FUNCTION: SHH 0x10bfb330 ??4TAnimSlot@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10bfb4a0 ?SetAllocLength@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@QAEXH@Z
// FUNCTION: SHH 0x10bfb650 ?Allocate@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@CAPAUTAccumulatedMatrixData@TGMMesh@@H@Z
// FUNCTION: SHH 0x10bfb6a0 ??$UninitializedCopy@PAUTAccumulatedMatrixData@TGMMesh@@PAU12@@opt@@YAXPAUTAccumulatedMatrixData@TGMMesh@@00@Z
// FUNCTION: SHH 0x10bfb770 ?SetAllocLength@?$TArray@UTAnimationRep@TAnimationAPI@@@@QAEXH@Z
// FUNCTION: SHH 0x10bfb950 ?Erase@?$TArray@UTAnimationRep@TAnimationAPI@@@@QAEXPAUTAnimationRep@TAnimationAPI@@0@Z
// FUNCTION: SHH 0x10bfba40 ?Allocate@?$TArray@UTAnimationRep@TAnimationAPI@@@@CAPAUTAnimationRep@TAnimationAPI@@H@Z
// FUNCTION: SHH 0x10bfba90 ?SetAllocLength@?$TArray@UTAnimSlot@@@@QAEXH@Z
// FUNCTION: SHH 0x10bfbce0 ?Erase@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@QAEXPAUTAccumulatedMatrixData@TGMMesh@@0@Z
// FUNCTION: SHH 0x10bfbdf0 ??$Move@PAUTAccumulatedMatrixData@TGMMesh@@PAU12@@opt@@YAXPAUTAccumulatedMatrixData@TGMMesh@@00@Z
// FUNCTION: SHH 0x10bfbf80 ?Allocate@?$TArray@UTAnimSlot@@@@CAPAUTAnimSlot@@H@Z
// FUNCTION: SHH 0x10bfaad0 ??_E?$TArray@UTAnimationRep@TAnimationAPI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bfac10 ??_E?$TArray@UTCBoneAnimTarget@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bfac50 ??_G?$TArray@UTAnimSlot@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bfbec0 ??$Move@PAUTAnimationRep@TAnimationAPI@@PAU12@@opt@@YAXPAUTAnimationRep@TAnimationAPI@@00@Z
// FUNCTION: SHH 0x10bf92b0 ?GetTypeInfo@TGMAnimMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10bf92e0 ?IsTypeOf@TGMAnimMesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10bf9360 ?IsTypeOf@TGMMesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10bf9400 ?GetParentTypeInfo@TGMAnimMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10bf9430 ?GetTypeName@TGMAnimMesh@@UAEPBDXZ
// FUNCTION: SHH 0x10bf9450 ?GetSkelInst@TGMAnimMesh@@UBEPAXXZ
// FUNCTION: SHH 0x10bf94a0 ?GetRagdollMgr@TGMAnimMesh@@UAEPAUTHavokRagdollManager@@XZ
// FUNCTION: SHH 0x10bf94c0 ??_ETGMAnimMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10bf9ab0 ??0?$TArray@M@@QAE@H@Z
// FUNCTION: SHH 0x10bf99e0 ??0?$TArray@M@@QAE@HABM@Z
// FUNCTION: SHH 0x10bfa9f0 ??0?$TArray@H@@QAE@H@Z
// FUNCTION: SHH 0x10bf9890 ?IsResourceValid@?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@QBE_NXZ
void TGMAnimMesh::UpdateHead(float time, float weight, float timeOld, float weightOld, float trackTime, float trackWeight, float fProceduralTween, bool bIsImportant) // FUNCTION: SHH 0x10bf6ab0
{
	if (m_slots.Length() == 0)
		return;
	TAnimSlot& slot = m_slots.At(14);
	slot.m_tweenInOutWeight = weight;
	slot.m_stateTweenWeight = weight;
	slot.m_stateIsTweening = false;
	TAnimPlayState& playState = slot.m_playstate;
	playState.m_entries[0].m_time = 0.0f;
	playState.m_entries[0].m_weight = 1.0f;
	playState.m_entries[0].m_additive = false;
	playState.m_entries[1].m_time = timeOld;
	playState.m_entries[1].m_weight = 0.0f;
	playState.m_entries[1].m_additive = true;
	playState.m_entries[2].m_time = trackTime;
	playState.m_entries[2].m_weight = trackWeight;
	playState.m_entries[2].m_additive = false;
	float invTrackWeight = 1.0 - trackWeight;
	MClamp(invTrackWeight, 0.0f, 1.0f); // the clamped value is not stored
	playState.m_entries[0].m_weight = invTrackWeight;
}
// FUNCTION: SHH 0x10bf9940 ?IsLoaded@?$TResource@UTHavokAnimData@HavokAnimationAPI@@@@QBE_NXZ
void TGMAnimMesh::RemapSkeleton() // FUNCTION: SHH 0x10bf6c10
{
	if (m_pModel.IsPtrValid() && m_pModel->GetBoneData())
	{
		TAnimationAPI::Skel_MapBones(m_pSkeletonState->GetInstanceData(), m_pModel, true);
	}
}