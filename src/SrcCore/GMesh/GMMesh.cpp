// include: c:\slayer\pc\slayer\stdglobal
// include: c:\slayer\PC
#include "slayer\standard\StdHashString.h"
#include <StdGlobalResource.h>
#include <EGInterface.h>
#include "GMMesh.h"
#include "GMMeshSpec.h"
#include "GMAttachment.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include "StdMemory.h"
#include "StdTime.h"
#include "StdTimer.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../GCore/GObjects/GO.h"
#include "../GCore/GObjects/IObject.h"
namespace physics { namespace import { const TResource<TMeshCollisionData> ImportHavokCollision(const TString&); } }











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














bool TGMMesh::Load(const TGMMeshSpec& spec) // STUB: SHH 0x10c06a90 // 1936/1926 B: alreadyLoaded/lowresMesh bool slot swap and second TempResource ~TResource_Base inlined vs called.
{
	bool lowresMesh;
	bool alreadyLoaded = false;


	TResource<TRndModel> pTemplate;
	TFileName resName, Path;
	spec.GetResourceLockName(resName);
	IStandard->base.pIF->Res()->GetResource(pTemplate, resName, RESOURCETYPE_MODEL);
	TTimerManager::PushTimer(__FILE__, __LINE__, "InitCharMeshLock");
	IStandard->base.pIF->Res()->Lock(pTemplate.m_pResBase, 0);
	TTimerManager::PopTimer(__FILE__, __LINE__);

	if (!m_pModel.IsPtrValid())
	{
		TMemoryGroup MemGroup;
		bool bDeducedCategory = IStandard->base.pIF->Res()->QueryResourceMemCategory(resName.GetPath(), "Mesh", MemGroup);

		if (pTemplate.IsPtrValid() || pTemplate.CanBeStreamed())
		{
			TTimerManager::PushTimer(__FILE__, __LINE__, "InitCharMeshAlloc");
			if (bDeducedCategory)
				Mem_PushCategory("Mesh", MemGroup);


			TTrivialMemoryPool::Enable();






			m_pModel.Allocate(RESOURCETYPE_MODEL);
			m_pModel->CreateFromTemplate(pTemplate, const_cast<char*>(spec.m_file.GetFile(REMOVE_EXT)));

			TTrivialMemoryPool::Disable();

			if (bDeducedCategory)
				Mem_PopCategory("Mesh");

			TTimerManager::PopTimer(__FILE__, __LINE__);

			TTimerManager::PushTimer(__FILE__, __LINE__, "InitCharMeshCopy");

			if (pTemplate.CanBeStreamed())
			{
				TResource_Base* pMasterResource = pTemplate.m_pResBase;
				TResource_Base* pInstanceResource = m_pModel.m_pResBase;
				TResource_Base TempResource;
				unsigned short memThread = (Threading_GetCurrentThreadId() == TResourceManager::s_streamingThread) ? 4 : 2;
				unsigned short newFlags = (pInstanceResource->m_flags | pMasterResource->m_flags) & ~memThread;


				if (pTemplate.IsResourceValid())
					newFlags |= memThread;

				TempResource = *pMasterResource;
				TempResource.m_pData = pInstanceResource->m_pData;
				*m_pModel.m_pResBase = TempResource;
				m_pModel.m_pResBase->m_flags = newFlags;
			}
			TTimerManager::PopTimer(__FILE__, __LINE__);






			alreadyLoaded = false;
		}
	}




	else if (m_pModel.CanBeStreamed() && !m_pModel.IsLoaded() && pTemplate.IsPtrValid())
	{



		unsigned short templateMemValid = pTemplate.m_pResBase->m_flags & 6;
		unsigned short memThread = (Threading_GetCurrentThreadId() == TResourceManager::s_streamingThread) ? 4 : 2;

		pTemplate.m_pResBase->m_flags &= ~6;

		TTrivialMemoryPool::Enable();
		m_pModel->CreateFromTemplate(pTemplate, 0);
		TTrivialMemoryPool::Disable();


		TResource_Base* pMasterResource = pTemplate.m_pResBase;
		TResource_Base* pInstanceResource = m_pModel.m_pResBase;
		TResource_Base TempResource;
		unsigned short prevFlags = pInstanceResource->m_flags;

		TempResource = *pMasterResource;
		TempResource.m_pData = pInstanceResource->m_pData;
		*m_pModel.m_pResBase = TempResource;
		m_pModel.m_pResBase->m_flags |= prevFlags;


		pTemplate.m_pResBase->m_flags |= templateMemValid;

		m_pModel.m_pResBase->m_flags |= memThread;
	}

	lowresMesh = m_initialized;


	if (!m_pModel.IsPtrValid())
		return false;

	TFileName fileName;
	spec.GetResourceLockName(fileName);
	fileName.SetExt(".gin");

	if (m_pModel.IsPtrValid())
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "InitMesh_Tables");

		LoadPhysics(spec);

		TFileName fileName;
		spec.GetResourceLockName(fileName);
		if (LoadProperties(fileName.GetFilePath(REMOVE_EXT)))
			InitProperties();

		TTimerManager::PopTimer(__FILE__, __LINE__);
	}

	return true;
}








void TGMMesh::SlayEd_Load(const TGMMeshSpec& spec) // FUNCTION: SHH 0x10c07220
{
	if (LoadPhysics(spec))
	{
		InitPhysics();
	}
}

bool TGMMesh::LoadPhysics(const TGMMeshSpec& spec) // FUNCTION: SHH 0x10c07250
{
	TString filePath;
	if (!spec.m_ragdollName)
	{
		TFileName fileName;
		spec.GetResourceLockName(fileName);
		filePath = fileName.GetFilePath(REMOVE_EXT);
	}
	else
	{
		filePath = spec.m_ragdollName;
	}
	if (IStandard->base.pIF->pRes->QueryResourceExists(filePath, 0x22))
	{
		TResource<physics::TMeshCollisionData> data = physics::import::ImportHavokCollision(filePath);
		if (data.IsPtrValid())
		{
			m_pCollisionFileData.m_pResBase = data.m_pResBase;
			return true;
		}
	}
	return false;
}

bool TGMMesh::LoadProperties(const char* fileName) // STUB: SHH 0x10c073b0
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_BINARY_GAT))
	{
		m_pAttachmentInfo.m_pResBase = IStandard->base.pIF->Res()->GetResource(fileName, RESOURCETYPE_BINARY_GAT);
		IStandard->base.pIF->Res()->Lock(m_pAttachmentInfo.m_pResBase, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_GAT))
	{
		m_pAttachmentInfo.m_pResBase = IStandard->base.pIF->Res()->GetResource(fileName, RESOURCETYPE_GAT);
		IStandard->base.pIF->Res()->Lock(m_pAttachmentInfo.m_pResBase, 0);
	}

	for (int i = 0, len = m_capsuleInfoFiles.Length(); i < len; ++i)
	{
		TFileName capsuleXMLFile(*m_capsuleInfoFiles[i]);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(capsuleXMLFile, RESOURCETYPE_BINARY_CAP))
		{
			TResource<TMeshCapsuleInfo> pData = g_binaryCapsuleInfoCache.Lock(*m_capsuleInfoFiles[i]);
			if (pData.IsPtrValid())
				m_meshCapsuleInfoList.Add(pData);
		}
		else
		{
			TResource<TMeshCapsuleInfo> pData = g_capsuleInfoCache.Lock(*m_capsuleInfoFiles[i]);
			if (pData.IsPtrValid())
				m_meshCapsuleInfoList.Add(pData);
		}
	}

	m_capsuleInfoFiles.Reset();
	return true;
}


























void TGMMesh::InitPhysics() // FUNCTION: SHH 0x10c07840
{
}

void TGMMesh::InitProperties() // FUNCTION: SHH 0x10c07850
{
	InitPhysics();

	if (m_pAttachmentInfo.IsPtrValid())
	{
		const TMatrix4* base = &m_pModel->GetWorldTransform();
		for (int j = 0; j < m_pAttachmentInfo->m_attachmentPoints.Length(); ++j)
		{
			const TMeshAttachmentInfo::TAttachment& att = m_pAttachmentInfo->m_attachmentPoints[j];
			TMatrix4 offset = MMatrixFromQuat(att.m_rotation);
			offset.rl = att.m_translation;
			Mem_PushCategory("Attachment points", MEMORYGROUP_PROGRAMMING);
			TGMAttachment* pAtt = new TGMAttachment(att.m_name, att.m_boneName, offset, base, false);
			m_dAttachment.Add(pAtt);
			Mem_PopCategory("Attachment points");
		}
	}

	int caps = 0;
	for (int i = 0; i < m_meshCapsuleInfoList.Length(); ++i)
		caps += m_meshCapsuleInfoList[i]->m_capsules.Length();
	m_meshCapsules.Clear();
	m_meshCapsules.Reserve(caps);
	for (int i = 0; i < m_meshCapsuleInfoList.Length(); ++i)
	{
		for (int j = 0; j < m_meshCapsuleInfoList[i]->m_capsules.Length(); ++j)
		{
			m_meshCapsules.Add(&m_meshCapsuleInfoList[i]->m_capsules[j]);
		}
	}
}
TVector TGMMesh::GetMeshOrigin() // FUNCTION: SHH 0x10c07c40
{
	return m_pModel->GetWorldTransform().GetTranslation();
}

bool TGMMesh::Unload() // FUNCTION: SHH 0x10c07c90
{
	ClearAndDelete(m_dAttachment);
	if (m_pCollisionFileData.IsPtrValid())
	{
		IStandard->base.pIF->Res()->Unlock(m_pCollisionFileData.m_pResBase, false, false);
		m_pCollisionFileData = 0;
	}
	if (m_pAttachmentInfo.IsPtrValid())
	{
		IStandard->base.pIF->Res()->Unlock(m_pAttachmentInfo.m_pResBase, false, false);
	}
	for (int i = 0; i < m_meshCapsuleInfoList.Length(); ++i)
	{
	}
	if (m_pModel.IsPtrValid())
	{
		if (m_pModel.CanBeStreamed())
		{
			TResource_Base* pBase = m_pModel.m_pResBase;
			pBase->m_filename = TIDString("");
		}
		if (m_pModel.GetResourceBase()->m_flags & RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD)
		{
			m_pModel.Free(false);
		}
	}
	for (int j = 0; j < m_dAttachment.Length(); ++j)
	{
		delete m_dAttachment[j];
	}
	m_dAttachment.Clear();
	return true;
}

void TGMMesh::Update_Base(const TMatrix4& modelToWorld, float elapsed, float scale, const TVector& vRndBoundOffset) // STUB: SHH 0x10c07f90 // Retail expands GetBoneMatrices inline; ours declines it (the InsertScale chain uses up the /Ob1 budget).
{
	if (!m_pModel.IsResourceValid())
		return;

	bool bScaled = scale != 1.0f;

	if (m_scaleCache != scale)
	{
		int numAttachments = m_dAttachment.Length();
		for (int i = 0; i < numAttachments; ++i)
		{
			if (m_dAttachment[i])
				m_dAttachment[i]->SetScale(scale);
		}
	}

	if (bScaled)
	{
		TMatrix4 scaledMatrix(modelToWorld);
		scaledMatrix.InsertScale(TVector(scale, scale, scale));
		m_pModel->SetWorldTransform(scaledMatrix, vRndBoundOffset);
	}
	else
	{
		m_pModel->SetWorldTransform(modelToWorld, vRndBoundOffset);
	}

	m_pModel->Update();

	if (!m_validBoneanimState && m_pModel->GetBoneData())
	{
		unsigned int numBones = m_pModel->GetBoneData()->m_numBones;
		TMatrix4* pBoneMatrices = m_pModel->GetBoneMatrices();
		for (unsigned int i = 0; i < numBones; ++i)
			pBoneMatrices[i] = modelToWorld;
	}

	if (m_StopCulling)
		m_pModel->RemoveStateFlag(0x80, 0);
	else
		m_pModel->AddStateFlag(0x80, 0);
}

void TGMMesh::ComputeAccumulatedMatrixDelta(TQuat& dstRot, TVector& dstTrans, const TMatrix4& charMtx, float dt) // FUNCTION: SHH 0x10c082d0
{
	dstRot.Identity();
	dstTrans.Zero();
	for (int i = 0; i < m_dAccumulatedMatrixDelta.Length(); ++i)
	{
		TMatrix4& delta = m_dAccumulatedMatrixDelta[i].m_delta;
		float weight = m_dAccumulatedMatrixDelta[i].m_weight;
		TQuat q = MQuatFromMatrix(delta);
		if (weight == 1.0f)
		{
			dstRot = dstRot * q;
			dstTrans += delta.rl;
		}
		else
		{
			TQuat qIdent(true);
			q = MQuatSlerp(qIdent, q, weight, true);
			dstRot = dstRot * q;
			dstTrans += delta.rl * weight;
		}
	}
	m_dAccumulatedMatrixDelta.Clear();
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

void TGMMesh::SetupPlayStateEntry(TAnimPlayStateEntry& entry, TResource<HavokAnimationAPI::THavokAnimData> anim, float weight, float offsetTicks, float startTime, float endTime, float speed) // FUNCTION: SHH 0x10c086b0
{
	float animLen = TAnimationAPI::Anim_GetLength(anim);
	entry.m_weight = weight;
	entry.m_animation = anim;
	if (startTime < 0.0f)
		startTime = animLen;
	entry.m_startTime = MClamp(startTime, 0.0f, animLen);
	if (endTime < 0.0f)
		endTime = animLen;
	entry.m_endTime = MClamp(endTime, 0.0f, animLen);
	entry.m_speed = speed;
	float time = startTime;
	if (offsetTicks >= 0.0f)
	{
		time = MClamp(TTickTime::TicksToTime(static_cast<int>(offsetTicks)), MathMin(startTime, endTime), MathMax(startTime, endTime));
	}
	entry.m_time = time;
}

void TGMMesh::UpdatePlayStateEntry(TAnimPlayStateEntry& entry, float elapsed, bool looping, float matrixDeltaWeight) // FUNCTION: SHH 0x10c088e0
{
	bool bNoSkeleton = (GetSkelInst() == 0);
	float scaledElapsed = entry.m_speed * elapsed;
	TResource<HavokAnimationAPI::THavokAnimData> animHandle = entry.m_animation;
	float duration = entry.Length();


	float previousTime = entry.m_time;
	int loops = entry.AdvanceTime(scaledElapsed, looping);
	ASSERT(entry.m_time >= 0 && entry.m_time <= TAnimationAPI::Anim_GetLength(animHandle));

	if (matrixDeltaWeight <= 0.0f || duration <= 0.0f)
		return;

	float delta = MAbs(scaledElapsed);

	if (loops == 0)
	{
		float entryWeight = entry.m_weight;
		if (entryWeight > 0.0f)
		{
			TAccumulatedMatrixData delta;
			AnimMatrixDelta(delta.m_delta, previousTime, entry.m_time, animHandle, bNoSkeleton);
			delta.m_weight = matrixDeltaWeight * entryWeight;
			m_dAccumulatedMatrixDelta.Add(delta);
		}
	}
	else if (loops < 0)
	{







		ASSERT(loops == -1);
		float entryWeight = entry.m_weight;
		if (entryWeight > 0.0f)
		{
			TAccumulatedMatrixData delta;
			AnimMatrixDelta(delta.m_delta, previousTime, 0.0f, animHandle, bNoSkeleton);
			TMatrix4 temp;
			AnimMatrixDelta(temp, duration, entry.m_time, animHandle, bNoSkeleton);
			delta.m_delta *= temp;
			delta.m_weight = matrixDeltaWeight * entryWeight;
			m_dAccumulatedMatrixDelta.Add(delta);
		}
	}
	else
	{



		ASSERT(loops == 1);
		float entryWeight = entry.m_weight;
		if (entryWeight > 0.0f)
		{
			TAccumulatedMatrixData delta;
			AnimMatrixDelta(delta.m_delta, previousTime, duration, animHandle, bNoSkeleton);
			TMatrix4 temp;
			AnimMatrixDelta(temp, 0.0f, entry.m_time, animHandle, bNoSkeleton);
			delta.m_delta *= temp;
			delta.m_weight = matrixDeltaWeight * entryWeight;
			m_dAccumulatedMatrixDelta.Add(delta);
		}
	}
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

void TGMMesh::Render_Debug() // FUNCTION: SHH 0x10c09030
{
	if (!IStandard->base.pIF->pDynamicParams->drawRenderBounds)
		return;
	if (!m_pModel.IsPtrValid())
		return;
	const TMatrix4& mtxWorld = m_pModel->GetWorldTransform();
	if (TGO::GetCamera() && (mtxWorld.rl - TGO::GetCamera()->Mtx_GetPosition()).LengthSquared() >
		IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
		return;
	const TBoundSphere* pSphere = m_pModel->GetBoundSphere();
	if (pSphere)
	{
		TRGBA color(TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)));
		TVector center(pSphere->m_center.x, pSphere->m_center.y, pSphere->m_center.z);
		float radius = pSphere->m_radius;
		TRnd3DPrim::Sphere(center, radius, color, 6, 6, true, false, -1);
	}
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

// FUNCTION: SHH 0x10c0adb0 ?Allocate@?$THashAllocator@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEPAU?$THashNode@U?$TResource@UTMeshCapsuleInfo@@@@@@XZ
template THashNode<TResource<TMeshCapsuleInfo> >* THashAllocator<TResource<TMeshCapsuleInfo> >::Allocate();
// FUNCTION: SHH 0x10c09f70 ??1TResource_Base@@QAE@XZ
// FUNCTION: SHH 0x10c0a9c0 ?Insert@?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@QAEXPBDU?$TResource@UTMeshCapsuleInfo@@@@@Z
// FUNCTION: SHH 0x10c09fd0 ??4TResource_Base@@QAEAAU0@ABU0@@Z
