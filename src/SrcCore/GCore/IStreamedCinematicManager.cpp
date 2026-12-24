// include: c:\slayer\pc

#include "RenderAPI.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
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
#include "IAnimatedMesh.h"
#include "IUIManager.h"
#include "UIControllers.h"
#include "TGCoreInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
// flags: /D RND_EXTERNAL
#include "../GMesh/GMAnimMeshAHO.h"
#include "IFXGroup.h"
#include "SceneBoneAnimAPI.h"
#include "ICinematicLoader.h"
#include "RndModel.hpp"
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Texture.h"
#include "./PC/StdMathMatrix_pc.hpp"
int IStreamedCinematicManager::m_cameraControlledCineCount = 0;

















// Shows an object by unghosting it, or hides it by ghosting it. Leaves it alone when it is already in that
// state.
static void Object_SetVisible(IObject* obj, bool visible) // FUNCTION: SHH 0x1076c8e0 static Object_SetVisible
{
	if (visible && obj->Ghosted())
		obj->UnGhost();
	else if (!visible && !obj->Ghosted())
		obj->Ghost();
}







// Deletes the meshes that were queued with AddDeletableMesh() and empties the queue.
void IStreamedCinematicManager::ClearDeletableMeshes() // FUNCTION: SHH 0x10768620 // Verify the mesh-list storage, deletion slot, and clear call.
{
	for (int i = 0; i < s_dpMeshesToDelete.Length(); ++i)
	{
		delete s_dpMeshesToDelete.At(i);
	}
	s_dpMeshesToDelete.Clear();
}














// Starts unbound: no object, mesh, character or animation, not hidden, and a saved render scale of 1.
TStreamedCinematicObject::TStreamedCinematicObject() // FUNCTION: SHH 0x107686a0
	: m_pCharacter(0), m_pObject(0), m_mesh(0), m_pAnimMesh(0), m_idxAnim(-1),
	  m_startGhosted(false), m_startAnimGhosted(false), m_endGhosted(false), m_renderDisabled(false),
	  m_loadedFromFile(false), m_setPositionAtStartup(false), m_savedScale(1.0f), m_headerIndex(-1), m_hAnim(0) {}
TStreamedCinematicObject::~TStreamedCinematicObject() // FUNCTION: SHH 0x10768780
{}




// Reads the name of the submesh to link.
void TCinMeshRenderLink::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x107687e0 // Needs the original XML formatter expansion and property call sequence.
{
	formatter.XML_Attr("Name", m_subMeshName);
}





INSTANCE_IMPLEMENT(IStreamedCinematicManager, IEntity) // FUNCTION: SHH 0x10768810 // FUNCTION: SHH 0x10768820 // FUNCTION: SHH 0x10768830 // FUNCTION: SHH 0x10768840 // FUNCTION: SHH 0x10768850



































// Starts idle, with no cinematic loaded. By default it can be triggered again, does not loop, and plays its
// soundtrack automatically.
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















// Exposes the stream name, the audio override, the sound settings, retriggering, looping, the ghosting of other
// NPCs and the playing order to the editor.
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



// Precaches the cinematic, its event XML and what the events need. The XML is taken in binary form when that is
// enabled and exists. Cinematic m07_030_010 also gets its German event file.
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
// Returns how many bytes the animations need. Only the cinematic must be loaded, not its animations.
int IStreamedCinematicManager::GetAnimSize() // FUNCTION: SHH 0x107691c0 // The reconstructed body still differs from retail in the compiler comparison.
{
	return m_assetData->GetAnimSize();
}

// Creates the event manager, which preloads what its events need. For m07_030_010 the German one replaces it.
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
// Loads and locks the cinematic and creates its event manager. Returns false if the cinematic can't load.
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

// Binds the cinematic to the level's objects, and loads its animations now unless it has a playing order.
void IStreamedCinematicManager::InitInLevel() // FUNCTION: SHH 0x107695d0
{
	InitCinematic();
	if (m_cinematicOrder == 0)
	{
		LoadAnims();
		InitializeObjects();
	}
}
// Unlocks and drops the cinematic resource, unless the resource system is already gone.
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
// Loads the cinematic's animations. Returns false if that fails, but true if there is no cinematic.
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

// Frees the cinematic's animations and marks the cinematic as not loaded.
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
// Sets flags on the skeleton animations the resource depends on, including those of nested cinematics.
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
// Loads the animations, then poses the objects that start in place. Returns true even if loading fails.
bool IStreamedCinematicManager::InitFinal() // FUNCTION: SHH 0x10769930
{
	LoadAnims();
	InitializeObjects();
	return true;
}




// Sets up the events, subtitles, objects and soundtrack of the cinematic. The soundtrack is the sound chosen in
// the editor, or else the one named by the audio override or by the cinematic.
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
// Adds nothing of its own to what the entity draws in the editor.
void IStreamedCinematicManager::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10769a60
{
	IEntity::SlayEd_QueryDrawInfo(dList);
}
// Returns the cinematic's record of the object with this name, or 0 if there is none.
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
// Ghosts or unghosts the level object bound to this name. Does nothing if no object is bound.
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









// Moves every object marked for startup positioning to the start of the first shot that animates it, and puts
// its animated mesh in the first pose of that shot.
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












// Adds a record for one of the cinematic's objects and binds it to the named level instance. If that instance
// doesn't exist yet, the record stays unbound until AssignMeshInstance(). Returns false if the object already
// has a record or is not in the cinematic.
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

// Snaps an instance to the object's last pose in its last animated shot. Shot 0 is never considered.
bool IStreamedCinematicManager::SetMeshInstanceToFinalPosition(const TIDString& meshName, const TString& instanceName) // FUNCTION: SHH 0x1076a360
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








// Binds a level instance to an object that already has a record; a cinematics player stands for the real
// player. endGhosted hides the instance when the cinematic stops. Returns false if there is no record or the
// instance has no mesh.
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

bool IStreamedCinematicManager::LoadMesh(const TIDString& meshName, const char* targetName, const char* subMesh,
	const char* textureSuffix, bool isMesh, const TArray<TCinMeshRenderLink>& renderLinks,
	bool startGhosted, bool startAnimGhosted, bool endGhosted, bool disableStreaming, TString strDialogueID) // FUNCTION: SHH 0x1076aba0
{
	bool success = false;
	for (int i = 0; i < m_assetData->ObjectCount(); ++i)
	{
		if (meshName == TIDString(m_assetData->ObjectName(i)))
		{
			for (int j = 0; j < m_dObject.Length(); ++j)
			{
				if (m_dObject[j].m_name == meshName)
				{
					m_dObject.Remove(j);
					continue;
				}
			}

			IObject* pObj = 0;
			IAnimatedMesh* pAnimObj = 0;
			ICharacter* pCharacter = 0;
			TGMMesh* pMesh = 0;
			TGMAnimMesh* pAnimMesh = 0;
			if (isMesh)
			{
				int streamGroupIndex = GetStreamGroupIndexForObject(this);
				IStandard->base.pIF->pRes->BeginStreamGroup(streamGroupIndex);
				pAnimObj = rtti_cast<IAnimatedMesh>(TGO::Object_SpawnBegin(IAnimatedMesh::GetClassScriptDef()));
				pAnimObj->mesh.m_file = targetName;
				if (subMesh && StrLen(subMesh))
					pAnimObj->mesh.m_baseMeshName = TIDString(subMesh);
				if (textureSuffix && StrLen(textureSuffix))
					pAnimObj->m_textureVariationOverride = textureSuffix;
				bool accepted; // R36: Retail records the spawn result without reading it.
				if (TGO::Object_SpawnEnd(pAnimObj, 0, m4Identity, true))
				{
					pObj = pAnimObj;
					pMesh = pAnimObj->m_pMesh;
					pAnimMesh = rtti_cast<TGMAnimMesh>(pAnimObj->m_pMesh);
					accepted = true;
				}
				else
				{
					Warning(WARNING_Cinematics, TString("[IStreamedCinematicManager::LoadMesh] Could not load mesh ('%s') Cinematic file %s, object id = %d", targetName, *m_strCinematicStream, id));
					accepted = false;
				}
				IStandard->base.pIF->pRes->EndStreamGroup();
			}
			else
			{
				TScriptDef* pDef = TInstanceManager::FindScriptDef(targetName);
				if (pDef)
				{
					pObj = TGO::Object_SpawnBegin(pDef->GetTypeInfo());
					if (pObj && TGO::Object_SpawnEnd(pObj, 0, m4Identity, true))
					{
						pMesh = pObj->Mesh();
						pCharacter = rtti_cast<ICharacter>(pObj);
					}
					else
					{
						Warning(WARNING_Cinematics, TString("[IStreamedCinematicManager::LoadMesh] Could not load instance ('%s')", targetName));
					}
				}
				else
				{
					Warning(WARNING_Cinematics, TString("[IStreamedCinematicManager::LoadMesh] Could not find instance ('%s')", targetName));
				}
			}

			if (!pObj)
				break;

			if (!strDialogueID.IsEmpty())
				pObj->m_SpeakerTag = strDialogueID;
			if (startGhosted)
				pObj->Ghost();
			pObj->m_instanceName = meshName;
			TResource<TRndModel> pIF = pMesh->m_pModel;
			if (pIF.IsPtrValid())
			{
				for (int j = 0; j < renderLinks.Length(); ++j)
				{
					unsigned short idx;
					if (pIF->GetMesh(renderLinks[j].GetSubMeshName(), idx))
						pIF->RenderMeshLink(pMesh->m_baseMesh, idx);
				}
			}
			TStreamedCinematicObject cinObj;
			cinObj.m_name = meshName;
			cinObj.m_startGhosted = startGhosted;
			cinObj.m_startAnimGhosted = startAnimGhosted;
			cinObj.m_endGhosted = endGhosted;
			cinObj.m_idxAnim = 0;
			cinObj.m_pCharacter = pCharacter;
			cinObj.m_pObject = pObj;
			cinObj.m_headerIndex = i;
			cinObj.m_loadedFromFile = true;
			cinObj.m_pAnimMesh = pAnimMesh;
			cinObj.m_hAnim = pMesh->GetSkelInst();
			if (!startGhosted && !m_dynamicLoad)
			{
				// R36: Retail initializes world before unghosting the object.
				TMatrix4 world(true);
				pObj->UnGhost();
			}
			m_dObject.Add(cinObj);
			success = true;
			break;
		}
	}
	if (!success)
		Warning(WARNING_Cinematics, TString("Cinematic %s: Object %s refers to auto-load-mesh named %s, but this could not be found!", *m_strCinematicStream, meshName.ToCharPtr(), targetName));
	return success;
}
// Moves an effect group to position and turns it. The angles count as degrees, but LoadFX() passes radians.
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

// Adds an effect to a bound object, on the named attachment point, bone or mesh. Without an attachment name the
// effect is only placed at the offset. TriggerFX() finds the effect by refID.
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

// Sends msg to the object's first effect with this refID, ignoring case. Unknown names do nothing.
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
// Returns true if a cinematic is loaded and it has its own camera animation.
bool IStreamedCinematicManager::ContainsCameraData() // FUNCTION: SHH 0x1076c170 // Verify expansion of the cinematic's camera predicate.
{
	return m_assetData.IsPtrValid() && m_assetData->ContainsCameraData();
}
// Returns the first playing cinematic that has its own camera, or 0 if there is none.
IStreamedCinematicManager* IStreamedCinematicManager::IsStreamingCinePlaying() // FUNCTION: SHH 0x1076c1f0
{
	for (int i = 0; i < s_dCurrentlyPlaying.Length(); ++i)
		if (s_dCurrentlyPlaying[i]->ContainsCameraData())
			return s_dCurrentlyPlaying[i];
	return 0;
}
// Always returns false, even while the cinematic shows a subtitle.
bool IStreamedCinematicManager::IsSubtitleActive() // FUNCTION: SHH 0x1076c260
{
	return false;
}


































// Switches to a shot: moves the objects that the shot animates to their starting positions, hides the ones it
// doesn't use, and updates the camera. Objects that were teleported during the cinematic stay where they are,
// unless they are characters.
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























// Works out an object's world matrix at a time within a shot, from the starting position of the shot and the
// movement in the animation. Returns the animation.
TResource<HavokAnimationAPI::THavokAnimData> IStreamedCinematicManager::QueryObjectTargetMatrix(int iObjectIndex, int iShotIndex, float time, bool isSkinned, TMatrix4& matrix) // FUNCTION: SHH 0x1076c950
{
	TMatrix4 transform_start(true);
	m_assetData->GetObjectShotStartingPos(iObjectIndex, iShotIndex, transform_start);
	TMatrix4 transform_relative(true);
	ASSERTMSG(m_assetData->ValidObjectShot(iObjectIndex, iShotIndex), TErrorString("QueryObjectTargetMatrix failed for object %s using shot index %d", m_assetData->ObjectName(iObjectIndex), iShotIndex));
	TResource<HavokAnimationAPI::THavokAnimData> animation = m_assetData->GetObjectAnim(iObjectIndex, iShotIndex);
	TAnimationAPI::Skel_GetOriginTransformForAnimInModelSpace(animation, time, transform_relative, !isSkinned);
	matrix = transform_relative * transform_start;
	return animation;
}

// Locks the game camera to the cinematic's view at fElapsed in the current shot. iShotIndex is ignored.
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
































// Advances the objects of the current shot by thisFrameElapsed seconds: moves and poses them, plays facial
// animation, applies texture overrides and ticks them. Also updates the camera, and moves startFrameShotElapsed
// on to the new time.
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





























































































// Plays the cinematic: keeps it in step with its soundtrack, changes shots, shows subtitles, runs the events,
// and stops or loops at the end. Stands still while cinematics are paused. A start that was put off until the
// HUD screen is up happens here.
void IStreamedCinematicManager::Tick(const TGTickParams& __params) // FUNCTION: SHH 0x1076d820
{
	if (unk230)
	{
		_UI::IUIManager* pUI = _UI::IUIManager::Instance();
		if (pUI->GetScreenList()->GetCurrentScreen()->GetName() == TIDStringLiteral("HUD"))
		{
			unk230 = false;
			PlayStreamedCinematic();
		}
		return;
	}
	if (m_iTime < 1.0 && IsPlaying())
	{
		if (!m_strCinematicStream.IsEmpty() && ContainsCameraData())
		{
			_UI::IUIManager* pUI = _UI::IUIManager::Instance();
			if (pUI->GetScreenList()->GetCurrentScreen()->GetName() != TIDStringLiteral("HUD"))
			{
				_UI::TUIController* pController = pUI->GetScreenList()->GetCurrentScreen()->GetController("SwitchToHUD");
				if (pController)
					pController->Trigger(0);
				else
					m_skipStream = true;
			}
		}
	}

	TGTickParams params = __params;
	HavokAnimationAPI::g_bHackMakeAllTrackWeights1 = IsPlaying();
	if (!TGO::FullFrameHasElapsed())
		params.elapsed = 0.001f;
	if (m_bWaitingForStreams)
		UpdateStreamCheck(params.elapsed);
	if (static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->IsPaused())
	{
		TGTickParams pausedParams = __params;
		pausedParams.elapsed = 0.0f;
		IObject::Tick(pausedParams);
		return;
	}

	m_iTime_LastFrame = m_iTime;
	if (IsPlaying() && TGO::IsGameFrozen())
		m_WasPaused = true;

	if (HasCinematic() && IsPlaying() &&
		!static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->IsPaused())
	{
		if (!m_WasPaused)
			m_cineMusic.AdjustElapsed(m_iTime, params.elapsed, m_audioTimeElapsedLastFrame);
		m_iTime += params.elapsed;
	}

	bool tick2DItems = false; // R36: The PC build sets this flag without ticking 2D items.
	if (IsPlaying() && HasCinematic())
	{
		TMatrix4 mOrigin, mRoot; // R36: The PC build leaves the shot matrices unused.
		if (m_skipStream)
		{
			StopStreamedCinematic(true, false, false);
			m_skipStream = false;
			return;
		}
		float fTick = m_iTime * static_cast<float>(TTickTime::m_tps);
		m_iTick = static_cast<int>(fTick);
		m_fracTick = fTick - static_cast<float>(m_iTick);
		TGO::Cine_SetStreamTime(m_iTime);

		if (m_iTime_LastFrame != 0.0 && m_iTick + 1 >= m_assetData->Duration())
		{
			StopStreamedCinematic(false, true, false);
			goto exitTick;
		}

		if (m_subtitleLines.Length() && m_currentSubtitleNdx < m_subtitleLines.Length())
		{
			if (m_iTime > m_subtitleLines[m_currentSubtitleNdx].m_startTime)
			{
				TMovieSubtitleManager::TLineEntry& thisLine = m_subtitleLines[m_currentSubtitleNdx];
				TGCoreInterface::GetGCoreInterface()->DisplayDialogText(0,
					IStandard->base.pIF->pStringTable->GetLocalText(TIDString(IStandard->base.pIF->pMovieSubtitleManager->String(thisLine.m_speaker)), 0),
					IStandard->base.pIF->pStringTable->GetLocalText(thisLine.m_stringID, 0),
					0, 0, 0, thisLine.m_duration);
				++m_currentSubtitleNdx;
			}
		}
		if (m_charPlayingCinematicDelay)
			--m_charPlayingCinematicDelay;
		int nIter = 0;
		for (;;)
		{
			ASSERT(++nIter < 10);


			int iShotIndex = m_assetData->GetShotIndex(m_iTime * static_cast<float>(TTickTime::m_tps));
			ASSERT(iShotIndex >= 0 && iShotIndex < m_assetData->GetShotCount());
			if (iShotIndex != m_iShotIndex)
			{
				++m_iShotIndex;
				CinObjects_SetShot(m_iShotIndex);
				m_iTime_ThisShot = 0.0f;
			}
			CinObjects_Elapse(m_iTime_ThisShot, m_iTime - m_iTime_LastFrame, params.elapsed);
			break;
		}
		if (m_pEventManager)
			m_pEventManager->Tick(params.elapsed);
		tick2DItems = true;
	}

exitTick:
	IObject::Tick(params);
	const int nSubtitles = m_subtitleLines.Length(); // R36: The PC build leaves the subtitle count unused.
}

// While the cinematic plays, gives each bound object a new world matrix. The matrix is never filled in, so the
// position it sets is undefined.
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

// Takes the cinematic off the list of playing cinematics.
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












































// Creates the event manager from the event XML of the cinematic, unless there is one already. Asserts if the
// file can't be loaded.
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



























































// Starts the cinematic: puts its objects in cinematic mode, ghosts the other NPCs if asked to, and plays the
// soundtrack. One with a camera turns on god mode, and waits for the HUD screen first. Returns false if it has
// to wait, if a camera cinematic is already playing (unless this one loops), or if it can't be triggered again.
bool IStreamedCinematicManager::PlayStreamedCinematic() // FUNCTION: SHH 0x1076ed00
{
	if (!m_strCinematicStream.IsEmpty() && ContainsCameraData())
	{
		_UI::IUIManager* pUI = _UI::IUIManager::Instance();
		if (pUI->GetScreenList()->GetCurrentScreen()->GetName() != TIDStringLiteral("HUD"))
		{
			unk230 = true;
			return false;
		}
	}
	if (m_cinematicOrder > 0)
		static_cast<ICinematicLoader*>(ICinematicLoader::GetSingleton())->EnsureLoaded(m_cinematicOrder - 1);

	if (!HasCinematic())
		return true;
	m_iTick = 0;
	m_cineMusic.Reset();
	if (m_assetData.IsPtrValid())
	{
		if (!m_looping)
		{
			if (IsStreamingCinePlaying() && !m_playingIndex)
				return false;
			ASSERT(!IsStreamingCinePlaying() || m_playingIndex);
		}
		if (m_played && !m_retriggerable)
			return false;

		m_played = true;
		int nStreamGroup = GetStreamGroupIndexForObject(this);
		IStandard->base.pIF->pRes->BeginStreamGroup(nStreamGroup);
		if (m_pEventManager && !m_looping)
			m_pEventManager->Event_StartPlaying();
		IStandard->base.pIF->pRes->EndStreamGroup();

		IStandard->base.pIF->pDynamicParams->timeScale = 1.0f;
		m_charPlayingCinematicDelay = 2;
		for (int i = m_dObject.Length() - 1; i >= 0; --i)
		{
			TStreamedCinematicObject& cinObj = m_dObject[i];
			if (cinObj.m_pObject && (cinObj.m_pObject->WaitingForDeletion() || cinObj.m_pObject->Disabled()))
				m_dObject.Remove(i);
		}
		for (int i = 0; i < m_dObject.Length(); ++i)
		{
			TStreamedCinematicObject& cinObj = m_dObject[i];
			if (cinObj.m_pObject)
			{
				if (!cinObj.m_startAnimGhosted)
					cinObj.m_pObject->UnGhost();
				cinObj.m_pObject->SetPlayingCinematic(true);
				cinObj.m_pObject->m_fTeleportedDuringCinematic = false;
				cinObj.m_savedScale = cinObj.m_pObject->Render_GetScale();
				cinObj.m_pObject->Event_CineStart(this);
			}
			if (cinObj.m_pCharacter)
			{
				cinObj.m_pCharacter->Event_PlayStreamedCinematic();
				cinObj.m_pObject->Render_SetScale(1.0f);
			}
		}
		m_rFOV = IStandard->base.pIF->pDynamicParams->fov;
		m_isPlaying = true;
		if (!s_dCurrentlyPlaying.Contains(this))
			s_dCurrentlyPlaying.Add(this);

		for (int i = 0; i < m_dObject.Length(); ++i)
		{
			TStreamedCinematicObject& cinObj = m_dObject[i];
			if (cinObj.m_pCharacter)
				cinObj.m_pCharacter->m_bTickDisabledViaCinematics = true;
		}
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->AddStreamedCinematic(this);
	}

	m_ghostedNPCs.Clear();
	if (m_ghostNonActors)
	{
		TArray<IObject*> npcList;
		TGO::List_GetNearObject(npcList, TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
		for (int i = 0; i < npcList.Length(); ++i)
		{
			if (npcList[i]->Ghosted())
				continue;

			bool found = false;
			for (int j = 0; j < m_dObject.Length(); ++j)
			{
				if (m_dObject[j].m_pObject == npcList[i])
				{
					found = true;
					break;
				}
			}
			if (!found)
			{
				npcList[i]->Ghost();
				m_ghostedNPCs.Add(npcList[i]->GetID());
			}
		}
	}
	IAudioManager::GetSingleton()->SetTriggeringItem(IAudioManager::NONE);
	m_cineMusic.Play();
	if (!m_strCinematicStream.IsEmpty() && ContainsCameraData())
	{
		m_WasGodModeOn = IStandard->base.pIF->pDynamicParams->godMode;
		IStandard->base.pIF->pDynamicParams->godMode = true;
	}
	return true;
}


// Sets a transform that is applied on top of every camera position of the cinematic, but not to its objects.
void IStreamedCinematicManager::SetCameraTransformOffset(const TMatrix4& offset) // FUNCTION: SHH 0x1076f790
{
	m_cameraTransform = offset;
	m_cameraTransformIsSet = true;
}

// Stops the cinematic, returns its objects and the ghosted NPCs to the game, and loads the next one in order.
// With allowLoop, a looping cinematic starts again instead. skipAll is not used.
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










































// If the cinematic had its own camera, resets and unlocks the game camera, removes the letterbox and stops
// lowering the other sounds. Always turns off the depth of field set by a cinematic.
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




// Returns true from when the animations are loaded until they are freed.
bool IStreamedCinematicManager::IsCinematicLoaded() const // FUNCTION: SHH 0x1076fe10
{
	return m_isCinematicLoaded;
}

// Fills in the load state and, while playing, the times, the shot number, the object counts and the names of
// the objects that were not found in the level.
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
// Returns the length of the cinematic in ticks, or 0 before it is set up.
int IStreamedCinematicManager::GetStreamedCinematicLength() // FUNCTION: SHH 0x107701b0
{
	int length = 0;
	length += m_cine_ticks;
	return length;
}

// Unpauses cinematics once the soundtrack plays, or after one second when a file seek is pending. Tick() never
// gets here, because nothing sets m_bWaitingForStreams.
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



















// Returns the size of the cinematic's animations in bytes. The value is kept after the first call.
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

// Marks the soundtrack as ended, cutting it off only after a skip, and stops lowering the other sounds.
void IStreamedCinematicManager::OnStreamsStop() // FUNCTION: SHH 0x107703a0
{
	m_cineMusic.Stop();
	TSoundAPI::GetSingleton()->StopDuck();
}








// Starts with no music playing and no saved volume.
TCineMusic::TCineMusic() // FUNCTION: SHH 0x107703d0
{
	m_MusicStarted = false;
	m_fTimeWaitedForMusic = 0.0f;
	m_fSavedVolumeMusic = 0.0f;
}





// Nothing to release beyond the members.
TCineMusic::~TCineMusic() // FUNCTION: SHH 0x10770410
{}


// Remembers the cinematic and the name. With bAutoPlay, sets up the sound chosen in the editor, or the sound
// called name if that one can't be used.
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










// Restarts the count of seconds spent waiting for the music.
void TCineMusic::Reset() // FUNCTION: SHH 0x107704d0
{
	m_fTimeWaitedForMusic = 0.0f;
}



// Starts the soundtrack, if automatic playback is on and the sound is valid.
void TCineMusic::Play() // FUNCTION: SHH 0x107704f0 // Verify the sound and audio-manager call boundaries.
{
	if (m_bAutoPlay && mSound.IsValid())
	{
		IAudioManager::GetSingleton()->SetTriggeringItem(IAudioManager::NONE);
		mSound.Play();
		m_MusicStarted = true;
	}

}

// Returns true once the soundtrack is playing, or right away if there is no valid sound. Counts the time
// waited.
bool TCineMusic::ReadyToStart(float elapsed) // FUNCTION: SHH 0x10770540 // Verify the sound validity and playback referents.
{
	if (mSound.IsValid())
	{
		m_fTimeWaitedForMusic += elapsed;
		return mSound.IsPlaying();
	}

	return true;
}


// Marks the soundtrack as ended. The sound itself is only cut off when the cinematic was skipped.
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
void TCineMusic::StoreVolume() // FUNCTION: SHH 0x107705e0
{
	m_fSavedVolumeMusic = IStandard->base.pIF->pDynamicParams->soundVolumeMusic;
	TSoundAPI::GetSingleton()->SetMasterVolume(0.0f);
	const float fVolume = MMax(IStandard->base.pIF->pDynamicParams->soundVolumeFX, m_fSavedVolumeMusic);
	IStandard->base.pIF->pDynamicParams->soundVolumeMusic = fVolume;
}


// Undoes StoreVolume(): sets the master volume to full and the music volume back to the saved value.
void TCineMusic::RestoreVolume() // FUNCTION: SHH 0x10770680 // Verify the dynamic music-volume member and master-volume call.
{

	TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
	IStandard->base.pIF->pDynamicParams->soundVolumeMusic = m_fSavedVolumeMusic;
}


// FUNCTION: SHH 0x10772bc0 ??1TFXRecord@@QAE@XZ
// FUNCTION: SHH 0x10774290 ??0TStreamedCinematicObject@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107755b0 ??4TStreamedCinematicObject@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x107737d0 ?Clear@?$TArray@PAUTGMMesh@@@@QAEXXZ

// FUNCTION: SHH 0x10773f80 ??0?$TArray@UTFileDependency@@@@QAE@XZ

// FUNCTION: SHH 0x10774000 ??1?$TArray@UTFileDependency@@@@UAE@XZ

// FUNCTION: SHH 0x10774100 ?OnHeapSwitch@?$TArray@UTFileDependency@@@@UAEXXZ

// FUNCTION: SHH 0x10774140 ?OnHeapReset@?$TArray@UTFileDependency@@@@UAEXXZ

// FUNCTION: SHH 0x10774ba0 ?At@?$TArray@PAUTGMMesh@@@@QAEAAPAUTGMMesh@@H@Z

// FUNCTION: SHH 0x10775370 ?At@?$TArray@UTFileDependency@@@@QAEAAUTFileDependency@@H@Z

// FUNCTION: SHH 0x10775460 ??$Destroy@PAUTFileDependency@@@opt@@YAXPAUTFileDependency@@0@Z

// FUNCTION: SHH 0x107767e0 ??0?$TArray@PAUTGMMesh@@@@QAE@XZ

// FUNCTION: SHH 0x10776860 ?OnHeapSwitch@?$TArray@PAUTGMMesh@@@@UAEXXZ

// FUNCTION: SHH 0x107768a0 ?OnHeapReset@?$TArray@PAUTGMMesh@@@@UAEXXZ

// FUNCTION: SHH 0x107769a0 ??1?$TArray@PAUTGMMesh@@@@UAE@XZ

// FUNCTION: SHH 0x10774490 ??_E?$TArray@UTFileDependency@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10776960 ??_E?$TArray@PAUTGMMesh@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107731f0 ??0?$TArray@UTStreamedCinematicObject@@@@QAE@XZ

// FUNCTION: SHH 0x10773270 ??1?$TArray@UTStreamedCinematicObject@@@@UAE@XZ

// FUNCTION: SHH 0x10773370 ?Clear@?$TArray@UTStreamedCinematicObject@@@@QAEXXZ

// FUNCTION: SHH 0x10773400 ?OnHeapSwitch@?$TArray@UTStreamedCinematicObject@@@@UAEXXZ

// FUNCTION: SHH 0x10773440 ?OnHeapReset@?$TArray@UTStreamedCinematicObject@@@@UAEXXZ

// FUNCTION: SHH 0x10773510 ?Add@?$TArray@UTStreamedCinematicObject@@@@QAEHABUTStreamedCinematicObject@@@Z

// FUNCTION: SHH 0x10773760 ?Remove@?$TArray@UTStreamedCinematicObject@@@@QAE_NH@Z

// FUNCTION: SHH 0x10773850 ??0?$TArray@UTFXRecord@@@@QAE@XZ

// FUNCTION: SHH 0x107738d0 ??1?$TArray@UTFXRecord@@@@UAE@XZ

// FUNCTION: SHH 0x107739d0 ?OnHeapSwitch@?$TArray@UTFXRecord@@@@UAEXXZ

// FUNCTION: SHH 0x10773a10 ?OnHeapReset@?$TArray@UTFXRecord@@@@UAEXXZ

// FUNCTION: SHH 0x10773ae0 ?Add@?$TArray@UTFXRecord@@@@QAEHABUTFXRecord@@@Z

// FUNCTION: SHH 0x10773cd0 ??0?$TArray@UTTextureHintRecord@@@@QAE@XZ

// FUNCTION: SHH 0x10773d50 ??1?$TArray@UTTextureHintRecord@@@@UAE@XZ

// FUNCTION: SHH 0x10773e60 ?OnHeapSwitch@?$TArray@UTTextureHintRecord@@@@UAEXXZ

// FUNCTION: SHH 0x10773ea0 ?OnHeapReset@?$TArray@UTTextureHintRecord@@@@UAEXXZ

// FUNCTION: SHH 0x10774750 ?At@?$TArray@UTStreamedCinematicObject@@@@QAEAAUTStreamedCinematicObject@@H@Z

// FUNCTION: SHH 0x10774840 ?At@?$TArray@UTStreamedCinematicObject@@@@QBEABUTStreamedCinematicObject@@H@Z

// FUNCTION: SHH 0x10774930 ?Erase@?$TArray@UTStreamedCinematicObject@@@@QAEXPAUTStreamedCinematicObject@@0@Z

// FUNCTION: SHH 0x10774a20 ?Expand@?$TArray@UTStreamedCinematicObject@@@@AAEXH@Z

// FUNCTION: SHH 0x10774ac0 ?MoveToNewBuffer@?$TArray@UTStreamedCinematicObject@@@@AAEXXZ

// FUNCTION: SHH 0x10774b40 ??$Destroy@PAUTStreamedCinematicObject@@@opt@@YAXPAUTStreamedCinematicObject@@0@Z

// FUNCTION: SHH 0x10774c90 ??0?$TArray@UTFXRecord@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10774d60 ?At@?$TArray@UTFXRecord@@@@QAEAAUTFXRecord@@H@Z

// FUNCTION: SHH 0x10774e50 ?Expand@?$TArray@UTFXRecord@@@@AAEXH@Z

// FUNCTION: SHH 0x10774ef0 ?MoveToNewBuffer@?$TArray@UTFXRecord@@@@AAEXXZ

// FUNCTION: SHH 0x10774f70 ??$Destroy@PAUTFXRecord@@@opt@@YAXPAUTFXRecord@@0@Z

// FUNCTION: SHH 0x10774fd0 ??0?$TArray@UTTextureHintRecord@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x107750a0 ?At@?$TArray@UTTextureHintRecord@@@@QAEAAUTTextureHintRecord@@H@Z

// FUNCTION: SHH 0x10775190 ?At@?$TArray@UTShot@TAnimatedCinematicData@@@@QBEABUTShot@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x10775280 ?At@?$TArray@PAUTCinematicObject@TAnimatedCinematicData@@@@QBEABQAUTCinematicObject@TAnimatedCinematicData@@H@Z
// FUNCTION: SHH 0x107754c0 ?At@?$TArray@UTCinMeshRenderLink@@@@QBEABUTCinMeshRenderLink@@H@Z

// FUNCTION: SHH 0x10775980 ?SetAllocLength@?$TArray@UTStreamedCinematicObject@@@@QAEXH@Z

// FUNCTION: SHH 0x10775af0 ?Allocate@?$TArray@UTStreamedCinematicObject@@@@CAPAUTStreamedCinematicObject@@H@Z

// FUNCTION: SHH 0x10775c00 ??4?$TArray@UTFXRecord@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10775ce0 ?Add@?$TArray@UTFXRecord@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10775d70 ?SetAllocLength@?$TArray@UTFXRecord@@@@QAEXH@Z

// FUNCTION: SHH 0x10775ee0 ?Allocate@?$TArray@UTFXRecord@@@@CAPAUTFXRecord@@H@Z

// FUNCTION: SHH 0x10776000 ??4?$TArray@UTTextureHintRecord@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x107760e0 ?Add@?$TArray@UTTextureHintRecord@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10776260 ?Reset@?$TArray@UTFXRecord@@@@QAEXXZ

// FUNCTION: SHH 0x10776320 ?Erase@?$TArray@UTFXRecord@@@@QAEXPAUTFXRecord@@0@Z

// FUNCTION: SHH 0x10776410 ??$Add@PBUTFXRecord@@@?$TArray@UTFXRecord@@@@QAEXPBUTFXRecord@@0@Z

// FUNCTION: SHH 0x10776450 ?Reset@?$TArray@UTTextureHintRecord@@@@QAEXXZ

// FUNCTION: SHH 0x10776520 ??$Add@PBUTTextureHintRecord@@@?$TArray@UTTextureHintRecord@@@@QAEXPBUTTextureHintRecord@@0@Z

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

// FUNCTION: SHH 0x10774210 ??_E?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107744d0 ?At@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEAAUTUnfoundObject@IStreamedCinematicManager@@H@Z
// FUNCTION: SHH 0x107745c0 ?Expand@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@AAEXH@Z // Needs the original member call site to emit the protected record instantiation.

// FUNCTION: SHH 0x10774660 ?MoveToNewBuffer@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@AAEXXZ // Needs the original member call site to emit the protected record instantiation.

// FUNCTION: SHH 0x107746e0 ??$Destroy@PAUTUnfoundObject@IStreamedCinematicManager@@@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@0@Z
// FUNCTION: SHH 0x107756e0 ?SetAllocLength@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEXH@Z // Needs the original member call site to emit the protected record instantiation.

// FUNCTION: SHH 0x10775850 ?Allocate@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@CAPAUTUnfoundObject@IStreamedCinematicManager@@H@Z // VC8 requires the original member call site to emit this protected record allocator.
// FUNCTION: SHH 0x107758a0 ??$UninitializedCopy@PAUTUnfoundObject@IStreamedCinematicManager@@PAU12@@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@00@Z // Needs the original member call site to emit the protected record instantiation.

// FUNCTION: SHH 0x10776170 ?Erase@?$TArray@UTUnfoundObject@IStreamedCinematicManager@@@@QAEXPAUTUnfoundObject@IStreamedCinematicManager@@0@Z // Needs the original member call site to emit the protected record instantiation.

// FUNCTION: SHH 0x10776560 ??$MoveOpt@PAUTUnfoundObject@IStreamedCinematicManager@@PAU12@@detail@opt@@YAXPAUTUnfoundObject@IStreamedCinematicManager@@00U?$IsPODTag@$0A@@01@@Z // Verify the record copy and destructor calls in the relocation loop.


























// FUNCTION: SHH 0x10772b40 ??_GIStreamedCinematicManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10772c00 ??C?$TResource@UTAnimatedCinematicData@@@@QAEPAUTAnimatedCinematicData@@XZ
// FUNCTION: SHH 0x10775b40 ??$UninitializedCopy@PAUTStreamedCinematicObject@@PAU1@@opt@@YAXPAUTStreamedCinematicObject@@00@Z
// FUNCTION: SHH 0x10775f30 ??$UninitializedCopy@PAUTFXRecord@@PAU1@@opt@@YAXPAUTFXRecord@@00@Z
// FUNCTION: SHH 0x10776640 ??$MoveOpt@PAUTStreamedCinematicObject@@PAU1@@detail@opt@@YAXPAUTStreamedCinematicObject@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10776700 ??$MoveOpt@PAUTFXRecord@@PAU1@@detail@opt@@YAXPAUTFXRecord@@00U?$IsPODTag@$0A@@01@@Z
// Lengthens elapsed to catch up with the soundtrack, or sets it to 0 while the sound has not started.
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

