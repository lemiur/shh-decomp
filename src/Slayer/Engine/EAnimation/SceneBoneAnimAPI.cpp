#include "StdDynArray.hpp"
#include "SceneBoneAnimAPI.h"
#include "HavokAnimationAPI.h"
#include "StdHashString.h"
#include <stdio.h>

namespace TAnimationAPI
{
TAnimationRep::~TAnimationRep() // FUNCTION: SHH 0x10fcfd40
{
}

TAnimationRep& TAnimationRep::operator=(const TAnimationRep& other) // FUNCTION: SHH 0x10fcfd50
{
	m_animation = other.m_animation;
	m_updateTrackMask = other.m_updateTrackMask;
	m_isFacial = other.m_isFacial;
	m_group = other.m_group;
	m_dirty = other.m_dirty;
	m_time = other.m_time;
	m_weight = other.m_weight;
	return *this;
}

bool TAnimationRep::operator==(const TAnimationRep& other) // FUNCTION: SHH 0x10fcfdc0
{
	return m_animation == other.m_animation
		&& m_group == other.m_group
		&& m_time == other.m_time
		&& m_weight == other.m_weight
		&& m_updateTrackMask == other.m_updateTrackMask
		&& m_isFacial == other.m_isFacial;
}

TSkeletonState::TSkeletonState(void* pInstanceData, TResource<HavokAnimationAPI::THavokAnimData> animation, void* pGroup) // STUB: SHH 0x10fcfe60 // The inline animation constructor still allocates a different caller frame.
{
	m_instanceData = pInstanceData;
	m_dirty = true;
	m_numFacialAnimReps = 0;
	TAnimationRep rep(animation, pGroup, 0.0f, 1.0f);
	AddRep(rep);
}

TSkeletonState::~TSkeletonState() // FUNCTION: SHH 0x10fcff20
{
	if (m_instanceData)
	{
		ReleaseSkeletonInstance(m_instanceData);
	}
	m_dAnimation.Clear();
}

int TSkeletonState::FindRep(TResource<HavokAnimationAPI::THavokAnimData> animation) // FUNCTION: SHH 0x10fcff90
{
	int count = m_dAnimation.Length();
	for (int i = 0; i < count; ++i)
	{
		if (animation == m_dAnimation[i].GetAnimation())
		{
			return i;
		}
	}
	return -1;
}

void L_EliminateDuplicates(const TArray<const char*>& dSource, TArray<const char*>& dUnique) // STUB: SHH 0x10fd0000 // The hash and insertion path agrees, but the original stack reservation is still unexplained.
{
	THashString<int, 101> hNames(false);
	for (int i = 0; i < dSource.Length(); ++i)
	{
		int nPrevious;
		if (!hNames.Find(nPrevious, dSource[i]))
		{
			hNames.Insert(dSource[i], i);
			dUnique.Add(dSource[i]);
		}
	}
}

void* Resource_LoadAnim(TArchive& archive, int bytes, const TFileName&, void*) // FUNCTION: SHH 0x10fd03a0
{
	HavokAnimationAPI::THavokAnimData* pAnim = GetAnimation(archive, bytes, 0, 0);
	return pAnim;
}

const char* Resource_StatSkel(void* pData, int, int iter, char* output) // FUNCTION: SHH 0x10fd03d0
{
	HavokAnimationAPI::THavokSkeletonData* pSkel = static_cast<HavokAnimationAPI::THavokSkeletonData*>(pData);
	switch (iter)
	{
	case 1:
		sprintf(output, "%d", pSkel->GetNumBones());
		return "BoneCount";
	default:
		return 0;
	}
}

void Resource_InitSkel(void*) // FUNCTION: SHH 0x10fd0580
{
}

void Resource_InitAnim(void*) // FUNCTION: SHH 0x10fd0590
{
}

void Resource_AnimMapUnload(void* pData) // FUNCTION: SHH 0x10fd05a0
{
	if (!pData)
	{
		return;
	}

	HavokAnimationAPI::THavokAnimData* pAnim = static_cast<HavokAnimationAPI::THavokAnimData*>(pData);
	Mem_DataIsInGlobalHeap(pAnim); // R36: The original discards the heap query result.
}

void Resource_UnloadSkel(void* pData) // FUNCTION: SHH 0x10fd05d0
{
	delete static_cast<HavokAnimationAPI::THavokSkeletonData*>(pData);

}


void Resource_UnloadAnim(void* pData) // FUNCTION: SHH 0x10fd0620
{
	ReleaseAnimation(static_cast<HavokAnimationAPI::THavokAnimData*>(pData));
}


























































































































































































































void Skel_ProcessCallbacks(void* hAnim, float elapsed) // FUNCTION: SHH 0x10fd07b0
{
	HavokAnimationAPI::THavokSkeletonInst* pInst = static_cast<HavokAnimationAPI::THavokSkeletonInst*>(hAnim);

	ASSERT(pInst != NULL);
	pInst->ProcessCallbacks(elapsed);
}





void Skel_RegisterCallback(void* hAnim, TAnimationCallback* pCallback) // FUNCTION: SHH 0x10fd0800
{
	HavokAnimationAPI::THavokSkeletonInst* pInst = static_cast<HavokAnimationAPI::THavokSkeletonInst*>(hAnim);

	ASSERT(pInst != NULL);
	pInst->RegisterCallback(pCallback);
}





void Skel_UnregisterCallback(void* hAnim, TAnimationCallback* pCallback) // FUNCTION: SHH 0x10fd0850
{
	HavokAnimationAPI::THavokSkeletonInst* pInst = static_cast<HavokAnimationAPI::THavokSkeletonInst*>(hAnim);

	ASSERT(pInst != NULL);
	pInst->UnregisterCallback(pCallback);
}

bool FacialAnimation_IsValid() // FUNCTION: SHH 0x10fd08a0
{
	return true;
}

TFacialAnimation* FacialAnimation_Get() // FUNCTION: SHH 0x10fd0930
{
	return 0;
}
}





struct TBoneAnimPackageRef;
struct TBoneAnimRef;

// FUNCTION: SHH 0x10fd1890 ?Clear@?$TArray@PAUTBoneAnimPackageRef@@@@QAEXXZ
// FUNCTION: SHH 0x10fd1910 ?Add@?$TArray@PAUTBoneAnimPackageRef@@@@QAEHABQAUTBoneAnimPackageRef@@@Z
// FUNCTION: SHH 0x10fd1a70 ?Expand@?$TArray@PAUTBoneAnimPackageRef@@@@AAEXH@Z
// FUNCTION: SHH 0x10fd1b10 ?MoveToNewBuffer@?$TArray@PAUTBoneAnimPackageRef@@@@AAEXXZ
// FUNCTION: SHH 0x10fd1bc0 ?SetAllocLength@?$TArray@PAUTBoneAnimPackageRef@@@@QAEXH@Z
// FUNCTION: SHH 0x10fd1d70 ?Allocate@?$TArray@PAUTBoneAnimPackageRef@@@@CAPAPAUTBoneAnimPackageRef@@H@Z
// FUNCTION: SHH 0x10fd1dc0 ?Erase@?$TArray@PAUTBoneAnimPackageRef@@@@QAEXPAPAUTBoneAnimPackageRef@@0@Z
// FUNCTION: SHH 0x10fd1ea0 ??0?$TArray@PAUTBoneAnimRef@@@@QAE@XZ
// FUNCTION: SHH 0x10fd1f20 ?OnHeapSwitch@?$TArray@PAUTBoneAnimRef@@@@UAEXXZ
// FUNCTION: SHH 0x10fd1f60 ?OnHeapReset@?$TArray@PAUTBoneAnimRef@@@@UAEXXZ
// FUNCTION: SHH 0x10fd2020 ??_E?$TArray@PAUTBoneAnimRef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fd2060 ??1?$TArray@PAUTBoneAnimRef@@@@UAE@XZ
// FUNCTION: SHH 0x10fd2150 ??0?$TArray@PAUTBoneAnimPackageRef@@@@QAE@XZ
// FUNCTION: SHH 0x10fd21d0 ?OnHeapSwitch@?$TArray@PAUTBoneAnimPackageRef@@@@UAEXXZ
// FUNCTION: SHH 0x10fd2210 ?OnHeapReset@?$TArray@PAUTBoneAnimPackageRef@@@@UAEXXZ
// FUNCTION: SHH 0x10fd22d0 ??_G?$TArray@PAUTBoneAnimPackageRef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fd2310 ??1?$TArray@PAUTBoneAnimPackageRef@@@@UAE@XZ

template void TArray<TBoneAnimPackageRef*>::Clear();
template int TArray<TBoneAnimPackageRef*>::Add(TBoneAnimPackageRef* const&);
template void TArray<TBoneAnimPackageRef*>::Expand(int);
template void TArray<TBoneAnimPackageRef*>::MoveToNewBuffer();
template void TArray<TBoneAnimPackageRef*>::SetAllocLength(int);
template TBoneAnimPackageRef** TArray<TBoneAnimPackageRef*>::Allocate(int);
template void TArray<TBoneAnimPackageRef*>::Erase(TBoneAnimPackageRef**, TBoneAnimPackageRef**);
template TArray<TBoneAnimRef*>::TArray();
template void TArray<TBoneAnimRef*>::OnHeapSwitch();
template void TArray<TBoneAnimRef*>::OnHeapReset();
template TArray<TBoneAnimRef*>::~TArray();
template TArray<TBoneAnimPackageRef*>::TArray();
template void TArray<TBoneAnimPackageRef*>::OnHeapSwitch();
template void TArray<TBoneAnimPackageRef*>::OnHeapReset();
template TArray<TBoneAnimPackageRef*>::~TArray();
