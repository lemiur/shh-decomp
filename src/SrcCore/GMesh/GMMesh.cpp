// include: c:\slayer\pc\slayer\stdglobal
#include <StdGlobalResource.h>
#include <EGInterface.h>
#include "GMMesh.h"
#include "GMMeshSpec.h"
#include "GMAttachment.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include "StdTime.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"













template <class T, unsigned int ResourceType, int Flags>
inline TResource<T> TResourceCache<T, ResourceType, Flags>::Lock(const char* fileName)
{
	resource entry;
	if (m_cache.Find(entry, fileName))
		return entry;

	TString file(fileName);
	resource res;
	{
		TFileName name(file, LOWERCASE);
		res.m_pResBase = IStandard->base.pIF->Res()->GetResource(name, ResourceType);
	}
	IStandard->base.pIF->Res()->Lock(res.m_pResBase, 0);
	m_cache.Insert(*file, res);
	return res;
}

template <class T, unsigned int ResourceType, int Flags>
inline void TResourceCache<T, ResourceType, Flags>::OnMapUnload()
{
	m_cache.Clear();
	m_cache.OnMapUnload();
}

// GLOBAL: SHH 0x11b7a648
TResourceCache<TMeshCapsuleInfo, RESOURCETYPE_CAP, 0> g_capsuleInfoCache;
// GLOBAL: SHH 0x11b7a5a0
TResourceCache<TMeshCapsuleInfo, RESOURCETYPE_BINARY_CAP, 0> g_binaryCapsuleInfoCache;

void TGMMesh::OnMapUnload() // FUNCTION: SHH 0x10c06400
{
	g_capsuleInfoCache.OnMapUnload();
	g_binaryCapsuleInfoCache.OnMapUnload();
}


























void TGMMesh::FreeLevelData() // FUNCTION: SHH 0x10c06440
{
	for (int i = m_dAttachment.Length() - 1; i >= 0; --i)
	{
		TGMAttachment* pAtt = m_dAttachment[i];
		if (!Mem_DataIsInGlobalHeap(pAtt))
		{
			delete pAtt;
			m_dAttachment.Remove(i);
		}
	}
}

void TGMMesh::HandleStreamingUnload() // FUNCTION: SHH 0x10c06530
{
}



int TAnimPlayStateEntry::AdvanceTime(float elapsed, bool looping) // FUNCTION: SHH 0x10c06540
{
	int loopCount = 0;

	float len = Length();
	if (len <= 0.0)
	{
		m_time = m_startTime;
		return 0;
	}

	float timeMin = m_startTime;
	float timeMax = m_endTime;

	if (IsPlayingBackwards())
	{
		timeMin = m_endTime;
		timeMax = m_startTime;
	}

	m_time += elapsed;

	if (looping)
	{
		while (m_time < timeMin)
		{
			m_time += len;
			--loopCount;
		}

		while (m_time > timeMax)
		{
			m_time -= len;
			++loopCount;
		}
	}
	else
	{
		m_time = MClamp(m_time, timeMin, timeMax);
	}

	return loopCount;
}






































void TGMMeshSpec::GetResourceLockName(TFileName& name) const // FUNCTION: SHH 0x10c06740
{
	name.Clear();
	const char* pPath = m_file.GetPath();
	if (m_useMapDir)
	{
		if (StrNICmp(pPath, "Levels", StrLen("Levels")) == 0)
		{	// the path already starts in the levels folder
		}
		else
			name.SetPath("Levels");
	}
	else
	{
		if (StrNICmp(pPath, "Meshes", StrLen("Meshes")) == 0)
		{	// the path already starts in the meshes folder
		}
		else
			name.SetPath("Meshes");
	}
	name.ChildPath(m_file.GetPath());
	name.SetFileOnly(m_file);
	name.SetExt(IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_MODEL));
}

TGMMesh::TGMMesh() // FUNCTION: SHH 0x10c06830
	: m_StopCulling(false), m_validBoneanimState(false)
{
	m_pAttachmentInfo = 0;
	m_initialized = false;
	m_scaleCache = 1.0f;
	m_pModel = 0;
	m_baseMesh = 0;
	m_simplePlayState.m_entry.m_animation = 0;
	m_simplePlayState.m_entry.m_weight = 0.0f;
}
TGMMesh::~TGMMesh() // FUNCTION: SHH 0x10c069b0
{
	Unload();
}









































































































































void TGMMesh::SlayEd_Load(const TGMMeshSpec& spec) // FUNCTION: SHH 0x10c07220
{
	if (LoadPhysics(spec))
	{
		InitPhysics();
	}
}
































































void TGMMesh::InitPhysics() // FUNCTION: SHH 0x10c07840
{
}













































































































































































TVector TGMMesh::GetMeshOrigin() // FUNCTION: SHH 0x10c07c40
{
	return m_pModel->GetWorldTransform().GetTranslation();
}

void TGMMesh::GetLocalBounds(unsigned short mesh, TBoundBox& bbLocal) // STUB: SHH 0x10c08500
{
	if (m_pModel->GetNumMeshes() > 0)
		m_pModel->GetMesh(mesh)->GetTemplate()->GetBoundBox(bbLocal);
}

const TIDString& TGMMesh::GetNameID() const // FUNCTION: SHH 0x10c08580 // The retail TResource dereference still needs recovery.
{
	return m_pModel->GetNameID();
}

const char* TGMMesh::GetName() const // FUNCTION: SHH 0x10c085b0 // The retail TResource dereference still needs recovery.
{
	return m_pModel->GetName();
}

bool TGMMesh::AddToDefaultWorldRenderList(unsigned int addPerFrame) // FUNCTION: SHH 0x10c085e0 // The retail TResource dereference still needs recovery.
{
	return m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), addPerFrame);
}

bool TGMMesh::RemoveFromDefaultWorldRenderList() // FUNCTION: SHH 0x10c08620 // The retail TResource dereference still needs recovery.
{
	return m_pModel->RemoveFromAllRenderLists();
}


void TGMMesh::TweenToAnimation(int slot, TResource<HavokAnimationAPI::THavokAnimData> anim, float tweenLength, float offsetTicks, float startTime, float endTime, bool looping, float speed) // FUNCTION: SHH 0x10c08650
{
	SetupPlayStateEntry(m_simplePlayState.m_entry, anim, 1.0f, offsetTicks, startTime, endTime, speed);
	m_simplePlayState.m_entry.m_additive = false;
	m_simplePlayState.m_bLooping = looping;
}































































































































void TGMMesh::UpdateSlotAnimTime(int slot, float ticks, bool isTweening, float tweenWeight, float elapsed) // FUNCTION: SHH 0x10c08dd0
{
	float length = m_simplePlayState.m_entry.Length();
	float curAnimTime = m_simplePlayState.m_entry.m_time;
	elapsed = ticks * TTickTime::m_tickTime - curAnimTime;
	if (length * 0.5 < elapsed)
		elapsed -= length;
	else if (length * -0.5 > elapsed)
		elapsed += length;
	if (MAbs(elapsed) > 0.001f)
		UpdatePlayStateEntry(m_simplePlayState.m_entry, elapsed, m_simplePlayState.m_bLooping, 1.0f);
}

int TGMMesh::GetNumAnimations() const // FUNCTION: SHH 0x10c08f40
{
	if (m_simplePlayState.m_entry.m_weight <= 0.0)
		return 0;

	return 1;
}

TResource<HavokAnimationAPI::THavokAnimData> TGMMesh::GetAnimation(int index) const // FUNCTION: SHH 0x10c08f70
{
	if (index < 0 || index >= GetNumAnimations())
		return TResource<HavokAnimationAPI::THavokAnimData>();

	return m_simplePlayState.m_entry.m_animation;
}

float TGMMesh::GetAnimationTime(int index) const // FUNCTION: SHH 0x10c08fc0
{
	if (index < 0 || index >= GetNumAnimations())
		return 0.0f;

	return m_simplePlayState.m_entry.m_time;
}

void TGMMesh::MatrixDelta(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to) // FUNCTION: SHH 0x10c08ff0
{
	TMatrix4 inverse;
	Matrix4Inverse(&inverse, &from);






	Matrix4Mul(&dst, &to, &inverse);
}

#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
void TGMMesh::AnimMatrixDelta(TMatrix4& dst, float time1, float time2, TResource<HavokAnimationAPI::THavokAnimData> animHandle, bool bIncludeOriginBone) // FUNCTION: SHH 0x10c09250
{
	TMatrix4 before(true);
	TMatrix4 after(true);
	TAnimationAPI::Skel_GetOriginTransformForAnimInModelSpace(animHandle, time1, before, bIncludeOriginBone);
	TAnimationAPI::Skel_GetOriginTransformForAnimInModelSpace(animHandle, time2, after, bIncludeOriginBone);
	MatrixDelta(dst, before, after);
}

#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "StdHashString.h"
#include "StdContainerManager.h"
#include "StdDynArray.hpp"
#include "GMAttachment.h"

struct TGMAttachment;

// FUNCTION: SHH 0x10c0ab90 ?Clear@?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10c0ace0 ?HashKey@?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10c0ae70 ?Free@?$THashAllocator@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEPAU?$THashNode@U?$TResource@UTMeshCapsuleInfo@@@@@@PAU2@@Z
// FUNCTION: SHH 0x10c0aef0 ??0?$TArray@PAUTGMAttachment@@@@QAE@XZ
// FUNCTION: SHH 0x10c0af70 ??1?$TArray@PAUTGMAttachment@@@@UAE@XZ
// FUNCTION: SHH 0x10c0b060 ?Clear@?$TArray@PAUTGMAttachment@@@@QAEXXZ
// FUNCTION: SHH 0x10c0b0e0 ?OnHeapSwitch@?$TArray@PAUTGMAttachment@@@@UAEXXZ
// FUNCTION: SHH 0x10c0b120 ?OnHeapReset@?$TArray@PAUTGMAttachment@@@@UAEXXZ
// FUNCTION: SHH 0x10c0b1e0 ?Remove@?$TArray@PAUTGMAttachment@@@@QAE_NH@Z
// FUNCTION: SHH 0x10c0b500 ??0?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAE@XZ
// FUNCTION: SHH 0x10c0b580 ??1?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@UAE@XZ
// FUNCTION: SHH 0x10c0b690 ?OnHeapSwitch@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@UAEXXZ
// FUNCTION: SHH 0x10c0b6d0 ?OnHeapReset@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@UAEXXZ
// FUNCTION: SHH 0x10c0b7b0 ?Add@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEHABU?$TResource@UTMeshCapsuleInfo@@@@@Z
// FUNCTION: SHH 0x10c0b900 ??0?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10c0bbf0 ??$ClearAndDelete@U?$TArray@PAUTGMAttachment@@@@@@YAXAAU?$TArray@PAUTGMAttachment@@@@@Z
// FUNCTION: SHH 0x10c0bd10 ??_E?$TArray@PAUTGMAttachment@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c0bd90 ??_E?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c0be10 ?At@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEAAUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH 0x10c0bff0 ?At@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEAAU?$TResource@UTMeshCapsuleInfo@@@@H@Z
// FUNCTION: SHH 0x10c0c0e0 ?Expand@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@AAEXH@Z
// FUNCTION: SHH 0x10c0c180 ?MoveToNewBuffer@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@AAEXXZ
// FUNCTION: SHH 0x10c0c250 ?SetAllocLength@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10c0c470 ?Allocate@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@CAPAU?$TResource@UTMeshCapsuleInfo@@@@H@Z
// FUNCTION: SHH 0x10c0c4c0 ?Erase@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEXPAU?$TResource@UTMeshCapsuleInfo@@@@0@Z
// FUNCTION: SHH 0x10c0c640 ??_E?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c0c680 ??1?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@UAE@XZ
// FUNCTION: SHH 0x10c0c740 ??1?$THashAllocator@U?$TResource@UTMeshCapsuleInfo@@@@@@QAE@XZ

template void THashString<TResource<TMeshCapsuleInfo>, 37>::Clear();
template unsigned int THashString<TResource<TMeshCapsuleInfo>, 37>::HashKey(char const*)const ;
template THashNode<TResource<TMeshCapsuleInfo> >* THashAllocator<TResource<TMeshCapsuleInfo> >::Free(THashNode<TResource<TMeshCapsuleInfo> >*);
template TArray<TGMAttachment*>::TArray();
template TArray<TGMAttachment*>::~TArray();
template void TArray<TGMAttachment*>::Clear();
template void TArray<TGMAttachment*>::OnHeapSwitch();
template void TArray<TGMAttachment*>::OnHeapReset();
template bool TArray<TGMAttachment*>::Remove(int);
template TArray<TResource<TMeshCapsuleInfo> >::TArray();
template TArray<TResource<TMeshCapsuleInfo> >::~TArray();
template void TArray<TResource<TMeshCapsuleInfo> >::OnHeapSwitch();
template void TArray<TResource<TMeshCapsuleInfo> >::OnHeapReset();
template int TArray<TResource<TMeshCapsuleInfo> >::Add(TResource<TMeshCapsuleInfo> const&);
template TArray<TMeshCapsuleInfo::TCapsule const*>::TArray();
template void ClearAndDelete<TArray<TGMAttachment*> >(TArray<TGMAttachment*>&);
template TMeshCapsuleInfo::TCapsule& TArray<TMeshCapsuleInfo::TCapsule>::At(int);
template TResource<TMeshCapsuleInfo>& TArray<TResource<TMeshCapsuleInfo> >::At(int);
template void TArray<TResource<TMeshCapsuleInfo> >::Expand(int);
template void TArray<TResource<TMeshCapsuleInfo> >::MoveToNewBuffer();
template void TArray<TResource<TMeshCapsuleInfo> >::SetAllocLength(int);
template TResource<TMeshCapsuleInfo>* TArray<TResource<TMeshCapsuleInfo> >::Allocate(int);
template void TArray<TResource<TMeshCapsuleInfo> >::Erase(TResource<TMeshCapsuleInfo>*, TResource<TMeshCapsuleInfo>*);
template THashString<TResource<TMeshCapsuleInfo>, 37>::~THashString();
template THashAllocator<TResource<TMeshCapsuleInfo> >::~THashAllocator();

// FUNCTION: SHH 0x10c0b250 ??0?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@QAE@XZ
template TArray<TGMMesh::TAccumulatedMatrixData>::TArray();
// FUNCTION: SHH 0x10c0b2d0 ??1?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@UAE@XZ
template TArray<TGMMesh::TAccumulatedMatrixData>::~TArray();
// FUNCTION: SHH 0x10c0b3e0 ?OnHeapSwitch@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@UAEXXZ
template void TArray<TGMMesh::TAccumulatedMatrixData>::OnHeapSwitch();
// FUNCTION: SHH 0x10c0b420 ?OnHeapReset@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@UAEXXZ
template void TArray<TGMMesh::TAccumulatedMatrixData>::OnHeapReset();
// FUNCTION: SHH 0x10c0b980 ??0?$TArray@PBUTBaseConstraint@TMeshConstraintInfo@@@@QAE@XZ
template TArray<TMeshConstraintInfo::TBaseConstraint const*>::TArray();
// FUNCTION: SHH 0x10c0ba00 ??1?$TArray@PBUTBaseConstraint@TMeshConstraintInfo@@@@UAE@XZ
template TArray<TMeshConstraintInfo::TBaseConstraint const*>::~TArray();
// FUNCTION: SHH 0x10c0baf0 ?OnHeapSwitch@?$TArray@PBUTBaseConstraint@TMeshConstraintInfo@@@@UAEXXZ
template void TArray<TMeshConstraintInfo::TBaseConstraint const*>::OnHeapSwitch();
// FUNCTION: SHH 0x10c0bb30 ?OnHeapReset@?$TArray@PBUTBaseConstraint@TMeshConstraintInfo@@@@UAEXXZ
template void TArray<TMeshConstraintInfo::TBaseConstraint const*>::OnHeapReset();
// FUNCTION: SHH 0x10c0bf00 ?At@?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@QAEAAUTAccumulatedMatrixData@TGMMesh@@H@Z
template TGMMesh::TAccumulatedMatrixData& TArray<TGMMesh::TAccumulatedMatrixData>::At(int);
// FUNCTION: SHH 0x10c0bd50 ??_E?$TArray@UTAccumulatedMatrixData@TGMMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c0bdd0 ??_E?$TArray@PBUTBaseConstraint@TMeshConstraintInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c09f30 ??_ETGMMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10c0a120 ??C?$TResource@UTRndModel@@@@QBEPBUTRndModel@@XZ
// FUNCTION: SHH 0x10c0a1d0 ??C?$TResource@UTMeshAttachmentInfo@@@@QAEPAUTMeshAttachmentInfo@@XZ
// FUNCTION: SHH 0x10c0a650 ??C?$TResource@UTMeshCapsuleInfo@@@@QAEPAUTMeshCapsuleInfo@@XZ
template TMeshAttachmentInfo* TResource<TMeshAttachmentInfo>::operator->();
template TMeshCapsuleInfo* TResource<TMeshCapsuleInfo>::operator->();

// STUB: SHH 0x10c0a330 ?Lock@?$TResourceCache@UTMeshCapsuleInfo@@$0BH@$0A@@@QAE?AU?$TResource@UTMeshCapsuleInfo@@@@PBD@Z // The TFileName and TIDString temporaries have different lifetimes and unwind state.
template TResource<TMeshCapsuleInfo> TResourceCache<TMeshCapsuleInfo, RESOURCETYPE_CAP, 0>::Lock(const char*);
// STUB: SHH 0x10c0a4c0 ?Lock@?$TResourceCache@UTMeshCapsuleInfo@@$0CL@$0A@@@QAE?AU?$TResource@UTMeshCapsuleInfo@@@@PBD@Z // The TFileName and TIDString temporaries have different lifetimes and unwind state.
template TResource<TMeshCapsuleInfo> TResourceCache<TMeshCapsuleInfo, RESOURCETYPE_BINARY_CAP, 0>::Lock(const char*);
// FUNCTION: SHH 0x10c0a7b0 ?OnMapUnload@?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10c0c5c0 ??0?$TResourceCache@UTMeshCapsuleInfo@@$0BH@$0A@@@QAE@XZ
// FUNCTION: SHH 0x10c0c7a0 ??0?$TResourceCache@UTMeshCapsuleInfo@@$0CL@$0A@@@QAE@XZ

// Compiler-emitted functions.
// FUNCTION: SHH 0x10c0a900 ?Find@?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@QBE_NAAU?$TResource@UTMeshCapsuleInfo@@@@PBD@Z

// STUB: SHH 0x10c0adb0 ?Allocate@?$THashAllocator@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEPAU?$THashNode@U?$TResource@UTMeshCapsuleInfo@@@@@@XZ
template THashNode<TResource<TMeshCapsuleInfo> >* THashAllocator<TResource<TMeshCapsuleInfo> >::Allocate();
