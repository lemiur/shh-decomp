// include: c:\slayer\pc
#include <slayer\stdglobal\StdGlobalResource.h>
#include "../../Slayer/Engine/EAnimation/CineCameraNode.h"
#include "GObjects/IStreamedCinematicManager.h"
#include "StdDynArray.hpp"
#include "../../Slayer/StdGlobal/StdCinematics.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "TXMLPropertyTextStream.hpp"
#include "CinEventManager.h"
#include "ICinematicsManager.h"
#include "InstanceManager.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "../GMesh/GMMesh.h"
TArray<IStreamedCinematicManager*> IStreamedCinematicManager::s_dCurrentlyPlaying;
TArray<TGMMesh*> IStreamedCinematicManager::s_dpMeshesToDelete; // GLOBAL: SHH 0x11aa1bec
#include "IAudioManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdMathTrig.h"
#include "IFXHandleManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "StdTime.h"
#include "ILetterBox.h"
#include "ICameraControl.h"
#include "XMLSpecialFXManager.h"
#include "StdTimer.h"
#undef GetObject
#include "GObjects/GO.h"
#include <limits.h>
#include "ISectorInfo.h"
#include "ICinematicsPlayer.h"
#include "ICharacter.h"
#include "../GMesh/GMAnimMeshAHO.h"
#include "IFXGroup.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "ICinematicLoader.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Texture.h"
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"

































static void Object_SetVisible(IObject* obj, bool visible) // FUNCTION: SHH 0x1076c8e0 static Object_SetVisible
{
	if (visible && obj->Ghosted())
		obj->UnGhost();
	else if (!visible && !obj->Ghosted())
		obj->Ghost();
}








void IStreamedCinematicManager::ClearDeletableMeshes() // FUNCTION: SHH 0x10768620 // Verify the mesh-list storage, deletion slot, and clear call.
{
	for (int i = 0; i < s_dpMeshesToDelete.Length(); ++i)
	{
		delete s_dpMeshesToDelete.At(i);
	}
	s_dpMeshesToDelete.Clear();
}















TStreamedCinematicObject::TStreamedCinematicObject() // FUNCTION: SHH 0x107686a0
	: m_pCharacter(0), m_pObject(0), m_mesh(0), m_pAnimMesh(0), m_idxAnim(-1),
	  m_startGhosted(false), m_startAnimGhosted(false), m_endGhosted(false), m_renderDisabled(false),
	  m_loadedFromFile(false), m_setPositionAtStartup(false), m_savedScale(1.0f), m_headerIndex(-1), m_hAnim(0) {}
TStreamedCinematicObject::~TStreamedCinematicObject() // FUNCTION: SHH 0x10768780
{}





void TCinMeshRenderLink::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x107687e0 // Needs the original XML formatter expansion and property call sequence.
{
	formatter.XML_Attr("Name", m_subMeshName);
}





INSTANCE_IMPLEMENT(IStreamedCinematicManager, IEntity) // FUNCTION: SHH 0x10768810 // FUNCTION: SHH 0x10768820 // FUNCTION: SHH 0x10768830 // FUNCTION: SHH 0x10768840 // FUNCTION: SHH 0x10768850





































IStreamedCinematicManager::IStreamedCinematicManager() // FUNCTION: SHH 0x10768890
	: m_bMuteMusicBus(true), m_bMuteAmbianceBus(true), m_bMuteExplosionsBus(true),
	  m_bMuteImpactsBus(true), m_bMuteAllOtherBusses(true), m_streamLevelDataWhilePlaying(false),
	  m_skipStream(false), m_isCinematicLoaded(false), unk230(false),
	  m_pStreamingCinToSkipIfSkipped(0), m_abortedCinematicByPredecessor(false),
	  m_LastFOV(0.0f), m_WasGodModeOn(false), m_cineSize(-1), m_iTick(0), m_iTime(0.0f),
	  m_fracTick(0.0f), m_iTime_LastFrame(0.0f), m_iTime_ThisShot(0.0f), m_iShotIndex(-1),
	  m_audioTimeElapsedLastFrame(0.0f), m_ghostNonActors(false), m_dynamicLoad(false),
	  m_dynamicLoadPredecessorWaitTime(0.0f), m_directorToLoadAfter(0), m_retriggerable(true),
	  m_looping(false), m_rFOV(0.0f), m_played(false), m_playingIndex(0), m_cine_ticks(0),
	  m_bAutoPlaySoundTrack(true), m_bMuteGameAudio(false), m_resetCameraOnEnd(false),
	  m_cinematicOrder(0), m_bWaitingForStreams(false), m_fTimeWaitedForStreamedCinematicToLoad(0.0f),
	  m_WasPaused(false), m_pEventManager(0), m_isPlaying(false), m_cameraControlledCine(false)
{
	m_bShouldControlCamera = true;
	managerFlags |= MANAGERFLAG_UNK8;
	m_cameraTransform.Identity();
	m_cameraTransformIsSet = false;
	m_timerGroup = 18;
}
IStreamedCinematicManager::~IStreamedCinematicManager() // FUNCTION: SHH 0x10768bc0
{
	StopStreamedCinematic(true, false, true);
	ClearStreamedCinematic();
	if (m_pEventManager)
		delete m_pEventManager;
	m_dObject.Clear();
}

















void IStreamedCinematicManager::Prop_Serialize() // FUNCTION: SHH 0x10768d40
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddStr("Cinematic Stream Name", m_strCinematicStream, 0)
		->SetHelpText("Name of cinematic stream to be played")
		->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddStr("Cinematic Audio Name Override", m_strCinematicAudioOverride, 0)
		->SetHelpText("The name of the audio stream. If this is not set the \"Cinematic Stream Name\" is used.");

	if (GetClassScriptDef()->Prop_AddGrpBegin_(this, "Audio Settings", 0, __FILE__, __LINE__))
	{
		m_cineMusic.mSound.Prop_Serialize(GetClassScriptDef(), 0);
		GetClassScriptDef()->Prop_AddBool("Mute Game Audio?", m_bMuteGameAudio, 0x10)
			->SetHelpText("NOT SUPPORTED - LEGACY - Old Audio Engine - If TRUE all game SFX playing prior to start are muted. Music, Dialogue or SFX played after start will still be heard.");
		GetClassScriptDef()->Prop_AddGrpEnd();
	}

	GetClassScriptDef()->Prop_AddBool("Retriggerable?", m_retriggerable, 0);
	GetClassScriptDef()->Prop_AddBool("Looping?", m_looping, 0);
	GetClassScriptDef()->Prop_AddBool("Ghost All NPCs not in Cinematic?", m_ghostNonActors, 0)
		->SetHelpText("If set, all NPCs not involved in the cinematic will be ghosted during play.");
	GetClassScriptDef()->Prop_AddInt("Cinematic Order", m_cinematicOrder, 0, INT_MIN, INT_MAX)
		->SetHelpText("Specifiy the cinematic in the order they will play");
}





void IStreamedCinematicManager::PreCache() // FUNCTION: SHH 0x10768f10
{
	Mem_PushCategory("PreCacheCinematic", MEMORYGROUP_CINEMATIC);
	TTimerManager::PushTimer(__FILE__, __LINE__, "PreCacheCinematic");
	IStandard->base.pIF->pRes->PreCache(m_assetData, *m_strCinematicStream, RESOURCETYPE_CINEMATIC);
	TFileName xmlFile(m_strCinematicStream, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
		if (StrICmp("m07_030_010", *m_strCinematicStream) == 0)
		{
			IStandard->base.pIF->pRes->PreCache("m07_030_010_German", RESOURCETYPE_BINARY_XML, 0);
		}
	}
	else
	{
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
		if (StrICmp("m07_030_010", *m_strCinematicStream) == 0)
		{
			IStandard->base.pIF->pRes->PreCache("m07_030_010_German", RESOURCETYPE_XML, 0);
		}
	}

	SetDependencyFlags(m_assetData.GetResourceBase(), 0x2000);
	PreCacheStreamedCinematic();








	TTimerManager::PopTimer(__FILE__, __LINE__);
	Mem_PopCategory("PreCacheCinematic");
}

int IStreamedCinematicManager::GetAnimSize() // FUNCTION: SHH 0x107691c0 // The reconstructed body still differs from retail in the compiler comparison.
{
	return m_assetData->GetAnimSize();
}


void IStreamedCinematicManager::PreCacheStreamedCinematic() // FUNCTION: SHH 0x107691f0
{
	if (!m_strCinematicStream.IsEmpty())
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "InitCinematic_LoadXML");
		PreCacheEventManager(m_strCinematicStream);
		if (StrICmp("m07_030_010", *m_strCinematicStream) == 0)
		{
			PreCacheEventManager(TString("m07_030_010_German"));
		}


		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
}

bool IStreamedCinematicManager::Init() // FUNCTION: SHH 0x10769300
{
	if (!IObject::Init())
		return false;

	if (m_tieToSector && !m_tieToStreamGroup)
	{
		ISectorInfo* pSector = rtti_cast<ISectorInfo>((IObject*)m_tieToSector);
		if (pSector)
			m_tieToStreamGroup = pSector->m_tieToStreamGroup;
	}

	if (!m_strCinematicStream.IsEmpty())
	{
		Mem_PushCategory("Cinematic", MEMORYGROUP_CINEMATIC);

		TTimerManager::PushTimer(__FILE__, __LINE__, "LoadCinematic");
		IStandard->base.pIF->pRes->GetResource(m_assetData, *m_strCinematicStream, RESOURCETYPE_CINEMATIC);
		IStandard->base.pIF->Res()->Lock(m_assetData.m_pResBase, 0);
		TTimerManager::PopTimer(__FILE__, __LINE__);
		Mem_PopCategory("Cinematic");

		if (!m_assetData.IsPtrValid())
			return false;

		TTimerManager::PushTimer(__FILE__, __LINE__, "InitCinematic_LoadXML");
		LoadEventManager(m_strCinematicStream);









		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
	else
	{
		m_assetData = 0;
	}

	return true;
}


void IStreamedCinematicManager::InitInLevel() // FUNCTION: SHH 0x107695d0
{
	InitCinematic();
	if (m_cinematicOrder == 0)
	{
		LoadAnims();
		InitializeObjects();
	}
}

void IStreamedCinematicManager::CleanData() // FUNCTION: SHH 0x10769600
{
	if (m_assetData.IsPtrValid())
	{
		if (IStandard->base.pIF->pRes)
		{
			IStandard->base.pIF->Res()->Unlock(m_assetData.m_pResBase, false, false);
			m_assetData = 0;
		}
	}
}

bool IStreamedCinematicManager::LoadAnims() // FUNCTION: SHH 0x10769690
{
	if (m_assetData.IsPtrValid())
	{
		Mem_PushCategory("CinematicAnims", MEMORYGROUP_CINEMATIC);
		TTimerManager::PushTimer(__FILE__, __LINE__, "LoadCinematicAnims");

		bool loaded = m_assetData->LoadAnims();

		TTimerManager::PopTimer(__FILE__, __LINE__);
		Mem_PopCategory("CinematicAnims");
		if (!loaded)
			return false;

		m_isCinematicLoaded = true;
	}
	return true;
}


void IStreamedCinematicManager::FreeAnims() // FUNCTION: SHH 0x10769750
{
	if (m_assetData.IsPtrValid())
	{
		Mem_PushCategory("CinematicAnims", MEMORYGROUP_CINEMATIC);
		TTimerManager::PushTimer(__FILE__, __LINE__, "FreeCinematicAnims");
		m_assetData->FreeAnims();
		TTimerManager::PopTimer(__FILE__, __LINE__);
		Mem_PopCategory("CinematicAnims");

		m_isCinematicLoaded = false;
	}
}

void IStreamedCinematicManager::SetDependencyFlags(TResource_Base* resource, unsigned int flags) // FUNCTION: SHH 0x10769800
{
	if (!resource)
		return;
	TArray<TFileDependency> dependencies;
	IStandard->base.pIF->pRes->GetDependencies(resource, dependencies);
	for (int i = 0; i < dependencies.Length(); ++i)
	{
		TFileDependency& dep = dependencies.At(i);
		if (dep.m_iFileType == RESOURCETYPE_SKELETON_ANIM)
		{
			TResource_Base* pDepRes = IStandard->base.pIF->pRes->GetResource(dep.m_strFileName, RESOURCETYPE_SKELETON_ANIM);
			if (pDepRes)
				pDepRes->m_flags |= flags;
		}
		else if (dep.m_iFileType == RESOURCETYPE_CINEMATIC)
		{
			TResource_Base* pDepRes = IStandard->base.pIF->pRes->GetResource(dep.m_strFileName, RESOURCETYPE_CINEMATIC);
			if (pDepRes)
				SetDependencyFlags(pDepRes, flags);
		}
	}
}

bool IStreamedCinematicManager::InitFinal() // FUNCTION: SHH 0x10769930
{
	LoadAnims();
	InitializeObjects();
	return true;
}






void IStreamedCinematicManager::InitCinematic() // FUNCTION: SHH 0x10769950
{
	Mem_PushCategory("StreamedCinematic", MEMORYGROUP_CINEMATIC);
	if (m_strCinematicStream.Length())
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "InitStreamedCinematic");
		InitStreamedCinematic();
		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
	if (!m_strCinematicAudioOverride.IsEmpty())
		m_cineMusic.Init(this, *m_strCinematicAudioOverride, m_bAutoPlaySoundTrack);
	else
		m_cineMusic.Init(this, *m_strCinematicStream, m_bAutoPlaySoundTrack);
	IObject::InitInLevel();
	Mem_PopCategory("StreamedCinematic");
}

void IStreamedCinematicManager::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10769a60
{
	IEntity::SlayEd_QueryDrawInfo(dList);
}

TStreamedCinematicObject* IStreamedCinematicManager::FindObject(const TIDString& meshName) const // FUNCTION: SHH 0x10769a80
{
	for (int i = 0; i < m_dObject.Length(); ++i)
	{
		const TStreamedCinematicObject& object = m_dObject[i];
		if (meshName == object.m_name)
			return const_cast<TStreamedCinematicObject*>(&object);
	}
	return 0;
}

void IStreamedCinematicManager::HideObject(const TIDString& meshName, bool hide) // FUNCTION: SHH 0x10769af0 // Verify the PC ghost and unghost virtual slots.
{
	TStreamedCinematicObject* pObject = FindObject(meshName);
	if (pObject && pObject->m_pObject)
	{
		if (hide)
			pObject->m_pObject->Ghost();
		else
			pObject->m_pObject->UnGhost();
	}
}











void IStreamedCinematicManager::InitializeObjects() // FUNCTION: SHH 0x10769b60
{
	for (int i = 0, n = m_dObject.Length(); i < n; ++i)
	{
		TStreamedCinematicObject& obj = m_dObject.At(i);
		if (obj.m_setPositionAtStartup)
		{
			IObject* pObject = obj.m_pObject;
			if (pObject)
			{
				for (int shot = 0; shot < m_assetData->GetShotCount(); ++shot)
				{
					if (m_assetData->GetObjectAnim(obj.m_headerIndex, shot).IsPtrValid())
					{


						TTimerManager::PushTimer(__FILE__, __LINE__, "CinLoad_SkelSTuff");
						TGMAnimMesh* pAnimMesh = obj.m_pAnimMesh;
						if (pAnimMesh && !pAnimMesh->m_validBoneanimState && pAnimMesh->GetSkelInst())
						{
							TAnimationAPI::Skel_SetBoneTRSInLocalSpace(pAnimMesh->GetSkelInst(), 0, TVector(0.0f, 0.0f, 0.0f), TQuat(0.0f, 0.0f, 0.0f, 1.0f), TVector(1.0f, 1.0f, 1.0f));
						}



						TTimerManager::PopTimer(__FILE__, __LINE__);
						TMatrix4 targetMat;
						QueryObjectTargetMatrix(obj.m_headerIndex, shot, 0.0f, pAnimMesh != 0, targetMat);
						pObject->Mtx_SetWorld(targetMat, true);
						if (pAnimMesh)
						{
							float shotStart = m_assetData->GetShotStartTime(shot);
							TTimerManager::PushTimer(__FILE__, __LINE__, "CinLoad_SetAnim");
							pAnimMesh->CinematicMode_SetAnimation(m_assetData->GetObjectAnim(obj.m_headerIndex, shot), 0.0f);
							TTimerManager::PopTimer(__FILE__, __LINE__);
							TTimerManager::PushTimer(__FILE__, __LINE__, "CinLoad_UpdateBase");
							pAnimMesh->SetCinematicRenderboundUpdateSkip(true);
							pAnimMesh->Update_Base(targetMat, 1.0f, 1.0f, TVector::ZERO);
							pAnimMesh->SetCinematicRenderboundUpdateSkip(false);
							TTimerManager::PopTimer(__FILE__, __LINE__);
						}
						break;
					}
				}
			}
		}
	}
}















bool IStreamedCinematicManager::ReserveMeshInstance(const TIDString& meshName, bool setPositionAtStartup, const TString& instanceName) // FUNCTION: SHH 0x1076a030
{
	if (FindObject(meshName))
		return false;
	for (int i = 0; i < m_assetData->ObjectCount(); ++i)
	{
		if (meshName != TIDString(m_assetData->ObjectName(i)))
			continue;
		TGMMesh* pMesh = 0;
		IObject* pObject = TGO::GetObjectByName(TIDString(instanceName));
		if (pObject)
		{
			if (rtti_cast<ICinematicsPlayer>(pObject))
				pObject = TGO::GetPlayer();
			pMesh = pObject->Mesh();
		}
		TStreamedCinematicObject obj;
		obj.m_name = meshName;
		obj.m_startGhosted = false;
		obj.m_startAnimGhosted = false;
		obj.m_endGhosted = false;
		obj.m_idxAnim = 0;
		obj.m_pCharacter = rtti_cast<ICharacter>(pObject);
		obj.m_pObject = pObject;
		obj.m_headerIndex = i;
		obj.m_loadedFromFile = false;
		obj.m_pAnimMesh = rtti_cast<TGMAnimMesh>(pMesh);
		obj.m_mesh = pMesh;
		obj.m_setPositionAtStartup = setPositionAtStartup;
		obj.m_hAnim = pMesh ? pMesh->GetSkelInst() : 0;
		m_dObject.Add(obj);
		return true;
	}
	return false;
}


bool IStreamedCinematicManager::SetMeshInstanceToFinalPosition(const TIDString& meshName, const TString& instanceName) // STUB: SHH 0x1076a360
{
	TMatrix4 matrix;
	for (int i = 0; i < m_assetData->ObjectCount(); ++i)
	{
		if (meshName == TIDString(m_assetData->ObjectName(i)))
		{
			IObject* pObject = TGO::GetObjectByName(TIDString(instanceName));
			if (pObject)
			{
				if (m_assetData->GetShotCount() > 0)
				{
					for (int shot = m_assetData->GetShotCount() - 1; shot > 0; --shot)
					{
						if (m_assetData->GetObjectAnim(i, shot).IsPtrValid())
						{
							TGMMesh* pMesh = pObject->Mesh();
							float shotDuration = m_assetData->GetShotEndTime(shot) - m_assetData->GetShotStartTime(shot);
							QueryObjectTargetMatrix(i, shot, shotDuration, pMesh != 0, matrix);
							pObject->Mtx_SetWorld(matrix, true);
							if (pMesh)
							{
								TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(pMesh);
								if (pAnimMesh)
								{
									pAnimMesh->CinematicMode_SetAnimation(m_assetData->GetObjectAnim(i, shot), shotDuration);
									pAnimMesh->Update_Base(matrix, 1.0f, 1.0f, TVector::ZERO);
									pAnimMesh->CinematicMode_Stop();
								}
								else
								{
									pMesh->Update_Base(matrix, 1.0f, 1.0f, TVector::ZERO);
								}
							}
							break;
						}
					}
				}
			}
			else
			{
				Warning(WARNING_Cinematics, TString("Couldn't 'snap' linked instance '%s' to start position, because it coulnd't be found!", *instanceName));
			}
			return true;
		}
	}
	return false;
}











bool IStreamedCinematicManager::AssignMeshInstance(const TIDString& meshName, IObject* pInstance, bool endGhosted) // FUNCTION: SHH 0x1076a9b0
{
	TStreamedCinematicObject* pObj = FindObject(meshName);
	if (pObj)
	{
		ICharacter* pCharacter = 0;
		TGMMesh* pMesh = 0;
		TGMAnimMesh* pAnimMesh = 0;
		if (rtti_cast<ICinematicsPlayer>(pInstance))
			pInstance = TGO::GetPlayer();
		pMesh = pInstance->Mesh();
		if (pMesh)
		{
			ASSERT(pMesh);
			pAnimMesh = rtti_cast<TGMAnimMesh>(pMesh);
			pCharacter = rtti_cast<ICharacter>(pInstance);
			if (pCharacter)
				pAnimMesh = pCharacter->m_pMesh;
			pObj->m_pCharacter = pCharacter;
			pObj->m_pObject = pInstance;
			pObj->m_pAnimMesh = pAnimMesh;
			pObj->m_mesh = pMesh;
			pObj->m_hAnim = pMesh->GetSkelInst();
			pObj->m_endGhosted = endGhosted;
			return true;
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("Cinematic trying to bind to mesh '%s', found object id=%d, but this mesh looks to be 'deleted/killed'", meshName.ToCharPtr(), pInstance->id));
			return false;
		}
	}
	return false;
}



























































































void L_SetOffset(IFXGroup* pGroup, const TVector& position, const TVector& rotation) // FUNCTION: SHH 0x1076b840
{
	TRotation rotX(g_vX, rotation.x);
	TRotation rotY(g_vY, rotation.y);
	TRotation rotZ(g_vZ, rotation.z);
	TMatrix3 mat;
	mat.Identity();
	mat = rotX.ToMatrix() * mat;
	mat = rotY.ToMatrix() * mat;
	mat = rotZ.ToMatrix() * mat;
	TMatrix4 mat4(mat, position);
	pGroup->UpdatePosition(mat4);
}



void IStreamedCinematicManager::LoadFX(const TIDString& meshName, TFXHandle* pFX, const char* refID, const TVector& offset, const TVector& rotationDegrees, const TIDString& attachmentName) // FUNCTION: SHH 0x1076bc60
{
	if (!pFX)
		return;
	TVector rotation = rotationDegrees * 0.017453292f;
	TStreamedCinematicObject* pObj = FindObject(meshName);
	if (pObj && pObj->m_pObject)
	{
		if (!attachmentName.IsEmpty())
		{
			if (pObj->m_pObject->Attachment_Get(attachmentName, false))
			{
				pFX->GetFXGroup()->Attach_Attachment(pObj->m_pObject->GetID(), attachmentName);
			}
			else
			{
				TGMMesh* pMesh = pObj->m_pObject->Mesh();
				if (pMesh)
				{
					if (pMesh->GetSkelInst())
					{
						short boneIdx = TAnimationAPI::Skel_GetBoneIndex(pMesh->GetSkelInst(), attachmentName);
						if (boneIdx != -1)
						{
							pFX->GetFXGroup()->Attach_Bone(pObj->m_pObject->GetID(), boneIdx, true);
							pFX->GetFXGroup()->SetOffset(offset, rotation);
						}
					}
					else
					{
						pFX->GetFXGroup()->Attach_Mesh(pObj->m_pObject->GetID(), meshName, pObj->m_pObject->Mesh(), true);
						pFX->GetFXGroup()->SetOffset(offset, rotation);
					}
				}
			}
			pFX->GetFXGroup()->m_tieToSector = pObj->m_pObject->m_tieToSector;
		}
		else
		{
			L_SetOffset(pFX->GetFXGroup(), offset, rotation);
		}
		pObj->m_fxList.Add(TFXRecord(refID, pFX));
	}
	else
	{
		Warning(WARNING_Cinematics, TString("Could not find mesh named ('%s') in cinematic data", *meshName.ToString()));
	}
}













void IStreamedCinematicManager::TriggerFX(const TIDString& meshName, const char* refID, EParticleEventMsg msg) // FUNCTION: SHH 0x1076c0b0
{
	TStreamedCinematicObject* pObject = FindObject(meshName);
	if (pObject)
	{
		for (int i = 0, count = pObject->m_fxList.Length(); i < count; ++i)
		{
			if (StrICmp(*pObject->m_fxList[i].m_refID, refID) == 0)
			{
				pObject->m_fxList[i].m_pFX->ProcEvent(TFXEvent(msg));
				break;
			}
		}
	}
}

bool IStreamedCinematicManager::ContainsCameraData() // FUNCTION: SHH 0x1076c170 // Verify expansion of the cinematic's camera predicate.
{
	return m_assetData.IsPtrValid() && m_assetData->ContainsCameraData();
}

IStreamedCinematicManager* IStreamedCinematicManager::IsStreamingCinePlaying() // FUNCTION: SHH 0x1076c1f0
{
	for (int i = 0; i < s_dCurrentlyPlaying.Length(); ++i)
		if (s_dCurrentlyPlaying[i]->ContainsCameraData())
			return s_dCurrentlyPlaying[i];
	return 0;
}

bool IStreamedCinematicManager::IsSubtitleActive() // FUNCTION: SHH 0x1076c260
{
	return false;
}




















































void IStreamedCinematicManager::CinObjects_SetShot(int shotIndex) // FUNCTION: SHH 0x1076c270
{
	ElapseCamera(shotIndex, 0.0f);
	for (int i = 0; i < m_dObject.Length(); ++i)
	{
		TStreamedCinematicObject& obj = m_dObject.At(i);
		if (obj.m_pObject)
		{
			ASSERTMSG(!obj.m_pObject->WaitingForDeletion(), TErrorString("Cinematic object '%s' is supposed to be in cinematic but its instance has been deleted!", m_assetData->ObjectName(obj.m_headerIndex)));
		}
		if (obj.m_headerIndex >= m_assetData->ObjectCount())
		{
			ObjLog(TString("IStreamedCinematicManager::CinObjects_SetShot obj.m_headerIndex is not valid %d", obj.m_headerIndex));
			return;
		}
		bool bHide = true;
		if (!m_assetData->ValidObjectShot(obj.m_headerIndex, shotIndex))
			ObjLog(TString("IStreamedCinematicManager::CinObjects_SetShot shotIndex is not valid %d", shotIndex));
		else if (m_assetData->GetObjectAnim(obj.m_headerIndex, shotIndex) != 0)
			bHide = false;
		if (bHide != obj.m_renderDisabled)
		{
			obj.m_renderDisabled = bHide;
			if (obj.m_pObject)
				Object_SetVisible(obj.m_pObject, !bHide);
		}
		if (bHide)
			continue;
		TVector position;
		TQuat rotation;
		m_assetData->GetObjectShotStartingPos(obj.m_headerIndex, shotIndex, position, rotation);
		TMatrix4 matrix;
		matrix = MMatrixFromQuat(rotation);
		matrix.rl = position;
		if (obj.m_pObject)
		{
			if (obj.m_pCharacter)
				obj.m_pCharacter->Mtx_SetWorldNoInterp(matrix, true);
			else if (!obj.m_pObject->m_fTeleportedDuringCinematic)
				obj.m_pObject->Mtx_SetWorld(matrix, true);
			TGTickParams params;
			params.elapsed = 0.0f;
			obj.m_pObject->Tick(params);
		}
	}
	TRndWeatherParticleFog::OnCameraCut(TGO::GetCamera()->Mtx_GetWorld().rl);
}


























TResource<HavokAnimationAPI::THavokAnimData> IStreamedCinematicManager::QueryObjectTargetMatrix(int iObjectIndex, int iShotIndex, float time, bool isSkinned, TMatrix4& matrix) // STUB: SHH 0x1076c950
{
	TMatrix4 startMatrix(true);
	m_assetData->GetObjectShotStartingPos(iObjectIndex, iShotIndex, startMatrix);
	TMatrix4 animMatrix(true);
	ASSERTMSG(m_assetData->ValidObjectShot(iObjectIndex, iShotIndex), TErrorString("QueryObjectTargetMatrix failed for object %s using shot index %d", m_assetData->ObjectName(iObjectIndex), iShotIndex));
	TResource<HavokAnimationAPI::THavokAnimData> anim = m_assetData->GetObjectAnim(iObjectIndex, iShotIndex);
	TAnimationAPI::Skel_GetOriginTransformForAnimInModelSpace(anim, time, animMatrix, !isSkinned);
	matrix = animMatrix * startMatrix;
	return anim;
}

void IStreamedCinematicManager::ElapseCamera(int iShotIndex, float fElapsed) // FUNCTION: SHH 0x1076cc50
{
	if (m_assetData->ContainsCameraData())
	{
		bool status = false;
		if (!m_assetData->ContainsCameraData())
		{
			ObjLog(TString("IStreamedCinematicManager::ElapseCamera '%s' assetData does not contain a camera!", m_instanceName.ToCharPtr()));
			return;
		}
		if (!m_assetData->ValidCameraShot(m_iShotIndex))
		{
			ObjLog(TString("IStreamedCinematicManager::ElapseCamera '%s' assetData camera anim does not contain a shot with the requested index %d!", m_instanceName.ToCharPtr(), m_iShotIndex));
			return;
		}
		TCineCameraNode nodeData;
		status = TAnimationAPI::Anim_GetCameraData(m_assetData->GetCameraAnim(m_iShotIndex), fElapsed, nodeData, 0);









		ASSERT(status);
		TQuat q(nodeData.rotation.x, nodeData.rotation.y, nodeData.rotation.z, nodeData.rotation.w);
		TMatrix4 mCam;
		mCam = MMatrixFromQuat(q);
		mCam.rl = TVector(nodeData.translation.x, nodeData.translation.y, nodeData.translation.z);
		float width, height;
		TRndDeviceManager::GetCanvasResolution(width, height, NULL);
		float InvAspectRatio = height / width;
		float radians = nodeData.fov * 0.5f * (3.14159265358979323846f / 180.0f);
		float vertFOVradians = MATan(1.0f, tanf(radians) * InvAspectRatio);
		float camFOV = vertFOVradians * 2.0f * static_cast<float>(180.0 / 3.14159265358979323846);
		mCam.rx *= -1.0f;
		mCam.rz *= -1.0f;
		if (m_cameraTransformIsSet)
		{
			mCam = mCam * m_cameraTransform;
		}
		ICameraControlManager* pCamera = TGO::Interface_MasterCamera();
		if (!pCamera->IsCameraLocked())
		{
			pCamera->SetCameraLocked(true);
			TSoundAPI::GetSingleton()->StartDuck();
		}
		pCamera->SetLockedCameraMatrix(mCam);
		pCamera->SetLockedFOV(camFOV);
	}
}



































void IStreamedCinematicManager::CinObjects_Elapse(float& startFrameShotElapsed, float thisFrameElapsed, float thisTickOnly) // FUNCTION: SHH 0x1076d350
{
	float newElapsed = startFrameShotElapsed + thisFrameElapsed;
	ElapseCamera(m_iShotIndex, newElapsed);
	for (int i = 0; i < m_dObject.Length(); ++i)
	{
		TStreamedCinematicObject& obj = m_dObject.At(i);
		if (obj.m_renderDisabled)
			continue;
		if (obj.m_pObject)
		{
			ASSERTMSG(!obj.m_pObject->WaitingForDeletion(), TErrorString("Cinematic object '%s' is supposed to be in cinematic but its instance has been deleted!", m_assetData->ObjectName(obj.m_headerIndex)));
		}
		TGMAnimMesh* pAnimMesh = obj.m_pAnimMesh;
		TMatrix4 transform;
		TResource<HavokAnimationAPI::THavokAnimData> animation = QueryObjectTargetMatrix(obj.m_headerIndex, m_iShotIndex, newElapsed, pAnimMesh != 0, transform);
		if (obj.m_pObject)
		{
			if (obj.m_pCharacter)
				obj.m_pCharacter->Mtx_SetWorldNoInterp(transform, true);
			else if (!obj.m_pObject->m_fTeleportedDuringCinematic)
				obj.m_pObject->Mtx_SetWorld(transform, true);
		}
		if (pAnimMesh)
		{
			pAnimMesh->CinematicMode_SetAnimation(animation, newElapsed);
			pAnimMesh->CinematicMode_TickFacial(thisTickOnly);
		}
		if (obj.m_mesh)
		{
			obj.m_mesh->Update_Base(transform, 0.0f, 1.0f, TVector::ZERO);
			for (int j = 0; j < obj.m_textureHints.Length(); ++j)
			{
				TTextureHintRecord& hint = obj.m_textureHints.At(j);
				if (obj.m_mesh->m_pModel.IsResourceValid())
					obj.m_mesh->m_pModel->VisualHint_Texture(hint.m_texture, hint.m_material, hint.m_TextureIndex, false);
			}
		}
		if (obj.m_pObject)
		{
			TGTickParams params;
			params.elapsed = thisFrameElapsed;
			obj.m_pObject->Tick(params);
		}
	}
	startFrameShotElapsed = newElapsed;
}













































































































































void IStreamedCinematicManager::Pre_ElapseDirector() // FUNCTION: SHH 0x1076e510
{
	if (!IsPlaying())
		return;
	for (int i = 0; i < m_dObject.Length(); ++i)
	{
		TStreamedCinematicObject& obj = m_dObject.At(i);
		if (obj.m_pObject)
		{
			TMatrix4 mat;
			obj.m_pObject->Mtx_SetWorld(mat, true);
		}
	}
}



void IStreamedCinematicManager::ClearStreamedCinematic() // FUNCTION: SHH 0x1076e5b0
{
	if (s_dCurrentlyPlaying.Contains(this))
		s_dCurrentlyPlaying.Remove(s_dCurrentlyPlaying.Idx(this));
}
void IStreamedCinematicManager::InitStreamedCinematic() // FUNCTION: SHH 0x1076e600
{
	m_cine_ticks = static_cast<int>(m_assetData->Duration());
	if (m_pEventManager)
	{
		m_pEventManager->Init();
		m_pEventManager->InitInLevel();
	}
	m_currentSubtitleNdx = 0;
	m_subtitleLines.Clear();
	if (IStandard->base.pIF->pMovieSubtitleManager)
		IStandard->base.pIF->pMovieSubtitleManager->Query(*m_strCinematicStream, m_subtitleLines);
	int count = m_assetData->ObjectCount();
	TGMAnimMesh* pMeshAnim;
	IObject* pObject;
	ICharacter* pCharacter;
	for (int i = 0; i < count; ++i)
	{
		const char* pName = m_assetData->ObjectName(i);
		TIDString idName(pName);
		bool isDuplicate = false;
		for (int j = 0, n = m_dObject.Length(); j < n; ++j)
		{
			if (m_dObject[j].m_name == idName)
			{
				isDuplicate = true;
				break;
			}
		}
		if (isDuplicate)
			continue;
		pObject = TGO::GetObjectByName(idName);
		if (rtti_cast<ICinematicsPlayer>(pObject))
			pObject = TGO::GetPlayer();
		if (pObject && pObject->Disabled())
			pObject = 0;
		if (!pObject)
		{
			m_dUnfoundObjects.Add(TUnfoundObject(i, pName));
			continue;
		}
		pMeshAnim = 0;
		pCharacter = rtti_cast<ICharacter>(pObject);
		TGMMeshSpec* pSpec;
		TGMMesh* pMesh;
		if (pObject->Mesh_Get(pSpec, pMesh))
		{
			pMeshAnim = rtti_cast<TGMAnimMesh>(pMesh);
			if (pMeshAnim && !pMeshAnim->GetSkelInst())
				pMeshAnim = 0;
		}
		TStreamedCinematicObject cinObj;
		cinObj.m_name = idName;
		cinObj.m_startAnimGhosted = false;
		cinObj.m_endGhosted = pObject->Ghosted();
		cinObj.m_idxAnim = 0;
		cinObj.m_mesh = pMesh;
		cinObj.m_pAnimMesh = pMeshAnim;
		cinObj.m_pCharacter = pCharacter;
		cinObj.m_pObject = pObject;
		cinObj.m_headerIndex = i;
		if (cinObj.m_pCharacter)
			cinObj.m_hAnim = pCharacter->m_pMesh->GetSkelInst();
		else if (pMeshAnim)
			cinObj.m_hAnim = pMeshAnim->GetSkelInst();
		m_dObject.Add(cinObj);
	}
}






















































































































void IStreamedCinematicManager::LoadEventManager(const TString& resource) // FUNCTION: SHH 0x1076eb30
{
	if (!m_pEventManager)
	{
		m_pEventManager = TCinEventManager::Create(resource, this);

		ASSERTMSG(m_pEventManager, TErrorString("Failed to load queried CinEvent XML file '%s'", *resource));
	}
}
void IStreamedCinematicManager::PreCacheEventManager(const TString& resource) // FUNCTION: SHH 0x1076ec20
{
	m_pEventManager = TCinEventManager::Create(resource, this);

	ASSERTMSG(m_pEventManager, TErrorString("Failed to load queried CinEvent XML file '%s' during precache", *resource));
}








































































































void IStreamedCinematicManager::SetCameraTransformOffset(const TMatrix4& offset) // FUNCTION: SHH 0x1076f790
{
	m_cameraTransform = offset;
	m_cameraTransformIsSet = true;
}



void IStreamedCinematicManager::StopStreamedCinematic(bool skipAll, bool allowLoop, bool bDeleting) // FUNCTION: SHH 0x1076f7c0
{
	if (HasCinematic() && m_isPlaying)
	{
		if (s_dCurrentlyPlaying.Contains(this))
			s_dCurrentlyPlaying.Remove(s_dCurrentlyPlaying.Idx(this));
		m_iShotIndex = -1;
		m_iTime_LastFrame = 0.0f;
		m_iTime = 0.0f;
		m_playingIndex = 0;
		m_isPlaying = false;
		if (m_cameraControlledCine)
		{
			if (--m_cameraControlledCineCount < 0)
				m_cameraControlledCineCount = 0;
		}
		if (allowLoop && m_looping && m_assetData.IsPtrValid() && !bDeleting)
		{
			if (m_pEventManager)
				m_pEventManager->OnLoopBackToBeginning();
			PlayStreamedCinematic();
			return;
		}
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->RemoveStreamedCinematic(this);
		for (int i = 0; i < m_dObject.Length(); ++i)
		{
			TStreamedCinematicObject& obj = m_dObject.At(i);
			for (int j = 0; j < obj.m_fxList.Length(); ++j)
			{
				IFXHandleManager::ReleaseHandle(obj.m_fxList.At(j).m_pFX, false);
			}
			if (!bDeleting || (obj.m_pCharacter && Mem_DataIsInGlobalHeap(obj.m_pCharacter)))
			{
				if (obj.m_renderDisabled)
				{
					obj.m_renderDisabled = true;
					if (obj.m_pObject)
						Object_SetVisible(obj.m_pObject, true);
				}
				if (obj.m_pCharacter)
					obj.m_pCharacter->m_bTickDisabledViaCinematics = false;
				if (obj.m_pObject)
				{
					obj.m_pObject->SetPlayingCinematic(false);
					obj.m_pObject->Event_CineEnd();
					obj.m_pObject->Render_SetScale(obj.m_savedScale);
					if (obj.m_pAnimMesh)
						obj.m_pAnimMesh->CinematicMode_Stop();
				}
				if (obj.m_endGhosted && obj.m_pObject && obj.m_pObject != TGO::GetPlayer())
					obj.m_pObject->Ghost();
			}
		}
		TGO::Cine_SetStreamTime(0.0f);
		if (m_pEventManager)
			m_pEventManager->Event_StopPlaying();
		for (int i = 0; i < m_ghostedNPCs.Length(); ++i)
		{
			IObject* pObj = TGO::GetObject(m_ghostedNPCs[i], false);
			if (pObj)
				pObj->UnGhost();
		}
		m_ghostedNPCs.Clear();
		OnStreamsStop();
		if (m_assetData.IsPtrValid() && m_assetData->ContainsCameraData())
			m_resetCameraOnEnd = true;
		if (m_cinematicOrder && !bDeleting)
			static_cast<ICinematicLoader*>(ICinematicLoader::GetSingleton())->LoadNext(m_cinematicOrder, true);
		if (!m_strCinematicStream.IsEmpty() && m_assetData.IsPtrValid() && ContainsCameraData())
			IStandard->base.pIF->pDynamicParams->godMode = m_WasGodModeOn;
		if (bDeleting)
			Event_CineEnd();
	}
}












































void IStreamedCinematicManager::Event_CineEnd() // FUNCTION: SHH 0x1076fd10
{
	if ((m_assetData.IsPtrValid() && m_assetData->ContainsCameraData()) || m_resetCameraOnEnd)
	{
		m_resetCameraOnEnd = false;
		TGO::ResetCamera(0.0f);
		static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(false, 0.25f, 0.217f);
		TSoundAPI::GetSingleton()->StopDuck();
		TGO::Interface_MasterCamera()->SetCameraLocked(false);
	}
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SHVDOFHackFunction(0.0f, 0.0f, 0.0f, 0.0f, false, 0.0f, 6);
}





bool IStreamedCinematicManager::IsCinematicLoaded() const // FUNCTION: SHH 0x1076fe10
{
	return m_isCinematicLoaded;
}



void IStreamedCinematicManager::GetPlayInfo(TStreamCinematicStatus& status) // FUNCTION: SHH 0x1076fe30
{
	status.dynamicLoading = false;
	status.dynamicLoad = m_cinematicOrder > 0;
	status.inMemory = IsCinematicLoaded();

	if (m_isPlaying)
	{
		status.totalTime = m_assetData->Duration() * static_cast<double>(TTickTime::m_tickTime);
		status.nObject = m_assetData->ObjectCount();
		status.iSegment = m_iShotIndex;
		status.nTotalSegment = m_assetData.IsPtrValid() ? m_assetData->GetShotCount() : 0;
		status.nObjectsInSegment = 0;
		status.elapsed = m_iTime;
		if (m_iShotIndex >= 0)
		{
			for (int i = 0; i < m_assetData->ObjectCount(); ++i)
			{
				if (m_assetData->GetObjectAnim(i, m_iShotIndex).IsPtrValid())
					++status.nObjectsInSegment;
			}
			status.elapsedInSegment = status.elapsed - m_assetData->GetShotStartTime(status.iSegment) * TTickTime::m_tickTime;
		}
		else
			status.elapsedInSegment = 0.0f;

		for (int i = 0; i < m_dUnfoundObjects.Length(); ++i)
			status.dUnfoundObjects.Add(TIDString(m_dUnfoundObjects[i].m_name));
	}
}

int IStreamedCinematicManager::GetStreamedCinematicLength() // FUNCTION: SHH 0x107701b0
{
	int length = 0;
	length += m_cine_ticks;
	return length;
}



void IStreamedCinematicManager::UpdateStreamCheck(float fElapsed) // FUNCTION: SHH 0x107701e0
{
	if (m_fileSeek)
	{
		m_fTimeWaitedForStreamedCinematicToLoad += fElapsed;
		if (m_fTimeWaitedForStreamedCinematicToLoad < 1.0f)
			return;
		else
		{
			Log(TString("IDirector: Timout waiting for streamed cinematic to start, starting anyway."));
			OnStreamsBegin();
			return;
		}
	}
	if (m_cineMusic.ReadyToStart(fElapsed))
	{
		OnStreamsBegin();
	}
}




















int IStreamedCinematicManager::GetCineSize() // FUNCTION: SHH 0x10770320 // The reconstructed body still differs from retail in the compiler comparison.
{
	if (m_cineSize == -1)
		m_cineSize = m_assetData->GetAnimSize();
	return m_cineSize;
}
void IStreamedCinematicManager::OnStreamsBegin() // FUNCTION: SHH 0x10770360
{
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(false);
	m_bWaitingForStreams = false;
}


void IStreamedCinematicManager::OnStreamsStop() // FUNCTION: SHH 0x107703a0
{
	m_cineMusic.Stop();
	TSoundAPI::GetSingleton()->StopDuck();
}









TCineMusic::TCineMusic() // FUNCTION: SHH 0x107703d0
{
	m_MusicStarted = false;
	m_fTimeWaitedForMusic = 0.0f;
	m_fSavedVolumeMusic = 0.0f;
}






TCineMusic::~TCineMusic() // FUNCTION: SHH 0x10770410
{}




void TCineMusic::Init(IStreamedCinematicManager* manager, const char* name, bool bAutoPlay) // FUNCTION: SHH 0x10770430
{
	m_manager = manager;
	m_name = name;
	m_bAutoPlay = bAutoPlay;

	if (bAutoPlay && !mSound.Init())
	{
		mSound.Init(TString(name));
	}
}











void TCineMusic::Reset() // FUNCTION: SHH 0x107704d0
{
	m_fTimeWaitedForMusic = 0.0f;
}




void TCineMusic::Play() // FUNCTION: SHH 0x107704f0 // Verify the sound and audio-manager call boundaries.
{
	if (m_bAutoPlay && mSound.IsValid())
	{
		IAudioManager::GetSingleton()->SetTriggeringItem(IAudioManager::NONE);
		mSound.Play();
		m_MusicStarted = true;
	}

}



bool TCineMusic::ReadyToStart(float elapsed) // FUNCTION: SHH 0x10770540 // Verify the sound validity and playback referents.
{
	if (mSound.IsValid())
	{
		m_fTimeWaitedForMusic += elapsed;
		return mSound.IsPlaying();
	}

	return true;
}



void TCineMusic::Stop() // FUNCTION: SHH 0x10770590 // Verify the stream-skip flag and playback stop sequence.
{
	IAudioManager::GetSingleton()->SetTriggeringItem(IAudioManager::PLAYER);
	if (mSound.IsValid())
	{

		if (m_manager->m_skipStream)
			mSound.Stop();

		m_MusicStarted = false;
	}




}


void TCineMusic::StoreVolume() // STUB: SHH 0x107705e0 // The expanded maximum helper uses different stack homes in retail.
{

	m_fSavedVolumeMusic = IStandard->base.pIF->pDynamicParams->soundVolumeMusic;
	TSoundAPI::GetSingleton()->SetMasterVolume(0.0f);
	IStandard->base.pIF->pDynamicParams->soundVolumeMusic = MathMax(IStandard->base.pIF->pDynamicParams->soundVolumeFX, m_fSavedVolumeMusic);
}



void TCineMusic::RestoreVolume() // FUNCTION: SHH 0x10770680 // Verify the dynamic music-volume member and master-volume call.
{

	TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
	IStandard->base.pIF->pDynamicParams->soundVolumeMusic = m_fSavedVolumeMusic;
}


// STUB: SHH 0x10772b80 ?GetSubMeshName@TCinMeshRenderLink@@QBE?AUTIDString@@XZ // Needs the streaming, asset, or audio state updates and their original calls.
// FUNCTION: SHH 0x10772bc0 ??1TFXRecord@@QAE@XZ
// FUNCTION: SHH 0x10774290 ??0TStreamedCinematicObject@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107755b0 ??4TStreamedCinematicObject@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x107737d0 ?Clear@?$TArray@PAUTGMMesh@@@@QAEXXZ
template void TArray<TGMMesh*>::Clear();
// FUNCTION: SHH 0x10773f80 ??0?$TArray@UTFileDependency@@@@QAE@XZ
template TArray<TFileDependency>::TArray();
// FUNCTION: SHH 0x10774000 ??1?$TArray@UTFileDependency@@@@UAE@XZ
template TArray<TFileDependency>::~TArray();
// FUNCTION: SHH 0x10774100 ?OnHeapSwitch@?$TArray@UTFileDependency@@@@UAEXXZ
template void TArray<TFileDependency>::OnHeapSwitch();
// FUNCTION: SHH 0x10774140 ?OnHeapReset@?$TArray@UTFileDependency@@@@UAEXXZ
template void TArray<TFileDependency>::OnHeapReset();
// FUNCTION: SHH 0x10774ba0 ?At@?$TArray@PAUTGMMesh@@@@QAEAAPAUTGMMesh@@H@Z
template TGMMesh*& TArray<TGMMesh*>::At(int);
// FUNCTION: SHH 0x10775370 ?At@?$TArray@UTFileDependency@@@@QAEAAUTFileDependency@@H@Z
template TFileDependency& TArray<TFileDependency>::At(int);
// FUNCTION: SHH 0x10775460 ??$Destroy@PAUTFileDependency@@@opt@@YAXPAUTFileDependency@@0@Z
template void opt::Destroy<TFileDependency*>(TFileDependency*, TFileDependency*);
// FUNCTION: SHH 0x107767e0 ??0?$TArray@PAUTGMMesh@@@@QAE@XZ
template TArray<TGMMesh*>::TArray();
// FUNCTION: SHH 0x10776860 ?OnHeapSwitch@?$TArray@PAUTGMMesh@@@@UAEXXZ
template void TArray<TGMMesh*>::OnHeapSwitch();
// FUNCTION: SHH 0x107768a0 ?OnHeapReset@?$TArray@PAUTGMMesh@@@@UAEXXZ
template void TArray<TGMMesh*>::OnHeapReset();
// FUNCTION: SHH 0x107769a0 ??1?$TArray@PAUTGMMesh@@@@UAE@XZ
template TArray<TGMMesh*>::~TArray();
// FUNCTION: SHH 0x10774490 ??_E?$TArray@UTFileDependency@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10776960 ??_E?$TArray@PAUTGMMesh@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107731f0 ??0?$TArray@UTStreamedCinematicObject@@@@QAE@XZ
template TArray<TStreamedCinematicObject>::TArray();
// FUNCTION: SHH 0x10773270 ??1?$TArray@UTStreamedCinematicObject@@@@UAE@XZ
template TArray<TStreamedCinematicObject>::~TArray();
// FUNCTION: SHH 0x10773370 ?Clear@?$TArray@UTStreamedCinematicObject@@@@QAEXXZ
template void TArray<TStreamedCinematicObject>::Clear();
// FUNCTION: SHH 0x10773400 ?OnHeapSwitch@?$TArray@UTStreamedCinematicObject@@@@UAEXXZ
template void TArray<TStreamedCinematicObject>::OnHeapSwitch();
// FUNCTION: SHH 0x10773440 ?OnHeapReset@?$TArray@UTStreamedCinematicObject@@@@UAEXXZ
template void TArray<TStreamedCinematicObject>::OnHeapReset();
// FUNCTION: SHH 0x10773510 ?Add@?$TArray@UTStreamedCinematicObject@@@@QAEHABUTStreamedCinematicObject@@@Z
template int TArray<TStreamedCinematicObject>::Add(TStreamedCinematicObject const&);
// FUNCTION: SHH 0x10773760 ?Remove@?$TArray@UTStreamedCinematicObject@@@@QAE_NH@Z
template bool TArray<TStreamedCinematicObject>::Remove(int);
// FUNCTION: SHH 0x10773850 ??0?$TArray@UTFXRecord@@@@QAE@XZ
template TArray<TFXRecord>::TArray();
// FUNCTION: SHH 0x107738d0 ??1?$TArray@UTFXRecord@@@@UAE@XZ
template TArray<TFXRecord>::~TArray();
// FUNCTION: SHH 0x107739d0 ?OnHeapSwitch@?$TArray@UTFXRecord@@@@UAEXXZ
template void TArray<TFXRecord>::OnHeapSwitch();
// FUNCTION: SHH 0x10773a10 ?OnHeapReset@?$TArray@UTFXRecord@@@@UAEXXZ
template void TArray<TFXRecord>::OnHeapReset();
// FUNCTION: SHH 0x10773ae0 ?Add@?$TArray@UTFXRecord@@@@QAEHABUTFXRecord@@@Z
template int TArray<TFXRecord>::Add(TFXRecord const&);
// FUNCTION: SHH 0x10773cd0 ??0?$TArray@UTTextureHintRecord@@@@QAE@XZ
template TArray<TTextureHintRecord>::TArray();
// FUNCTION: SHH 0x10773d50 ??1?$TArray@UTTextureHintRecord@@@@UAE@XZ
template TArray<TTextureHintRecord>::~TArray();
// FUNCTION: SHH 0x10773e60 ?OnHeapSwitch@?$TArray@UTTextureHintRecord@@@@UAEXXZ
template void TArray<TTextureHintRecord>::OnHeapSwitch();
// FUNCTION: SHH 0x10773ea0 ?OnHeapReset@?$TArray@UTTextureHintRecord@@@@UAEXXZ
template void TArray<TTextureHintRecord>::OnHeapReset();
// FUNCTION: SHH 0x10774750 ?At@?$TArray@UTStreamedCinematicObject@@@@QAEAAUTStreamedCinematicObject@@H@Z
template TStreamedCinematicObject& TArray<TStreamedCinematicObject>::At(int);
// FUNCTION: SHH 0x10774840 ?At@?$TArray@UTStreamedCinematicObject@@@@QBEABUTStreamedCinematicObject@@H@Z
template TStreamedCinematicObject const& TArray<TStreamedCinematicObject>::At(int)const ;
// FUNCTION: SHH 0x10774930 ?Erase@?$TArray@UTStreamedCinematicObject@@@@QAEXPAUTStreamedCinematicObject@@0@Z
template void TArray<TStreamedCinematicObject>::Erase(TStreamedCinematicObject*, TStreamedCinematicObject*);
// FUNCTION: SHH 0x10774a20 ?Expand@?$TArray@UTStreamedCinematicObject@@@@AAEXH@Z
template void TArray<TStreamedCinematicObject>::Expand(int);
// FUNCTION: SHH 0x10774ac0 ?MoveToNewBuffer@?$TArray@UTStreamedCinematicObject@@@@AAEXXZ
template void TArray<TStreamedCinematicObject>::MoveToNewBuffer();
// FUNCTION: SHH 0x10774b40 ??$Destroy@PAUTStreamedCinematicObject@@@opt@@YAXPAUTStreamedCinematicObject@@0@Z
template void opt::Destroy<TStreamedCinematicObject*>(TStreamedCinematicObject*, TStreamedCinematicObject*);
// FUNCTION: SHH 0x10774c90 ??0?$TArray@UTFXRecord@@@@QAE@ABU0@@Z
template TArray<TFXRecord>::TArray(TArray<TFXRecord> const&);
// FUNCTION: SHH 0x10774d60 ?At@?$TArray@UTFXRecord@@@@QAEAAUTFXRecord@@H@Z
template TFXRecord& TArray<TFXRecord>::At(int);
// FUNCTION: SHH 0x10774e50 ?Expand@?$TArray@UTFXRecord@@@@AAEXH@Z
template void TArray<TFXRecord>::Expand(int);
// FUNCTION: SHH 0x10774ef0 ?MoveToNewBuffer@?$TArray@UTFXRecord@@@@AAEXXZ
template void TArray<TFXRecord>::MoveToNewBuffer();
// FUNCTION: SHH 0x10774f70 ??$Destroy@PAUTFXRecord@@@opt@@YAXPAUTFXRecord@@0@Z
template void opt::Destroy<TFXRecord*>(TFXRecord*, TFXRecord*);
// FUNCTION: SHH 0x10774fd0 ??0?$TArray@UTTextureHintRecord@@@@QAE@ABU0@@Z
template TArray<TTextureHintRecord>::TArray(TArray<TTextureHintRecord> const&);
// FUNCTION: SHH 0x107750a0 ?At@?$TArray@UTTextureHintRecord@@@@QAEAAUTTextureHintRecord@@H@Z
template TTextureHintRecord& TArray<TTextureHintRecord>::At(int);
// FUNCTION: SHH 0x10775190 ?At@?$TArray@UTShot@TAnimatedCinematicData@@@@QBEABUTShot@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10775280 ?At@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QBEABQAUTCinematicObject@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x107754c0 ?At@?$TArray@UTCinMeshRenderLink@@@@QBEABUTCinMeshRenderLink@@H@Z
template TCinMeshRenderLink const& TArray<TCinMeshRenderLink>::At(int)const ;
// FUNCTION: SHH 0x10775980 ?SetAllocLength@?$TArray@UTStreamedCinematicObject@@@@QAEXH@Z
template void TArray<TStreamedCinematicObject>::SetAllocLength(int);
// FUNCTION: SHH 0x10775af0 ?Allocate@?$TArray@UTStreamedCinematicObject@@@@CAPAUTStreamedCinematicObject@@H@Z
template TStreamedCinematicObject* TArray<TStreamedCinematicObject>::Allocate(int);
// FUNCTION: SHH 0x10775c00 ??4?$TArray@UTFXRecord@@@@QAEAAU0@ABU0@@Z
template TArray<TFXRecord>& TArray<TFXRecord>::operator=(TArray<TFXRecord> const&);
// FUNCTION: SHH 0x10775ce0 ?Add@?$TArray@UTFXRecord@@@@QAEXABU1@@Z
template void TArray<TFXRecord>::Add(TArray<TFXRecord> const&);
// FUNCTION: SHH 0x10775d70 ?SetAllocLength@?$TArray@UTFXRecord@@@@QAEXH@Z
template void TArray<TFXRecord>::SetAllocLength(int);
// FUNCTION: SHH 0x10775ee0 ?Allocate@?$TArray@UTFXRecord@@@@CAPAUTFXRecord@@H@Z
template TFXRecord* TArray<TFXRecord>::Allocate(int);
// FUNCTION: SHH 0x10776000 ??4?$TArray@UTTextureHintRecord@@@@QAEAAU0@ABU0@@Z
template TArray<TTextureHintRecord>& TArray<TTextureHintRecord>::operator=(TArray<TTextureHintRecord> const&);
// FUNCTION: SHH 0x107760e0 ?Add@?$TArray@UTTextureHintRecord@@@@QAEXABU1@@Z
template void TArray<TTextureHintRecord>::Add(TArray<TTextureHintRecord> const&);
// FUNCTION: SHH 0x10776260 ?Reset@?$TArray@UTFXRecord@@@@QAEXXZ
template void TArray<TFXRecord>::Reset();
// FUNCTION: SHH 0x10776320 ?Erase@?$TArray@UTFXRecord@@@@QAEXPAUTFXRecord@@0@Z
template void TArray<TFXRecord>::Erase(TFXRecord*, TFXRecord*);
// FUNCTION: SHH 0x10776410 ??$Add@PBUTFXRecord@@@?$TArray@UTFXRecord@@@@QAEXPBUTFXRecord@@0@Z
template void TArray<TFXRecord>::Add<TFXRecord const*>(TFXRecord const*, TFXRecord const*);
// FUNCTION: SHH 0x10776450 ?Reset@?$TArray@UTTextureHintRecord@@@@QAEXXZ
template void TArray<TTextureHintRecord>::Reset();
// FUNCTION: SHH 0x10776520 ??$Add@PBUTTextureHintRecord@@@?$TArray@UTTextureHintRecord@@@@QAEXPBUTTextureHintRecord@@0@Z
template void TArray<TTextureHintRecord>::Add<TTextureHintRecord const*>(TTextureHintRecord const*, TTextureHintRecord const*);
// FUNCTION: SHH 0x10774250 ??_G?$TArray@UTStreamedCinematicObject@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10774410 ??_G?$TArray@UTFXRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10774450 ??_E?$TArray@UTTextureHintRecord@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10772ab0 ?GetTypeInfo@IStreamedCinematicManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10772ae0 ?GetParentTypeInfo@IStreamedCinematicManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10772b10 ?GetTypeName@IStreamedCinematicManager@@UAEPBDXZ
// FUNCTION: SHH 0x10772b30 ?IsEditorType@IStreamedCinematicManager@@UBE_NXZ
// FUNCTION: SHH 0x10776a90 ?CreateInstance@?$TScriptDefTemplate@UIStreamedCinematicManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10776c10 ?GetTypeInfo@?$TScriptDefTemplate@UIStreamedCinematicManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10776c40 ?CreateDefaultInstance@?$TScriptDefTemplate@UIStreamedCinematicManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10776de0 ??_E?$TScriptDefTemplate@UIStreamedCinematicManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10772be0 ??1TUnfoundObject@IStreamedCinematicManager@@QAE@XZ // Needs the original member call site to emit the protected record instantiation.
// FUNCTION: SHH 0x10772d60 ??0?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAE@XZ
// FUNCTION: SHH 0x10772de0 ??1?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@UAE@XZ
// FUNCTION: SHH 0x10772ee0 ?OnHeapSwitch@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@UAEXXZ
// FUNCTION: SHH 0x10772f20 ?OnHeapReset@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@UAEXXZ
// FUNCTION: SHH 0x10772ff0 ?Add@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEHABUTUnfoundObject@IStreamedCinematicManager@@@Z // Needs the original member call site to emit the protected record instantiation.
template int TArray<IStreamedCinematicManager::TUnfoundObject>::Add(const IStreamedCinematicManager::TUnfoundObject&);
// FUNCTION: SHH 0x10774210 ??_E?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107744d0 ?At@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEAAUTUnfoundObject@IStreamedCinematicManager@@H@Z
// FUNCTION: SHH 0x107745c0 ?Expand@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@AAEXH@Z // Needs the original member call site to emit the protected record instantiation.
template void TArray<IStreamedCinematicManager::TUnfoundObject>::Expand(int);
// FUNCTION: SHH 0x10774660 ?MoveToNewBuffer@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@AAEXXZ // Needs the original member call site to emit the protected record instantiation.
template void TArray<IStreamedCinematicManager::TUnfoundObject>::MoveToNewBuffer();
// FUNCTION: SHH 0x107746e0 ??$Destroy@PAUTUnfoundObject@IStreamedCinematicManager@@@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@0@Z
// FUNCTION: SHH 0x107756e0 ?SetAllocLength@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEXH@Z // Needs the original member call site to emit the protected record instantiation.
template void TArray<IStreamedCinematicManager::TUnfoundObject>::SetAllocLength(int);
// FUNCTION: SHH 0x10775850 ?Allocate@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@CAPAUTUnfoundObject@IStreamedCinematicManager@@H@Z // VC8 requires the original member call site to emit this protected record allocator.
// FUNCTION: SHH 0x107758a0 ??$UninitializedCopy@PAUTUnfoundObject@IStreamedCinematicManager@@PAU12@@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@00@Z // Needs the original member call site to emit the protected record instantiation.
template void opt::UninitializedCopy<IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*>(IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*);
// FUNCTION: SHH 0x10776170 ?Erase@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEXPAUTUnfoundObject@IStreamedCinematicManager@@0@Z // Needs the original member call site to emit the protected record instantiation.
template void TArray<IStreamedCinematicManager::TUnfoundObject>::Erase(IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*);
// FUNCTION: SHH 0x10776560 ??$MoveOpt@PAUTUnfoundObject@IStreamedCinematicManager@@PAU12@@detail@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@00U?$IsPODTag@$0A@@01@@Z // Verify the record copy and destructor calls in the relocation loop.
template void opt::detail::MoveOpt<IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*>(IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*, IStreamedCinematicManager::TUnfoundObject*, opt::detail::IsPODTag<false>);










// STUB: SHH 0x1076aba0 ?LoadMesh@IStreamedCinematicManager@@QAE_NABUTIDString@@PBD11_NABU?$TArray@UTCinMeshRenderLink@@@@2222UTString@@@Z // Needs the original template body or its instantiating caller.





// STUB: SHH 0x1076d820 ?Tick@IStreamedCinematicManager@@UAEXABUTGTickParams@@@Z // Needs the streaming, asset, or audio state updates and their original calls.




// STUB: SHH 0x1076ed00 ?PlayStreamedCinematic@IStreamedCinematicManager@@QAE_NXZ // Needs the streaming, asset, or audio state updates and their original calls.



// FUNCTION: SHH 0x10772b40 ??_GIStreamedCinematicManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10772c00 ??C?$TResource@UTAnimatedCinematicData@@@@QAEPAUTAnimatedCinematicData@@XZ
// FUNCTION: SHH 0x10775b40 ??$UninitializedCopy@PAUTStreamedCinematicObject@@PAU1@@opt@@YAXPAUTStreamedCinematicObject@@00@Z
// FUNCTION: SHH 0x10775f30 ??$UninitializedCopy@PAUTFXRecord@@PAU1@@opt@@YAXPAUTFXRecord@@00@Z
// FUNCTION: SHH 0x10776640 ??$MoveOpt@PAUTStreamedCinematicObject@@PAU1@@detail@opt@@YAXPAUTStreamedCinematicObject@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10776700 ??$MoveOpt@PAUTFXRecord@@PAU1@@detail@opt@@YAXPAUTFXRecord@@00U?$IsPODTag@$0A@@01@@Z

void TCineMusic::AdjustElapsed(float time, float& elapsed, float& m_audioTimeElapsedLastFrame) // FUNCTION: SHH 0x107706c0
{
	if (!mSound.IsValid())
		return;
	float audioTime = 0.0f;
	if (mSound.IsPlaying())
		audioTime = mSound.GetElapsedTimeSincePlay();
	else if (m_MusicStarted)
		return;

	if (audioTime > 0.0f)
	{
		float delta = audioTime - time;
		if (delta < 0.0f)
			delta = 0.0f;
		elapsed += delta;
	}
	else
	{
		elapsed = 0.0f;
		Warning(WARNING_Programming, TErrorString("Streamed Cinematic music not loaded and cinematic is trying to play"));
	}

	if (elapsed < 0.0f)
	{
		Warning(WARNING_Programming, TErrorString("Streamed Cinematic adjusting by negative time"));
	}
}

