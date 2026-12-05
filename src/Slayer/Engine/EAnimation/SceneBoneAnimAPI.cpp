#include "StdDynArray.hpp"
#include "SceneBoneAnimAPI.h"
#include "HavokAnimationAPI.h"
#include "StdHashString.h"
#include <stdio.h>
#include "SceneFacialAnimation.h"
namespace TAnimationAPI
{
TAnimationRep::~TAnimationRep() // FUNCTION: SHH 0x10fcfd40
{
}
// include: c:\slayer\PC\Slayer\Standard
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

TSkeletonState::TSkeletonState(void* pInstanceData, TResource<HavokAnimationAPI::THavokAnimData> animation, void* pGroup) // FUNCTION: SHH 0x10fcfe60 // The inline animation constructor still allocates a different caller frame.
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

void L_EliminateDuplicates(const TArray<const char*>& dSource, TArray<const char*>& dUnique) // FUNCTION: SHH 0x10fd0000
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
}

struct TBoneAnimPackageRef;

// PC-only package cache records. Recovered member names describe their uses.
struct TBoneAnimRef
{
	TBoneAnimPackageRef* m_pPackage;
	unsigned int unk04;

	TBoneAnimRef() : m_pPackage(0), unk04(0) {}
};

struct TBoneAnimPackageRef
{
	THashString<TBoneAnimRef, 101> m_hAnimations;
	bool m_bObsolete;
	TString m_name;
	TString m_path;

	TBoneAnimPackageRef(THashAllocator<TBoneAnimRef>* pAllocator)
		: m_hAnimations(false, pAllocator)
	{
	}
};

// GLOBAL: SHH 0x11dfc704
THashAllocator<TBoneAnimRef>* m_pNodes;
// GLOBAL: SHH 0x11dfc70c
THashString<TBoneAnimPackageRef*, 37>* h_Packages;
// GLOBAL: SHH 0x11dfc730
TArray<TBoneAnimPackageRef*> m_dPackages;
#include "StdTimer.h"
#include "../../StdGlobal/EGInterface.h"
namespace TAnimationAPI
{
void L_BuildRefs(const char* pDirectory, const char* pPackageName, const char* pAnimName, void*) // FUNCTION: SHH 0x10fd0140
{
	if (!pDirectory)
	{
		return;
	}
	TBoneAnimRef* pAnimRef;
	TBoneAnimPackageRef* pPackage = h_Packages->Find(pPackageName);
	if (!pPackage)
	{
		pPackage = new TBoneAnimPackageRef(m_pNodes);
		pPackage->m_name.SetSimple(pPackageName);
		pPackage->m_bObsolete = !StrICmp(*pPackage->m_name, "obsolete");
		if (StrICmp(pDirectory, "animation"))
		{
			pPackage->m_path.Set("animation\\%s\\%s\\", pDirectory, pPackageName);
		}
		else
		{
			pPackage->m_path.Set("animation\\%s\\", pPackageName);
		}
		m_dPackages.Add(pPackage);
		h_Packages->Insert(*pPackage->m_name, pPackage);
	}

	if (!pPackage->m_hAnimations.Find(pAnimRef, pAnimName))
	{
		TBoneAnimRef ref;
		ref.m_pPackage = pPackage;
		pPackage->m_hAnimations.Insert(pAnimName, ref);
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

const char* Resource_StatAnim(void* pData, int bytes, int iter, char* output) // FUNCTION: SHH 0x10fd0420
{
	struct TInline
	{
		static int GetTotalAnimationTrackCount(HavokAnimationAPI::THavokAnimData* pAnim) // STUB: SHH 0x10fd0500 // Matches once THavokAnimData::GetHKAnimation is inline in HavokAnimationAPI.h; that move loses the out-of-line copy HavokAnimationAPI.obj emits until Skel_GetOriginTransformForAnimInModelSpace is written.
		{
			int total = 0;
			int numAnimations = pAnim->GetNumAnimations();
			for (int i = 0; i < numAnimations; ++i)
			{
				total += pAnim->GetHKAnimation(i)->m_numberOfTracks;
			}
			return total;
		}
	};
	HavokAnimationAPI::THavokAnimData* pAnim = static_cast<HavokAnimationAPI::THavokAnimData*>(pData);
	switch (iter)
	{
	case 1:
		sprintf(output, "%d", TInline::GetTotalAnimationTrackCount(pAnim));
		return "BoneCount";
	case 2:
		sprintf(output, "%.2f", pAnim->GetAnimationLength());
		return "Duration";
	case 3:
	{
		int numTracks = TInline::GetTotalAnimationTrackCount(pAnim);
		float length = pAnim->GetAnimationLength();
		int bytesPerBonePerSec = (int)((float)bytes / (float)numTracks / length);
		sprintf(output, "%d", bytesPerBonePerSec);
		return "Bytes/Bones/Sec";
	}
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




























































































void LoadAnimations(const TArray<const char*>& packages, const TArray<const char*>& animNames, const TArray<bool>* pAnimNamesInUse, TArray<TResource<HavokAnimationAPI::THavokAnimData> >& handles, TArray<const char*>& noMatchesOut, bool) // STUB: SHH 0x10fd0640 // Open. Body and calls agree; retail orders the TIDString reference temporary and the second resource-manager temporary the other way round.
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "GetAnims");
	Mem_PushCategory("BoneAnims", MEMORYGROUP_SCRIPT_ANIMATION);
	for (int i = 0; i < animNames.Length(); ++i)
	{
		TResource<HavokAnimationAPI::THavokAnimData> handle;
		handle.m_pResBase = IStandard->base.pIF->Res()->GetResource(TIDString(animNames[i]), RESOURCETYPE_SKELETON_ANIM);
		IStandard->base.pIF->Res()->Lock(handle.m_pResBase, 0);
		handles.Add(handle);
		if (!handle.IsPtrValid())
			noMatchesOut.Add(animNames.At(i));
	}
	Mem_PopCategory("BoneAnims");

	TTimerManager::PopTimer(__FILE__, __LINE__);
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

TFacialAnimation* FacialAnimation_Init() // FUNCTION: SHH 0x10fd08b0
{
	return new TFacialAnimation;
}

TFacialAnimation* FacialAnimation_Get() // FUNCTION: SHH 0x10fd0930
{
	return 0;
}
}





// FUNCTION: SHH 0x10fd0c40 ??0TBoneAnimPackageRef@@QAE@PAU?$THashAllocator@UTBoneAnimRef@@@@@Z
// FUNCTION: SHH 0x10fd0d20 ??1?$THashString@UTBoneAnimRef@@$0GF@@@UAE@XZ
// FUNCTION: SHH 0x10fd0de0 ?Find@?$THashString@UTBoneAnimRef@@$0GF@@@QBE_NAAPAUTBoneAnimRef@@PBD@Z
// FUNCTION: SHH 0x10fd0ea0 ?Insert@?$THashString@UTBoneAnimRef@@$0GF@@@QAEXPBDUTBoneAnimRef@@@Z
// FUNCTION: SHH 0x10fd1080 ?Find@?$THashString@PAUTBoneAnimPackageRef@@$0CF@@@QBEPAUTBoneAnimPackageRef@@PBD@Z
// FUNCTION: SHH 0x10fd1140 ?Insert@?$THashString@PAUTBoneAnimPackageRef@@$0CF@@@QAEXPBDPAUTBoneAnimPackageRef@@@Z
// FUNCTION: SHH 0x10fd1300 ??_E?$THashString@UTBoneAnimRef@@$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fd1340 ?HashKey@?$THashString@UTBoneAnimRef@@$0GF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10fd1410 ?Clear@?$THashString@UTBoneAnimRef@@$0GF@@@QAEXXZ
// FUNCTION: SHH 0x10fd1560 ?HashKey@?$THashString@PAUTBoneAnimPackageRef@@$0CF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10fd1630 ??1?$THashAllocator@UTBoneAnimRef@@@@QAE@XZ
// FUNCTION: SHH 0x10fd1690 ?Allocate@?$THashAllocator@UTBoneAnimRef@@@@QAEPAU?$THashNode@UTBoneAnimRef@@@@XZ
// FUNCTION: SHH 0x10fd1750 ?Allocate@?$THashAllocator@PAUTBoneAnimPackageRef@@@@QAEPAU?$THashNode@PAUTBoneAnimPackageRef@@@@XZ
// FUNCTION: SHH 0x10fd1810 ?Free@?$THashAllocator@UTBoneAnimRef@@@@QAEPAU?$THashNode@UTBoneAnimRef@@@@PAU2@@Z

template THashString<TBoneAnimRef, 101>::~THashString();
template bool THashString<TBoneAnimRef, 101>::Find(TBoneAnimRef*&, const char*) const;
template void THashString<TBoneAnimRef, 101>::Insert(const char*, TBoneAnimRef);
template TBoneAnimPackageRef* THashString<TBoneAnimPackageRef*, 37>::Find(const char*) const;
template void THashString<TBoneAnimPackageRef*, 37>::Insert(const char*, TBoneAnimPackageRef*);
template unsigned int THashString<TBoneAnimRef, 101>::HashKey(const char*) const;
template void THashString<TBoneAnimRef, 101>::Clear();
template unsigned int THashString<TBoneAnimPackageRef*, 37>::HashKey(const char*) const;
template THashAllocator<TBoneAnimRef>::~THashAllocator();
template THashNode<TBoneAnimRef>* THashAllocator<TBoneAnimRef>::Allocate();
template THashNode<TBoneAnimPackageRef*>* THashAllocator<TBoneAnimPackageRef*>::Allocate();
template THashNode<TBoneAnimRef>* THashAllocator<TBoneAnimRef>::Free(THashNode<TBoneAnimRef>*);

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

// GLOBAL: SHH 0x11900718
bool m_mustResourceScan = true;

void TAnimationAPI::Initialize() // FUNCTION: SHH 0x10fd02f0
{
	m_dPackages.Clear();
	m_mustResourceScan = true;
	Mem_PushCategory("Havok_System", MEMORYGROUP_PROGRAMMING);
	HavokAnimationAPI::Init();
	Mem_PopCategory("Havok_System");
}

void TAnimationAPI::Shutdown() // FUNCTION: SHH 0x10fd0330
{
	HavokAnimationAPI::Shutdown();
}

#include "../../StdGlobal/EGInterface.h"
#include "../../StdGlobal/StdGlobalParams.h"

void* TAnimationAPI::Resource_LoadSkel(TArchive& archive, int bytes, const TFileName& filename, void*) // STUB: SHH 0x10fd0340 // The packed-mode TString accessor still emits a stack temporary before dispatch.
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->createPakMode.GetBufPtr())
		return CreateNativeSkeletonData(archive, bytes, filename);
	else
		return CreateNonNativeSkeletonData(archive, bytes, filename);
}
