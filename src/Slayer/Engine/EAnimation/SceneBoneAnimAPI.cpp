#include "Slayer\Standard\StdHashString.h"
#include "StdDynArray.hpp"
#include "HavokAnimationAPI.h"
#include <stdio.h>
#include "SceneFacialAnimation.h"
#include "../../Tools/HavokTools/BoneGroupFileNames.h"
#include "../../StdGlobal/StdGlobalParams.h"
static float FPS = 60.0f; static float R2D = 57.29578f; // no retail code reads them
namespace TAnimationAPI {



// include: c:\slayer\PC

































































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
bool dbAnimationAPI = false; THashAllocator<TBoneAnimRef>* m_pNodes = 0; static const char* s_pCurrentScriptName = 0;
// GLOBAL: SHH 0x11dfc70c
THashString<TBoneAnimPackageRef*, 37>* h_Packages = 0;
// GLOBAL: SHH 0x11dfc710
TArray<TBoneAnimRef*> s_dTempRefs;
// GLOBAL: SHH 0x11dfc730
TArray<TBoneAnimPackageRef*> m_dPackages;
#include "StdTimer.h"
#include "../../StdGlobal/EGInterface.h"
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
// GLOBAL: SHH 0x11900718
bool m_mustResourceScan = true;
// Starts Havok's animation system and forgets all animation packages.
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
void* TAnimationAPI::Resource_LoadSkel(TArchive& archive, int bytes, const TFileName& filename, void*) // FUNCTION: SHH 0x10fd0340
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
		return CreateNativeSkeletonData(archive, bytes, filename);
	else
		return CreateNonNativeSkeletonData(archive, bytes, filename);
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
		static int GetTotalAnimationTrackCount(HavokAnimationAPI::THavokAnimData* pAnim) // FUNCTION: SHH 0x10fd0500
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



// Does nothing: a skeleton is ready for use as soon as it is loaded.
void Resource_InitSkel(void*) // FUNCTION: SHH 0x10fd0580
{
}

// Does nothing: an animation is ready for use as soon as it is loaded.
void Resource_InitAnim(void*) // FUNCTION: SHH 0x10fd0590
{
}

// Called for each animation when the map is unloaded. Has no effect: the result of its check is not used.
void Resource_AnimMapUnload(void* pData) // FUNCTION: SHH 0x10fd05a0
{
	if (!pData)
	{
		return;
	}

	HavokAnimationAPI::THavokAnimData* pAnim = static_cast<HavokAnimationAPI::THavokAnimData*>(pData);
	Mem_DataIsInGlobalHeap(pAnim); // R36: The original discards the heap query result.
}

// Frees a skeleton when the resource system unloads it.
void Resource_UnloadSkel(void* pData) // FUNCTION: SHH 0x10fd05d0
{
	delete static_cast<HavokAnimationAPI::THavokSkeletonData*>(pData);

}
// Frees an animation when the resource system unloads it.
void Resource_UnloadAnim(void* pData) // FUNCTION: SHH 0x10fd0620
{
	ReleaseAnimation(static_cast<HavokAnimationAPI::THavokAnimData*>(pData));
}


// Loads the named animations and locks them in memory. handles gets one entry per name; the names that were not
// found are also listed in noMatchesOut. The packages, the "in use" list and the last parameter are ignored.
void LoadAnimations(const TArray<const char*>& packages, const TArray<const char*>& animNames, const TArray<bool>* pAnimNamesInUse, TArray<TResource<HavokAnimationAPI::THavokAnimData> >& handles, TArray<const char*>& noMatchesOut, bool) // FUNCTION: SHH 0x10fd0640
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "GetAnims");
	Mem_PushCategory("BoneAnims", MEMORYGROUP_SCRIPT_ANIMATION);
	for (int i = 0; i < animNames.Length(); ++i)
	{
		TResource<HavokAnimationAPI::THavokAnimData> handle;
		IStandard->base.pIF->Res()->GetResource(handle, TIDString(animNames[i]), RESOURCETYPE_SKELETON_ANIM);
		IStandard->base.pIF->Res()->Lock(handle);
		handles.Add(handle);
		if (!handle.IsPtrValid())
			noMatchesOut.Add(animNames.At(i));
	}
	Mem_PopCategory("BoneAnims");

	TTimerManager::PopTimer(__FILE__, __LINE__);
}


// Updates the callbacks registered on a skeleton, such as foot IK. elapsed is the time in seconds since the
// last update.
void Skel_ProcessCallbacks(void* hAnim, float elapsed) // FUNCTION: SHH 0x10fd07b0
{
	HavokAnimationAPI::THavokSkeletonInst* pInst = static_cast<HavokAnimationAPI::THavokSkeletonInst*>(hAnim);

	ASSERT(pInst != NULL);
	pInst->ProcessCallbacks(elapsed);
}



// Adds a callback, such as foot IK or a spring, that adjusts the pose on every update. The skeleton takes
// ownership of it.
void Skel_RegisterCallback(void* hAnim, TAnimationCallback* pCallback) // FUNCTION: SHH 0x10fd0800
{
	HavokAnimationAPI::THavokSkeletonInst* pInst = static_cast<HavokAnimationAPI::THavokSkeletonInst*>(hAnim);

	ASSERT(pInst != NULL);
	pInst->RegisterCallback(pCallback);
}



// Removes a callback from the skeleton without deleting it. Only works for the callback that was registered
// first.
void Skel_UnregisterCallback(void* hAnim, TAnimationCallback* pCallback) // FUNCTION: SHH 0x10fd0850
{
	HavokAnimationAPI::THavokSkeletonInst* pInst = static_cast<HavokAnimationAPI::THavokSkeletonInst*>(hAnim);

	ASSERT(pInst != NULL);
	pInst->UnregisterCallback(pCallback);
}
















// Always returns true: facial animation is supported on this platform.
bool FacialAnimation_IsValid() // FUNCTION: SHH 0x10fd08a0
{
	return true;
}



// Creates a new facial animation. The caller owns it.
TFacialAnimation* FacialAnimation_Init() // FUNCTION: SHH 0x10fd08b0
{
	return new TFacialAnimation;
}




// Always returns NULL: there is no shared facial animation.
TFacialAnimation* FacialAnimation_Get() // FUNCTION: SHH 0x10fd0930
{
	return 0;
}
}





























































#include "../../StdGlobal/EGInterface.h"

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
