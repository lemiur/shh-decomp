// flags: /D RND_EXTERNAL
#include "StdDynArray.hpp"
#include "GameExec.h"
#include "ControllerCheatDisplay.h"
#include "StdGlobalResource.h"
#include "ICharacter.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/Engine/ENet/networkimplement.h"
// include: c:\slayer\PC
#include "GOTypes.h"
// include: c:\slayer\pc\slayer\engine\egraphics
#include "Manager_Time.h"
#include "ICinematicLoader.h"
#include "StdContainerManager.h"
#include "StdMemory.h"
#include "TGCoreInterface.h"
#include "GameLoadLog.h"
// include: c:\slayer\pc\slayer\stdglobal
#include "InstanceManager.h"
#include "TXMLPropertyFormatter.hpp"
#include "GameConsoleCommands.h"
#include "GameConsoleDebugDisplays.h"
#include "InteractiveConsoleDebugDisplay.h"
#include "XMLDataLoader.hpp"
#include "../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "../../Slayer/Engine/eGraphics/Scene/rndWorld.h"
#include "IUIManager.h"
#include "../../Slayer/Engine/eShellManager/input/input.h"
#include <dinput.h>
#include "Manager_Base.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#undef GetObject
#include "StdTimer.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "GameInfoManager.h"
#include "Manager_Object.h"
#include <stdio.h>
#include "../GScriptCore/ScriptBind.h"
#include "GameMapManager.h"
#include "GOPhysics.h"
#include "TCine_EventsDef.h"
#include "DialogueEngine.h"
#include "../../Slayer/StdGlobal/StdMapSequencer.h"
#include "../../Slayer/Engine/eShellManager/gamemanager.h"
#include "Scene/RndCamera.hpp"
#include <limits.h>
#include "../../Slayer/Engine/eGraphics/particles/FXParticleTemplate.h"
#include "ILevelProperties.h"
#include "XMLSpecialFXManager.h"
#include "GObjects/CharScriptImplement.h"
#include "GObjects/GCharGrappling.h"
#include "IAudioManager.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../Slayer/Tools/HavokTools/HavokSystem.h"
#include "../../Slayer/Engine/eGraphics/Components/rndWeatherMgr.h"
#include "TGameFacialAnimation.h"
#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"
#include "SrcCore/GHavokPhysics/HavokPhysicsManager.h"
TGame* gGame; // GLOBAL: SHH 0x11a90b24
#include "GameNetDebug.h"
#include "GameUI.h"
#include "NetworkManager.h"
#include "VariableSystem.h"
#include "../../Slayer/Engine/eGraphics/Components/rndComponent.h"
#include "../../Slayer/Standard/StdMathPerlinNoise.h"
extern "C" void Inst_Term();
#include "AIMgr.h"
#include "GObjects/Footsteps.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
bool (*TGame::EngineAbort)(const char*); // GLOBAL: SHH 0x11a90b30
#include "../../Slayer/Engine/eGraphics/particles/FXGroupInstance.h"
#include "InstanceManagerLog.h"
#include "GObjects/IFXHandleManager.h"
#include "GObjects/IInteractiveMesh.h"
#include "../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "AIDatabase.h"
#include "StdFileSystem.h"
extern "C" void Inst_Init();
static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}
#include "../../Slayer/Engine/eShellManager/gamemodules.h"
#include "../../Slayer/Tools/HavokTools/HavokSerialization.h"
#include "CharEventManager.h"
#include "TWeaponManager.h"
#include "StdMem_util.h"
#include "IPoint.h"
#include "IAnimatedMesh.h"
#include "ILetterBox.h"
#include "ICinematicsManager.h"
#include "SrcCore/GHavokPhysics/HavokDebugger.h"
#include "StdFileDiscAccess.h"
#include "StdGlobalShell.h"
















































































































































static inline void SetScreenCaptureName(TString& dst) // FUNCTION: SHH 0x101ca050 static SetScreenCaptureName
{
	TString baseName("Cap_%s_", IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr());

	for (int i = 1; ; i++)
	{
		dst.Set("%s%03d.tga", baseName, i);
		if (!StdFile::Exists(dst.GetBufPtr(), false))
			return;
	}


}

static inline void SetScreenCaptureNameHighRez(TString& dst) // FUNCTION: SHH 0x101ca110 static SetScreenCaptureNameHighRez
{
	TString baseName("Cap_%s_highrez_", IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr());

	for (int i = 1; ; i++)
	{
		dst.Set("%s%03d.tga", baseName, i);
		if (!StdFile::Exists(dst.GetBufPtr(), false))
			return;
	}


}





































// L_PositionOrientation
bool L_PositionOrientation(float* pPosition, float* pOrientation, int id) // FUNCTION: SHH 0x101bd8b0
{
	IObject* pObject = TGO::GetObject(id, false);
	if (!pObject)
		return false;
	if (!pPosition)
		return false;
	if (!pOrientation)
		return false;

	TMatrix4 mtx = pObject->Mtx_GetWorld();
	pPosition[0] = mtx.rl.x;
	pPosition[1] = mtx.rl.y;
	pPosition[2] = mtx.rl.z;
	pOrientation[0] = mtx.rz.x;
	pOrientation[1] = mtx.rz.y;
	pOrientation[2] = mtx.rz.z;

	return true;
}

// L_PositionOrientationUp
bool L_PositionOrientationUp(float* pPosition, float* pOrientation, float* pUp, int id) // FUNCTION: SHH 0x101bd960
{
	IObject* pObject = TGO::GetObject(id, false);
	if (!pObject)
		return false;
	if (!pPosition)
		return false;
	if (!pOrientation)
		return false;
	if (!pUp)
		return false;

	TMatrix4 mtx = pObject->Mtx_GetWorld();
	pPosition[0] = mtx.rl.x;
	pPosition[1] = mtx.rl.y;
	pPosition[2] = mtx.rl.z;
	pOrientation[0] = mtx.rz.x;
	pOrientation[1] = mtx.rz.y;
	pOrientation[2] = mtx.rz.z;
	pUp[0] = mtx.ry.x;
	pUp[1] = mtx.ry.y;
	pUp[2] = mtx.ry.z;

	return true;
}


// L_HoldingControl
bool L_HoldingControl() // FUNCTION: SHH 0x101bda50
{
	return !IStandard->base.pIF->pStaticParams->noControl && (IEngine()->Input()->DebugKeyState(DIK_LCONTROL) || IEngine()->Input()->DebugKeyState(DIK_RCONTROL));
}
bool L_HoldingShift() // FUNCTION: SHH 0x101bdb60
{
	return !IStandard->base.pIF->pStaticParams->noControl && (IEngine()->Input()->DebugKeyState(DIK_LSHIFT) || IEngine()->Input()->DebugKeyState(DIK_RSHIFT));
}
// L_HoldingAlt
bool L_HoldingAlt() // FUNCTION: SHH 0x101bdc60
{
	return !IStandard->base.pIF->pStaticParams->noControl && (IEngine()->Input()->DebugKeyState(DIK_LMENU) || IEngine()->Input()->DebugKeyState(DIK_RMENU));
}

// L_KeyboardDebugMode
bool L_KeyboardDebugMode() // FUNCTION: SHH 0x101bdd70
{
	if (IStandard->base.pIF->pDynamicParams->noCheat)
		return false;

	return IEngine()->Input()->DebugKeyState(DIK_TAB) && !L_HoldingAlt();
}
// L_GamepadDebugMode
bool L_GamepadDebugMode() // FUNCTION: SHH 0x101bde20
{
	return TControllerCheatDisplay::Instance()->IsPhysicsCheatActive();






















}


// L_QueryInputDebugMode
bool L_QueryInputDebugMode(ICharacter* pCharacter) // FUNCTION: SHH 0x101bde40
{
	if (IStandard->base.pIF->pDynamicParams->noCheat)
		return false;

	if (pCharacter != TGO::GetPlayer())
		return false;

	return L_KeyboardDebugMode() || L_GamepadDebugMode();
}












template<class T, int ResourceType>
void* ResourceSerialize_MeshProperties(TArchive& archive, int archiveLength, const TFileName& filename, void* pAppData)
{
	T* pInfo = new T();
	if (!TXMLDataLoader::XML_DeserializeFromResource(T::GetRootName(), *pInfo, archive, archiveLength, filename, ResourceType, true))
	{
		Warning(WARNING_Programming, TString("Failed to deserialize mesh info '%s'", filename.GetFilePath()));
		delete pInfo;
		return NULL;
	}
	return pInfo;
}


template<class T>
void ResourceFree_MeshProperties(void* data)
{
	delete (T*)data;
}

// TGame::QueryTimeScale
float TGame::QueryTimeScale() // FUNCTION: SHH 0x101bdea0
{
	if (gGame->GetGameState() == TGAMESTATE_INVENTORY)
	{
		return 0.0f;
	}
	return IStandard->base.pIF->pDynamicParams->timeScale;
}
void TGame::TimeScaleChange(void* value) // FUNCTION: SHH 0x101bdee0 // Verify the change flag in the time manager.
{
	float timeScale = *static_cast<float*>(value); // NOTE: The original reads and discards the callback value (R36).
	gGame->m_pManagerTime->isTimeModified = true;
}
void TGame::LightChange(void* value) // FUNCTION: SHH 0x101bdf10
{
	TGO::RecomputeSceneAmbient();
}


TGame::TGame() // FUNCTION: SHH 0x101bdf20
	: m_bFirstLoad(true)
	, m_bFrozen(false)
	, m_bSoundFrozen(false)
	, m_bDialogFrozen(false)
	, m_bMusicFrozen(false)
	, m_frameCapture_frame(0)
	, m_sceneVersion(0)
	, m_fullFrameElapsed(false)
	, m_bNoPlayer(false)
	, m_bPendingMapReset(false)
	, m_bPendingMapChange(false)
	, pTool_CharMaterial(NULL)
	, pTool_PropMaterial(NULL)
	, m_elapsed(0.0f)
	, m_soundScale(1.0f)
	, m_SFXScale(1.0f)
	, m_musicScale(1.0f)
	, m_VoiceScale(1.0f)
	, m_prevSoundScale(1.0f)
	, m_prevSFXScale(1.0f)
	, m_prevMusicScale(1.0f)
	, m_prevVoiceScale(1.0f)
	, m_relaunch(false)
	, m_bInRenderSync(false)
	, m_levelLoadSound(0)
	, m_disabledNextmap(false)
	, m_eGameState(TGAMESTATE_GAME)
	, m_bInterceptedState(false)
	, m_listenerZone(-2)
	, m_renderOptionsDirty(NULL)
	, m_consoleFrozen(false)
{



	ASSERTMSG(!gGame, "Loading second instance of game which is not allowed.");
	gGame = this;
	MemSet(m_szPendingMapChange, 0, sizeof(m_szPendingMapChange));
	IStandard->base.pIF->pRes->BeginGlobalPreCachePhase();
	g_isThisProgramExemptFromPrecaching = false;

	m_pSelectedPlayer = NULL;
	m_selectedIndex = 0;
	m_targetLOD = 1.0f;
	m_notifiedHeadphonesEnabled = false;

	TManager_Base* pManager = TManager_Base::Game_GetManager();
	if (pManager)
	{
		pManager->m_pGameStatus = &m_status;
		m_dManager.Add(pManager);
	}

	fpslimit_start = 0;
	m_mapElapsed = 0.0f;
	m_pManagerObject = new TManager_Object(&m_status);
	m_pManagerTime = new TManager_Time(&m_status);

	_hackInterface = IEngine();
	TGCoreInterface::GetGCoreInterface()->Init();

	{
		char version[512];
		sprintf(version, "[RELEASE] v%d.%d %s %s",
			IStandard->base.pIF->pStaticParams->version_major,
			IStandard->base.pIF->pStaticParams->version_minor,
			IStandard->base.pIF->pStaticParams->pVersion_SubString ? IStandard->base.pIF->pStaticParams->pVersion_SubString : "",
			IStandard->base.pIF->pStaticParams->pVersion_Name ? IStandard->base.pIF->pStaticParams->pVersion_Name : "(Unknown)");
		Log(version);
		TGameLoadLog::Message(version, false, true);
		TGameLoadLog::Message("Initializing Engine...", false, true);
	}	m_initMesh = IStandard->base.pIF->pStaticParams->playerMesh;
	m_initScript = IStandard->base.pIF->pStaticParams->strPlayerName;

	TResourceManager::RegisterAssetType(RESOURCETYPE_LOCALTEXTTABLE, false, localization::ResourceSerializeTextTable, NULL, localization::ResourceFreeTextTable, NULL, NULL, NULL);
	TResourceManager::RegisterAssetType(RESOURCETYPE_XMLDATA, false, TXMLDataLoader::ResourceSerialize, NULL, TXMLDataLoader::ResourceFree, NULL, NULL, NULL);
	TResourceManager::RegisterAssetType(RESOURCETYPE_GAT, false, ResourceSerialize_MeshProperties<TMeshAttachmentInfo, RESOURCETYPE_GAT>, NULL, ResourceFree_MeshProperties<TMeshAttachmentInfo>, NULL, NULL, NULL);
	TResourceManager::RegisterAssetType(RESOURCETYPE_CAP, false, ResourceSerialize_MeshProperties<TMeshCapsuleInfo, RESOURCETYPE_CAP>, NULL, ResourceFree_MeshProperties<TMeshCapsuleInfo>, NULL, NULL, NULL);
	TResourceManager::RegisterAssetType(RESOURCETYPE_BINARY_GAT, false, ResourceSerialize_MeshProperties<TMeshAttachmentInfo, RESOURCETYPE_BINARY_GAT>, NULL, ResourceFree_MeshProperties<TMeshAttachmentInfo>, NULL, NULL, NULL);
	TResourceManager::RegisterAssetType(RESOURCETYPE_BINARY_CAP, false, ResourceSerialize_MeshProperties<TMeshCapsuleInfo, RESOURCETYPE_BINARY_CAP>, NULL, ResourceFree_MeshProperties<TMeshCapsuleInfo>, NULL, NULL, NULL);
	TResourceManager::RegisterAssetType(RESOURCETYPE_FOOTSTEP_RULES, false, TFootstepManager::ResourceSerialize, NULL, TFootstepManager::ResourceFree, NULL, NULL, NULL);
	TResourceManager::RegisterAssetType(RESOURCETYPE_BINARY_FOOTSTEP_RULES, false, TFootstepManager::ResourceBinarySerialize, NULL, TFootstepManager::ResourceFree, NULL, NULL, NULL);
	TResourceManager::RegisterAssetType(RESOURCETYPE_NAVMESH_DATA, false, TNavMesh::Resource_Load, NULL, TNavMesh::Resource_Unload, NULL, NULL, NULL);

	TRndDeviceManager::AddEndFrameCallback(RenderSynchronize);
}










































































TGame::~TGame() // FUNCTION: SHH 0x101be770
{
	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->PreShutdown();

	_UI::ILoadingScreenManager::LoadingScreen_Shutdown();
	TRndDeviceManager::RemoveEndFrameCallback(RenderSynchronize);

	if (m_pManagerObject)
		m_pManagerObject->m_shuttingDown = true;

	TGameNetDebugServer::GetInstance()->Shutdown();
	ShutdownSound();
	TRndComponentManager::ShutDown();

	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Shutdown();

	TGameLoadLog::Clear();
	Map_Clear();

	delete m_pDialogueEngine;
	m_pDialogueEngine = NULL;

	delete m_pNetworkManager;
	m_pNetworkManager = NULL;

	ClearAndDelete(m_dManager);
	m_pManagerObject = NULL;
	m_pManagerTime = NULL;

	Inst_Term();
	IStandard->base.pIF->lpConsole->ScriptShutdown();
	TVariableSystem::GetInstance()->Destroy();

	delete m_pUI;
	delete m_pManager_Map;

	TGCoreInterface::GetGCoreInterface()->DeInit();
	TGO::Term();
	TAIMgr::TerminateAI();
	TPerlinNoise::ForceCleanup();

	delete m_renderOptionsDirty;
	gGame = NULL;

	IStandard->base.pIF->lpConsole->Shutdown();
	physics::system::UnInit();
}




























// TGame::RenderSynchronize
void TGame::RenderSynchronize() // FUNCTION: SHH 0x101bebf0
{
	if (gGame->m_bInRenderSync)
	{
		return;
	}
	gGame->m_bInRenderSync = true;
	gGame->m_bInRenderSync = false;

}
// TGame::SetGameState
void TGame::SetGameState(TGAMESTATE newState) // FUNCTION: SHH 0x101bec20
{
	m_eGameState = newState;
}

void TGameManager::LogTimer() // FUNCTION: SHH 0x101bec40
{
	if (IStandard->base.pIF->pStaticParams->logLoad)
	{
		TTimerManager::LogTimer(TIMERCAT_INIT, NULL);

		Log(TString("==================================================================="));
		Log(TString("Synchronous CPU blocking serialization time : %8.3f", *IStandard->base.m_timeDiskSerialize));
		Log(TString("==================================================================="));
		TScriptDef::LogInitTimers();
	}

}

void TGame::LoadSpecialFX(bool reload) // FUNCTION: SHH 0x101bee20
{
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->BeginSerialization();




	TFileName fileName;
	TString strGlobal("Global_sfx");
	IEngine()->Res()->QueryPath(strGlobal.GetBufPtr(), RESOURCETYPE_XML, fileName);



	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SerializeDataFromXML(fileName.GetFullFilePath(), reload);


	if (ILevelProperties::GetGlobalInstance()->m_xmlSpecialFXFile.Length())
	{

		static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SerializeDataFromXML(ILevelProperties::GetGlobalInstance()->m_xmlSpecialFXFile.GetBufPtr(), reload);
	}
	else
	{
		TString strLevel("%s_sfx", IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr());
		IEngine()->Res()->QueryPath(strLevel.GetBufPtr(), RESOURCETYPE_XML, fileName);
		static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SerializeDataFromXML(fileName.GetFullFilePath(), reload);
	}
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->EndSerialization();
	if (reload)
		static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->ReInitEffects();
}



// TSpecialFXXMLPreCacher::TWeatherTextures::XML_GetInstName
const char* TSpecialFXXMLPreCacher::TWeatherTextures::XML_GetInstName() const // FUNCTION: SHH 0x101eaa10
{
	return XML_GetName();
}
inline void TSpecialFXXMLPreCacher::TWeatherTextures::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x101eaa30
{
	TIDString SnowTexture;
	TIDString RainTexture;
	TIDString RainSheetTexture;
	TIDString SplashTexture;
	TIDString FogTexture;

	f.XML_Attr("SnowTexture", SnowTexture);
	f.XML_Attr("RainTexture", RainTexture);
	f.XML_Attr("RainSheetTexture", RainSheetTexture);
	f.XML_Attr("SplashTexture", SplashTexture);
	f.XML_Attr("FogTexture", FogTexture);

	IStandard->base.pIF->pRes->PreCache(SnowTexture, RESOURCETYPE_TEXTURE, 0);
	IStandard->base.pIF->pRes->PreCache(RainTexture, RESOURCETYPE_TEXTURE, 0);
	IStandard->base.pIF->pRes->PreCache(RainSheetTexture, RESOURCETYPE_TEXTURE, 0);
	IStandard->base.pIF->pRes->PreCache(SplashTexture, RESOURCETYPE_TEXTURE, 0);
	IStandard->base.pIF->pRes->PreCache(FogTexture, RESOURCETYPE_TEXTURE, 0);
}



inline TSpecialFXXMLPreCacher::TWeatherTextures* TSpecialFXXMLPreCacher::TController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x101ea950
{
	if (StrICmp(name, TWeatherTextures::XML_GetName()) == 0)
	{
		TWeatherTextures temp;
		temp.XML_Serialize(f);
	}
	else
	{
		TArray<TWeatherTextures*> tempArray;
		f.XML_ElementInstanceList(TController(), tempArray, INT_MAX);
	}
	return 0;
}


inline void TSpecialFXXMLPreCacher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x101ea390
{
	TArray<TWeatherTextures*> tempArray;
	f.XML_ElementInstanceList(TController(), tempArray, INT_MAX);
}



void TGame::PreCacheSpecialFX() // FUNCTION: SHH 0x101befe0
{
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->BeginPreCache();




	TFileName path;
	TString xmlFileName("Global_sfx");

	if (IEngine()->Res()->QueryPath(xmlFileName.GetBufPtr(), RESOURCETYPE_XML, path))
	{
		IStandard->base.pIF->Res()->PreCache(static_cast<const TFileName&>(path.GetFullFilePath()), RESOURCETYPE_XML, 0);
		static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->PreCacheDataFromXML(path.GetFullFilePath());
		TSpecialFXXMLPreCacher preCacher;
		TXMLDataLoader::XML_Deserialize("SpecialFX", preCacher, path, false);
	}




	if (!ILevelProperties::GetGlobalInstance()->m_xmlSpecialFXFile.IsEmpty())
		xmlFileName = ILevelProperties::GetGlobalInstance()->m_xmlSpecialFXFile;
	else
		xmlFileName = TString("%s_sfx", IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr());

	xmlFileName.Path_StripPath();
	xmlFileName.Path_StripExt();

	if (IEngine()->Res()->QueryPath(xmlFileName.GetBufPtr(), RESOURCETYPE_XML, path))
	{
		IStandard->base.pIF->Res()->PreCache(static_cast<const TFileName&>(path.GetFullFilePath()), RESOURCETYPE_XML, 0);
		static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->PreCacheDataFromXML(path.GetFullFilePath());
		TSpecialFXXMLPreCacher preCacher;
		TXMLDataLoader::XML_Deserialize("SpecialFX", preCacher, path, false);
	}

	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->EndPreCache();
}

bool TGame::IncludePreCacheStep() // FUNCTION: SHH 0x101bf2d0
{

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->bDisablePrecache)
		return false;










	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
		return false;
	return true;
}






// TGame::PreCacheGlobalSound
void TGame::PreCacheGlobalSound() // FUNCTION: SHH 0x101bf330
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "PreCache_Global_Sound");
	ASSERT(IStandard->base.pIF);


	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->soundEnabled)
	{
		TSoundAPI::GetSingleton()->PreCacheConfiguration(TGameInfoManager::GetSingleton()->Audio.GlobalConfigSAC);
	}




	TTimerManager::PushTimer(__FILE__, __LINE__, "LoadGlobalHierarchy");
	TSoundAPI::GetSingleton()->LoadGlobalHierarchy(TGameInfoManager::GetSingleton()->Audio.GlobalHierarchyXML);
	TTimerManager::PopTimer(__FILE__, __LINE__);


	TTimerManager::PopTimer(__FILE__, __LINE__);
}

void TGame::PreCacheLevelSound() // FUNCTION: SHH 0x101bf410
{

	TTimerManager::PushTimer(__FILE__, __LINE__, "PreCache_Level_Sound");
	ASSERT(IStandard->base.pIF);
	ASSERT(IStandard->base.pIF->pStaticParams);
	if (IStandard->base.pIF->pStaticParams->soundEnabled)
	{
		if (!IStandard->base.pIF->pStaticParams->strLevelAudioConfig.IsEmpty())
			TSoundAPI::GetSingleton()->PreCacheConfiguration(IStandard->base.pIF->pStaticParams->strLevelAudioConfig);
		else
		{
			TString& levelConfig = ILevelProperties::GetGlobalInstance()->m_soundLevelConfigFile;
			if (!levelConfig.IsEmpty())
				TSoundAPI::GetSingleton()->PreCacheConfiguration(levelConfig);
			else
			{
				TString strMap;
				if (m_pManager_Map && m_pManager_Map->Query_Name(strMap))
					TSoundAPI::GetSingleton()->PreCacheConfiguration(strMap);
			}
		}
	}








	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// TGame::ShutdownSound
void TGame::ShutdownSound() // FUNCTION: SHH 0x101bf610
{
	TSoundAPI::GetSingleton()->ShutdownEngine();
	ASSERT(IStandard->base.pIF);
	ASSERT(IStandard->base.pIF->pRes);
	for (unsigned int i = 0; i < mWaveBankData.Length(); i++)
		IStandard->base.pIF->pRes->Unlock(mWaveBankData[i], false, false);
	for (unsigned int j = 0; j < mSoundBankData.Length(); j++)
		IStandard->base.pIF->pRes->Unlock(mSoundBankData[j], false, false);
	IStandard->base.pIF->pRes->Unlock(mpGlobalSoundSettingsData);

	mWaveBankData.Clear();
	mSoundBankData.Clear();
	mpGlobalSoundSettingsData = 0;
}



bool TGame::AddSingletonsToInstanceContainer(TScriptDef* pScriptDef, int depth, void* pAppData) // FUNCTION: SHH 0x101bf790
{
	if (pScriptDef->m_pInstanceDefault && (pScriptDef->m_pInstanceDefault->managerFlags & MANAGERFLAG_SINGLETON))
	{
		IObject* pSingleton = rtti_cast<IObject>(pScriptDef->m_pInstanceDefault);
		if (pSingleton && !gGame->m_dSingleton.Contains(pSingleton))
		{

			gGame->m_dSingleton.Add(pSingleton);
		}
	}

	return true;
}




void TGame::TestLoadAllStreamGroups() // FUNCTION: SHH 0x101bf810
{




	if (!IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->enableStreaming || IStandard->base.pIF->pStaticParams->emulateStreaming == true)
		return;



	Log("--- Test loading stream groups ---");
	TRndScene::DisableAllActiveLists();
	int numStreamGroups = IStandard->base.pIF->pStreamMgr->GetNumStreamGroups();

	while (numStreamGroups--)
	{

		Log(*TString(" %s", IStandard->base.pIF->pStreamMgr->GetStreamGroupNameFromIndex(numStreamGroups)));

		IStandard->base.pIF->pStreamMgr->LoadStreamGroup(numStreamGroups);

		float elapsedTime = 0.04f;
		unsigned int flags = 0;
		while (!IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(numStreamGroups))
		{
			IStandard->base.pIF->pStreamMgr->Update(elapsedTime, flags);
			PumpRendererForSynch(1);
		}
		IStandard->base.pIF->pStreamMgr->UnloadStreamGroup(numStreamGroups);
		while (!IStandard->base.pIF->pStreamMgr->IsStreamGroupUnloaded(numStreamGroups))
		{
			IStandard->base.pIF->pStreamMgr->Update(elapsedTime, flags);
			PumpRendererForSynch(1);
		}
	}
	TRndScene::RestoreAllActiveLists();
	Log("---- Test complete ---");
}

// TGame::StartInitialStreamGroupLoading
void TGame::StartInitialStreamGroupLoading() // FUNCTION: SHH 0x101bfa90
{

	if (!IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->enableStreaming)
		return;



	IStandard->base.pIF->pStreamMgr->BeginInitialLoadPhase();

	int numStreamGroups = IStandard->base.pIF->pStreamMgr->GetNumStreamGroups();
	int numInitialGroups = 0;

	while (numStreamGroups--)
	{
		if (IStandard->base.pIF->pStreamMgr->GroupIsInitiallyLoaded(numStreamGroups))
		{

			numInitialGroups++;

			Log(*TString("Stream group \"%s\" is flagged to load before level start.", IStandard->base.pIF->pStreamMgr->GetStreamGroupNameFromIndex(numStreamGroups)));


			printf("Initially-loading group %d\n", numStreamGroups);
			IStandard->base.pIF->pStreamMgr->LoadStreamGroup(numStreamGroups);

			float elapsedTime = 0.04f;
			unsigned int flags = 0;

			while (!IStandard->base.pIF->pStreamMgr->IsStreamGroupReadyForActivation(numStreamGroups))
			{
				IStandard->base.pIF->pStreamMgr->Update(elapsedTime, flags);
			}


			Log(*TString("Stream group \"%s\" has been loaded.  Activation pending.", IStandard->base.pIF->pStreamMgr->GetStreamGroupNameFromIndex(numStreamGroups)));
		}
	}

}


// TGame::EndInitialStreamGroupLoading
void TGame::EndInitialStreamGroupLoading() // FUNCTION: SHH 0x101bfce0
{

	ASSERTMSG(_UI::ILoadingScreenManager::LoadingScreen_IsGameLoading() == FALSE, "Loading thread is still active but we're about to activate stream groups!");


	IStandard->base.pIF->pStreamMgr->SetAllowGroupActivation(true);


	WaitForInitialStreamGroups();


	IStandard->base.pIF->pStreamMgr->EndInitialLoadPhase();


	IStandard->base.pIF->pStreamMgr->Start();
}
void TGame::WaitForInitialStreamGroups() // FUNCTION: SHH 0x101bfdd0
{
	int numStreamGroups = IStandard->base.pIF->pStreamMgr->GetNumStreamGroups();
	float elapsedTime = 0.04f;
	unsigned int flags = 0;
	while (numStreamGroups--)
	{
		if (IStandard->base.pIF->pStreamMgr->GroupIsInitiallyLoaded(numStreamGroups))
		{
			while (!IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(numStreamGroups))
			{
				IStandard->base.pIF->pStreamMgr->Update(elapsedTime, flags);
			}
		}
	}
}




void TGame::CreateLevelHeap() // FUNCTION: SHH 0x101bfe70 // Verify heap activation and container notification.
{
	Mem_ActivateLevelHeap();
	TStdContainerManager::GetInstance()->OnHeapSwitch();
}



























































































// TGame::ResetLevelHeap
void TGame::ResetLevelHeap() // FUNCTION: SHH 0x101bfe90
{
	IStandard->base.pLog("Resetting level heap.");

	IStandard->base.pLog("RESET: Resetting persistent containers");
	TStdContainerManager::GetInstance()->OnHeapReset();

	IStandard->base.pLog("RESET: Reporting leaks");
	Mem_ReportAndClearLevelHeapAllocations();






	g_MemHeapTracker.ResetLevelHeap();



	OutputMemoryStats(true, true, false);

	IStandard->base.pLog("RESET: Notifying persistent containers");
	TStdContainerManager::GetInstance()->OnHeapResetComplete();
}

void TGame::OutputMemoryStats(bool bOutputStats, bool bGenFragReport, bool bMapLoaded) // FUNCTION: SHH 0x101bff20
{


	if (bOutputStats)
	{
		physics::TPhysicsMemoryStats havokStats;
		physics::GetFixedMemoryStats(havokStats, false);
		TGameLoadLog::Message(TString("Havok Memory: %.2f MB Free, %.2f MB Used, %.2f MB Largest Block", havokStats.nFreeBytes / (1024.0 * 1024.0), havokStats.nUsedBytes / (1024.0 * 1024.0), havokStats.nLargestBlockBytes / (1024.0 * 1024.0)).GetBufPtr(), false, true, TRGB(0.0f, 1.0f, 0.0f));
	}
}






















































// TGame::NotifyRenderFrameComplete
void TGame::NotifyRenderFrameComplete() // FUNCTION: SHH 0x101c00d0
{

}

void TGame::Map_QueueReset() // FUNCTION: SHH 0x101c00e0
{
	TString mapName;
	TGO::Map_QueryName(mapName);
	TGO::Map_Set(TParamsMapSet(*mapName, -1));
}



























































// TGame::Map_QueueChange
void TGame::Map_QueueChange(const char* szName) // FUNCTION: SHH 0x101c0170
{
	ASSERT(StrLen( szName ) < sizeof( m_szPendingMapChange ));
	StrCpy(m_szPendingMapChange, szName);
	m_bPendingMapChange = true;


	if (m_bFirstLoad || _UI::ILoadingScreenManager::LoadingScreen_IsGameLoading())
	{
		TString outputMsg;
		DoMapLoad(gGame->m_szPendingMapChange, &outputMsg, true);
		m_bPendingMapChange = false;
	}
}

bool TGame::ReloadMap(TString& outputMessage, bool log) // FUNCTION: SHH 0x101c0250
{



	if (!IStandard->base.pIF->pStaticParams->sessionName.IsEmpty() && !IStandard->base.pIF->pStaticParams->nextmap && gGame->m_status.mapCompleted)
		for (int i = 0; i < m_dManager.Length(); i++)
			m_dManager[i]->Map_Completed();

	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_Ended();

	TString mapName;
	m_pManager_Map->Query_Name(mapName);
	DoMapLoad(mapName.GetBufPtr(), &outputMessage, log);

	return false;
}

void TGame::DoMapUnload(const TString& newMapName) // FUNCTION: SHH 0x101c03e0
{
	IStandard->base.pIF->pRes->SetGameReinitializing(true);

	float fDummy;
	unsigned int nDummy;





	bool bWasEnabled = TGameLoadLog::m_enabled;
	TGameLoadLog::Clear();
	TGameLoadLog::SetEnabled(true);
	TGameLoadLog::Render();
	TGameLoadLog::SetEnabled(bWasEnabled);

	TGameLoadLog::Message("Unloading map...", false, true, TRGB(1.0f, 0.2f, 0.2f));

	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_PreUnload();
	TStdContainerManager::GetInstance()->Test();


	IStandard->base.pIF->lpConsole->OnMapUnload();
	IStandard->base.pIF->lpConsole->SetActive(false, false);
	if (m_consoleFrozen)
	{
		m_consoleFrozen = false;
		TGO::FreezeGame(false, false, false, false);

		if (m_wasCameraLocked &&
			TGO::Interface_MasterCamera())
			TGO::Interface_MasterCamera()->SetCameraLocked(true);
	}



	TString currentMapName;
	m_pManager_Map->Query_Name(currentMapName);
	TFileName currentMapFileName, newMapFileName;
	TManager_Base::ConvertMapName(currentMapName.GetBufPtr(), currentMapFileName);
	TManager_Base::ConvertMapName(newMapName.GetBufPtr(), newMapFileName);
	bool bMapChanged = StrICmp(newMapName.GetBufPtr(), currentMapName.GetBufPtr()) != 0; // never read: the original keeps this dead store (X360 PDB local)



	TGameLoadLog::Message("\t\tStreaming shutting down...", true, true);
	IStandard->base.pIF->pStreamMgr->BeginShutDown();
	while (!IStandard->base.pIF->pStreamMgr->IsShutdownComplete())
	{

		float elapse = 0.0f;
		unsigned int flags = 0;
		GAMEMODULES::GameUpdateStreaming(elapse, flags);

		PumpRendererForSynch(1);
	}

	TStdContainerManager::GetInstance()->Test();

	TInteractiveMeshManager::GetSingleton()->Cleanup();

	unsigned int flags = 0;
	if (m_bFirstLoad)
		flags |= IObject::MAPFLAG_FIRSTMAP;
	TArray<IObject*>& dAllObjects = m_pManagerObject->QueryObjects();
	for (unsigned int iObject = 0; iObject < dAllObjects.Length(); iObject++)
	{
		IObject* pObject = dAllObjects[iObject];
		if (pObject && !Mem_DataIsInGlobalHeap(pObject))

			pObject->Singleton_OnMapEvent(newMapName.GetBufPtr(), IObject::MAPEVENT_Unload, flags);

	}



	for (unsigned int iSingleton = 0, nSingleton = m_dSingleton.Length(); iSingleton < nSingleton; iSingleton++)

		m_dSingleton[iSingleton]->Singleton_OnMapEvent(newMapName.GetBufPtr(), IObject::MAPEVENT_Unload, flags);


	TStdContainerManager::GetInstance()->Test();



	TGameNetDebugServer::GetInstance()->KillAllClients();




	TArray<IObject*> dPersistentObjects;


	if (ICameraControlManager::GetCameraControlManager())
	{
		ICameraControlManager::GetCameraControlManager()->Reset(0.0f);
		dPersistentObjects.Add(ICameraControlManager::GetCameraControlManager());
		gGame->m_pManagerObject->ResetSingleton(ICameraControlManager::GetCameraControlManager());
	}


	TStandardPersistent::Get(false)->Singleton_OnMapEvent(newMapName.GetBufPtr(), IObject::MAPEVENT_Unload, flags);



	TStandardPersistent::Get(false)->GetPersistedEntities(dPersistentObjects);


	TStdContainerManager::GetInstance()->Test();



	TGameLoadLog::Message("\t\tDeleting old objects...", true, true);
	for (int i = 0; i < dAllObjects.Length(); i++)
	{


		if (!Mem_DataIsInGlobalHeap(dAllObjects[i]) && !dPersistentObjects.Contains(dAllObjects[i]))

			physics::ReleasePhysics(dAllObjects[i]);
	}

	TStdContainerManager::GetInstance()->Test();


	TAIMgr::WorldPreStart();


	m_pManagerObject->ClearDeletableInstances();


	m_pManagerObject->Delete_All(dPersistentObjects);
	m_pManagerObject->m_allinitCalled = false;

	TStdContainerManager::GetInstance()->Test();


	TWeaponManager::GetInstance()->CleanupSingleton();











	m_pSelectedPlayer = NULL;
	m_dIDDeleted.Clear();
	physics::import::Cleanup();
	physics::TPhysicsManager::Instance()->OnMapUnload();
	physics::TPhysicsManager::Instance()->DumpObjectsToLog();

	TStdContainerManager::GetInstance()->Test();

	m_pDialogueEngine->Reset();
	g_pRndWeatherMgr->ShutDown();






	TStandardPersistent::Get(false)->ReAddToLevel(dPersistentObjects);




	m_dIDDeleted.Clear();


	TString renderableSceneName(newMapFileName.GetFile(REMOVE_EXT));
	ILevelProperties* pLP = ILevelProperties::GetGlobalInstance();
	if (pLP)
	{
		if (pLP->m_strMYSFile.Length())
		{
			renderableSceneName = pLP->m_strMYSFile;
			renderableSceneName.Path_GetName();
		}
	}

	TStdContainerManager::GetInstance()->Test();




	{
		TGameLoadLog::Message("\t\tFreeing Render World...", true, true);
		TResource<TRndWorld>& prevWorld = TRndWorld::GetWorld();
		while (prevWorld.GetResourceBase())
			IStandard->base.pIF->Res()->Unlock(prevWorld.m_pResBase, false, false);



		TGameLoadLog::Message("\t\tFreeing Navmesh....", true, true);
		TFileName navMeshFile(renderableSceneName);
		navMeshFile.SetExt("nvm");
		if (IStandard->base.pIF->pRes->QueryResourceExists(navMeshFile, RESOURCETYPE_NAVMESH_DATA))
		{
			TResource_Base* pResNavMesh = IStandard->base.pIF->pRes->GetResource(navMeshFile, RESOURCETYPE_NAVMESH_DATA);
			if (pResNavMesh)
			{
				while (pResNavMesh->m_lockCount)
					IStandard->base.pIF->pRes->Unlock(pResNavMesh, false, false);
			}
		}
	}

	TGameLoadLog::Message("\t\tUnloading SES...", true, true);




	if (IStandard->base.pIF->Res()->QueryResourceExists(currentMapName, RESOURCETYPE_SLAYEDSCENE))
	{
		TResource_Base* pResSES = IStandard->base.pIF->Res()->GetResource(currentMapName, RESOURCETYPE_SLAYEDSCENE);
		if (pResSES)

			IStandard->base.pIF->Res()->Unlock(pResSES, true, false);
	}




	scripting::OnMapUnload();

	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->Reset();

	TScriptBindInstanceCounter* pCounter = TScriptBindSystem::GetSingleton()->GetInstanceCounter();
	if (pCounter)
		pCounter->ClearAll();



	for (unsigned int iSingleton = 0, nSingleton = m_dSingleton.Length(); iSingleton < nSingleton; iSingleton++)

		m_dSingleton[iSingleton]->Singleton_OnMapEvent(newMapName.GetBufPtr(), IObject::MAPEVENT_UnloadComplete, flags);


	TStdContainerManager::GetInstance()->Test();



	IStandard->base.pIF->Res()->OnMapUnload(currentMapName, newMapName);

	TCharEventTreeSerializer::OnMapUnload();
	TCharEventManager::OnMapUnload();

	TCine_Event::OnMapUnload();

	m_pDialogueEngine->OnMapUnload();
	TAIMgr::OnMapUnload();

	IAudioManager::GetSingleton()->OnMapUnload();









	if (ILevelProperties::GetGlobalInstance())
	{
		delete ILevelProperties::GetGlobalInstance();
		ILevelProperties::SetGlobalInstance(NULL);
	}

	m_pManager_Map->m_dSectorInfo.Reset();

	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_Unloaded();

	TRndDeviceManager::OnMapUnload();




	IStandard->base.pIF->pStreamMgr->ReInit();
	fDummy = 0.0f;
	nDummy = 0;
	GAMEMODULES::GameInitStreamManager(fDummy, nDummy);

	TInstanceManager::OnMapUnload();

	if (m_pManagerTime)
		m_pManagerTime->totalElapsedGameTime = 0.0f;

	if (m_pUI)
		m_pUI->OnMapUnload();
	if (TGCoreInterface::GetGCoreInterface())
		TGCoreInterface::GetGCoreInterface()->OnMapUnload();

	TGameLoadLog::Message("\t\t... Unload complete.", false, false, TRGB(0.2f, 0.2f, 1.0f));





}

void TGame::Map_Clear() // FUNCTION: SHH 0x101c1400
{
	TScriptBindInstanceCounter* pCounter = TScriptBindSystem::GetSingleton()->GetInstanceCounter();
	if (pCounter)
		pCounter->ClearAll();




	TArray<IObject*>& dObjects = m_pManagerObject->QueryObjects();

	for (int i = 0; i < dObjects.Length(); i++)

		physics::ReleasePhysics(dObjects[i]);


	for (int i = 0; i < m_dManager.Length(); i++)

		m_dManager[i]->Map_PreUnload();


	TGO::SceneShutdown();

	m_pDialogueEngine->Reset();
	delete IEngine()->pMapSequencer;

	IEngine()->pMapSequencer = NULL;



	if (!m_pManager_Map->Query_IsValid())
		return;


	TManager_Base::RemovePersistent();




	m_pManager_Map->ManageMap_Free();


	m_dDisplayGameInfo.Clear();




	TCine_Event::ReleaseEventMap();

	IStandard->base.pIF->Res()->Unlock(TRndWorld::GetWorld().m_pResBase, false, false);
	TResource<TRndWorld> NullWorld(NULL); TRndWorld::GetWorld() = NullWorld;
	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_Unloaded();
}
// TGame::UniversalInput
void TGame::UniversalInput() // FUNCTION: SHH 0x101c1610
{
	if (!(L_HoldingControl() && L_HoldingShift()))
	{
		if (IEngine()->Input()->DebugKeyState(DIK_F1) == 1)
		{
			if (L_HoldingControl() && !L_HoldingAlt() && !L_HoldingShift())
				IStandard->base.pIF->pDynamicParams->drawPhysics = !IStandard->base.pIF->pDynamicParams->drawPhysics;

			if (!L_HoldingControl() && L_HoldingAlt() && !L_HoldingShift())
			{
				IStandard->base.pIF->pDynamicParams->conRenderOptions.bones++;
				if (IStandard->base.pIF->pDynamicParams->conRenderOptions.bones >= 3)
					IStandard->base.pIF->pDynamicParams->conRenderOptions.bones = 0;
			}

			if (!L_HoldingControl() && !L_HoldingAlt() && !L_HoldingShift())
				IStandard->base.pIF->pDynamicParams->conRenderOptions.wire = !IStandard->base.pIF->pDynamicParams->conRenderOptions.wire;
		}

		if (L_HoldingAlt())
		{
			if (IEngine()->Input()->DebugKeyState(DIK_F2) == 1)
				IStandard->base.pIF->pDynamicParams->drawCameras = !IStandard->base.pIF->pDynamicParams->drawCameras;
			if (IEngine()->Input()->DebugKeyState(DIK_F3) == 1)
				IStandard->base.pIF->pDynamicParams->debugCamera = !IStandard->base.pIF->pDynamicParams->debugCamera;
		}
	}

	if (!L_HoldingAlt() && !L_HoldingShift() && !L_HoldingControl() && IEngine()->Input()->DebugKeyState(DIK_V) == 1 && !IStandard->base.pIF->lpConsole->GetActive())
		IStandard->base.pIF->pDynamicParams->conRenderOptions.version = !IStandard->base.pIF->pDynamicParams->conRenderOptions.version;
}























void TGame::FrameUpdate_Input(float elapsed, bool isActive) // FUNCTION: SHH 0x101c19d0
{
	if (!m_pSelectedPlayer)
	{
		m_pSelectedPlayer = TGO::GetPlayer();
		m_selectedIndex = 0;
	}



	if (IEngine()->Input()->DebugKeyState(DIK_INSERT))
		SaveAllPositions();
	if (IEngine()->Input()->DebugKeyState(DIK_HOME))
		RestoreAllPositions();


	if (L_HoldingControl() && L_HoldingAlt())
	{









	}
	if (L_HoldingControl() && L_HoldingShift())
	{

		if (!L_HoldingAlt())
		{
			if (IEngine()->Input()->DebugKeyState(DIK_F1) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.standardMeshes = !IStandard->base.pIF->pDynamicParams->conRenderOptions.standardMeshes;
			if (IEngine()->Input()->DebugKeyState(DIK_F2) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.skinnedMeshes = !IStandard->base.pIF->pDynamicParams->conRenderOptions.skinnedMeshes;
			if (IEngine()->Input()->DebugKeyState(DIK_F3) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.instanceMeshes = !IStandard->base.pIF->pDynamicParams->conRenderOptions.instanceMeshes;
			if (IEngine()->Input()->DebugKeyState(DIK_F4) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.scenery = !IStandard->base.pIF->pDynamicParams->conRenderOptions.scenery;
			if (IEngine()->Input()->DebugKeyState(DIK_F5) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.lighting = !IStandard->base.pIF->pDynamicParams->conRenderOptions.lighting;
			if (IEngine()->Input()->DebugKeyState(DIK_F6) == 1)
			{
				IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity++;
				if (IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity == 3)
					IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity = 0;
			}
			if (IEngine()->Input()->DebugKeyState(DIK_F7) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.hdr = !IStandard->base.pIF->pDynamicParams->conRenderOptions.hdr;
			if (IEngine()->Input()->DebugKeyState(DIK_F8) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.colorcontrol = !IStandard->base.pIF->pDynamicParams->conRenderOptions.colorcontrol;
			if (IEngine()->Input()->DebugKeyState(DIK_F10) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.blendShapes = !IStandard->base.pIF->pDynamicParams->conRenderOptions.blendShapes;
			if (IEngine()->Input()->DebugKeyState(DIK_F11) == 1)
			{
				IStandard->base.pIF->pDynamicParams->conRenderOptions.toggleVSync++;
				if (IStandard->base.pIF->pDynamicParams->conRenderOptions.toggleVSync > 1) IStandard->base.pIF->pDynamicParams->conRenderOptions.toggleVSync = 0;
			}
		}
		else
		{
			if (IEngine()->Input()->DebugKeyState(DIK_F1) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.portals = !IStandard->base.pIF->pDynamicParams->conRenderOptions.portals;
			if (IEngine()->Input()->DebugKeyState(DIK_F2) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.lightFrustums = !IStandard->base.pIF->pDynamicParams->conRenderOptions.lightFrustums;
			if (IEngine()->Input()->DebugKeyState(DIK_F3) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.sectorBounds = !IStandard->base.pIF->pDynamicParams->conRenderOptions.sectorBounds;
			if (IEngine()->Input()->DebugKeyState(DIK_F4) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.gpuProfiler = !IStandard->base.pIF->pDynamicParams->conRenderOptions.gpuProfiler;
			if (IEngine()->Input()->DebugKeyState(DIK_F5) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.convexHulls = !IStandard->base.pIF->pDynamicParams->conRenderOptions.convexHulls;
			if (IEngine()->Input()->DebugKeyState(DIK_F6) == 1)
			{
				IStandard->base.pIF->pDynamicParams->conRenderOptions.toggleTransparenciesAndOpaques++;
				if (IStandard->base.pIF->pDynamicParams->conRenderOptions.toggleTransparenciesAndOpaques > 2) IStandard->base.pIF->pDynamicParams->conRenderOptions.toggleTransparenciesAndOpaques = 0;
			}
			if (IEngine()->Input()->DebugKeyState(DIK_F7) == 1)
			{
				IStandard->base.pIF->pDynamicParams->conRenderOptions.showDepthComplexity++;
				if (IStandard->base.pIF->pDynamicParams->conRenderOptions.showDepthComplexity > 4) IStandard->base.pIF->pDynamicParams->conRenderOptions.showDepthComplexity = 0;
			}

			if (IEngine()->Input()->DebugKeyState(DIK_F8) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.sunlightShader = !IStandard->base.pIF->pDynamicParams->conRenderOptions.sunlightShader;
			if (IEngine()->Input()->DebugKeyState(DIK_F9) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.projectorShader = !IStandard->base.pIF->pDynamicParams->conRenderOptions.projectorShader;
			if (IEngine()->Input()->DebugKeyState(DIK_F10) == 1)
				IStandard->base.pIF->pDynamicParams->conRenderOptions.perpixelShader = !IStandard->base.pIF->pDynamicParams->conRenderOptions.perpixelShader;
		}

		if (IEngine()->Input()->DebugKeyState(DIK_F) == 1)
			IStandard->base.pIF->pDynamicParams->conRenderOptions.fog = !IStandard->base.pIF->pDynamicParams->conRenderOptions.fog;
		if (IEngine()->Input()->DebugKeyState(DIK_G) == 1)
			IStandard->base.pIF->pDynamicParams->showAwakeCharacters = !IStandard->base.pIF->pDynamicParams->showAwakeCharacters;
	}

	if (L_HoldingShift() && !L_HoldingControl() && !L_HoldingAlt())
	{
		if (IEngine()->Input()->DebugKeyState(DIK_F5) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD0) == 1)
		{

			int count = 0;
			int bytesPerDebugAlloc;
			const TMemoryCategory* pCat = Mem_QueryCategory(bytesPerDebugAlloc);
			while (pCat)
			{
				count++;
				Mem_LogCategory(pCat, false);

				Log(TString(""));

				pCat = pCat->pNext;
			}

			TGO::UIMessage(TString("All %d memory categories logged to file!", count), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		}

		if (IEngine()->Input()->DebugKeyState(DIK_V) == 1)
		{
			IStandard->base.pIF->pDynamicParams->bTriggerVisibleDebugRender = !IStandard->base.pIF->pDynamicParams->bTriggerVisibleDebugRender;
		}
	}

	if (L_HoldingControl() && L_HoldingShift() && IEngine()->Input()->DebugKeyState(DIK_L) == 1)
	{
		IStandard->base.pIF->pDynamicParams->allowFixedCharLights = !IStandard->base.pIF->pDynamicParams->allowFixedCharLights;
	}

	if (L_HoldingAlt() && !L_HoldingControl())
	{
		if (IEngine()->Input()->DebugKeyState(DIK_A) == 1)
			IStandard->base.pIF->pDynamicParams->armageddon = !IStandard->base.pIF->pDynamicParams->armageddon;

		if (IEngine()->Input()->DebugKeyState(DIK_M) == 1)
		{
			KillNearestCharacterToCamera(false);
		}

		if (IEngine()->Input()->DebugKeyState(DIK_B) == 1)
		{
			if (GetPrimaryCharacter())
				GetPrimaryCharacter()->ToggleInputStreamId();
		}






		if (IEngine()->Input()->DebugKeyState(DIK_C) == 1)
			IStandard->base.pIF->pDynamicParams->conRenderOptions.collision = (IStandard->base.pIF->pDynamicParams->conRenderOptions.collision + 1) % 2;

		if (IEngine()->Input()->DebugKeyState(DIK_D) == 1)
			IStandard->base.pIF->pDynamicParams->deathMode = !IStandard->base.pIF->pDynamicParams->deathMode;

		if (IEngine()->Input()->DebugKeyState(DIK_G) == 1)
			IStandard->base.pIF->pDynamicParams->godMode = !IStandard->base.pIF->pDynamicParams->godMode;

		if (IEngine()->Input()->DebugKeyState(DIK_I) == 1)
		{
			IStandard->base.pIF->pDynamicParams->drawDriverStats = !IStandard->base.pIF->pDynamicParams->drawDriverStats;
		}


		if (IEngine()->Input()->DebugKeyState(DIK_P) == 1)
			IStandard->base.pIF->pDynamicParams->conRenderOptions.particles = !IStandard->base.pIF->pDynamicParams->conRenderOptions.particles;




		if (IEngine()->Input()->DebugKeyState(DIK_R) == 1)
			IStandard->base.pIF->pDynamicParams->drawFPS = !IStandard->base.pIF->pDynamicParams->drawFPS;

		if (IEngine()->Input()->DebugKeyState(DIK_S) == 1)
			IStandard->base.pIF->pDynamicParams->drawShadowVolumes = !IStandard->base.pIF->pDynamicParams->drawShadowVolumes;

		if (IEngine()->Input()->DebugKeyState(DIK_T) == 1)
		{
			if (L_HoldingShift())
				TConsoleDebugDisplayTrigger::Clear();
		}

		if (IEngine()->Input()->DebugKeyState(DIK_X) == 1)
			TGO::s_bPlayerOnly = !TGO::s_bPlayerOnly;

		if (IEngine()->Input()->DebugKeyState(DIK_V) == 1)
			IStandard->base.pIF->pDynamicParams->aiDrawFOV = !IStandard->base.pIF->pDynamicParams->aiDrawFOV;

		if (IEngine()->Input()->DebugKeyState(DIK_Y) == 1)
			IStandard->base.pIF->pDynamicParams->conRenderOptions.particleSynth = !IStandard->base.pIF->pDynamicParams->conRenderOptions.particleSynth;
	}
	else
	if (L_HoldingControl())
	{
		if (IEngine()->Input()->DebugKeyState(DIK_C) == 1)
		{
			if (TGO::GetCamera())
			{
				TString text;
				TMatrix4 matrix = TGO::GetCamera()->Mtx_GetWorld();
				float fov = IStandard->base.pIF->pDynamicParams->fov;
				ICharacter* relative = NULL;


				if (L_HoldingShift())
				{

					TArray<ICharacter*> dCharacter;
					TGO::List_GetNearObject((TArray<IObject*>&)dCharacter, TProximity(), ICharacter::GetClassScriptDef(), true, 0xffffffff, false);
					TGO::List_SortByDistance((TArray<IObject*>&)dCharacter, matrix.rl);
					float bestScore = 1.0e38f;
					for (int i = 0; i < dCharacter.Length(); i++)
					{
						TVector offset = dCharacter[i]->Mtx_GetPosition() - matrix.rl;
						float dist = offset.Length();
						offset.y = 0.0f;
						offset.Normalize();
						float angle = offset ^ matrix.rz;
						if (angle > 0.0f)
						{
							float score = dist + acos(MathMin(MathMax(angle, -1.0f), 1.0f)) * 114.59156f;
							if (score < bestScore)
							{
								relative = dCharacter.At(i);
								bestScore = score;
							}
						}
					}
				}

				if (relative)
				{
					TMatrix4 hm, inverse;
					relative->GetHeadBoneWorldMatrix(hm);

					TMatrix4 m = relative->Mtx_GetAbsolute();
					m.rl.y = hm.rl.y;
					Matrix4Inverse(&inverse, &m);
					m = matrix * inverse;
					TQuat qCamera(m);
					TVector vCamera = m.rl;
					text = TString("CAM(R:%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f F:%d)", vCamera.x, vCamera.y, vCamera.z, qCamera.x, qCamera.y, qCamera.z, qCamera.w, (int)fov);
				}
				else
				{
					TQuat qCamera(matrix);
					TVector vCamera = matrix.rl;
					text = TString("CAM(A:%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f F:%d)", vCamera.x, vCamera.y, vCamera.z, qCamera.x, qCamera.y, qCamera.z, qCamera.w, (int)fov);
				}

				Log(TString("CLIPBOARD: %s", text.GetBufPtr()));
			}
			else
				TGO::UIMessage(TString("Unable to paste camera to clipboard, as the camera is invalid!"), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		}

		if (IEngine()->Input()->DebugKeyState(DIK_V) == 1)
		{
			if (!L_HoldingAlt())
			{
				if (!L_HoldingShift())
					UnghostNearestCharacterToPlayer();
				else
					UnghostAllCharacters();
			}
			else
			{
				LoadSpecialFX(true);
				TString msg("Reloaded Special Effects");
				TRGBA color(1.0f, 0.0f, 1.0f, 0.0f);
				TGO::UIMessage(msg, false, 1.0f, color, false);
				Log(msg);
			}
		}

		if (IEngine()->Input()->DebugKeyState(DIK_BACK) == 1)
			IStandard->base.pIF->pDynamicParams->showNoText = !IStandard->base.pIF->pDynamicParams->showNoText;


		if (IEngine()->Input()->DebugKeyState(DIK_LBRACKET) == 1)
			IPointWarp::WarpTo(IPointWarp::Prev());
		if (IEngine()->Input()->DebugKeyState(DIK_RBRACKET) == 1)
			IPointWarp::WarpTo(IPointWarp::Next());



		if (IEngine()->Input()->DebugKeyState(DIK_SLASH) == 1)
		{
			ICameraControlManager* pCamera = rtti_cast<ICameraControlManager>(TGO::GetCamera());
			if (pCamera)
			{
				if (pCamera->Debug_IsDebugMode())
				{
					((_UI::IUIManager*)_UI::IUIManager::GetSingleton())->SetInputEnabled(true);
					pCamera->Debug_SetCameraMode(0);
				}
				else
				{
					pCamera->Debug_SetCameraMode(1);
					((_UI::IUIManager*)_UI::IUIManager::GetSingleton())->SetInputEnabled(false);
				}
			}
		}


		if (IEngine()->Input()->DebugKeyState(DIK_K) == 1)
		{
			if (L_HoldingShift())
				KillAllVisibleCharacters();
			else
				KillNearestCharacterToCamera(true);
		}


		if (IEngine()->Input()->DebugKeyState(DIK_W) == 1)
			IStandard->base.pIF->pDynamicParams->drawWatch = !IStandard->base.pIF->pDynamicParams->drawWatch;


		if (IEngine()->Input()->DebugKeyState(DIK_B) == 1)
		{
			ToggleAllAICharsFreeze();
		}


		if (IEngine()->Input()->DebugKeyState(DIK_H) == 1 && !L_HoldingAlt() && !L_HoldingShift())
			TGO::Interface_MasterCamera()->Debug_SetCameraLocked(!TGO::Interface_MasterCamera()->Debug_IsCameraLocked());


		if (IEngine()->Input()->DebugKeyState(DIK_RETURN) == 1)
		{

			// The test below is a constant in both builds, so the window-mode branch never runs (R36).

			if (1)
			{
				m_pUI->Message_Warning(TString("Failed to switch to mode at resolution").GetBufPtr());
			}

			else
			{
				int targetWidth = IStandard->base.pIF->pDynamicParams->ScreenResWidth ? IStandard->base.pIF->pDynamicParams->ScreenResWidth : IStandard->base.pIF->pStaticParams->preferredWindowRes;
				int targetHeight = IStandard->base.pIF->pStaticParams->useWidescreen ? targetWidth * 9 / 16 : targetWidth * 3 / 4;

				// targetWidth and targetHeight are computed and never read (R36).

				m_pUI->Message_Warning(TString("Failed to switch to window mode at resolution %d x %d", IStandard->base.pIF->pStaticParams->preferredWindowRes, IStandard->base.pIF->pStaticParams->preferredWindowRes * 3 / 4).GetBufPtr());
			}
		}



		if (IEngine()->Input()->DebugKeyState(DIK_G) == 1 && !L_HoldingAlt() && !L_HoldingShift())
			IStandard->base.pIF->pDynamicParams->gravity = !IStandard->base.pIF->pDynamicParams->gravity;

		if (IEngine()->Input()->DebugKeyState(DIK_U) == 1)
		{
			IStandard->base.pIF->pDynamicParams->chunkPhysics = !IStandard->base.pIF->pDynamicParams->chunkPhysics;
		}


		if (IEngine()->Input()->DebugKeyState(DIK_E) == 1)
			IStandard->base.pIF->pDynamicParams->conRenderOptions.entities = !IStandard->base.pIF->pDynamicParams->conRenderOptions.entities;




		if (IEngine()->Input()->DebugKeyState(DIK_N) == 1)
		{
			TArray<IObject*> dList;
			if (L_HoldingShift())
				TGO::List_GetNearObject(dList, TProximity(), IAnimatedMesh::GetClassScriptDef(), true, 0xffffffff, false);
			else
				TGO::List_GetNearObject(dList, TProximity(), ICharacter::GetClassScriptDef(), true, 0xffffffff, false);
			if (dList.Length())
			{
				m_selectedIndex = ++m_selectedIndex % dList.Length();
				m_pSelectedPlayer = dList[m_selectedIndex];
			}

			IStandard->base.pIF->lpConsole->printf(TString("Selected character: %s", m_pSelectedPlayer ? *m_pSelectedPlayer->m_SpeakerTag : "None"));
			Log(TString("Selected character: %s", m_pSelectedPlayer ? *m_pSelectedPlayer->m_SpeakerTag : "None"));
		}
	}
	else if (L_HoldingShift())
	{
		if (!IStandard->base.pIF->lpConsole->GetActive())
		{
			if (IEngine()->Input()->DebugKeyState(DIK_I) == 1)
			{

				if (IStandard->base.pIF->pDynamicParams->renderSurfaces == 0)
					IStandard->base.pIF->pDynamicParams->renderSurfaces = 1;
				else
					IStandard->base.pIF->pDynamicParams->renderSurfaces = IStandard->base.pIF->pDynamicParams->renderSurfaces << 1;
			}

			if (IEngine()->Input()->DebugKeyState(DIK_J) == 1)
				IStandard->base.pIF->pDynamicParams->ffAllCinematics = !IStandard->base.pIF->pDynamicParams->ffAllCinematics;

			if (IEngine()->Input()->DebugKeyState(DIK_K) == 1)
				WoundNearestCharacterToPlayer();

			if (IEngine()->Input()->DebugKeyState(DIK_L) == 1)
				((ILetterBox*)ILetterBox::GetSingleton())->Activate(!((ILetterBox*)ILetterBox::GetSingleton())->IsClosed(), 0.5f, 0.125f);

			if (IEngine()->Input()->DebugKeyState(DIK_M) == 1)
				IStandard->base.pIF->pDynamicParams->noMusic = !IStandard->base.pIF->pDynamicParams->noMusic;

			if (IEngine()->Input()->DebugKeyState(DIK_Q) == 1)
				IStandard->base.pIF->pDynamicParams->everythingEquipable = !IStandard->base.pIF->pDynamicParams->everythingEquipable;

			if (IEngine()->Input()->DebugKeyState(DIK_R) == 1)
				IStandard->base.pIF->pDynamicParams->drawScreenReferences = !IStandard->base.pIF->pDynamicParams->drawScreenReferences;

			if (IEngine()->Input()->DebugKeyState(DIK_T) == 1)
				TGO::DumpTimerHierarchy();

			if (IEngine()->Input()->DebugKeyState(DIK_X) == 1)
				((ICinematicsManager*)ICinematicsManager::GetSingleton())->Pause(!((ICinematicsManager*)ICinematicsManager::GetSingleton())->IsPaused());

			if (IEngine()->Input()->DebugKeyState(DIK_Z) == 1)
			{

				if (!IEngine()->Console()->GetActive())
				{
					IStandard->base.pIF->pDynamicParams->logTransInfo = !IStandard->base.pIF->pDynamicParams->logTransInfo;

					if (IStandard->base.pIF->pDynamicParams->logTransInfo)
						m_pManagerTime->SetFrozen(true);
					else
						m_pManagerTime->SetFrozen(false);
				}
			}

			if (IEngine()->Input()->DebugKeyState(DIK_B) == 1)
			{
				if (GetSecondaryCharacter())
					GetSecondaryCharacter()->ToggleInputStreamId();
			}
		}
	}






	else
	{
		if (IEngine()->Input()->DebugKeyState(DIK_SLASH) == 1)
			IStandard->base.pIF->pDynamicParams->flagDebug = !IStandard->base.pIF->pDynamicParams->flagDebug;
	}

	if (L_HoldingAlt())
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(m_pSelectedPlayer);
		if (pCharacter)
		{
			if (IEngine()->Input()->DebugKeyState(DIK_1) == 1)
			{
				static int frame = 0;
				pCharacter->GetFA().Set(0, ++frame, 0.0f, 0.0f, false);
			}
			if (IEngine()->Input()->DebugKeyState(DIK_2) == 1)
			{
				static int frame = 0;
				pCharacter->GetFA().Set(1, ++frame, 0.0f, 0.0f, false);
			}
			if (IEngine()->Input()->DebugKeyState(DIK_3) == 1)
			{
				static int frame = 0;
				pCharacter->GetFA().Set(2, ++frame, 0.0f, 0.0f, false);
			}
			if (IEngine()->Input()->DebugKeyState(DIK_4) == 1)
			{
				static int frame = 0;
				pCharacter->GetFA().Set(3, ++frame, 0.0f, 0.0f, false);
			}
			if (IEngine()->Input()->DebugKeyState(DIK_5) == 1)
			{
				static int frame = 0;
				pCharacter->GetFA().SetExpressionIndex(++frame, 0.0f, 0.2f);
			}
			if (IEngine()->Input()->DebugKeyState(DIK_0) == 1)
			{
				TGO::Interface_DialogueEngine()->DebugPlayPhonemeLine(pCharacter);
			}
			if (IEngine()->Input()->DebugKeyState(DIK_K) == 1)
			{
				ForcePlanForNearestCharacterToCamera();
			}
		}
	}


	// scaleFogFlag is set and never read (R36).
	bool scaleFogFlag = false;

	if (IEngine()->Input()->DebugKeyState(DIK_LSHIFT) && !L_HoldingControl())
	{
		scaleFogFlag = true;

		if (IEngine()->Input()->DebugKeyState(DIK_COMMA))
			IStandard->base.pIF->pDynamicParams->fogScale -= elapsed;
		else if (IEngine()->Input()->DebugKeyState(DIK_PERIOD))
			IStandard->base.pIF->pDynamicParams->fogScale += elapsed;
		else
			scaleFogFlag = false;

		if (IStandard->base.pIF->pDynamicParams->fogScale < 0.0f) IStandard->base.pIF->pDynamicParams->fogScale = 0.0f;
		if (IStandard->base.pIF->pDynamicParams->fogScale > 5.0f) IStandard->base.pIF->pDynamicParams->fogScale = 5.0f;
	}
	else

	if (IStandard->base.pIF->lpConsole && !IStandard->base.pIF->lpConsole->GetActive())
	{
		if (IEngine()->Input()->DebugKeyState(DIK_COMMA))
		{
			IStandard->base.pIF->pDynamicParams->fov = IStandard->base.pIF->pDynamicParams->fov + TGO::Time_GetTrueElapsed() * 57.29578f;
			IStandard->base.pIF->pDynamicParams->defaultfov = IStandard->base.pIF->pDynamicParams->fov;
		}

		if (IEngine()->Input()->DebugKeyState(DIK_PERIOD))
		{
			IStandard->base.pIF->pDynamicParams->fov = IStandard->base.pIF->pDynamicParams->fov - TGO::Time_GetTrueElapsed() * 57.29578f;
			IStandard->base.pIF->pDynamicParams->defaultfov = IStandard->base.pIF->pDynamicParams->fov;
		}
	}


	if (IStandard->base.pIF->pDynamicParams->fov < 5.0f)
		IStandard->base.pIF->pDynamicParams->fov = 5.0f;

	if (IStandard->base.pIF->pDynamicParams->fov > 170.0f)
		IStandard->base.pIF->pDynamicParams->fov = 170.0f;
	// pc is never read (R36).
	ICharacter* pc = (ICharacter*)TGO::GetPlayer();

	if (L_HoldingAlt() && L_HoldingControl())
	{
		if (IEngine()->Input()->DebugKeyState(DIK_F9) == 1)
		{
			// The bodies of these four key tests are empty in both builds (R36).




		}
		if (IEngine()->Input()->DebugKeyState(DIK_F10) == 1)
		{








		}
		if (IEngine()->Input()->DebugKeyState(DIK_F11) == 1)
		{








		}
		if (IEngine()->Input()->DebugKeyState(DIK_F12) == 1)
		{






		}
	}
	TConsoleDebugDisplayTrigger::Tick(elapsed);
	TConsoleDebugDisplayTimer::Tick(elapsed);
	TConsoleDebugDisplayNetwork::Tick(elapsed);
	TConsoleDebugDisplayMemory::Tick(elapsed);
	TConsoleLayeredAnimationDebugInfo::Tick(elapsed);
	TConsoleDebugDisplayStatistics::Tick(elapsed);
	TConsoleDebugDisplayDamage::Tick(elapsed);
	TConsoleDebugDisplayActiveFX::Tick(elapsed);
	TConsoleDebugDisplaySleep::Tick(elapsed);
	TConsoleDebugDisplayAnimatedCamera::Tick(elapsed);

	TConsoleDebugDisplayStreaming::Tick(elapsed);


	TControllerCheatDisplay::Tick();








}

bool BootToLauncher() // FUNCTION: SHH 0x101c6f10 // Verify the PC launcher branch.
{
	return false;
}























// TGame::CheckSoftReboot
void TGame::CheckSoftReboot() // FUNCTION: SHH 0x101c6f20
{



























}







// TGame::FrameUpdate_Sound
void TGame::FrameUpdate_Sound(float elapsed) // FUNCTION: SHH 0x101c6f30
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "SoundProcessing");

	m_earMatrix = TGO::GetCamera()->Mtx_GetWorld();
	m_listenerZone = 0;
	TSoundAPI::GetSingleton()->SetListenerMatrix(TGO::GetCamera()->Mtx_GetWorld());
	TSoundAPI::GetSingleton()->SetListenerVelocity(TGO::GetCamera()->GetVelocity());

	if (m_notifiedHeadphonesEnabled != IStandard->base.pIF->pDynamicParams->headphones)
		m_notifiedHeadphonesEnabled = IStandard->base.pIF->pDynamicParams->headphones;

	if (m_prevSoundScale != IStandard->base.pIF->pDynamicParams->soundVolume)
	{
		TSoundAPI::GetSingleton()->SetMasterVolume(IStandard->base.pIF->pDynamicParams->soundVolume * m_soundScale);
		m_prevSoundScale = IStandard->base.pIF->pDynamicParams->soundVolume;
	}

	if (m_prevMusicScale != IStandard->base.pIF->pDynamicParams->soundVolumeMusic)
	{
		TSoundAPI::GetSingleton()->SetMusicVolume(IStandard->base.pIF->pDynamicParams->soundVolumeMusic * m_musicScale);
		m_prevMusicScale = IStandard->base.pIF->pDynamicParams->soundVolumeMusic;
	}

	if (m_prevSFXScale != IStandard->base.pIF->pDynamicParams->soundVolumeFX)
	{
		TSoundAPI::GetSingleton()->SetSFXVolume(IStandard->base.pIF->pDynamicParams->soundVolumeFX * m_SFXScale);
		m_prevSFXScale = IStandard->base.pIF->pDynamicParams->soundVolumeFX;
	}

	if (m_prevVoiceScale != IStandard->base.pIF->pDynamicParams->soundVolumeVoice)
	{
		TSoundAPI::GetSingleton()->SetDialogueVolume(IStandard->base.pIF->pDynamicParams->soundVolumeVoice * m_VoiceScale);
		m_prevVoiceScale = IStandard->base.pIF->pDynamicParams->soundVolumeVoice;
	}

	TSoundAPI::GetSingleton()->UpdateStatus(&TGO::GetCamera()->Mtx_GetWorld(), elapsed);
	IAudioManager::GetSingleton()->Update(elapsed);










	TTimerManager::PopTimer(__FILE__, __LINE__);
}

#include "GObjects/IStreamedCinematicManager.h"
#include "GObjects/ICharacterProfile.h"
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint.h"
















































// GLOBAL: SHH 0x118e36e8
int frameRegister;


// TGame::ExecFrame
bool TGame::ExecFrame(float& elapsed, bool isActive) // FUNCTION: SHH 0x101c7230
{
	m_elapsed = elapsed;
	if (m_elapsed > 0.08f)
		m_elapsed = 0.08f;

	// Average the frame time over the last few frames.
	const int NumTimeFrames = 5;
	const float fNumTimeFrames = (float)NumTimeFrames;
	const float fInvNumTimeFrames = 1.0f / fNumTimeFrames;
	static bool FirstTime = true;
	static float TimeFrames[NumTimeFrames];
	static int TimeFrameCounter = 0;
	if (FirstTime)
	{
		for (int i = 0; i < NumTimeFrames; i++)
			TimeFrames[i] = 0.0f;
		FirstTime = false;
	}
	TimeFrames[TimeFrameCounter] = m_elapsed;
	TimeFrameCounter++;
	if (TimeFrameCounter >= NumTimeFrames)
		TimeFrameCounter = 0;
	float totalTime = 0.0f;
	for (int j = 0; j < NumTimeFrames; j++)
		totalTime += TimeFrames[j];
	m_elapsed = totalTime * fInvNumTimeFrames;

	TRndVisualHintManager::BeginFrame();
	frameRegister++;
	m_pManager_Map->m_performanceTracker.Frame(m_elapsed);


	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG);
	TTimerManager::PushTimer(__FILE__, __LINE__, "ResetProfilers");
	static_cast<IActiveCharacterProfileManager*>(IActiveCharacterProfileManager::GetSingleton())->AdvanceFrame();
	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_DEBUG);


	TTimerManager::PushTimer(__FILE__, __LINE__, "GameFrame");

	// The console freezes the game while it is open.
	if (IEngine()->Console()->GetActive())
	{
		if (!TGO::IsGameFrozen())
		{
			m_wasCameraLocked = false;
			if (TGO::Interface_MasterCamera())
				m_wasCameraLocked = TGO::Interface_MasterCamera()->IsCameraLocked();
			m_consoleFrozen = true;
			TGO::FreezeGame(true, true, true, false);
		}
	}
	else if (m_consoleFrozen)
	{
		m_consoleFrozen = false;
		TGO::FreezeGame(false, false, false, false);
		if (m_wasCameraLocked && TGO::Interface_MasterCamera())
			TGO::Interface_MasterCamera()->SetCameraLocked(true);
	}

	if (!IStandard->base.pIF->pDynamicParams->fpsLimit || IStandard->base.pIF->pDynamicParams->fpsLimit > IStandard->base.pIF->pDynamicParams->maxFPSLimit)
		IStandard->base.pIF->pDynamicParams->fpsLimit = IStandard->base.pIF->pDynamicParams->maxFPSLimit;

	// Lower the target level of detail as the frame time grows.
	if (m_mapElapsed > 2.0f)
	{
		if (m_elapsed < 0.033f)
			m_targetLOD = 1.0f;
		else if (m_elapsed < 0.04f)
			m_targetLOD = (0.04f - m_elapsed) / (0.04f - 0.033f);
		else
			m_targetLOD = 0.0f;
	}

	CheckSoftReboot();
	m_mapElapsed += m_elapsed;

	if (!isActive)
	{
		m_elapsed = 0.0f;
		TRndVisualHintManager::EndFrame();
		return !m_relaunch;
	}
	if (m_elapsed == 0.0f)
	{
		TRndVisualHintManager::EndFrame();
		return !m_relaunch;
	}

	IStandard->base.pIF->pDynamicParams->tanfov = tan(IStandard->base.pIF->pDynamicParams->fov * 0.017453292f * 0.5f);
	m_status.input_holdingControl = L_HoldingControl();
	m_status.input_holdingAlt = L_HoldingAlt();

	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Frame_Enter(m_elapsed);

	TRndDeviceManager::SetTimeDeltaMs(m_elapsed * 1000.0f);
	m_pUI->BeginFrame(m_elapsed);

	m_frameCapture_name.Empty();
	if (IEngine()->pStaticParams->cinematicCaptureMode)
	{
		if (TGO::Cine_IsCutsceneRunning())
		{
			TArray<IStreamedCinematicManager*> cines;
			TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(cines), TProximity(), IStreamedCinematicManager::GetClassScriptDef(), true, (unsigned int)-1, false);
			for (int i = cines.Length() - 1; i >= 0; i--)
			{
				if (!cines[i]->HasCinematic())
					cines.Remove(i);
			}
			IStreamedCinematicManager* pPlaying = 0;
			for (int j = 0; j < cines.Length(); j++)
			{
				if (cines[j]->IsPlaying())
				{
					pPlaying = cines[j];
					break;
				}
			}
			if (pPlaying)
			{
				m_elapsed = IStandard->base.pIF->pStaticParams->cinematicCaptureFrameTime;
				m_frameCapture_frame++;
				m_frameCapture_name.Set("capture\\%s_%04d", pPlaying->m_strCinematicStream.GetBufPtr(), m_frameCapture_frame);
			}
		}
	}
	else if (IStandard->base.pIF->pDynamicParams->animatedFrameCapture && !IStandard->base.pIF->lpConsole->GetActive())
	{
		m_elapsed = IStandard->base.pIF->pStaticParams->cinematicCaptureFrameTime;
		m_frameCapture_frame++;
		m_frameCapture_name.Set("capture\\user_%s_%04d", IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr(), m_frameCapture_frame);
	}

	bool bMapValid = m_pManager_Map->m_isValid;
	bool bConsoleToggled = false; // RULE-EXCEPTION: R36, set below and never read; retail keeps the store.
	if (IStandard->base.pIF->lpConsole && !L_HoldingControl())
	{
		if (IEngine()->Input()->DebugKeyState(DIK_GRAVE) == 1)
		{
			IStandard->base.pIF->lpConsole->SetActive(!IStandard->base.pIF->lpConsole->GetActive(), !m_status.input_holdingAlt);
			bConsoleToggled = true;
		}
	}

	if (IStandard->base.pIF->lpConsole && IStandard->base.pIF->lpConsole->GetActive())
	{
		IStandard->base.pIF->lpConsole->ProcessInput();
	}
	else
	{








































		TTimerManager::PushTimer(__FILE__, __LINE__, "CommandManagerUpdate");
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->Update(m_elapsed);


		TTimerManager::PopTimer(__FILE__, __LINE__);
	}

	UniversalInput();
	ICameraControlManager* pCameraControl = rtti_cast<ICameraControlManager>(TGO::GetCamera()); // RULE-EXCEPTION: R36, never read; retail keeps the store.

	if (bMapValid)
	{
		TAIMgr::Tick(m_elapsed);
		if (IStandard->base.pIF->pStaticParams->useLiveMode)
			TGameNetDebugServer::GetInstance()->Update(m_elapsed);













		TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_SYSTEM);
		FrameUpdate_Sound(m_elapsed);

		TTimerManager::PushTimer(__FILE__, __LINE__, "DialogueEngine");
		m_pDialogueEngine->TickDialog(m_elapsed);
		TTimerManager::SetTimer("GameManagers");
		m_pInteractiveMeshManager->Tick(m_elapsed);
		FrameUpdate_Input(m_elapsed, isActive);
		m_pNetworkManager->FrameUpdate(m_elapsed);
		for (int i = 0; i < m_dManager.Length(); i++)
			m_dManager[i]->Frame_Tick(m_elapsed);
		for (int j = 0; j < m_dManager.Length(); j++)
			m_dManager[j]->Frame_PreRender();






		TTimerManager::PopTimer(__FILE__, __LINE__);
		TTimerManager::PopGroup(TIMERCAT_SYSTEM);

		Render(true, true, m_elapsed);
	}
	else
	{
		for (int i = 0; i < m_dManager.Length(); i++)
			m_dManager[i]->Frame_PreRender();

		Render(false, true, m_elapsed);
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->Tick(m_elapsed);
	}

	ProcessRenderFlags();

	for (int k = 0; k < m_dManager.Length(); k++)
		m_dManager[k]->Frame_Cleanup();

	m_pManager_Map->Frame_Finalize(this);
	TRndVisualHintManager::EndFrame();

	// Move on to the next map after a set time.
	int nextmapTime = IStandard->base.pIF->pStaticParams->makePrecacheItemsList ? 5 : IStandard->base.pIF->pStaticParams->nextmap;
	if (nextmapTime && m_mapElapsed > nextmapTime && !TGO::InShellMode() && !m_disabledNextmap)
	{
		TGCoreInterface::GetGCoreInterface()->Nextmap();
		m_disabledNextmap = true;
	}
	m_pManager_Map->m_fJustLoadedMap = false;
	m_fullFrameElapsed = true;
























	TTimerManager::PopTimer(__FILE__, __LINE__);

	if (gGame->m_bPendingMapReset)
	{
		TString outputMsg;
		gGame->ReloadMap(outputMsg, true);
		gGame->m_bPendingMapReset = false;
	}
	else if (gGame->m_bPendingMapChange)
	{
		TString outputMsg;
		gGame->DoMapLoad(gGame->m_szPendingMapChange, &outputMsg, true);
		gGame->m_bPendingMapChange = false;
	}
	return !m_relaunch;
}

// TGame::EndFrame
void TGame::EndFrame(bool swap, bool vsync) // FUNCTION: SHH 0x101c8380
{



























}








#define SET_DEBUG_RENDER_MODE(mode, enable) if (enable) TRndDisplayManager::EnableDebugRenderMode(mode); else TRndDisplayManager::DisableDebugRenderMode(mode);
unsigned int TGame::ProcessRenderFlags() // FUNCTION: SHH 0x101c8390
{

	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_WIREFRAME, IStandard->base.pIF->pDynamicParams->conRenderOptions.wire);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOLIGHT, !IStandard->base.pIF->pDynamicParams->conRenderOptions.lighting);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOSECTORMESH, !IStandard->base.pIF->pDynamicParams->conRenderOptions.scenery);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOINSTANCEDMESH, !IStandard->base.pIF->pDynamicParams->conRenderOptions.instanceMeshes);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOSKINNEDMESH, !IStandard->base.pIF->pDynamicParams->conRenderOptions.skinnedMeshes);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOPARTICLES, !IStandard->base.pIF->pDynamicParams->conRenderOptions.particles);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOFOG, !IStandard->base.pIF->pDynamicParams->conRenderOptions.fog);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOHDR, !IStandard->base.pIF->pDynamicParams->conRenderOptions.hdr);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOCOLORCONTROL, !IStandard->base.pIF->pDynamicParams->conRenderOptions.colorcontrol);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_SHOWPROJECTORCOMPLEXITY, IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity == 1);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_SHOWPERPIXELCOMPLEXITY, IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity == 2);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOBLENDSHAPES, !IStandard->base.pIF->pDynamicParams->conRenderOptions.blendShapes);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_PORTALS, IStandard->base.pIF->pDynamicParams->conRenderOptions.portals);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_LIGHTFRUSTUMS, IStandard->base.pIF->pDynamicParams->conRenderOptions.lightFrustums);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_SECTORBOUNDS, IStandard->base.pIF->pDynamicParams->conRenderOptions.sectorBounds);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_CONVEXHULLS, IStandard->base.pIF->pDynamicParams->conRenderOptions.convexHulls);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_GPUPROFILER, IStandard->base.pIF->pDynamicParams->conRenderOptions.gpuProfiler);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_DISABLEVSYNC, IStandard->base.pIF->pDynamicParams->conRenderOptions.toggleVSync >= 1);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_DISABLEOPAQUES, IStandard->base.pIF->pDynamicParams->conRenderOptions.toggleTransparenciesAndOpaques == 1);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_DISABLETRANSPARENCIES, IStandard->base.pIF->pDynamicParams->conRenderOptions.toggleTransparenciesAndOpaques == 2);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_SHOWOVERDRAW, IStandard->base.pIF->pDynamicParams->conRenderOptions.showDepthComplexity >= 1 && IStandard->base.pIF->pDynamicParams->conRenderOptions.showDepthComplexity < 3);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_DISABLEZPREPASS, IStandard->base.pIF->pDynamicParams->conRenderOptions.showDepthComplexity == 2);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_SHOWZPREPASS, IStandard->base.pIF->pDynamicParams->conRenderOptions.showDepthComplexity == 3);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_SHOWCULLDIRECTION, IStandard->base.pIF->pDynamicParams->conRenderOptions.showDepthComplexity == 4);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_DISABLE_SUNLIGHT_SHADER, IStandard->base.pIF->pDynamicParams->conRenderOptions.sunlightShader == 0);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_DISABLE_PROJECTOR_SHADER, IStandard->base.pIF->pDynamicParams->conRenderOptions.projectorShader == 0);
	SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_DISABLE_PERPIXEL_SHADER, IStandard->base.pIF->pDynamicParams->conRenderOptions.perpixelShader == 0);

	if (IStandard->base.pIF->pDynamicParams->conRenderOptions.wire)
	{
		SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOLIGHT, true);
		SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOTEXTURE, true);
		SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOHDR, true);
		SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOFOG, true);
		SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOCOLORCONTROL, true);

		TResource<TRndWorld> pWorld = TRndWorld::GetWorld();
		if (pWorld.IsPtrValid())
		{
			for (int i = 0; i < pWorld->GetNumOfSectors(); i++)
			{
				TResource<TRndSector> pSector = pWorld->GetSector(i, false);
				if (pSector.IsPtrValid())
				{
					for (int j = 0; j < pSector->GetModelCount(); j++)
					{
						TResource<TRndModel> pModel = pSector->GetModel(j);
						if (pModel.IsResourceValid())
						{
							pModel->VisualHint_Tint(1.0f, TRGB(0.0f, 0.0f, 0.0f), TRGB(1.0f, 1.0f, 1.0f), false);
						}
					}
				}
			}
		}
	}
	else
	{
		SET_DEBUG_RENDER_MODE(RND_DEBUGMODE_NOTEXTURE, false);
	}
	return 0;
}
#undef SET_DEBUG_RENDER_MODE





void TGame::Render(bool drawGame, bool bufferSwap, float elapsed) // FUNCTION: SHH 0x101c8cb0
{
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_RENDERING);

	TMatrix4 matrix; // R36: never used; retail still aligns the frame for it (and esp,-16)



	GetCameraWorldTransform(elapsed);

	const float newFOV = TGO::Interface_MasterCamera()->GetFOVForRenderer() * 0.017453292f;

	TRndCamera::s_pCurrentCamera->SetFOV(newFOV);

	UpdateRenderEnabledStatus();

	if (L_HoldingControl() && L_HoldingShift() && IEngine()->Input()->DebugKeyState(DIK_F12) == 1)
	{
		TString name;
		SetScreenCaptureNameHighRez(name);
		TRndDisplayManager::CaptureScreenHighResolution(name.GetBufPtr(), IStandard->base.pIF->pStaticParams->highResolutionScreenshotScale);
	}



	bool queueMapChange = m_pManager_Map->m_queueMapChange;
	if (drawGame && m_status.renderGame && !queueMapChange)
	{




		TRGBA bufferClearColor(1.0f, 0.0f, 0.0f, 0.0f); // R36: never used

		if (IStandard->base.pIF->pDynamicParams->drawWatch)
			gGame->m_pManagerObject->RenderWatches(IStandard->base.pIF->pDynamicParams->watchMode);

		if (IStandard->base.pIF->pDynamicParams->drawPhysics)
			physics::debug::RenderScene(0);





		ICameraControlManager* camera = rtti_cast<ICameraControlManager>(TGO::GetCamera());
		if (camera)
		{
			TRndCamera* rndCamera = camera->m_pRenderCamera;
			TRndComponentManager::Tick(elapsed, rndCamera);
			TRndComponentManager::Render(rndCamera);
		}





		TTimerManager::PushTimer(__FILE__, __LINE__, "R_PostRender");
		TGO::PostRender();
		TTimerManager::PopTimer(__FILE__, __LINE__);

		TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG);
		TTimerManager::PushTimer(__FILE__, __LINE__, "Windows");

		TFXParticleTemplateProfile::TrackAll(!TGO::InTimeFreezeMode());


		m_pUI->Render(IStandard->base.pIF->pDynamicParams->drawHUD != 0.0);






		m_pUI->DrawOverlayInfo();

		if (IStandard->base.pIF->lpConsole)
		{
			bool bRenderConsole = IStandard->base.pIF->lpConsole->GetActive();

			if (!IStandard->base.pIF->lpConsole->GetActive())
			{
				if (InMenuState())
					bRenderConsole = false;
				else
					bRenderConsole = !m_pManager_Map->Query_IsValid();
			}





















			bool mustHide = false;
			if (TConsoleDebugDisplayStreaming::s_forceRender && TConsoleDebugDisplayStreaming::s_pGlobalInst)
			{
				if (IStandard->base.pIF->lpConsole->VisibleDebugDisplay(TConsoleDebugDisplayStreaming::displayHandle))
					mustHide = true;
				TConsoleDebugDisplayStreaming::s_pGlobalInst->Frame(elapsed);
				IStandard->base.pIF->lpConsole->ShowDebugDisplay(TConsoleDebugDisplayStreaming::displayHandle, true);
			}

			IStandard->base.pIF->lpConsole->RenderWindows();

			if (mustHide)
				IStandard->base.pIF->lpConsole->ShowDebugDisplay(TConsoleDebugDisplayStreaming::displayHandle, false);

			if (bRenderConsole)

				IStandard->base.pIF->lpConsole->Render();
		}

		TTimerManager::PopTimer(__FILE__, __LINE__);
		TTimerManager::PopGroup(TIMERCAT_DEBUG);
	}

	TTimerManager::SetTimer("BufferEnd");

	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Frame_Render();
	if (!drawGame)
	{
		if (IStandard->base.pIF->lpConsole->GetActive())
			IStandard->base.pIF->lpConsole->Render();
		IStandard->base.pIF->lpConsole->RenderWindows();
	}














































































	if (drawGame && m_status.renderGame && !TGO::IsGameFrozen())

		RenderWatermark();











	if (drawGame && m_status.renderGame && !m_pManager_Map->m_queueMapChange && IStandard->base.pIF->pDynamicParams->conRenderOptions.version && !IStandard->base.pIF->pDynamicParams->showNoText)

		RenderVersion();

	if (drawGame && m_status.renderGame && !m_pManager_Map->m_queueMapChange && g_numEngineWarnings && IStandard->base.pIF->pDynamicParams->drawBugLog && !IStandard->base.pIF->pDynamicParams->showNoText)
	{
		char szWarnings[256];
		sprintf(szWarnings, "Warnings: %d", g_numEngineWarnings);
		int textWidth = (int)TRndFont::GetASCIIStringWidth(0, szWarnings, 0.5f);
		int textHeight = (int)TRndFont::GetHeight(0, 0.5f);
		float screenWidth, screenHeight;
		TRndDeviceManager::GetDisplayResolution(screenWidth, screenHeight, 0);
		TRnd2DPrim::Rectangle(TRectangle(screenWidth - textWidth - 10.0, (screenHeight - textHeight) / 2.0 - 5.0, textWidth + 10, textHeight + 10), true, TRGBA(1.0f, 0.0f, 0.0f, 0.0f), true, 0.0f, false, -1);
		TRndFont::DrawASCIIString(screenWidth - textWidth - 5.0, (screenHeight - textHeight) / 2.0, szWarnings, TColor(255, 255, 255, 255), 0.5f, 0.5f, -1, -1);
	}










	if (drawGame && m_status.renderGame && !m_pManager_Map->m_queueMapChange && IStandard->base.pIF->pDynamicParams->drawScreenReferences)
	{

		TRectangle rect;
		TRnd2DPrim::GetSafeRect(rect, false);
		TRnd2DPrim::Rectangle(rect, false, TRGBA(1.0f, 0.7f, 0.7f, 0.7f), true, 0.0f, false, -1);
		TRnd2DPrim::Rectangle(TRectangle(rect.x, rect.y, rect.width / 2.0, rect.height / 2.0), false, TRGBA(1.0f, 0.7f, 0.7f, 0.7f), true, 0.0f, false, -1);
		TRnd2DPrim::Rectangle(TRectangle(rect.x + rect.width / 2.0, rect.y + rect.height / 2.0, rect.width / 2.0, rect.height / 2.0), false, TRGBA(1.0f, 0.7f, 0.7f, 0.7f), true, 0.0f, false, -1);

		TRnd2DPrim::GetSafeRect(rect, true);
		TRnd2DPrim::Rectangle(rect, false, TRGBA(1.0f, 0.7f, 0.7f, 0.7f), true, 0.0f, false, -1);
	}
	if (m_frameCapture_name.Length())
	{
		Dir_Create(TString("capture"));
		TRndDisplayManager::CaptureScreen(m_frameCapture_name.GetBufPtr());
	}


	if (IEngine()->Input()->DebugKeyState(DIK_F7) == 1)
	{
		if (IEngine()->Input()->DebugKeyState(DIK_LSHIFT) == 0 && !L_HoldingControl())
		{
			TString name;
			SetScreenCaptureName(name);
			TRndDisplayManager::CaptureScreen(name.GetBufPtr());
		}
	}


	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Frame_PostRender();
	TTimerManager::SetTimer("FrameLimiter");



	TStatisticsManager::SetupCategory(ESTATCATEGORY_FRAMERATE, "Frames at frame rate", true);
	if (elapsed < 1.0f / 59.0f)
	{
		static TIDString __s_statName("Over 60"); static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_FRAMERATE, 1);
	}
	else if (elapsed < 2.0f / 59.0f)
	{
		static TIDString __s_statName("Over 30"); static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_FRAMERATE, 1);
	}
	else if (elapsed < 2.0f / 39.0f)
	{
		static TIDString __s_statName("Over 20"); static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_FRAMERATE, 1);
	}
	else
	{
		static TIDString __s_statName("Below 20"); static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_FRAMERATE, 1);
	}




	if (drawGame && m_status.renderGame && !queueMapChange)
		EndFrame(bufferSwap, IStandard->base.pIF->pDynamicParams->vsync);






	TTimerManager::PopGroup(TIMERCAT_RENDERING);
}

void TGame::RenderWatermark() // FUNCTION: SHH 0x101ca1d0
{

	if (IStandard->base.pIF->pStaticParams->secretSwitch)
		return;










	char version[256];
	sprintf(version, "Babel-%d.%d", IStandard->base.pIF->pStaticParams->version_major, IStandard->base.pIF->pStaticParams->version_minor);





	if (IStandard->base.pIF->pStaticParams)
	{
		if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 1)
		{
			if (IStandard->base.pIF->pStaticParams->version_major || IStandard->base.pIF->pStaticParams->version_minor)
				sprintf(version, "DPS-%d.%d", IStandard->base.pIF->pStaticParams->version_major, IStandard->base.pIF->pStaticParams->version_minor);
			else
				sprintf(version, "DPS");
		}
		else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 2)
			sprintf(version, "PRESS 0220");
		else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 3)
			sprintf(version, "Konami Gamer's Day SHH WIP");
		else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 4)
			sprintf(version, "Konami GD Special SHH WIP");
		else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 5)
			sprintf(version, "Konami E3 SHH WIP");
	}
	else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 3)
		sprintf(version, "Konami Gamer's Day 5/08");
	else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 4)
		sprintf(version, "Konami GD Special 5/08");




	int displayWidth = (int)TRndFont::GetASCIIStringWidth(NULL, version, 0.5f);
	int displayHeight = (int)TRndFont::GetHeight(NULL, 0.5f);

	TColor VersionColor(50, 255, 255, 255);

	TRectangle SafeRect;
	TRnd2DPrim::GetSafeRect(SafeRect, false);

	int xVersion = (int)(SafeRect.x + SafeRect.width - displayWidth);
	int yVersion = (int)(SafeRect.y + SafeRect.height - displayHeight);

	TRndFont::DrawASCIIString((float)xVersion, (float)yVersion, version, VersionColor, 0.5f, 0.5f, -1, -1);


}

void TGame::RenderVersion() // FUNCTION: SHH 0x101ca4f0
{
	char version[256];








	sprintf(version, "[RELEASE] v%d.%d %s %s", IStandard->base.pIF->pStaticParams->version_major, IStandard->base.pIF->pStaticParams->version_minor, IStandard->base.pIF->pStaticParams->pVersion_SubString ? IStandard->base.pIF->pStaticParams->pVersion_SubString : "", IStandard->base.pIF->pStaticParams->pVersion_Name ? IStandard->base.pIF->pStaticParams->pVersion_Name : "(Unknown)");


	TArray<TString> dList;
	TGCoreInterface::GetGCoreInterface()->GetOnscreenDebugText(dList);


	int nLines = dList.Length() + 1;
	int displayWidth = (int)TRndFont::GetASCIIStringWidth(NULL, version, 0.5f);
	int displayHeight = ((int)TRndFont::GetHeight(NULL, 0.5f) + 2) * nLines;


	int LineSpacing = (int)TRndFont::GetHeight(NULL, 0.5f) + 2;

	TRectangle SafeRect;
	TRnd2DPrim::GetSafeRect(SafeRect, false);

	int TextX = (int)(SafeRect.x + SafeRect.width - displayWidth);
	int TextY = (int)(SafeRect.y + SafeRect.height - displayHeight);


	TextX = (int)SafeRect.x;

	TColor VersionColor(255, 255, 255, 255);

	TRnd2DPrim::Rectangle(TRectangle((float)(TextX - 5), (float)(TextY - 5), (float)(displayWidth + 5), (float)(displayHeight + 5)), true, TColor(255, 0, 0, 0), true, 0.0f, false, -1);

	for (int i = 0; i <= dList.Length(); i++)
	{
		const char* pLine = i == dList.Length() ? version : dList[i].GetBufPtr();
		TVector2 vPos((float)TextX, (float)(i * LineSpacing + TextY));

		TRndFont::DrawASCIIString(vPos.x, vPos.y, pLine, VersionColor, 0.5f, 0.5f, -1, -1);
	}
}

void TGame::GetCameraWorldTransform(float elapsed) // FUNCTION: SHH 0x101ca8e0
{
	ICameraControlManager* pCameraManager = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	if (pCameraManager)
	{
		TRndCamera* pCamera = pCameraManager->GetRenderCamera();

		if (pCamera)
		{
			if (m_pManager_Map->m_isValid)
			{
				pCamera->SetMatrix(pCameraManager->Mtx_GetWorld());
			}
			else
			{

				static TMatrix4 slayedCamera(true);

				ICameraControlManager::Debug_AdjustFrozenCamera(elapsed, slayedCamera);

				pCamera->SetMatrix(slayedCamera);
			}


			pCamera->AddToRenderList(TRndScene::GetDefaultWorldListID());
			pCamera->AddToRenderList(TRndScene::Get3DDebugList());
		}


		TRndCamera::s_pCurrentCamera = pCamera;
	}


}
void TGame::BindPlayerToInputStream(int inputStreamId) // FUNCTION: SHH 0x101ca9f0 // Verify the character binding and core interface call.
{
	ICharacter* pCharacter = GetPrimaryCharacter();
	if (pCharacter)
		pCharacter->SetInputStreamId(inputStreamId);

	TGCoreInterface::GetGCoreInterface()->BindPlayerToInputStream(inputStreamId);
}

// TGame::CaptureNearestAI
bool TGame::CaptureNearestAI(int inputStreamId) // FUNCTION: SHH 0x101caa40
{
	ICharacter* pPlayer = GetPrimaryCharacter();

	if (pPlayer)
	{
		TArray<ICharacter *> dChar;

		TGO::List_GetNearObject((TArray<IObject *>&)dChar, TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);



		ICharacter* pPrevious = 0;

		for (int i = 0; i < dChar.Length(); i++)
		{
			if (dChar[i]->QueryInputStreamId() == inputStreamId)
			{
				dChar[i]->SetInputStreamId(-1);


				pPrevious = dChar[i];
			}
		}
		TAIWMFact* pFact = pPlayer->GetAI()->GetWorkingMemory()->FindFactCharacterNearest(pPlayer->GetAI(), pPlayer->Mtx_GetPosition(), false, false);
		if (pFact)
		{
			ICharacter* pTarget = (ICharacter*)TGO::GetObject(pFact->GetTargetObject(), false);
			if (pTarget)
			{

				pTarget->SetInputStreamId(inputStreamId);

				return true;
			}
		}
	}
	return false;
}
// TGame::ReleaseAI
bool TGame::ReleaseAI(int inputStreamId) // FUNCTION: SHH 0x101cac30
{
	TArray<ICharacter *> dChar;
	TGO::List_GetNearObject((TArray<IObject *>&)dChar, TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int i = 0; i < dChar.Length(); i++)
	{
		if (dChar[i]->QueryInputStreamId() == inputStreamId)
		{
			Log(TString("Released %s", dChar[i]->GetScriptName()));
			dChar[i]->SetInputStreamId(-1);
			return true;
		}
	}
	return false;
}
// TGame::BindTargetToInputStream
void TGame::BindTargetToInputStream(int inputStreamId) // FUNCTION: SHH 0x101cae40
{
	ICharacter* pPlayer = GetPrimaryCharacter();

	if (pPlayer)
	{
		TAIWMFact* pFact = pPlayer->GetAI()->GetWorkingMemory()->FindFactCharacterNearest(pPlayer->GetAI(), pPlayer->Mtx_GetPosition(), false, false);
		if (pFact)
		{
			ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pFact->GetTargetObject(), false));
			if (pTarget)
				pTarget->SetInputStreamId(inputStreamId);
		}
	}
}
// TGame::GetPrimaryCharacter
ICharacter* TGame::GetPrimaryCharacter() // FUNCTION: SHH 0x101caee0
{
	ICharacter* pPlayer = (ICharacter*)TGO::GetPlayer();

	if (!pPlayer)
	{
		TArray<IObject *> dChar;
		TGO::List_GetNearObject(dChar, TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);


		if (dChar.Length() == 0)
			TGO::List_GetNearObject(dChar, TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, true);

		if (dChar.Length() != 0)
		{

			if (dChar.Length() > 1 && dChar[1]->GetID() < dChar[0]->GetID())
				pPlayer = (ICharacter*)dChar[1];
			else
				pPlayer = (ICharacter*)dChar[0];
		}
	}

	return pPlayer;
}


ICharacter* TGame::GetSecondaryCharacter() // FUNCTION: SHH 0x101cb090
{
	ICharacter* pPrimary = GetPrimaryCharacter();
	if (pPrimary->pScriptData->m_grappleManager->IsGrappling())
	{
		ICharacter* pPartner = pPrimary->pScriptData->m_grappleManager->GetPartner(0);
		if (pPartner)
			return pPartner;
	}
	TArray<IObject*> dChar;
	TGO::List_GetNearObject(dChar, TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	if (dChar.Length() == 0)
		TGO::List_GetNearObject(dChar, TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, true);

	ICharacter* pBest = NULL;
	float bestDistance = 1.0e38f;
	for (int i = 0; i < dChar.Length(); i++)
	{
		if (dChar[i] != pPrimary)
		{
			float distance = (dChar[i]->Mtx_GetPosition() - pPrimary->Mtx_GetPosition()).Length();
			if (distance < bestDistance)
			{
				pBest = (ICharacter*)dChar[i];
				bestDistance = distance;
			}
		}
	}
	return pBest;
}

// TGame::GetSelectedPlayer
ICharacter* TGame::GetSelectedPlayer() // FUNCTION: SHH 0x101cb360
{
	return rtti_cast<ICharacter>(m_pSelectedPlayer);
}


void TGame::ToggleInputStreams() // FUNCTION: SHH 0x101cb380
{
	ICharacter* unk1 = GetPrimaryCharacter();

	if (unk1)
	{

		if (unk1->inputId != 0)
		{
			BindPlayerToInputStream(0);
			BindTargetToInputStream(1);
		}
		else
		{
			BindPlayerToInputStream(1);

			BindTargetToInputStream(-1);
		}
	}

}

void TGame::SwapForAIStream(int inputStreamId) // FUNCTION: SHH 0x101cb3e0
{
	ICharacter* unk1 = GetPrimaryCharacter();

	if (unk1)
	{
		if (unk1->inputId != -1)
		{
			BindPlayerToInputStream(-1);
			BindTargetToInputStream(1);
		}
		else
		{
			BindPlayerToInputStream(1);
			BindTargetToInputStream(-1);
		}
	}
}
int TGame::GetPlayerInputStreamBinding() // FUNCTION: SHH 0x101cb440 // Verify the character input slot and fallback.
{
	ICharacter* pCharacter = GetPrimaryCharacter();
	return pCharacter ? pCharacter->QueryInputStreamId() : 0;
}





















float TGame::GetRandomNormalizedFloat() // FUNCTION: SHH 0x101cb480 // Verify the retail function-local seed referent.
{
	static int seed = 127;

	seed *= 214013;
	seed += 2531011;

	// The original retains the 15-bit sample as the seed for the next call.
	seed >>= 16;
	seed &= 0x7fff;

	float value = static_cast<float>(seed) / 32767.0;
	return value;
}








float TGame::GetGravity() // FUNCTION: SHH 0x101cb4f0 // Verify the gravity-disabled return.
{
	if (!IStandard->base.pIF->pDynamicParams->gravity)
		return 0.0f;
	else
		return -IStandard->base.pIF->pDynamicParams->magGravity;
}

void TGame::GetGravity(TVector& gravity) // FUNCTION: SHH 0x101cb530 // Verify vector helper expansion.
{
	if (!IStandard->base.pIF->pDynamicParams->gravity)
		gravity.Zero();
	else
		gravity.Set(0.0f, -IStandard->base.pIF->pDynamicParams->magGravity, 0.0f);
}
// TGame::OnChangeInputStream
void TGame::OnChangeInputStream(void* lpvData) // FUNCTION: SHH 0x101cb5e0
{
	gGame->BindPlayerToInputStream(*static_cast<int*>(lpvData));
}
// TGame::OnChangeTargetInputStream
void TGame::OnChangeTargetInputStream(void* lpvData) // FUNCTION: SHH 0x101cb600
{
	gGame->BindTargetToInputStream(*static_cast<int*>(lpvData));
}
// TGame::Static_CaptureNearestAI
bool TGame::Static_CaptureNearestAI(int inputStreamId) // FUNCTION: SHH 0x101cb620
{
	return gGame->CaptureNearestAI(inputStreamId);
}
// TGame::Static_ReleaseAI
bool TGame::Static_ReleaseAI(int inputStreamId) // FUNCTION: SHH 0x101cb640
{
	return gGame->ReleaseAI(inputStreamId);
}
// TGame::SwapForAI
void TGame::SwapForAI(void* lpvData) // FUNCTION: SHH 0x101cb660
{
	gGame->SwapForAIStream(*static_cast<int*>(lpvData));
}
// TGame::ToggleStreams
void TGame::ToggleStreams(void* lpvData) // FUNCTION: SHH 0x101cb680
{
	gGame->ToggleInputStreams();
}
// TGame::SaveAllPositions
void TGame::SaveAllPositions() // FUNCTION: SHH 0x101cb690
{

}
// TGame::RestoreAllPositions
void TGame::RestoreAllPositions() // FUNCTION: SHH 0x101cb6a0
{

}


ICharacter* TGame::GetNearestCharacterToCamera(bool bGetGhostedOnly, bool bEnemiesOnly, bool bAliveOnly) // FUNCTION: SHH 0x101cb6b0
{
	IObject* pCamera = TGO::GetCamera();
	if (!pCamera)
		return NULL;

	TArray<ICharacter*> dCharacter;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dCharacter), TProximity(), ICharacter::GetClassScriptDef(), true, 0xffffffff, true);

	float fMinDist = 1.0e38f;
	int nBest = -1;
	TVector vCamPos = pCamera->Mtx_GetWorld().rl;
	for (int i = 0; i < dCharacter.Length(); i++)
	{
		ICharacter* pChar = dCharacter.At(i);
		if (pChar == TGO::GetPlayer())
			continue;
		if (bAliveOnly && (pChar->m_health.current <= 0.0 || pChar->m_health.isDead))
			continue;
		if (m_dIDDeleted.Contains(pChar->id))
			continue;
		if (pChar->Disabled() || pChar->WaitingForDeletion())
			continue;
		if ((bGetGhostedOnly && !pChar->Ghosted()) || (!bGetGhostedOnly && pChar->Ghosted()))
			continue;
		if (bEnemiesOnly && TGO::GetPlayer() && pChar->GetAI() && !TAITools::ShouldAttack(pChar->GetAI(), TGO::GetPlayer()->GetID(), true))
			continue;

		TVector vDiff = pChar->Mtx_GetWorld().rl - vCamPos;
		if (vDiff.LengthSquared() < fMinDist)
		{
			fMinDist = vDiff.LengthSquared();
			nBest = i;
		}
	}
	if (nBest == -1)
		return NULL;
	return dCharacter.At(nBest);
}











// TGame::ForcePlanForNearestCharacterToCamera
void TGame::ForcePlanForNearestCharacterToCamera() // FUNCTION: SHH 0x101cba70
{
	ICharacter* pCharacter = GetNearestCharacterToCamera(false, false, false);

	if (pCharacter && !pCharacter->Ghosted())
	{
		pCharacter->GetAI()->GetBrain()->Set_InvalidatePlan(true);
		pCharacter->GetAI()->GetBrain()->Set_InvalidatePath(true);
	}
}


void TGame::KillNearestCharacterToCamera(bool bDeleteChar) // FUNCTION: SHH 0x101cbae0
{
	ICharacter* pCharacter = GetNearestCharacterToCamera(false, !IStandard->base.pIF->pDynamicParams->bKillAlliesWhenUsingShiftK, !bDeleteChar);
	if (pCharacter && !pCharacter->Ghosted())
	{
		if (bDeleteChar)
		{
			unsigned int id = pCharacter->GetID();
			m_dIDDeleted.Add(id);
			if (TGO::GetPlayer())
				pCharacter->DLG.m_lastHitBy = TGO::GetPlayer()->GetID();
			pCharacter->ExecuteScript(TIDStringLiteral("CharacterCleanup"), 0.0f, NULL);
			pCharacter->KilledByDebugCommand();
			pCharacter->m_delayDestroy = 0.0f;
			if (!TGO::Object_DestroyDelayed(pCharacter, 0.0f, TGDamage()))
				TGO::Object_Delete(pCharacter);
		}
		else
		{
			TGDamage damage;
			damage.damage = static_cast<float>(pCharacter->m_health.current * 2.0);
			damage.pObject = pCharacter;
			damage.pObjectAttacker = pCharacter;
			TGO::Object_Damage(pCharacter, damage);
		}
	}
}






void TGame::KillAllButNearestCharacterToPlayer() // FUNCTION: SHH 0x101cbd40
{
	ICharacter* pPrimary = GetPrimaryCharacter();
	if (!pPrimary)
		return;

	TArray<ICharacter*> dCharacter;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dCharacter), TProximity(), ICharacter::GetClassScriptDef(), true, 0xffffffff, false);

	float fMinDist = 1.0e38f;
	int nBest = -1;
	TVector vPlayerPos = pPrimary->Mtx_GetWorld().rl;
	for (int i = 0; i < dCharacter.Length(); i++)
	{
		ICharacter* pChar = dCharacter.At(i);
		if (pChar == pPrimary)
			continue;
		if (pChar->Disabled() || pChar->WaitingForDeletion())
			continue;
		if (pChar->Ghosted())
			continue;
		if (TGO::GetPlayer() && !IStandard->base.pIF->pDynamicParams->bKillAlliesWhenUsingShiftK && pChar->GetAI() && !TAITools::ShouldAttack(pChar->GetAI(), TGO::GetPlayer()->GetID(), true))
			continue;

		TVector vDiff = pChar->Mtx_GetWorld().rl - vPlayerPos;
		if (vDiff.LengthSquared() < fMinDist)
		{
			fMinDist = vDiff.LengthSquared();
			nBest = i;
		}
	}

	for (int i = 0; i < dCharacter.Length(); i++)
	{
		if (i != nBest && dCharacter[i] != pPrimary && !dCharacter[i]->Ghosted())
		{
			ICharacter* pChar = dCharacter.At(i);
			if (TGO::GetPlayer())
				pChar->DLG.m_lastHitBy = TGO::GetPlayer()->GetID();
			pChar->m_delayDestroy = 0.0f;
			if (!TGO::Object_DestroyDelayed(pChar, 2.0f, TGDamage()))
				TGO::Object_Delete(pChar);
		}
	}
}













void TGame::KillAllVisibleCharacters() // FUNCTION: SHH 0x101cc1f0
{
	TArray<ICharacter*> dCharacter;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dCharacter), TProximity(), ICharacter::GetClassScriptDef(), true, 0xffffffff, false);

	ICharacter* pPrimary = GetPrimaryCharacter();
	TVector vPos = pPrimary ? pPrimary->Mtx_GetPosition() : TGO::GetCamera()->Mtx_GetPosition();
	for (int i = dCharacter.Length() - 1; i >= 0; i--)
	{
		ICharacter* pChar = dCharacter.At(i);
		if (pChar == pPrimary)
			continue;
		if (pChar->Disabled() || pChar->WaitingForDeletion())
			continue;
		if (pChar->Ghosted())
			continue;
		if (TGO::GetPlayer() && !IStandard->base.pIF->pDynamicParams->bKillAlliesWhenUsingShiftK && pChar->GetAI() && !TAITools::ShouldAttack(pChar->GetAI(), TGO::GetPlayer()->GetID(), true))
			continue;
		if (m_dIDDeleted.Contains(pChar->id))
			continue;

		m_dIDDeleted.Add(pChar->GetID());
		if (TGO::GetPlayer())
			pChar->DLG.m_lastHitBy = TGO::GetPlayer()->GetID();
		if (!TGO::Object_DestroyDelayed(pChar, 2.0f, TGDamage()))
			TGO::Object_Delete(pChar);
	}
}











// TGame::WoundNearestCharacterToPlayer
void TGame::WoundNearestCharacterToPlayer() // FUNCTION: SHH 0x101cc4f0
{
	ICharacter* pCharacter = GetNearestCharacterToCamera(false, !IStandard->base.pIF->pDynamicParams->bKillAlliesWhenUsingShiftK, false);
	if (pCharacter)
	{
		float health = pCharacter->Health_Get();
		if (health > 1.0f)
		{
			pCharacter->Health_Change(1.0f - health, false, 0);

			pCharacter->TriggerToSequence(0, "R_OnBack", 0.0f, 0, false, 1.0f, false);
		}
	}
}
void TGame::UnghostNearestCharacterToPlayer() // FUNCTION: SHH 0x101cc5a0
{
	ICharacter* pCharacter = GetNearestCharacterToCamera(true, false, false);
	if (pCharacter)
	{
		pCharacter->UnGhost();
	}
}

// TGame::UnghostAllCharacters
void TGame::UnghostAllCharacters() // FUNCTION: SHH 0x101cc5e0
{
	if (m_pManagerObject)
	{
		TArray<IObject *> dCharacter;

		TGO::List_GetNearObject(dCharacter, TProximity(), ICharacter::GetClassScriptDef(), true, 1, true);

		for (int i = 0; i < dCharacter.Length(); i++)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(dCharacter[i]);

			if (pCharacter && pCharacter->Ghosted())
				pCharacter->UnGhost();
		}
	}
}

void TGame::ToggleAllAICharsFreeze() // FUNCTION: SHH 0x101cc700 // Verify the dynamic AI flag toggle.
{
	IStandard->base.pIF->pDynamicParams->aiDisabled = !IStandard->base.pIF->pDynamicParams->aiDisabled;
}
void TGame::InterceptWarning(TWarningCategory category, const char* pDesc) // FUNCTION: SHH 0x101cc740
{
	EngineWarning(category, pDesc);

	if (IStandard->base.pIF->pRes->IsLoadComplete())
		TGO::UIMessage(pDesc, true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
}

void TGame::InterceptNetLog(const char* category, const char* pDesc) // FUNCTION: SHH 0x101cc7d0
{
	TNetwork::LogToConsole(category, pDesc);
}
bool TGame::InterceptAbort(const char* pDesc) // FUNCTION: SHH 0x101cc7f0
{
	return EngineAbort(pDesc);
}
void TGame::UpdateRenderEnabledStatus() // FUNCTION: SHH 0x101cc810
{

	if (!m_renderOptionsDirty)
		m_renderOptionsDirty = new TConRenderOptions();
	if (!(*m_renderOptionsDirty == IStandard->base.pIF->pDynamicParams->conRenderOptions))
	{
		*m_renderOptionsDirty = IStandard->base.pIF->pDynamicParams->conRenderOptions;

		TArray<IObject*>& dObjects = m_pManagerObject->QueryObjects();
		for (int i = 0; i < dObjects.Length(); i++)
			dObjects[i]->SetRenderEnabled(TGO::RenderEnabled(dObjects[i]));
	}



}

















bool TGame::InitGameInstance() // FUNCTION: SHH 0x101cc970
{
	m_pInteractiveMeshManager = TInteractiveMeshManager::GetSingleton();
	m_pUI = new TGameInterface();
	m_pNetworkManager = TGCoreInterface::GetGCoreInterface()->CreateNetworkManager();
	m_pDialogueEngine = new TDialogueEngine();
	m_pManager_Map = new TGameMapManager();

	SlayerFileSystem().m_platformDataFactory.Initialize();

	ASSERT(m_pNetworkManager);
	ASSERT(m_pDialogueEngine);

	TTimerManager::PushTimer(__FILE__, __LINE__, "GameConstructor");
	IFXHandleManager::LoadStringTable();

	if (!IStandard->base.pIF->pStaticParams->cutScene)
		IStandard->base.pIF->pDynamicParams->noCinematics = true;

	if (!m_renderOptionsDirty)
		m_renderOptionsDirty = new TConRenderOptions();

	IStandard->base.pIF->pDynamicParams->logMusic = IStandard->base.pIF->pStaticParams->logMusic;

	TGO::Init();

	float dCategoryBudget[11];
	TGCoreInterface::GetGCoreInterface()->QueryMemoryBudgets(dCategoryBudget, false, false);
	IStandard->base.pIF->Res()->RegisterGameTitleMemoryBudget(dCategoryBudget);

	TVariableSystem::GetInstance();
	TVariableSystem::PreCache(0);
	TVariableSystem::GetInstance()->LoadVariableDefinitions(0);

	{
		const char* japVarName = "JapaneseLanguage";
		TVariableDefinition varDef;
		if (TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral(japVarName).ToUlong(), varDef))
		{
			if (StrICmp(IStandard->base.pIF->pStaticParams->strLanguage.GetBufPtr(), "japanese") == 0)
				varDef.m_bValue = true;
			TVariableSystem::GetInstance()->UpdateGlobalVariable(varDef);
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("The variable '%s' was not found in the Variables.xml file.", japVarName));
		}
	}

	IStandard->base.pIF->pStaticParams->globalVariables.Empty();
	SetGameState(TGAMESTATE_MENU);




























	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "AIDatabaseLoad");
	TSurfaceEdgePropertyManager::CreateInstance();
	if (IncludePreCacheStep())
		TSurfaceEdgePropertyManager::GetInstance()->PreCache();
	TSurfaceEdgePropertyManager::GetInstance()->Init();

	TAIDatabaseMgr::GetInstance()->LoadAIData();
	TAIMgr::InitializeAI();

	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "PropertiesInit");
	Inst_Init();
	TScriptDef::ForEachScriptDef(AddSingletonsToInstanceContainer, 0, 0, 0);


	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "DebugInit");
	InitDebug();


	TTimerManager::PopTimer(__FILE__, __LINE__);
	if (IStandard->base.pIF->pStaticParams->useLiveMode)
		TGameNetDebugServer::GetInstance()->Init(35001);
	return true;
}


bool TGame::ShouldUseLoadingScreen() // FUNCTION: SHH 0x101ccfd0 // Verify null static-parameter handling and XML name test.
{
	if (IStandard->base.pIF->pStaticParams)
		return IStandard->base.pIF->pStaticParams->strLoadingScreenXmlName.Length() > 0;

	return false;
}
// TGame::StartLoadingScreenIfEnabled
bool TGame::StartLoadingScreenIfEnabled() // FUNCTION: SHH 0x101cd010
{
	bool bUseLoadingScreen = ShouldUseLoadingScreen();

	if (bUseLoadingScreen)
	{
		TGameLoadLog::SetEnabled(false);
		if (!_UI::ILoadingScreenManager::LoadingScreen_IsGameLoading())
		{
			_UI::ILoadingScreenManager::LoadingScreen_Start();
		}
	}
	else
	{
		TGameLoadLog::SetEnabled(IStandard->base.pIF->pStaticParams->strLoadingParams.Length() == 0);
	}

	return bUseLoadingScreen;
}

void TGame::PumpRendererForSynch(unsigned int nFrames) // FUNCTION: SHH 0x101cd080
{
	for (unsigned int unk1 = 0; unk1 < nFrames; unk1++)
	{
		if (!TGameLoadLog::m_enabled)
		{
			if (!_UI::ILoadingScreenManager::LoadingScreen_IsGameLoading())
			{
				TRndDisplayManager::Present();
			}
		}

		if (TGameLoadLog::m_enabled)
		{
			TGameLoadLog::Render();
		}
	}
}


bool TGame::LoadFirstMap() // FUNCTION: SHH 0x101cd0e0
{
	TFileName mapOut;
	if (IStandard->base.pIF->pStaticParams->levelName.Length() && !TManager_Base::ConvertMapName(IStandard->base.pIF->pStaticParams->levelName, mapOut))
	{
		if (BootToLauncher())
			return false;
		else
		{
			Abort(TErrorString("Map name '%s' is not valid!", IStandard->base.pIF->pStaticParams->levelName.GetBufPtr()));
			IStandard->base.pIF->pStaticParams->levelName = "";
		}
	}

	bool bUseLoadingThread = StartLoadingScreenIfEnabled();

	TGameLoadLog::Message("\t\tInitializing Audio Engine...", true, true);
	TSoundAPI::GetSingleton()->InitializeEngine();

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
	{
		TGameLoadLog::Message("\t\tLoading Global Resources...", false, true);
		IStandard->base.pIF->pRes->LoadAllResources(true);
	}

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->createPakMode.Length())
	{
		_UI::ILoadingScreenManager::LoadingScreen_Stop();
		TGameLoadLog::SetEnabled(true);
		TGameLoadLog::Clear();
	}

	Mem_PushCategory("Modulator tables", MEMORYGROUP_PROGRAMMING);
	TResource_Base* resource = IEngine()->pRes->PreCache("Effects\\tablemods.cmf", RESOURCETYPE_PARTICLE_MODULATORTABLES, 0);
	IEngine()->pRes->Lock(resource, 0);
	Mem_PopCategory("Modulator tables");

	TStartupParameters params;





	TString mapNameOnly(IStandard->base.pIF->pStaticParams->levelName);
	mapNameOnly.Path_GetName();
	params.pLoadMap = mapNameOnly.GetBufPtr();

	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Startup(params);

	if (params.pLoadMap && !params.pLoadMap[0])
		params.pLoadMap = 0;

	if (m_initMesh == -1)
		m_initMesh = 0;


























	if (params.loadShellMap)
	{
		TMapSequencer* pSeq = IEngine()->pMapSequencer;
		ASSERTMSG(pSeq, TErrorString("Couldn't load map sequencer, hence a shell level could not be found"));
		for (int i = 0; i < pSeq->dEntry.Length(); i++)
		{
			if (pSeq->dEntry[i].shell)
			{
				params.pLoadMap = pSeq->dEntry[i].mapName.GetBufPtr();
				break;
			}
		}
	}

	if (IEngine()->pMapSequencer && params.pLoadMap)
	{
		if (TGCoreInterface::GetGCoreInterface()->SetSequencerMap(params.pLoadMap, IStandard->base.pIF->pStaticParams->spawnIndex))
			IStandard->base.pIF->pStaticParams->objective = IEngine()->pMapSequencer->dEntry[IEngine()->pMapSequencer->GetIndexOfCurrentMap()].objective;
		else
			IStandard->base.pIF->pStaticParams->objective = "";

		m_initMesh = IStandard->base.pIF->pStaticParams->playerMesh;
		if (m_initMesh == -1 && IEngine()->pMapSequencer)
		{
			int idx = IEngine()->pMapSequencer->GetIndexOfCurrentMap();
			if (idx != -1)
				m_initMesh = IEngine()->pMapSequencer->dEntry[idx].meshIndex;
		}
	}

	TGCoreInterface::GetGCoreInterface()->InstanceInit();

	if (params.pLoadMap)
	{
		PreCacheGlobalBegin();
		if (IncludePreCacheStep())
		{
			TGameLoadLog::Message("Global PreCaching...", false, true);
			TGCoreInterface::GetGCoreInterface()->GlobalPreCache();
			TMovieSubtitleManager::PreCache();
			TScriptDef::ForEachScriptDef(AddSingletonsToInstanceContainer, 0, 0, 0);
			TGCoreInterface::GetGCoreInterface()->SortSingletonsForInit(m_dSingleton);
			if (IncludePreCacheStep())
			{
				TGO::GetCamera()->PreCache();
				for (int i = 0; i < m_dSingleton.Length(); i++)
				{
					char szBuffer[128];
					sprintf(szBuffer, "\t\tPrecaching %s", m_dSingleton[i]->GetName());
					TGameLoadLog::Message(szBuffer, true, true);
					m_dSingleton[i]->PreCache();
				}
			}
			TGameMapManager::PreCacheGlobalSpecialCases();
			if (!IncludePreCacheStep())
				TGameLoadLog::Message("Loading Global Resources...", false, true);
		}
		InitPersistentSystems();
		PreCacheGlobalEnd();
		OutputMemoryStats(false, true, false);
		CreateLevelHeap();
		OutputMemoryStats(true, true, false);

		TString outputMessage;
		Map_QueueChange(params.pLoadMap);
	}

	return true;
}




















// TGame::PreCacheGlobalBegin
bool TGame::PreCacheGlobalBegin() // FUNCTION: SHH 0x101cdaf0
{
	m_bInGlobalPrecache = true;
	return true;
}
// TGame::PreCacheGlobalEnd
bool TGame::PreCacheGlobalEnd() // FUNCTION: SHH 0x101cdb10
{
	IStandard->base.pIF->pRes->EndGlobalPreCachePhase();

	if (!IStandard->base.pIF->pStaticParams || IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
	{

		IStandard->base.pIF->pRes->LoadGlobalResources();
	}

	m_bInGlobalPrecache = false;
	return true;
}
// TGame::PreCacheBegin
bool TGame::PreCacheBegin() // FUNCTION: SHH 0x101cdba0
{
	return true;
}
// TGame::PreCacheEnd
bool TGame::PreCacheEnd() // FUNCTION: SHH 0x101cdbb0
{
	return true;
}










void TGame::InitPersistentSystems() // FUNCTION: SHH 0x101cdbc0
{
	TGameLoadLog::Message("Initializing Persistent Systems...", false, true);
	TGameLoadLog::Message("\t\tInitializing Physics...", true, true);
	physics::TPhysicsManager::Instance()->CreateWorld();
	physics::TPhysicsManager::Instance()->SetLowMemoryCallback(AttemptToFreePhysicsMemory);

	TTimerManager::PushTimer(__FILE__, __LINE__, "Weather_System_Init");
	g_pRndWeatherMgr->Init();
	TTimerManager::PopTimer(__FILE__, __LINE__);

	Mem_PushCategory("Facial Animation", MEMORYGROUP_SCRIPT_ANIMATION);
	TGameLoadLog::Message("\t\tPrecaching Facial Animation", true, true);
	TGameFacialAnimation::PreCache();
	TGameLoadLog::Message("Initializing Facial Animation", false, true);
	TGameFacialAnimation::InitData();
	Mem_PopCategory("Facial Animation");

	IStandard->base.pIF->pMovieSubtitleManager = TMovieSubtitleManager::Create();





	TTimerManager::PushTimer(__FILE__, __LINE__, "InitSingletons");
	if (gGame->m_pManagerObject)
	{
		TGameLoadLog::Message("\t\tInitializing Global Singletons...", true, true);
		for (int i = 0; i < m_dSingleton.Length(); i++)
		{
			gGame->m_pManagerObject->Add_Dynamic(m_dSingleton[i], false, true);
		}
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);

	Mem_PushCategory("InitPlayerCharacter", MEMORYGROUP_PROGRAMMING);
	TGameLoadLog::Message("\t\tInitializing Player Character...", true, true);
	if (TStandardPersistent* pPersistent = TStandardPersistent::Get(false))
		pPersistent->AddAndInit();
	Mem_PopCategory("InitPlayerCharacter");

	m_pManagerObject->ClearDeletableInstances();
}


struct TPathSystem;
struct TSceneResourceLoadData
{
	TArray<IInstance*> dInstance;
	TPathSystem* pPathSystem;
};
// FUNCTION: SHH 0x101de880 ??1TSceneResourceLoadData@@QAE@XZ
// FUNCTION: SHH 0x101de8a0 ??1TMapSetParameters@@QAE@XZ







bool TGame::DoMapLoad(const char* szMapName, TString* pOutputMessage, bool bLog) // STUB: SHH 0x101cdf40 // all 10570 bytes equal but the frame, 0x6dc vs 0x6d8: our m_dSingleton[i] site (line 4764) reserves 4 bytes for the size-rejected TArray::At that retail budget-starves (X360 _d reserves them like ours, so a PC-only statement changes the /Ob1 budget)
{
	IStandard->base.pIF->lpConsole->SetActive(false, false);
	m_pManager_Map->m_bReinitializing = true;
	IStandard->base.pIF->pDynamicParams->godMode = false;
	bool bUseLoadingThread = ShouldUseLoadingScreen();
	if (!bUseLoadingThread)
		TGameLoadLog::SetEnabled(true);
	else
		TGameLoadLog::SetEnabled(false);
	TString prevMapName;
	m_pManager_Map->Query_Name(prevMapName);
	TStartupParameters params;
	TString mapNameOnly(szMapName);
	mapNameOnly.Path_GetName();
	params.pLoadMap = szMapName;
	bool bMapChanged = m_bFirstLoad || StrICmp(szMapName, prevMapName.GetBufPtr()) != 0;
	if (!m_bFirstLoad)
	{
		m_pManagerObject->m_isMapUnloading = true;
		TSoundAPI::GetSingleton()->ShutdownEngine();
		DoMapUnload(mapNameOnly);
		Log("\t\tResetting Level Heap and Reporting Leaks...");
		TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_LOADING).Enter();
		TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_RENDER).Enter();
		TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_AUDIO).Enter();
		TIDString::OnMapUnload();
		TTimerManager::OnMapUnload();
		physics::OnMapUnload();
		SlayerFileSystem().m_pDiscAccessThreadResumeWork->Reset();
		while (SlayerFileSystem().IsDoingAsyncWork())
			Threading_Sleep(0.0f, false);
		FileSystemDiscAccess().OnMapUnload();
		SlayerFileSystem().m_platformDataFactory.OnMapUnload();
		SlayerFileSystem().m_pDiscAccessThreadResumeWork->Set();
		ResetLevelHeap();
		TTimerManager::OnHeapReset();
		TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_AUDIO).Exit();
		TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_RENDER).Exit();
		TCriticalSection::StdCriticalSection(STD_CRITSEC_HEAPSWITCH_LOADING).Exit();
		m_pManagerObject->OnHeapReset();
		m_pManagerObject->m_isMapUnloading = false;
		IAudioManager::GetSingleton()->OnHeapReset();
		TSoundAPI::GetSingleton()->InitializeEngine();
		TSoundAPI::GetSingleton()->SetMusicVolume(IStandard->base.pIF->pDynamicParams->soundVolumeMusic * m_musicScale);
		m_prevMusicScale = IStandard->base.pIF->pDynamicParams->soundVolumeMusic;
		TSoundAPI::GetSingleton()->SetSFXVolume(IStandard->base.pIF->pDynamicParams->soundVolumeFX * m_SFXScale);
		m_prevSFXScale = IStandard->base.pIF->pDynamicParams->soundVolumeFX;
		TSoundAPI::GetSingleton()->SetDialogueVolume(IStandard->base.pIF->pDynamicParams->soundVolumeVoice * m_VoiceScale);
		m_prevVoiceScale = IStandard->base.pIF->pDynamicParams->soundVolumeVoice;
		IAudioManager::GetSingleton()->OnMapLoad();
	}
	bool status = false;
	TFileName mapName;
	status = TManager_Base::ConvertMapName(szMapName, mapName);
	if (!status)
	{
		if (BootToLauncher())
		{
			return false;
		}
		else
		{

































































			ASSERTMSG(status, TErrorString("Map name '%s' couldn't be found.  Reloading previous map.", szMapName));
			TManager_Base::ConvertMapName(prevMapName.GetBufPtr(), mapName);
		}
	}
	const char* mapFileName = mapName.GetFile(REMOVE_EXT);
	if (IStandard->base.pIF->pStaticParams)
	{
		IStandard->base.pIF->pStaticParams->levelName = szMapName;
		IStandard->base.pIF->pStaticParams->strLevelName = szMapName;
	}
	TRndDeviceManager::OnMapLoad();
	if (bUseLoadingThread)
		StartLoadingScreenIfEnabled();
	Log(TString("==> Setting map to '%s'", mapName.GetFullFilePath()));
	char buffer[256];
	sprintf(buffer, "Setting Level %s...", mapFileName);
	if (IStandard->base.pIF->pStaticParams->setPackMode == 1)
		StrCat(buffer, "Using pack mode");
	TGameLoadLog::Message(buffer, false, true, TRGB(1.0f, 0.2f, 0.2f));
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
	{
		TGameLoadLog::Message("\t\tPreparing Level Pak", true, true);
		IStandard->base.pIF->pRes->InitPackMode(szMapName);
		TGameLoadLog::Message("\t\tLoading Level Resources", false, true);
		IStandard->base.pIF->pRes->LoadAllResources(false);
	}
	m_mapElapsed = 0.0f;




















	TTimerManager::PushTimer(__FILE__, __LINE__, "MapInit");
	if (!m_bFirstLoad)
	{
		for (int i = 0; i < m_dManager.Length(); i++)
			m_dManager[i]->Startup(params);
	}
	TGameManager::ReInit();





	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PushTimer(__FILE__, __LINE__, "MapInit2");
	m_mapElapsed = 0.0f;
	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_PreLoad();
	m_status.mapCompleted = false;
	TGameLoadLog::Message("\t\tLoading GameInfo", true, true);
	TGameInfoManager::GetSingleton();
	TGameLoadLog::Message("\t\tDeleting temporary instances", true, true);
	m_pManagerObject->ClearDeletableInstances();
	TGameLoadLog::Message("\t\tInit Streaming", true, true);
	IStandard->base.pIF->pStreamMgr->SetMap(szMapName);
	{
		const char* japVarName = "JapaneseLanguage";
		TVariableDefinition varDef;
		if (TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral(japVarName).ToUlong(), varDef))
		{
			if (StrICmp(IStandard->base.pIF->pStaticParams->strLanguage.GetBufPtr(), "japanese") == 0)
				varDef.m_bValue = true;
			TVariableSystem::GetInstance()->UpdateGlobalVariable(varDef);
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("The variable '%s' was not found in the Variables.xml file.", japVarName));
		}
	}
	TSceneResourceLoadData data;
	TTimerManager::SetTimer("MapSerialize");
	m_pManager_Map->m_isValid = true;
	m_pManager_Map->m_name = mapFileName;
	IStandard->base.pIF->pRes->BeginPreCaching();
	TSoundAPI::GetSingleton()->SetPreCaching(true);
	if (IStandard->base.pIF->pStaticParams->precacheCharacters)
		TGCoreInterface::GetGCoreInterface()->PrecacheCharacters();
































	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "MapInit3");
	if (IncludePreCacheStep())
	{
		for (int i = 0; i < m_dSingleton.Length(); i++)
			m_dSingleton[i]->PreCacheForLevelSpecificSingleton();
	}





	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PushTimer(__FILE__, __LINE__, "MapInit4");
	TGameLoadLog::Message("\t\tInitializing Weapons...", true, true);
	TWeaponManager::GetInstance()->PreCache();
	TWeaponManager::GetInstance()->Init();



	TTimerManager::PushTimer(__FILE__, __LINE__, "Weather_System_Init");
	g_pRndWeatherMgr->OnMapLoad();
	TTimerManager::PopTimer(__FILE__, __LINE__);
	TGameLoadLog::Message("Loading and PreCaching Instances...", false, true);
	TGameLoadLog::Message("\t\tGame Objects", true, true);
	Mem_PushCategory("SlayEd_SES", MEMORYGROUP_LEVEL_DESIGN);
	if (IStandard->base.pIF->pRes->QueryResourceExists(mapName, RESOURCETYPE_SLAYEDSCENE))
	{


		TTimerManager::PushTimer(__FILE__, __LINE__, "Lock_SES");
		TResource_Base* resource = IStandard->base.pIF->pRes->PreCache(mapName, RESOURCETYPE_SLAYEDSCENE, 0);
		IStandard->base.pIF->pRes->Lock(resource, NULL);
		if (!resource || !resource->m_pData)
		{
			m_pManager_Map->m_isValid = false;
			Abort(TErrorString("Couldn't find level map %s", mapFileName));
		}
		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
	else
	{
		m_pManager_Map->m_isValid = false;
	}
	Mem_PopCategory("SlayEd_SES");
	TGameMapManager::PreCacheLevelSpecialCases(mapFileName);
	if (IncludePreCacheStep())
		TStandardPersistent::Get(false)->PreCacheLevelSpecific();
	PreMapStart(params);
	if (IncludePreCacheStep())
	{
		TGameLoadLog::Message("Loading Level Resources...", false, true);
		IStandard->base.pIF->pRes->DonePreCaching();
		if (IStandard->base.pIF->pStaticParams->ExitAfterLoad)
			exit(0);
	}

















	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "MapInit6");
	if (!IncludePreCacheStep())
		IStandard->base.pIF->pRes->DonePreCaching();
	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_PreInit();
	TGameLoadLog::Message("\t\tInitializing NavMesh...", true, true);
	TString renderableSceneName(mapFileName);
	ILevelProperties* pLP = ILevelProperties::GetGlobalInstance();
	if (pLP && pLP->m_strMYSFile.Length())
	{
		renderableSceneName = pLP->m_strMYSFile;
		renderableSceneName.Path_GetName();
	}
	{
		TFileName navmeshfilename(renderableSceneName, LOWERCASE);
		navmeshfilename.SetExt("nvm");
		if (IStandard->base.pIF->pRes->QueryResourceExists(navmeshfilename, RESOURCETYPE_NAVMESH_DATA))
		{

















			TTimerManager::PushTimer(__FILE__, __LINE__, "Lock_NVM");
			IStandard->base.pIF->pRes->Lock(navmeshfilename, RESOURCETYPE_NAVMESH_DATA, 0);
			TTimerManager::PopTimer(__FILE__, __LINE__);
		}
		TNavMesh* pNM = TNavMesh::GetSingleton();
		if (pNM)
		{
			pNM->CacheBounds();
			pNM->LinkNavAreas();
		}
	}
	TGameLoadLog::Message("\t\tInitializing Instances...", true, true);
	if (m_bFirstLoad)
		gGame->m_pManager_Map->ManageMap_Initialize(mapName);
	else
		gGame->m_pManager_Map->ManageMap_ReInitialize();
	TStandardPersistent::Get(false)->InitLevelSpecific();








	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PushTimer(__FILE__, __LINE__, "MapInit7");
	if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->emulateStreaming) || !IStandard->base.pIF->pStreamMgr->ValidateStreamingScheme())
		IStandard->base.pIF->lpConsole->ShowDebugDisplay(TConsoleDebugDisplayStreaming::displayHandle, true);
	else
		IStandard->base.pIF->lpConsole->ShowDebugDisplay(TConsoleDebugDisplayStreaming::displayHandle, false);
	Mem_PushCategory("Scene", MEMORYGROUP_ENVIRONMENT_ART);
	TResource<TRndWorld> world;
	IStandard->base.pIF->pRes->GetResource(world, renderableSceneName, 0);
	TGameLoadLog::Message("Loading Render Scene...", false, true);
	IStandard->base.pIF->pRes->Lock(world);
	if (!world.IsPtrValid())
	{
		Mem_PopCategory("Scene");
		Abort(TErrorString("Couldn't find renderable map data %s", renderableSceneName.GetBufPtr()));
		return false;
	}
	TRndWorld::GetWorld() = world;
	if (world.IsPtrValid())
		m_pManagerObject->SetSectorCount(world->GetNumOfSectors());
	Mem_PopCategory("Scene");




















	TTimerManager::PushTimer(__FILE__, __LINE__, "FixInstancePointers");
	m_pManagerObject->FixupInstancePointers();
	TTimerManager::PopTimer(__FILE__, __LINE__);
	TMapSetParameters mapSetParams;
	mapSetParams.dObject = data.dInstance;
	mapSetParams.pMapName = szMapName;
	mapSetParams.pPreviousMapName = IStandard->base.pIF->pStaticParams->strPreviousLevelName.GetBufPtr();
	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_ManageInstances(mapSetParams);
	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_InstancesSet(mapSetParams);
	TTimerManager::SetTimer("PhysicsSetup");
	TGameLoadLog::Message("\t\tInitializing Physics World...", true, true);
	physics::world::Init(renderableSceneName);
	TStaticParams* pParams = IStandard->base.pIF->pStaticParams;
	TGameLoadLog::Message("\t\tInitializing FX...", true, true);
	LoadSpecialFX(false);
	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_PreInitInLevel();
	TAIMgr::WorldPostStart();
	bool bDestroyLoadingScreenThread = IStandard->base.pIF->pStaticParams->strLoadingScreenXmlName.Length() != 0;
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->testLoadAllStreamGroups)
	{
		if (bDestroyLoadingScreenThread)
		{
			_UI::ILoadingScreenManager::LoadingScreen_Stop();
			bDestroyLoadingScreenThread = false;
		}
		TGameLoadLog::Message("Testing Stream Groups...", true, true);
		TestLoadAllStreamGroups();
	}
	TGameLoadLog::Message("Loading Initial Stream Groups...", false, true);
	StartInitialStreamGroupLoading();
	TSoundAPI::GetSingleton()->SetPreCaching(false);
	TSoundAPI::GetSingleton()->StopLoadingMusic();
	TGameLoadLog::Message("Preparing Level...", false, true);
	if (pOutputMessage)
		*pOutputMessage = TString("Map changed to %s", mapName.GetFullFilePath());
	TTimerManager::SetTimer("InitInLevel");
	Mem_PushCategory("Initialize Game Objects", MEMORYGROUP_PROGRAMMING);
	TArray<IObject*>& dObject = m_pManagerObject->dObject.dObject;
	const int ObjectCount = dObject.Length();
	physics::SetAllocationMark(14);
	for (int pass = 0; pass < 2; pass++)
	{
		for (int i = 0; i < ObjectCount; i++)
		{
			if (!dObject[i]->Disabled() && !dObject[i]->WaitingForDeletion())
			{
				bool doInitInLevel = false;
				switch (pass)
				{
				case 0:
					if (!rtti_cast<IPointSpawnPlayer>(dObject[i]) && !rtti_cast<ICinematicLoader>(dObject[i]))
						doInitInLevel = true;
					break;
				case 1:
					if (rtti_cast<IPointSpawnPlayer>(dObject[i]) || rtti_cast<ICinematicLoader>(dObject[i]))
						doInitInLevel = true;
					break;
				default:





















































					ASSERT(FALSE);
				}
				if (doInitInLevel)
				{
					dObject[i]->GetScriptDef()->Begin_InitInLevel();
					m_pManagerObject->Push_Initializing(dObject[i]);
					int streamGroupIndex = IObject::GetStreamGroupIndexForObject(dObject[i]);
					IStandard->base.pIF->pRes->BeginStreamGroup(streamGroupIndex);
					dObject[i]->InitInLevel();
					IStandard->base.pIF->pRes->EndStreamGroup();
					m_pManagerObject->Pop_Initializing();
					dObject[i]->GetScriptDef()->EndTime_InitInLevel();
				}
			}
		}
	}
	physics::ClearAllocationMark();
	if (m_bFirstLoad)
		m_pManagerObject->Physics_GlobalEnable(true);
	else
		m_pManagerObject->Physics_GlobalReEnable(true);
	TGO::NetworkManager()->InitInLevel();
	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_PostInitInLevel();
	Mem_PopCategory("Initialize Game Objects");
	if (IStandard->base.pIF->pStaticParams->logMemory)
		gGame->m_pManagerObject->LogMemory();
	m_pManager_Map->m_pLevelProperties->InitLevelLoaded();
	TArray<IObject*>& dGroup = m_pManagerObject->QueryGroup(0x800);
	for (int i = 0; i < dGroup.Length(); i++)
	{
		if (!dGroup[i]->Disabled() && !dGroup[i]->WaitingForDeletion())
			dGroup[i]->InitLevelLoaded();
	}
	TTimerManager::SetTimer("MapFinalize");
	if (TStandardPersistent::Get(false))
		TStandardPersistent::Get(false)->FinishLoad();
	for (int i = 0; i < m_dManager.Length(); i++)
		m_dManager[i]->Map_Loaded(mapSetParams);
	if (IStandard->base.pIF->pStaticParams->strippedGraphics)
	{
		IStandard->base.pIF->pDynamicParams->conRenderOptions.lighting = false;
		IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity = 0;
		IStandard->base.pIF->pDynamicParams->conRenderOptions.hdr = false;
	}
	if (bDestroyLoadingScreenThread)
		_UI::ILoadingScreenManager::LoadingScreen_Stop();
	EndInitialStreamGroupLoading();
	TRndDeviceManager::SetGammaAdjustment(IStandard->base.pIF->pDynamicParams->gamma);
	SetGameState(TGAMESTATE_GAME);
	PostMapStart(params);
	m_pManager_Map->m_bReinitializing = false;
	Log("*******************");
	Log("* GAME IS RUNNING *");
	Log("*******************");
	m_pManager_Map->m_bReinitializing = false;
	IStandard->base.pIF->pRes->SetGameReinitializing(false);
	TGameLoadLog::Message("First Frame...", false, true, TRGB(0.2f, 0.2f, 1.0f));
	TGameLoadLog::Clear();
	TGameLoadLog::SetEnabled(false);
	if (IStandard->base.pIF->pStaticParams->relaunch)
	{
		IStandard->base.pIF->pDynamicParams->ScreenResWidth = IStandard->base.pIF->pStaticParams->reloadVidResWidth;
		IStandard->base.pIF->pDynamicParams->ScreenResHeight = IStandard->base.pIF->pStaticParams->reloadVidResHeight;
		IStandard->base.pIF->pDynamicParams->ScreenRefresh = IStandard->base.pIF->pStaticParams->reloadRefresh;
		IStandard->base.pIF->pDynamicParams->LowQualityShaders = IStandard->base.pIF->pStaticParams->reloadLowQualityShaders;
		IStandard->base.pIF->lpConsole->SaveVariables();
	}
	float fElapsed = 0.017f; // never read: the X360 _d build also stores it and passes the literal (R36)
	Render(false, false, 0.017f);
























































	TTimerManager::PopTimer(__FILE__, __LINE__);
	IStandard->base.pIF->pShellInterface->DisplayQueuedWarnings();
	physics::TPhysicsMemoryStats havokStats;
	physics::GetFixedMemoryStats(havokStats, false);
	TGameLoadLog::Message(TString("Havok Memory: %.2f MB Free, %.2f MB Used, %.2f MB Largest Block", havokStats.nFreeBytes / 1048576.0, havokStats.nUsedBytes / 1048576.0, havokStats.nLargestBlockBytes / 1048576.0).GetBufPtr(), false, true, TRGB(0.0f, 1.0f, 0.0f));
	m_bFirstLoad = false;
	return true;
}











// TGame::PreMapStart
bool TGame::PreMapStart(const TStartupParameters& params) // FUNCTION: SHH 0x101d0890
{



	unsigned int flags = 0;
	if (m_bFirstLoad)
		flags |= IObject::MAPFLAG_FIRSTMAP;
	for (unsigned int i = 0, size = m_dSingleton.Length(); i < size; i++)
	{

		m_dSingleton[i]->Singleton_OnMapEvent(params.pLoadMap, IObject::MAPEVENT_PreStart, flags);
	}
	TStandardPersistent::Get(false)->Singleton_OnMapEvent(params.pLoadMap, IObject::MAPEVENT_PreStart, flags);
	return true;
}



bool TGame::PostMapStart(const TStartupParameters& params) // FUNCTION: SHH 0x101d0950
{
	OutputMemoryStats(true, true, true);

	if (params.flagLoadComplete)
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "LoadComplete");


		IEngine()->pRes->SetLoadComplete();



		TTimerManager::PopTimer(__FILE__, __LINE__);
		TParticleGroupAssetTrack::OutputAll();
		TInstanceManagerLog::Execute();
	}

	if (m_levelLoadSound)
	{
		TSoundAPI::GetSingleton()->StopSound(m_levelLoadSound, 0);
		TSoundAPI::GetSingleton()->ReleaseHandle(m_levelLoadSound);
		m_levelLoadSound = 0;
	}

	if (params.pLoadMap)
	{
		TGameLoadLog::Message("Initial Tick...", false, true);
		FrameUpdate_Sound(0.0f);

		for (int i = 0; i < m_dManager.Length(); i++)
			m_dManager[i]->Map_PostInit();

		TArray<IObject*>& dObject = m_pManagerObject->QueryObjects();
		for (int i = 0; i < dObject.Length(); i++)
		{
			if (!dObject[i]->Disabled() && !dObject[i]->WaitingForDeletion())
			{
				dObject[i]->PreFirstFrame();
			}
		}

		TTimerManager::SetTimer("InitialTick");
		m_pManagerObject->Frame_Tick(0.5f);
	}

	unk1E8 = 0;
	IStandard->base.pIF->pDynamicParams->conRenderOptions.blendShapes = !IStandard->base.pIF->pStaticParams->disableBlendShapes;

	unsigned int flags = 0;
	if (m_bFirstLoad)
		flags |= IObject::MAPFLAG_FIRSTMAP;

	for (unsigned int iSingleton = 0, nSingleton = m_dSingleton.Length(); iSingleton < nSingleton; iSingleton++)
	{
		m_dSingleton[iSingleton]->Singleton_OnMapEvent(params.pLoadMap, IObject::MAPEVENT_PostStart, flags);
	}

	return true;
}

















// TGame::AttemptToFreePhysicsMemory
void TGame::AttemptToFreePhysicsMemory() // FUNCTION: SHH 0x101d0c60
{




	for (int i = gGame->m_pManagerObject->QueryObjects().Length() - 1; i >= 0; i--)
	{
		IObject* pObject = gGame->m_pManagerObject->QueryObjects().At(i);
		if (!pObject || pObject->WaitingForDeletion())
			continue;





		if (pObject->managerFlags & MANAGERFLAG_UNK100)
		{

			IObject* pPhysicsObject = pObject;

			if (pPhysicsObject->m_health.current == 0.0f || pPhysicsObject->m_health.isDead)
				gGame->m_pManagerObject->Delete(pPhysicsObject);
		}
	}




}

bool TGame::InitDebug() // FUNCTION: SHH 0x101d0d40
{

	TTimerManager::SetTimer("ConfigFiles");

	Mem_PushCategory("Console", MEMORYGROUP_PROGRAMMING);

	void* hDbgWnd;


	IStandard->base.pIF->lpConsole->Variables().AddVariable("inputstream", (int*)&IStandard->base.pIF->pDynamicParams->inputstream, "Player input stream", TGame::OnChangeInputStream, true, 0, 4);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("targetinputstream", &IStandard->base.pIF->pDynamicParams->dummy, "Set nearest character input stream", TGame::OnChangeTargetInputStream, false, 0, 4);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("togglestreams", &IStandard->base.pIF->pDynamicParams->dummy, "", TGame::ToggleStreams, false, INT_MIN + 2, INT_MAX);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("swap", &IStandard->base.pIF->pDynamicParams->dummy, "", TGame::SwapForAI, false, INT_MIN + 2, INT_MAX);

	IStandard->base.pIF->lpConsole->Variables().AddVariable("lowchoke", &IStandard->base.pIF->pDynamicParams->dummy, "Low audio choke point", TSoundAPI::SetLowHungerChoke, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("highchoke", &IStandard->base.pIF->pDynamicParams->dummy, "High audio choke point", TSoundAPI::SetHighHungerChoke, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("health", &IStandard->base.pIF->pDynamicParams->dummy, "Player health", ICharacter::SetPlayerHealth, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("maxhealth", &IStandard->base.pIF->pDynamicParams->dummy, "Player max health", ICharacter::SetPlayerMaxHealth, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("targethealth", &IStandard->base.pIF->pDynamicParams->dummy, "Set nearest character health", ICharacter::SetTargetHealth, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("targetmaxhealth", &IStandard->base.pIF->pDynamicParams->dummy, "Set nearest character health", ICharacter::SetTargetMaxHealth, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("unlimitedammo", &IStandard->base.pIF->pDynamicParams->dummy, "Player unlimited ammo", ICharacter::SetPlayerUnlimitedAmmo, false, INT_MIN + 2, INT_MAX);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("debugsprites", &IStandard->base.pIF->pDynamicParams->debugSprites, "Debug sprite rendering", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("watchscreenitem", &IStandard->base.pIF->pDynamicParams->debugWatchScreenItem, "The ScreenItem to Watch", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("forcecapsules", &IStandard->base.pIF->pDynamicParams->bDrawHavokCapsules, "Draw the defensive capsules", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawRagdoll", &IStandard->base.pIF->pDynamicParams->bDrawHavokRagdoll, "Draw the havok ragdoll", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("framecapture", &IStandard->base.pIF->pDynamicParams->animatedFrameCapture, 0, 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("light", &IStandard->base.pIF->pDynamicParams->preDynamicLight, 0, TGame::LightChange, true, 0.0f, 1.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("gameInfo", &IStandard->base.pIF->pDynamicParams->showGameplayInfo, "Show IPointGameplayInfo text", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("timeScale", &IStandard->base.pIF->pDynamicParams->timeScale, "Current time scale", TGame::TimeScaleChange, false, 0.0f, 2.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("InputDeadZone", (float*)&IStandard->base.pIF->pDynamicParams->dummy, "Set input dead zone", TCommandManager::SetDeadZone, false, -1.0e38f, 1.0e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("InputSaturationZone", (float*)&IStandard->base.pIF->pDynamicParams->dummy, "Set input saturation zone", TCommandManager::SetSaturationZone, false, -1.0e38f, 1.0e38f);

	IStandard->base.pIF->lpConsole->Commands().AddCommand("setbind", new TConsoleCommandSetBind());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("addbind", new TConsoleCommandAddBind());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("setconfig", new TConsoleCommandSetConfig());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("quit", new TConsoleCommandQuit());

	IStandard->base.pIF->lpConsole->Commands().AddCommand("e", new TConsoleCommandEvent());




	IStandard->base.pIF->lpConsole->Commands().AddCommand("spawn", new TConsoleCommandSpawn());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("delete", new TConsoleCommandDelete());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("s", new TConsoleCommandSpawn());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("rumble", new TConsoleCommandRumble());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("rumbleScale", new TConsoleCommandRumbleScale());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("condition", new TConsoleCommandTestCondition());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("kill", new TConsoleCommandKill());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("killall", new TConsoleCommandKillAll());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("changemap", new TConsoleCommandChangeMap());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("nextmap", new TConsoleCommandNextmap());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("reload", new TConsoleCommandReload());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("video", new TConsoleCommandVideo());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("say", new TConsoleCommandSay());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("watch", new TConsoleCommandWatch());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("cutscene", new TConsoleCommandCutscene());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("god", new TConsoleCommandGod());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("die", new TConsoleCommandDie());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("warp", new TConsoleCommandWarp());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("loginstances", new TConsoleCommandLogInstances());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("logmem", new TConsoleCommandLogMem());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("logobjectmem", new TConsoleCommandLogObjectMem());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("logCharMem", new TConsoleCommandLogCharMem());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("bugload", new TConsoleCommandBugload());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("bugsave", new TConsoleCommandBugsave());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("logclass", new TConsoleCommandLogClass());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("crash", new TConsoleCommandCrash());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("trans", new TConsoleTrans());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("transtarget", new TConsoleTransTarget());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("script", new TConsoleCommandExecuteScript());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("scripttarget", new TConsoleCommandExecuteScriptTarget());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("dismember", new TConsoleDismember());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("logstrings", new TConsoleLogStrings());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("profile", new TConsoleProfile());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("moveto", new TConsoleMoveto());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("lockstream", new TConsoleLockStream());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("setprop", new TConsoleCommandSetProp());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("trigger", new TConsoleCommandTrigger());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("playcin", new TConsoleCommnadPlaycin());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("loganimstate", new TConsoleCommandAnimState());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("funcprofile", new TConsoleCommandStartFunctionProfiler());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("fastcap", new TConsoleCommandFastCAP());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("netSimulator", new TConsoleCommandNetSimulator());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("reloadtable", new TConsoleCommandReloadTable());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("reloadweapon", new TConsoleCommandReloadWeapon());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("reloadcameras", new TConsoleCommandReloadCameras());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("reloadai", new TConsoleCommandReloadAI());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("netChat", new TConsoleCommandNetChat());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("face", new TConsoleFace());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("writevariables", new TConsoleCommandVariableOutput());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("setcameraframe", new TConsoleCommandSetCameraFrame());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("wound", new TConsoleCommandWound());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("reloadpackage", new TConsoleCommandReloadPackage());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("reverbpreset", new TConsoleCommandReverbPreset());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("reloadmap", new TConsoleCommandReloadMap());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("interrupt", new TConsoleCommandIMSInterrupt());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("imsgenscriptbind", new TConsoleCommandIMSGenScriptBind());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("SequenceEditor", new TConsoleCommandStartSequenceEditor());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("AddAmmoToWeapon", new TConsoleCommandAddAmmoToWeapon());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("tick", new TConsoleCommandTick());
	IStandard->base.pIF->lpConsole->Commands().AddCommand("ghost", new TConsoleCommandGhost());




	TGCoreInterface::GetGCoreInterface()->InitConsole();








	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Standard", new TConsoleDebugDisplayStandard(), DBGWFLAG_SIZE_FITCONTENT, DIK_F2, false, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Sleep", new TConsoleDebugDisplaySleep(), DBGWFLAG_SIZE_FITCONTENT, DIK_F2, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 388, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("LightTime", new TConsoleDebugDisplayLightTime(), DBGWFLAG_SIZE_FITCONTENT, DIK_F2, true, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Timer", new TConsoleDebugDisplayTimer(), DBGWFLAG_SIZE_FITCONTENT, DIK_F3, false, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("AnimationInfo", new TConsoleDebugDisplayBoneUpdateInfo(), DBGWFLAG_SIZE_FITCONTENT, DIK_A, true, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Statistics", new TConsoleDebugDisplayStatistics(), DBGWFLAG_SIZE_FITCONTENT, DIK_F4, false, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 388, 120);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("SimpleDebugInfo", new TConsoleSimpleDebugDisplayDebugInfo(), DBGWFLAG_SIZE_FITCONTENT, DIK_F10, false, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 288, 120);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Spawn", new TConsoleDebugDisplaySpawner(), DBGWFLAG_SIZE_FITCONTENT, DIK_F5, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("AIInfo", new TConsoleDebugDisplayAIInfo(), DBGWFLAG_SIZE_FITCONTENT, DIK_F8, false, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 10, 10);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Traces", new TConsoleDebugDisplayTrace(), DBGWFLAG_SIZE_FITCONTENT, DIK_T, true, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 10, 10);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("ParticleInstanceTime", new TConsoleDebugDisplayParticleProfile(), DBGWFLAG_SIZE_FITCONTENT, DIK_Y, true, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 10, 10);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("FacialAnimation", new TConsoleDebugDisplayFacialAnimation(), DBGWFLAG_SIZE_FITCONTENT, DIK_F4, true, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("LayeredAnimations", new TConsoleLayeredAnimationDebugInfo(), DBGWFLAG_SIZE_FITCONTENT, DIK_F9, false, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 10, 10);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("ActiveCharacters", new TConsoleDebugDisplayActiveCharacters(), DBGWFLAG_SIZE_FITCONTENT, DIK_F4, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 20, 20);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Gamma", new TConsoleDebugDisplayGamma(), DBGWFLAG_SIZE_FITCONTENT, DIK_P, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 20, 20);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Network", new TConsoleDebugDisplayNetwork(), DBGWFLAG_SIZE_FITCONTENT, DIK_F6, false, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("ScriptTime", new TConsoleDebugDisplayScriptTime(), DBGWFLAG_SIZE_FITCONTENT, DIK_F9, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("ScriptFunctionTime", new TConsoleDebugDisplayScriptFuncTime(), DBGWFLAG_SIZE_FITCONTENT, DIK_D, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("GenericFunctionTime", new TConsoleDebugDisplayGenericFuncTime(), DBGWFLAG_SIZE_FITCONTENT, DIK_L, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("RenderTime", new TConsoleDebugDisplayRenderTime(), DBGWFLAG_SIZE_FITCONTENT, DIK_F10, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("TickTime", new TConsoleDebugDisplayTickTime(), DBGWFLAG_SIZE_FITCONTENT, DIK_F11, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("AIPlanner", new TConsoleDebugDisplayGOAP(), DBGWFLAG_SIZE_FITCONTENT, DIK_Q, false, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("User Interface", new TConsoleDebugDisplayUserInterface(), DBGWFLAG_SIZE_FITCONTENT, DIK_U, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Inventory", new TConsoleDebugDisplayInventory(), DBGWFLAG_SIZE_FITCONTENT, DIK_I, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("CharPhysicsTime", new TConsoleDebugDisplayCharPhysics(), DBGWFLAG_SIZE_FITCONTENT, DIK_F8, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("CinematicEvents", new TConsoleDebugDisplayCinematicEvents(), DBGWFLAG_SIZE_FITCONTENT, DIK_F11, false, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("DialogLoadTime", new TConsoleDebugDisplayDialogLoad(), DBGWFLAG_SIZE_FITCONTENT, DIK_Z, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Reactions", new TConsoleDebugDisplayReaction(), DBGWFLAG_SIZE_FITCONTENT, DIK_R, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Sound", new TConsoleDebugDisplaySound(), DBGWFLAG_SIZE_FITCONTENT, DIK_S, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Input", new TConsoleDebugInput(), DBGWFLAG_SIZE_FITCONTENT, DIK_N, false, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Music", new TConsoleDebugDisplayMusic(), DBGWFLAG_SIZE_FITCONTENT, DIK_M, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Physics", physics::CreatePerformanceDebugDisplay(), DBGWFLAG_SIZE_FITCONTENT, DIK_H, true, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("ProfileMeshes", new TConsoleDebugDisplayProfileMeshes(), DBGWFLAG_SIZE_FITCONTENT, DIK_P, true, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Cinematics", new TConsoleDebugDisplayCinematics(), DBGWFLAG_SIZE_FITCONTENT, DIK_X, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Triggers", new TConsoleDebugDisplayTrigger(), DBGWFLAG_SIZE_FITCONTENT, DIK_T, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 320, 240);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Cameras", new TConsoleDebugDisplayCamera(), DBGWFLAG_SIZE_FITCONTENT, DIK_A, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 240);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("CameraControls", new TConsoleDebugDisplayCameraControl(), DBGWFLAG_SIZE_FITCONTENT, DIK_APOSTROPHE, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Character Managers", new TConsoleDebugDisplayCharacterManager(), DBGWFLAG_SIZE_FITCONTENT, DIK_APOSTROPHE, false, true);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("ActiveFX", new TConsoleDebugDisplayActiveFX(), DBGWFLAG_SIZE_FITCONTENT, DIK_J, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Damage", new TConsoleDebugDisplayDamage(), DBGWFLAG_SIZE_FITCONTENT, DIK_F6, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Chunks", new TConsoleDebugDisplayChunks(), DBGWFLAG_SIZE_FITCONTENT, DIK_O, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 240);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Dialogue", new TConsoleDebugDisplayDialogue(), DBGWFLAG_SIZE_FITCONTENT, DIK_Y, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("HeadTracking", new TConsoleDebugDisplayHeadTracking(), DBGWFLAG_SIZE_FITCONTENT, DIK_F, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("StreamCinematics", new TConsoleDebugDisplayStreamCinematic(), DBGWFLAG_SIZE_FITCONTENT, DIK_C, true, true);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Collision", new TConsoleDebugDisplayCollision(), DBGWFLAG_SIZE_FITCONTENT, DIK_C, false, true);

	hDbgWnd = TConsoleDebugDisplayStreaming::displayHandle = IStandard->base.pIF->lpConsole->AddDebugDisplay("Streaming", new TConsoleDebugDisplayStreaming(), DBGWFLAG_SIZE_FITCONTENT, DIK_L, true, true);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("PlatformMemory", new TConsoleDebugSKUMemory(), DBGWFLAG_SIZE_FITCONTENT, DIK_Z, true, true);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("GPUPerformance", new TConsoleDebugGPUPerfTracking(), DBGWFLAG_SIZE_FITCONTENT, DIK_G, true, true);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Animated Cam", new TConsoleDebugDisplayAnimatedCamera(), DBGWFLAG_SIZE_FITCONTENT, DIK_G, true, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Memory", new TConsoleDebugDisplayMemory(), DBGWFLAG_SIZE_FITCONTENT, DIK_F5, false, false);
	IStandard->base.pIF->lpConsole->MoveDebugDisplay(hDbgWnd, 0, 0);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("FX Adjustment", new TSpecialFXConsoleDisplay(), DBGWFLAG_SIZE_FITCONTENT, DIK_A, false, true);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Bone Groups", new TBoneGroupConsoleDisplay(), DBGWFLAG_SIZE_FITCONTENT, DIK_F, false, true);

	hDbgWnd = IStandard->base.pIF->lpConsole->AddDebugDisplay("Cheats", TControllerCheatDisplay::Instance(), DBGWFLAG_SIZE_FITCONTENT, 0, false, false);

	IStandard->base.pIF->lpConsole->ExecFile("binds_pc_mjs", false);
	IStandard->base.pIF->lpConsole->ExecFile("bindcfgs_pc", false);
	IStandard->base.pIF->lpConsole->ScriptStartup();
	Mem_PopCategory("Console");
	return true;
}
































































































































































































































#include "StdDynArray.hpp"
#include "IPoint.h"
#include "StdRTTI.h"
#include "../GScriptCore/ScriptBind.h"
#include "Manager_Base.h"
#include "StdSequenceOptimizers.hpp"
#include "../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "../../Slayer/StdGlobal/StdMapSequencer.h"
#include "GOTypes.h"
#include "GameConsoleDebugDisplays.h"

struct IInstance;
struct TResource_Base;
struct TString;
struct TManager_Base;
struct IObject;
struct ISectorInfo;
struct TRTTI;
struct TInteractiveMeshScriptBind;

// FUNCTION: SHH 0x101e2420 ??0?$TArray@PAUIInstance@@@@QAE@XZ
template TArray<IInstance*>::TArray();
// FUNCTION: SHH 0x101e24a0 ??1?$TArray@PAUIInstance@@@@UAE@XZ
template TArray<IInstance*>::~TArray();
// FUNCTION: SHH 0x101e2670 ?OnHeapSwitch@?$TArray@PAUIInstance@@@@UAEXXZ
template void TArray<IInstance*>::OnHeapSwitch();
// FUNCTION: SHH 0x101e26b0 ?OnHeapReset@?$TArray@PAUIInstance@@@@UAEXXZ
template void TArray<IInstance*>::OnHeapReset();
// FUNCTION: SHH 0x101e2770 ??0?$TArray@PAUTResource_Base@@@@QAE@XZ
template TArray<TResource_Base*>::TArray();
// FUNCTION: SHH 0x101e27f0 ??1?$TArray@PAUTResource_Base@@@@UAE@XZ
template TArray<TResource_Base*>::~TArray();
// FUNCTION: SHH 0x101e28e0 ?Clear@?$TArray@PAUTResource_Base@@@@QAEXXZ
template void TArray<TResource_Base*>::Clear();
// FUNCTION: SHH 0x101e2960 ?OnHeapSwitch@?$TArray@PAUTResource_Base@@@@UAEXXZ
template void TArray<TResource_Base*>::OnHeapSwitch();
// FUNCTION: SHH 0x101e29a0 ?OnHeapReset@?$TArray@PAUTResource_Base@@@@UAEXXZ
template void TArray<TResource_Base*>::OnHeapReset();
// FUNCTION: SHH 0x101e2a60 ??0?$TArray@PAUTString@@@@QAE@XZ
template TArray<TString*>::TArray();
// FUNCTION: SHH 0x101e2ae0 ??1?$TArray@PAUTString@@@@UAE@XZ
template TArray<TString*>::~TArray();
// FUNCTION: SHH 0x101e2bd0 ?Clear@?$TArray@PAUTString@@@@QAEXXZ
template void TArray<TString*>::Clear();
// FUNCTION: SHH 0x101e2c50 ?OnHeapSwitch@?$TArray@PAUTString@@@@UAEXXZ
template void TArray<TString*>::OnHeapSwitch();
// FUNCTION: SHH 0x101e2c90 ?OnHeapReset@?$TArray@PAUTString@@@@UAEXXZ
template void TArray<TString*>::OnHeapReset();
// FUNCTION: SHH 0x101e2d50 ??0?$TArray@PAUTManager_Base@@@@QAE@XZ
template TArray<TManager_Base*>::TArray();
// FUNCTION: SHH 0x101e2dd0 ??1?$TArray@PAUTManager_Base@@@@UAE@XZ
template TArray<TManager_Base*>::~TArray();
// FUNCTION: SHH 0x101e2ec0 ?OnHeapSwitch@?$TArray@PAUTManager_Base@@@@UAEXXZ
template void TArray<TManager_Base*>::OnHeapSwitch();
// FUNCTION: SHH 0x101e2f00 ?OnHeapReset@?$TArray@PAUTManager_Base@@@@UAEXXZ
template void TArray<TManager_Base*>::OnHeapReset();
// FUNCTION: SHH 0x101e2fc0 ?Add@?$TArray@PAUTManager_Base@@@@QAEHABQAUTManager_Base@@@Z
template int TArray<TManager_Base*>::Add(TManager_Base* const&);
// FUNCTION: SHH 0x101e3120 ?Contains@?$TArray@PAUIObject@@@@QBE_NABQAUIObject@@@Z
template bool TArray<IObject*>::Contains(IObject* const&)const ;
// FUNCTION: SHH 0x101e3180 ?Reset@?$TArray@PAUISectorInfo@@@@QAEXXZ
template void TArray<ISectorInfo*>::Reset();
// FUNCTION: SHH 0x101e5a60 ??$rtti_cast@UIPointSpawnPlayer@@@@YAPAUIPointSpawnPlayer@@PAUTRTTI@@@Z
template IPointSpawnPlayer* rtti_cast<IPointSpawnPlayer>(TRTTI*);
// FUNCTION: SHH 0x101e5dc0 ?Reset@?$TArray@PAUIInstance@@@@QAEXXZ
template void TArray<IInstance*>::Reset();
// FUNCTION: SHH 0x101e5f00 ?Add@?$TArray@PAUIInstance@@@@QAEHABQAUIInstance@@@Z
template int TArray<IInstance*>::Add(IInstance* const&);
// FUNCTION: SHH 0x101e6060 ?Erase@?$TArray@PAUIInstance@@@@QAEXPAPAUIInstance@@0@Z
template void TArray<IInstance*>::Erase(IInstance**, IInstance**);
// FUNCTION: SHH 0x101e6140 ?At@?$TArray@PAUTResource_Base@@@@QAEAAPAUTResource_Base@@H@Z
template TResource_Base*& TArray<TResource_Base*>::At(int);
// FUNCTION: SHH 0x101e6230 ?Clear@?$TArray@PAUTManager_Base@@@@QAEXXZ
template void TArray<TManager_Base*>::Clear();
// FUNCTION: SHH 0x101e62b0 ?At@?$TArray@PAUTManager_Base@@@@QAEAAPAUTManager_Base@@H@Z
template TManager_Base*& TArray<TManager_Base*>::At(int);
// FUNCTION: SHH 0x101e63a0 ?Expand@?$TArray@PAUTManager_Base@@@@AAEXH@Z
template void TArray<TManager_Base*>::Expand(int);
// FUNCTION: SHH 0x101e6440 ?MoveToNewBuffer@?$TArray@PAUTManager_Base@@@@AAEXXZ
template void TArray<TManager_Base*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101e82c0 ?Expand@?$TArray@PAUIInstance@@@@AAEXH@Z
template void TArray<IInstance*>::Expand(int);
// FUNCTION: SHH 0x101e8360 ?MoveToNewBuffer@?$TArray@PAUIInstance@@@@AAEXXZ
template void TArray<IInstance*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101e8410 ??$Add@PBQAUIInstance@@@?$TArray@PAUIInstance@@@@QAEXPBQAUIInstance@@0@Z
template void TArray<IInstance*>::Add<IInstance* const*>(IInstance* const*, IInstance* const*);
// FUNCTION: SHH 0x101e8450 ?SetAllocLength@?$TArray@PAUTManager_Base@@@@QAEXH@Z
template void TArray<TManager_Base*>::SetAllocLength(int);
// FUNCTION: SHH 0x101e8600 ?Allocate@?$TArray@PAUTManager_Base@@@@CAPAPAUTManager_Base@@H@Z
template TManager_Base** TArray<TManager_Base*>::Allocate(int);
// FUNCTION: SHH 0x101e9970 ?SetAllocLength@?$TArray@PAUIInstance@@@@QAEXH@Z
template void TArray<IInstance*>::SetAllocLength(int);
// FUNCTION: SHH 0x101e9b20 ?Allocate@?$TArray@PAUIInstance@@@@CAPAPAUIInstance@@H@Z
template IInstance** TArray<IInstance*>::Allocate(int);
// FUNCTION: SHH 0x101e9b70 ?Erase@?$TArray@PAUTManager_Base@@@@QAEXPAPAUTManager_Base@@0@Z
template void TArray<TManager_Base*>::Erase(TManager_Base**, TManager_Base**);
// FUNCTION: SHH 0x101e5b40 ??_G?$TArray@PAUIInstance@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5b80 ??_E?$TArray@PAUTResource_Base@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5bc0 ??_E?$TArray@PAUTString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5c00 ??_G?$TArray@PAUTManager_Base@@@@UAEPAXI@Z



// FUNCTION: SHH 0x101e3bc0 ??0?$TArray@UTScriptBind@@@@QAE@XZ
template TArray<TScriptBind>::TArray();
// FUNCTION: SHH 0x101e3c40 ??1?$TArray@UTScriptBind@@@@UAE@XZ
template TArray<TScriptBind>::~TArray();
// FUNCTION: SHH 0x101e3d60 ?OnHeapSwitch@?$TArray@UTScriptBind@@@@UAEXXZ
template void TArray<TScriptBind>::OnHeapSwitch();
// FUNCTION: SHH 0x101e3da0 ?OnHeapReset@?$TArray@UTScriptBind@@@@UAEXXZ
template void TArray<TScriptBind>::OnHeapReset();
// FUNCTION: SHH 0x101e4be0 ??$ClearAndDelete@U?$TArray@PAUTManager_Base@@@@@@YAXAAU?$TArray@PAUTManager_Base@@@@@Z
template void ClearAndDelete<TArray<TManager_Base*> >(TArray<TManager_Base*>&);
// FUNCTION: SHH 0x101ec1c0 ??1?$TArray@UTInteractiveMeshScriptBind@@@@UAE@XZ
template TArray<TInteractiveMeshScriptBind>::~TArray();
// FUNCTION: SHH 0x101ec2c0 ?OnHeapSwitch@?$TArray@UTInteractiveMeshScriptBind@@@@UAEXXZ
template void TArray<TInteractiveMeshScriptBind>::OnHeapSwitch();
// FUNCTION: SHH 0x101ec300 ?OnHeapReset@?$TArray@UTInteractiveMeshScriptBind@@@@UAEXXZ
template void TArray<TInteractiveMeshScriptBind>::OnHeapReset();
// FUNCTION: SHH 0x101ec410 ??$Destroy@PAUTInteractiveMeshScriptBind@@@opt@@YAXPAUTInteractiveMeshScriptBind@@0@Z
template void opt::Destroy<TInteractiveMeshScriptBind*>(TInteractiveMeshScriptBind*, TInteractiveMeshScriptBind*);
// FUNCTION: SHH 0x101e5d80 ??_G?$TArray@UTScriptBind@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e98e0 ??_GTScriptBind@@QAEPAXI@Z // Verify the deleting destructor emitted by the script-bind array.
// FUNCTION: SHH 0x101ec3d0 ??_G?$TArray@UTInteractiveMeshScriptBind@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5e70 ?Add@?$TArray@PAUIInstance@@@@QAEXABU1@@Z
template void TArray<IInstance*>::Add(TArray<IInstance*> const&);
// FUNCTION: SHH 0x101e2590 ??4?$TArray@PAUIInstance@@@@QAEAAU0@ABU0@@Z
template TArray<IInstance*>& TArray<IInstance*>::operator=(TArray<IInstance*> const&);

// FUNCTION: SHH 0x101e4080 ??1?$TArray@UTAttachment@TMeshAttachmentInfo@@@@UAE@XZ
template TArray<TMeshAttachmentInfo::TAttachment>::~TArray();
// FUNCTION: SHH 0x101e4180 ?OnHeapSwitch@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@UAEXXZ
template void TArray<TMeshAttachmentInfo::TAttachment>::OnHeapSwitch();
// FUNCTION: SHH 0x101e41c0 ?OnHeapReset@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@UAEXXZ
template void TArray<TMeshAttachmentInfo::TAttachment>::OnHeapReset();
// FUNCTION: SHH 0x101e44f0 ??0?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAE@XZ
template TArray<TMeshCapsuleInfo::TCapsule>::TArray();
// FUNCTION: SHH 0x101e4570 ??1?$TArray@UTCapsule@TMeshCapsuleInfo@@@@UAE@XZ
template TArray<TMeshCapsuleInfo::TCapsule>::~TArray();
// FUNCTION: SHH 0x101e4670 ?OnHeapSwitch@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@UAEXXZ
template void TArray<TMeshCapsuleInfo::TCapsule>::OnHeapSwitch();
// FUNCTION: SHH 0x101e46b0 ?OnHeapReset@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@UAEXXZ
template void TArray<TMeshCapsuleInfo::TCapsule>::OnHeapReset();
// FUNCTION: SHH 0x101e64f0 ??0?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAE@XZ
template TArray<TMeshAttachmentInfo::TAttachment>::TArray();
// FUNCTION: SHH 0x101e6570 ??$Destroy@PAUTAttachment@TMeshAttachmentInfo@@@opt@@YAXPAUTAttachment@TMeshAttachmentInfo@@0@Z
template void opt::Destroy<TMeshAttachmentInfo::TAttachment*>(TMeshAttachmentInfo::TAttachment*, TMeshAttachmentInfo::TAttachment*);
// FUNCTION: SHH 0x101e6620 ??$Destroy@PAUTCapsule@TMeshCapsuleInfo@@@opt@@YAXPAUTCapsule@TMeshCapsuleInfo@@0@Z
template void opt::Destroy<TMeshCapsuleInfo::TCapsule*>(TMeshCapsuleInfo::TCapsule*, TMeshCapsuleInfo::TCapsule*);
// FUNCTION: SHH 0x101e66d0 ?At@?$TArray@UTEntry@TMapSequencer@@@@QAEAAUTEntry@TMapSequencer@@H@Z
template TMapSequencer::TEntry& TArray<TMapSequencer::TEntry>::At(int);

// FUNCTION: SHH 0x101e5c40 ??_G?$TArray@UTAttachment@TMeshAttachmentInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5c80 ??_G?$TArray@UTCapsule@TMeshCapsuleInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x101e3230 ?Clear@?$TArray@UTTriggerInfo@@@@QAEXXZ
template void TArray<TTriggerInfo>::Clear();
// FUNCTION: SHH 0x101e32e0 ??0?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@QAE@XZ
template TArray<TConsoleDebugDisplaySpawner::TObject>::TArray();
// FUNCTION: SHH 0x101e3360 ??1?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@UAE@XZ
template TArray<TConsoleDebugDisplaySpawner::TObject>::~TArray();
// FUNCTION: SHH 0x101e3470 ?OnHeapSwitch@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@UAEXXZ
template void TArray<TConsoleDebugDisplaySpawner::TObject>::OnHeapSwitch();
// FUNCTION: SHH 0x101e34b0 ?OnHeapReset@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@UAEXXZ
template void TArray<TConsoleDebugDisplaySpawner::TObject>::OnHeapReset();
// FUNCTION: SHH 0x101e3590 ?Reset@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@QAEXXZ
template void TArray<TConsoleDebugDisplayDamage::TDamageInfo>::Reset();
// FUNCTION: SHH 0x101e3660 ??0?$TArray@UTShowInfo@@@@QAE@XZ
template TArray<TShowInfo>::TArray();
// FUNCTION: SHH 0x101e36e0 ??1?$TArray@UTShowInfo@@@@UAE@XZ
template TArray<TShowInfo>::~TArray();
// FUNCTION: SHH 0x101e37f0 ?OnHeapSwitch@?$TArray@UTShowInfo@@@@UAEXXZ
template void TArray<TShowInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x101e3830 ?OnHeapReset@?$TArray@UTShowInfo@@@@UAEXXZ
template void TArray<TShowInfo>::OnHeapReset();
// FUNCTION: SHH 0x101e3910 ??0?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@QAE@XZ
template TArray<TConsoleDebugDisplayTrace::TTraceInfo>::TArray();
// FUNCTION: SHH 0x101e3990 ??1?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@UAE@XZ
template TArray<TConsoleDebugDisplayTrace::TTraceInfo>::~TArray();
// FUNCTION: SHH 0x101e3aa0 ?OnHeapSwitch@?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@UAEXXZ
template void TArray<TConsoleDebugDisplayTrace::TTraceInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x101e3ae0 ?OnHeapReset@?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@UAEXXZ
template void TArray<TConsoleDebugDisplayTrace::TTraceInfo>::OnHeapReset();

// FUNCTION: SHH 0x101e5cc0 ??_G?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5d00 ??_G?$TArray@UTShowInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101e5d40 ??_E?$TArray@UTTraceInfo@TConsoleDebugDisplayTrace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101ea420 ??0?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@QAE@XZ
template TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::TArray();
// FUNCTION: SHH 0x101ea4a0 ??1?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@UAE@XZ
template TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::~TArray();
// FUNCTION: SHH 0x101ea590 ?OnHeapSwitch@?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@UAEXXZ
template void TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::OnHeapSwitch();
// FUNCTION: SHH 0x101ea5d0 ?OnHeapReset@?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@UAEXXZ
template void TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::OnHeapReset();
// FUNCTION: SHH 0x101ea800 ??_E?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101eb070 ?Add@?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@QAEHABQAUTWeatherTextures@TSpecialFXXMLPreCacher@@@Z
template int TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::Add(TSpecialFXXMLPreCacher::TWeatherTextures* const&);
// FUNCTION: SHH 0x101eb1d0 ?At@?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@QAEAAPAUTWeatherTextures@TSpecialFXXMLPreCacher@@H@Z
template TSpecialFXXMLPreCacher::TWeatherTextures*& TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::At(int);
// FUNCTION: SHH 0x101eb2c0 ?Expand@?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@AAEXH@Z
template void TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::Expand(int);
// FUNCTION: SHH 0x101eb360 ?MoveToNewBuffer@?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@AAEXXZ
template void TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101ebb80 ?SetAllocLength@?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@QAEXH@Z
template void TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::SetAllocLength(int);
// FUNCTION: SHH 0x101ebd30 ?Allocate@?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@CAPAPAUTWeatherTextures@TSpecialFXXMLPreCacher@@H@Z
template TSpecialFXXMLPreCacher::TWeatherTextures** TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::Allocate(int);
// FUNCTION: SHH 0x101ec0e0 ?Erase@?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@QAEXPAPAUTWeatherTextures@TSpecialFXXMLPreCacher@@0@Z
template void TArray<TSpecialFXXMLPreCacher::TWeatherTextures*>::Erase(TSpecialFXXMLPreCacher::TWeatherTextures**, TSpecialFXXMLPreCacher::TWeatherTextures**);

// FUNCTION: SHH 0x101e5ad0 ??$rtti_cast@UICinematicLoader@@@@YAPAUICinematicLoader@@PAUTRTTI@@@Z // Verify the emitted RTTI cast.
template ICinematicLoader* rtti_cast<ICinematicLoader>(TRTTI*);

// Console command and debug display methods emitted by GameExec.obj:
// FUNCTION: SHH 0x101de8c0 ?GetUsage@TConsoleCommand@@UBEABUTString@@XZ
// FUNCTION: SHH 0x101de8e0 ?GetCompletions@TConsoleCommand@@UAEXPADPAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH 0x101de8f0 ?GetDescription@TConsoleCommandSetBind@@UBEPBDXZ
// FUNCTION: SHH 0x101de910 ?GetDescription@TConsoleCommandAddBind@@UBEPBDXZ
// FUNCTION: SHH 0x101de930 ?GetDescription@TConsoleCommandSetConfig@@UBEPBDXZ
// FUNCTION: SHH 0x101de950 ?GetDescription@TConsoleCommandQuit@@UBEPBDXZ
// FUNCTION: SHH 0x101de970 ?GetDescription@TConsoleCommandEvent@@UBEPBDXZ
// FUNCTION: SHH 0x101de990 ?GetDescription@TConsoleCommandSpawn@@UBEPBDXZ
// FUNCTION: SHH 0x101de9b0 ?GetDescription@TConsoleCommandDelete@@UBEPBDXZ
// FUNCTION: SHH 0x101de9d0 ?GetDescription@TConsoleCommandRumble@@UBEPBDXZ
// FUNCTION: SHH 0x101de9f0 ?GetDescription@TConsoleCommandRumbleScale@@UBEPBDXZ
// FUNCTION: SHH 0x101dea10 ?GetDescription@TConsoleCommandTestCondition@@UBEPBDXZ
// FUNCTION: SHH 0x101dea30 ?GetDescription@TConsoleCommandKill@@UBEPBDXZ
// FUNCTION: SHH 0x101dea50 ?GetDescription@TConsoleCommandKillAll@@UBEPBDXZ
// FUNCTION: SHH 0x101dea70 ?GetDescription@TConsoleCommandChangeMap@@UBEPBDXZ
// FUNCTION: SHH 0x101dea90 ?GetDescription@TConsoleCommandReload@@UBEPBDXZ
// FUNCTION: SHH 0x101deab0 ?GetDescription@TConsoleCommandNextmap@@UBEPBDXZ
// FUNCTION: SHH 0x101dead0 ?GetDescription@TConsoleCommandSay@@UBEPBDXZ
// FUNCTION: SHH 0x101deaf0 ?GetDescription@TConsoleCommandVideo@@UBEPBDXZ
// FUNCTION: SHH 0x101deb10 ?GetDescription@TConsoleCommandWatch@@UBEPBDXZ
// FUNCTION: SHH 0x101deb30 ?GetDescription@TConsoleCommandCutscene@@UBEPBDXZ
// FUNCTION: SHH 0x101deb50 ?GetDescription@TConsoleCommandDie@@UBEPBDXZ
// FUNCTION: SHH 0x101deb70 ?GetDescription@TConsoleCommandGod@@UBEPBDXZ
// FUNCTION: SHH 0x101deb90 ?GetDescription@TConsoleCommandWarp@@UBEPBDXZ
// FUNCTION: SHH 0x101debb0 ?GetDescription@TConsoleCommandLogInstances@@UBEPBDXZ
// FUNCTION: SHH 0x101debd0 ?GetDescription@TConsoleCommandBugsave@@UBEPBDXZ
// FUNCTION: SHH 0x101debf0 ?GetDescription@TConsoleCommandBugload@@UBEPBDXZ
// FUNCTION: SHH 0x101dec10 ?GetDescription@TConsoleCommandLogObjectMem@@UBEPBDXZ
// FUNCTION: SHH 0x101dec30 ?GetDescription@TConsoleCommandLogMem@@UBEPBDXZ
// FUNCTION: SHH 0x101dec50 ?GetDescription@TConsoleCommandLogCharMem@@UBEPBDXZ
// FUNCTION: SHH 0x101dec70 ?GetDescription@TConsoleCommandLogClass@@UBEPBDXZ
// FUNCTION: SHH 0x101dec90 ?GetDescription@TConsoleCommandCrash@@UBEPBDXZ
// FUNCTION: SHH 0x101decf0 ?GetDescription@TConsoleCommandExecuteScript@@UBEPBDXZ
// FUNCTION: SHH 0x101ded10 ?GetDescription@TConsoleCommandExecuteScriptTarget@@UBEPBDXZ
// FUNCTION: SHH 0x101dedb0 ??1TConsoleCommand@@QAE@XZ
// FUNCTION: SHH 0x101dee10 ?GetDescription@TConsoleCommandSetProp@@UBEPBDXZ
// FUNCTION: SHH 0x101dee30 ?GetDescription@TConsoleCommandTrigger@@UBEPBDXZ
// FUNCTION: SHH 0x101dee70 ?GetDescription@TConsoleCommandAnimState@@UBEPBDXZ
// FUNCTION: SHH 0x101dee90 ?GetDescription@TConsoleCommandStartFunctionProfiler@@UBEPBDXZ
// FUNCTION: SHH 0x101deeb0 ?GetDescription@TConsoleCommandNetSimulator@@UBEPBDXZ
// FUNCTION: SHH 0x101deed0 ?GetDescription@TConsoleCommandNetChat@@UBEPBDXZ
// FUNCTION: SHH 0x101deef0 ?GetDescription@TConsoleCommandFastCAP@@UBEPBDXZ
// FUNCTION: SHH 0x101def10 ?GetDescription@TConsoleCommandReloadTable@@UBEPBDXZ
// FUNCTION: SHH 0x101def30 ?GetDescription@TConsoleCommandReloadWeapon@@UBEPBDXZ
// FUNCTION: SHH 0x101def50 ?GetDescription@TConsoleCommandReloadCameras@@UBEPBDXZ
// FUNCTION: SHH 0x101def70 ?GetDescription@TConsoleCommandReloadAI@@UBEPBDXZ
// FUNCTION: SHH 0x101def90 ?GetDescription@TConsoleCommandVariableOutput@@UBEPBDXZ
// FUNCTION: SHH 0x101defb0 ?GetDescription@TConsoleCommandSetCameraFrame@@UBEPBDXZ
// FUNCTION: SHH 0x101defd0 ?GetDescription@TConsoleCommandWound@@UBEPBDXZ
// FUNCTION: SHH 0x101deff0 ?GetDescription@TConsoleCommandIMSInterrupt@@UBEPBDXZ
// FUNCTION: SHH 0x101df010 ?GetDescription@TConsoleCommandIMSGenScriptBind@@UBEPBDXZ
// FUNCTION: SHH 0x101df030 ?GetDescription@TConsoleCommandTick@@UBEPBDXZ
// FUNCTION: SHH 0x101df050 ?GetDescription@TConsoleCommandGhost@@UBEPBDXZ
// FUNCTION: SHH 0x101df070 ?GetDescription@TConsoleCommandReloadPackage@@UBEPBDXZ
// FUNCTION: SHH 0x101df090 ?GetDescription@TConsoleCommandReverbPreset@@UBEPBDXZ
// FUNCTION: SHH 0x101df0b0 ?GetDescription@TConsoleCommandReloadMap@@UBEPBDXZ
// FUNCTION: SHH 0x101df0d0 ?GetDescription@TConsoleCommandStartSequenceEditor@@UBEPBDXZ
// FUNCTION: SHH 0x101df0f0 ?GetDescription@TConsoleCommandAddAmmoToWeapon@@UBEPBDXZ
// FUNCTION: SHH 0x101df110 ?GetTypeInfo@TConsoleDebugDisplayActiveCharacters@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df140 ?IsTypeOf@TConsoleDebugDisplayActiveCharacters@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101df1c0 ?GetParentTypeInfo@TConsoleDebugDisplayActiveCharacters@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df1f0 ?GetTypeName@TConsoleDebugDisplayActiveCharacters@@UAEPBDXZ
// FUNCTION: SHH 0x101df210 ?GetTypeInfo@TConsoleLayeredAnimationDebugInfo@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df240 ?IsTypeOf@TConsoleLayeredAnimationDebugInfo@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101df2c0 ?GetParentTypeInfo@TConsoleLayeredAnimationDebugInfo@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df2f0 ?GetTypeName@TConsoleLayeredAnimationDebugInfo@@UAEPBDXZ
// FUNCTION: SHH 0x101df410 ?GetTypeInfo@TConsoleDebugDisplayAIInfo@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df440 ?IsTypeOf@TConsoleDebugDisplayAIInfo@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101df4c0 ?GetParentTypeInfo@TConsoleDebugDisplayAIInfo@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df4f0 ?GetTypeName@TConsoleDebugDisplayAIInfo@@UAEPBDXZ
// FUNCTION: SHH 0x101df510 ?GetTypeInfo@TConsoleDebugDisplayGOAP@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df540 ?IsTypeOf@TConsoleDebugDisplayGOAP@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101df5c0 ?GetParentTypeInfo@TConsoleDebugDisplayGOAP@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df5f0 ?GetTypeName@TConsoleDebugDisplayGOAP@@UAEPBDXZ
// FUNCTION: SHH 0x101df610 ??_GTConsoleDebugDisplayGOAP@@UAEPAXI@Z
// FUNCTION: SHH 0x101df660 ?GetTypeInfo@TConsoleDebugDisplayStandard@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df690 ?IsTypeOf@TConsoleDebugDisplayStandard@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101df710 ?GetParentTypeInfo@TConsoleDebugDisplayStandard@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df740 ?GetTypeName@TConsoleDebugDisplayStandard@@UAEPBDXZ
// FUNCTION: SHH 0x101df760 ?GetTypeInfo@TConsoleDebugDisplaySleep@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df790 ?IsTypeOf@TConsoleDebugDisplaySleep@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101df810 ?GetParentTypeInfo@TConsoleDebugDisplaySleep@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df840 ?GetTypeName@TConsoleDebugDisplaySleep@@UAEPBDXZ
// FUNCTION: SHH 0x101df860 ?GetTypeInfo@TConsoleDebugDisplayReaction@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df890 ?IsTypeOf@TConsoleDebugDisplayReaction@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101df910 ?GetParentTypeInfo@TConsoleDebugDisplayReaction@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df940 ?GetTypeName@TConsoleDebugDisplayReaction@@UAEPBDXZ
// FUNCTION: SHH 0x101df960 ?GetTypeInfo@TConsoleDebugInput@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df990 ?IsTypeOf@TConsoleDebugInput@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101dfa10 ?GetParentTypeInfo@TConsoleDebugInput@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfa40 ?GetTypeName@TConsoleDebugInput@@UAEPBDXZ
// FUNCTION: SHH 0x101dfa60 ?GetTypeInfo@TConsoleDebugDisplayMusic@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfa90 ?IsTypeOf@TConsoleDebugDisplayMusic@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101dfb10 ?GetParentTypeInfo@TConsoleDebugDisplayMusic@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfb40 ?GetTypeName@TConsoleDebugDisplayMusic@@UAEPBDXZ
// FUNCTION: SHH 0x101dfb60 ?GetTypeInfo@TConsoleDebugDisplayCinematics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfb90 ?IsTypeOf@TConsoleDebugDisplayCinematics@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101dfc10 ?GetParentTypeInfo@TConsoleDebugDisplayCinematics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfc40 ?GetTypeName@TConsoleDebugDisplayCinematics@@UAEPBDXZ
// FUNCTION: SHH 0x101dfc60 ?GetTypeInfo@TConsoleDebugDisplayCamera@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfc90 ?IsTypeOf@TConsoleDebugDisplayCamera@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101dfd10 ?GetParentTypeInfo@TConsoleDebugDisplayCamera@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfd40 ?GetTypeName@TConsoleDebugDisplayCamera@@UAEPBDXZ
// FUNCTION: SHH 0x101dfd60 ?GetTypeInfo@TConsoleDebugDisplayCameraControl@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfd90 ?IsTypeOf@TConsoleDebugDisplayCameraControl@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101dfe10 ?GetParentTypeInfo@TConsoleDebugDisplayCameraControl@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfe40 ?GetTypeName@TConsoleDebugDisplayCameraControl@@UAEPBDXZ
// FUNCTION: SHH 0x101dfe60 ?GetTypeInfo@TConsoleDebugDisplayCharacterManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dfe90 ?IsTypeOf@TConsoleDebugDisplayCharacterManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101dff10 ?GetParentTypeInfo@TConsoleDebugDisplayCharacterManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dff40 ?GetTypeName@TConsoleDebugDisplayCharacterManager@@UAEPBDXZ
// FUNCTION: SHH 0x101dff60 ?GetTypeInfo@TConsoleDebugDisplayChunks@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101dff90 ?IsTypeOf@TConsoleDebugDisplayChunks@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0010 ?GetParentTypeInfo@TConsoleDebugDisplayChunks@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0040 ?GetTypeName@TConsoleDebugDisplayChunks@@UAEPBDXZ
// FUNCTION: SHH 0x101e0060 ?GetTypeInfo@TConsoleDebugDisplayDialogue@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0090 ?IsTypeOf@TConsoleDebugDisplayDialogue@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0110 ?GetParentTypeInfo@TConsoleDebugDisplayDialogue@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0140 ?GetTypeName@TConsoleDebugDisplayDialogue@@UAEPBDXZ
// FUNCTION: SHH 0x101e0160 ?GetTypeInfo@TConsoleDebugDisplayHeadTracking@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0190 ?IsTypeOf@TConsoleDebugDisplayHeadTracking@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0210 ?GetParentTypeInfo@TConsoleDebugDisplayHeadTracking@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0240 ?GetTypeName@TConsoleDebugDisplayHeadTracking@@UAEPBDXZ
// FUNCTION: SHH 0x101e0260 ?GetTypeInfo@TConsoleDebugDisplayFacialAnimation@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0290 ?IsTypeOf@TConsoleDebugDisplayFacialAnimation@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0310 ?GetParentTypeInfo@TConsoleDebugDisplayFacialAnimation@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0340 ?GetTypeName@TConsoleDebugDisplayFacialAnimation@@UAEPBDXZ
// FUNCTION: SHH 0x101e0360 ?GetTypeInfo@TConsoleDebugDisplayCinematicEvents@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0390 ?IsTypeOf@TConsoleDebugDisplayCinematicEvents@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0410 ?GetParentTypeInfo@TConsoleDebugDisplayCinematicEvents@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0440 ?GetTypeName@TConsoleDebugDisplayCinematicEvents@@UAEPBDXZ
// FUNCTION: SHH 0x101e0460 ?GetTypeInfo@TConsoleDebugDisplayDamage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0490 ?IsTypeOf@TConsoleDebugDisplayDamage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0510 ?GetParentTypeInfo@TConsoleDebugDisplayDamage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0540 ?GetTypeName@TConsoleDebugDisplayDamage@@UAEPBDXZ
// FUNCTION: SHH 0x101e0560 ??_ETConsoleDebugDisplayDamage@@UAEPAXI@Z
// FUNCTION: SHH 0x101e0600 ?GetTypeInfo@TConsoleDebugDisplayScriptTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0630 ?IsTypeOf@TConsoleDebugDisplayScriptTime@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e06b0 ?GetParentTypeInfo@TConsoleDebugDisplayScriptTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e06e0 ?GetTypeName@TConsoleDebugDisplayScriptTime@@UAEPBDXZ
// FUNCTION: SHH 0x101e0700 ??0TConsoleDebugDisplayRenderTime@@QAE@XZ
// FUNCTION: SHH 0x101e07d0 ?GetTypeInfo@TConsoleDebugDisplayRenderTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0800 ?IsTypeOf@TConsoleDebugDisplayRenderTime@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0880 ?GetParentTypeInfo@TConsoleDebugDisplayRenderTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e08b0 ?GetTypeName@TConsoleDebugDisplayRenderTime@@UAEPBDXZ
// FUNCTION: SHH 0x101e08d0 ??_ETConsoleDebugDisplayRenderTime@@UAEPAXI@Z
// FUNCTION: SHH 0x101e0960 ??0TConsoleDebugDisplayTickTime@@QAE@XZ
// FUNCTION: SHH 0x101e0a30 ?GetTypeInfo@TConsoleDebugDisplayTickTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0a60 ?IsTypeOf@TConsoleDebugDisplayTickTime@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0ae0 ?GetParentTypeInfo@TConsoleDebugDisplayTickTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0b10 ?GetTypeName@TConsoleDebugDisplayTickTime@@UAEPBDXZ
// FUNCTION: SHH 0x101e0b30 ??_ETConsoleDebugDisplayTickTime@@UAEPAXI@Z
// FUNCTION: SHH 0x101e0bc0 ?GetTypeInfo@TConsoleDebugDisplayCharPhysics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0bf0 ?IsTypeOf@TConsoleDebugDisplayCharPhysics@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0c70 ?GetParentTypeInfo@TConsoleDebugDisplayCharPhysics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0ca0 ?GetTypeName@TConsoleDebugDisplayCharPhysics@@UAEPBDXZ
// FUNCTION: SHH 0x101e0cc0 ?GetTypeInfo@TConsoleDebugDisplayDialogLoad@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0cf0 ?IsTypeOf@TConsoleDebugDisplayDialogLoad@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0d70 ?GetParentTypeInfo@TConsoleDebugDisplayDialogLoad@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0da0 ?GetTypeName@TConsoleDebugDisplayDialogLoad@@UAEPBDXZ
// FUNCTION: SHH 0x101e0dc0 ?GetTypeInfo@TConsoleDebugSKUMemory@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0df0 ?IsTypeOf@TConsoleDebugSKUMemory@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0e70 ?GetParentTypeInfo@TConsoleDebugSKUMemory@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0ea0 ?GetTypeName@TConsoleDebugSKUMemory@@UAEPBDXZ
// FUNCTION: SHH 0x101e0ec0 ?GetTypeInfo@TConsoleDebugGPUPerfTracking@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0ef0 ?IsTypeOf@TConsoleDebugGPUPerfTracking@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e0f70 ?GetParentTypeInfo@TConsoleDebugGPUPerfTracking@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e0fa0 ?GetTypeName@TConsoleDebugGPUPerfTracking@@UAEPBDXZ
// FUNCTION: SHH 0x101e0fc0 ??_GTConsoleDebugDisplayStreaming@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1010 ?GetTypeInfo@TConsoleDebugDisplayGamma@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e1040 ?IsTypeOf@TConsoleDebugDisplayGamma@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e10c0 ?GetParentTypeInfo@TConsoleDebugDisplayGamma@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e10f0 ?GetTypeName@TConsoleDebugDisplayGamma@@UAEPBDXZ
// FUNCTION: SHH 0x101e1210 ??0TConsoleDebugDisplaySpawner@@QAE@XZ
// FUNCTION: SHH 0x101e12d0 ?GetTypeInfo@TConsoleDebugDisplaySpawner@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e1300 ?IsTypeOf@TConsoleDebugDisplaySpawner@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e1380 ?GetParentTypeInfo@TConsoleDebugDisplaySpawner@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e13b0 ?GetTypeName@TConsoleDebugDisplaySpawner@@UAEPBDXZ
// FUNCTION: SHH 0x101e13d0 ??0TConsoleDebugDisplayTrace@@QAE@XZ
// FUNCTION: SHH 0x101e1490 ??_ETConsoleDebugDisplayStandard@@UAEPAXI@Z
// FUNCTION: SHH 0x101e14e0 ??_ETConsoleDebugDisplaySleep@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1530 ??_GTConsoleDebugDisplayLightTime@@UAEPAXI@Z
// FUNCTION: SHH 0x101e15d0 ??_GTConsoleDebugDisplaySpawner@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1660 ??_GTConsoleDebugDisplayAIInfo@@UAEPAXI@Z
// FUNCTION: SHH 0x101e16b0 ??_GTConsoleDebugDisplayTrace@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1740 ??_GTConsoleDebugDisplayParticleProfile@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1790 ??_ETConsoleDebugDisplayFacialAnimation@@UAEPAXI@Z
// FUNCTION: SHH 0x101e17e0 ??_GTConsoleLayeredAnimationDebugInfo@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1830 ??_GTConsoleDebugDisplayActiveCharacters@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1880 ??_GTConsoleDebugDisplayGamma@@UAEPAXI@Z
// FUNCTION: SHH 0x101e18d0 ??_GTConsoleDebugDisplayScriptTime@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1920 ??_GTConsoleDebugDisplayCharPhysics@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1970 ??_ETConsoleDebugDisplayCinematicEvents@@UAEPAXI@Z
// FUNCTION: SHH 0x101e19c0 ??_ETConsoleDebugDisplayDialogLoad@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1a10 ??_GTConsoleDebugDisplayReaction@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1a60 ??_ETConsoleDebugInput@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1ab0 ??_GTConsoleDebugDisplayMusic@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1b00 ??_ETConsoleDebugDisplayProfileMeshes@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1b50 ??_GTConsoleDebugDisplayCinematics@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1ba0 ??_ETConsoleDebugDisplayCamera@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1bf0 ??_ETConsoleDebugDisplayCameraControl@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1c40 ??_ETConsoleDebugDisplayCharacterManager@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1c90 ??_ETConsoleDebugDisplayChunks@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1ce0 ??_GTConsoleDebugDisplayDialogue@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1d30 ??_GTConsoleDebugDisplayHeadTracking@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1d80 ??_GTConsoleDebugDisplayStreamCinematic@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1dd0 ??_ETConsoleDebugSKUMemory@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1e20 ??_GTConsoleDebugGPUPerfTracking@@UAEPAXI@Z
// FUNCTION: SHH 0x101decb0 ?GetDescription@TConsoleTrans@@UBEPBDXZ
// FUNCTION: SHH 0x101decd0 ?GetDescription@TConsoleTransTarget@@UBEPBDXZ
// FUNCTION: SHH 0x101ded30 ?GetDescription@TConsoleDismember@@UBEPBDXZ
// FUNCTION: SHH 0x101ded50 ?GetDescription@TConsoleLogStrings@@UBEPBDXZ
// FUNCTION: SHH 0x101ded70 ?GetDescription@TConsoleProfile@@UBEPBDXZ
// FUNCTION: SHH 0x101ded90 ?GetDescription@TConsoleMoveto@@UBEPBDXZ
// FUNCTION: SHH 0x101dedd0 ?GetDescription@TConsoleFace@@UBEPBDXZ
// FUNCTION: SHH 0x101dedf0 ?GetDescription@TConsoleLockStream@@UBEPBDXZ
// FUNCTION: SHH 0x101dee50 ?GetDescription@TConsoleCommnadPlaycin@@UBEPBDXZ
// FUNCTION: SHH 0x101df310 ?GetTypeInfo@TConsoleSimpleDebugDisplayDebugInfo@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df340 ?IsTypeOf@TConsoleSimpleDebugDisplayDebugInfo@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101df3c0 ?GetParentTypeInfo@TConsoleSimpleDebugDisplayDebugInfo@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101df3f0 ?GetTypeName@TConsoleSimpleDebugDisplayDebugInfo@@UAEPBDXZ
// FUNCTION: SHH 0x101e1580 ??_ETConsoleSimpleDebugDisplayDebugInfo@@UAEPAXI@Z
// FUNCTION: SHH 0x101e1110 ?GetTypeInfo@TBoneGroupConsoleDisplay@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e1140 ?IsTypeOf@TBoneGroupConsoleDisplay@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101e11c0 ?GetParentTypeInfo@TBoneGroupConsoleDisplay@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101e11f0 ?GetTypeName@TBoneGroupConsoleDisplay@@UAEPBDXZ
// FUNCTION: SHH 0x101e1e70 ??_GTBoneGroupConsoleDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x101e2380 ?IsLoaded@?$TResource@UTRndModel@@@@QBE_NXZ
// Mesh properties resource free and XML serialization templates emitted by GameExec.obj:
// FUNCTION: SHH 0x101e4290 ??$ResourceFree_MeshProperties@UTMeshAttachmentInfo@@@@YAXPAX@Z
template void ResourceFree_MeshProperties<TMeshAttachmentInfo>(void*);
// FUNCTION: SHH 0x101e4780 ??$ResourceFree_MeshProperties@UTMeshCapsuleInfo@@@@YAXPAX@Z
template void ResourceFree_MeshProperties<TMeshCapsuleInfo>(void*);
// FUNCTION: SHH 0x101e3e90 ??$ResourceSerialize_MeshProperties@UTMeshAttachmentInfo@@$0BG@@@YAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x101e42f0 ??$ResourceSerialize_MeshProperties@UTMeshCapsuleInfo@@$0BH@@@YAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x101e47f0 ??$ResourceSerialize_MeshProperties@UTMeshAttachmentInfo@@$0CK@@@YAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x101e49e0 ??$ResourceSerialize_MeshProperties@UTMeshCapsuleInfo@@$0CL@@@YAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x101e7880 ??$Res_DeserializeBinary@UTSpecialFXXMLPreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TSpecialFXXMLPreCacher>(TArchive&, int, const TFileName&, void*);
// FUNCTION: SHH 0x101e8650 ??$XML_DeserializeBinary@UTMeshAttachmentInfo@@@TXMLPropertyArchiveHandler@@QAE_NAAUTMeshAttachmentInfo@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TMeshAttachmentInfo>(TMeshAttachmentInfo&, TArchive&);
// FUNCTION: SHH 0x101e8d40 ??$XML_DeserializeBinary@UTMeshCapsuleInfo@@@TXMLPropertyArchiveHandler@@QAE_NAAUTMeshCapsuleInfo@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TMeshCapsuleInfo>(TMeshCapsuleInfo&, TArchive&);
// FUNCTION: SHH 0x101e9430 ??$XML_DeserializeBinary@UTSpecialFXXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSpecialFXXMLPreCacher@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TSpecialFXXMLPreCacher>(TSpecialFXXMLPreCacher&, TArchive&);
// FUNCTION: SHH 0x101e97d0 ??$XML_SerializeBinary@UTSpecialFXXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSpecialFXXMLPreCacher@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSpecialFXXMLPreCacher>(TSpecialFXXMLPreCacher&, TArchive&);
// FUNCTION: SHH 0x101e9c50 ??$Serialize@UTMeshAttachmentInfo@@@TXMLPropertyFormatter@@AAEXPBDAAUTMeshAttachmentInfo@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TMeshAttachmentInfo>(const char*, TMeshAttachmentInfo&, TArchive&);
// FUNCTION: SHH 0x101e9d60 ??$XML_DeserializeText@UTMeshAttachmentInfo@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTMeshAttachmentInfo@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TMeshAttachmentInfo>(const char*, TMeshAttachmentInfo&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x101e9e50 ??$XML_SerializeBinary@UTMeshAttachmentInfo@@@TXMLPropertyArchiveHandler@@QAE_NAAUTMeshAttachmentInfo@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TMeshAttachmentInfo>(TMeshAttachmentInfo&, TArchive&);
// FUNCTION: SHH 0x101e9f50 ??$Serialize@UTMeshCapsuleInfo@@@TXMLPropertyFormatter@@AAEXPBDAAUTMeshCapsuleInfo@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TMeshCapsuleInfo>(const char*, TMeshCapsuleInfo&, TArchive&);
// FUNCTION: SHH 0x101ea060 ??$XML_DeserializeText@UTMeshCapsuleInfo@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTMeshCapsuleInfo@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TMeshCapsuleInfo>(const char*, TMeshCapsuleInfo&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x101ea150 ??$XML_SerializeBinary@UTMeshCapsuleInfo@@@TXMLPropertyArchiveHandler@@QAE_NAAUTMeshCapsuleInfo@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TMeshCapsuleInfo>(TMeshCapsuleInfo&, TArchive&);
// FUNCTION: SHH 0x101ea250 ??$Serialize@UTSpecialFXXMLPreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTSpecialFXXMLPreCacher@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TSpecialFXXMLPreCacher>(const char*, TSpecialFXXMLPreCacher&, TArchive&);
// FUNCTION: SHH 0x101ea690 ??$XML_ElementInstanceList@UTWeatherTextures@TSpecialFXXMLPreCacher@@UTController@2@@TXMLPropertyFormatter@@QAEXABUTController@TSpecialFXXMLPreCacher@@AAU?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@H@Z
// FUNCTION: SHH 0x101ea840 ??$XML_ElementInstanceList@UTWeatherTextures@TSpecialFXXMLPreCacher@@UTController@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTController@TSpecialFXXMLPreCacher@@AAU?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@H@Z
// FUNCTION: SHH 0x101eac10 ??$XML_ElementInstanceList@UTWeatherTextures@TSpecialFXXMLPreCacher@@UTController@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTController@TSpecialFXXMLPreCacher@@AAU?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@H@Z
// FUNCTION: SHH 0x101ead40 ??$XML_ElementInstanceList@UTWeatherTextures@TSpecialFXXMLPreCacher@@UTController@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTController@TSpecialFXXMLPreCacher@@AAU?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@H@Z
// FUNCTION: SHH 0x101eaf50 ??$XML_ElementInstanceList@UTWeatherTextures@TSpecialFXXMLPreCacher@@UTController@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTController@TSpecialFXXMLPreCacher@@AAU?$TArray@PAUTWeatherTextures@TSpecialFXXMLPreCacher@@@@H@Z
// FUNCTION: SHH 0x101eb410 ??$XML_DeserializeText@UTSpecialFXXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSpecialFXXMLPreCacher@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSpecialFXXMLPreCacher>(const char*, TSpecialFXXMLPreCacher&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x101eb500 ??$Serialize@UTMeshAttachmentInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTMeshAttachmentInfo@@AAUTArchive@@@Z
// FUNCTION: SHH 0x101eb660 ??$Deserialize@UTMeshAttachmentInfo@@@TXMLPropertyFormatter@@AAEXPBDAAUTMeshAttachmentInfo@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TMeshAttachmentInfo>(const char*, TMeshAttachmentInfo&, const TXMLPropNodeLink*);
// FUNCTION: SHH 0x101eb840 ??$Serialize@UTMeshCapsuleInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTMeshCapsuleInfo@@AAUTArchive@@@Z
// FUNCTION: SHH 0x101eb9a0 ??$Deserialize@UTMeshCapsuleInfo@@@TXMLPropertyFormatter@@AAEXPBDAAUTMeshCapsuleInfo@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TMeshCapsuleInfo>(const char*, TMeshCapsuleInfo&, const TXMLPropNodeLink*);
// FUNCTION: SHH 0x101ebd80 ??$Serialize@UTSpecialFXXMLPreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSpecialFXXMLPreCacher@@AAUTArchive@@@Z
// FUNCTION: SHH 0x101ebf00 ??$Deserialize@UTSpecialFXXMLPreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTSpecialFXXMLPreCacher@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TSpecialFXXMLPreCacher>(const char*, TSpecialFXXMLPreCacher&, const TXMLPropNodeLink*);
// FUNCTION: SHH 0x101e1f60 ??C?$TResource@UTRndModel@@@@QAEPAUTRndModel@@XZ
template TRndModel* TResource<TRndModel>::operator->();
// FUNCTION: SHH 0x101e20c0 ??C?$TResource@UTRndSector@@@@QAEPAUTRndSector@@XZ
template TRndSector* TResource<TRndSector>::operator->();
// FUNCTION: SHH 0x101e2220 ??C?$TResource@UTRndWorld@@@@QAEPAUTRndWorld@@XZ
template TRndWorld* TResource<TRndWorld>::operator->();
// FUNCTION: SHH 0x101e7d90 ??$Res_DeserializeText@UTSpecialFXXMLPreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TSpecialFXXMLPreCacher>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x101e88a0 ??$XML_DeserializeText@UTMeshAttachmentInfo@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTMeshAttachmentInfo@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TMeshAttachmentInfo>(char const*, TMeshAttachmentInfo&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x101e8f90 ??$XML_DeserializeText@UTMeshCapsuleInfo@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTMeshCapsuleInfo@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TMeshCapsuleInfo>(char const*, TMeshCapsuleInfo&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x101e96a0 ??$XML_DeserializeText@UTSpecialFXXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSpecialFXXMLPreCacher@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSpecialFXXMLPreCacher>(char const*, TSpecialFXXMLPreCacher&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x101de000 ?GetSingleton@TScriptBindSystem@@SAPAU1@XZ
// FUNCTION: SHH 0x101de0b0 ??1TScriptBindList@@QAE@XZ
// FUNCTION: SHH 0x115bde70 ??__FsgSingleton@?1??GetSingleton@TScriptBindSystem@@SAPAU1@XZ@YAXXZ
// FUNCTION: SHH 0x101ddf50 ?DisableAllActiveLists@TRndScene@@SAXXZ
// FUNCTION: SHH 0x101ddfa0 ?RestoreAllActiveLists@TRndScene@@SAXXZ
// FUNCTION: SHH 0x101e4ca0 ??$XML_Deserialize@UTSpecialFXXMLPreCacher@@@TXMLDataLoader@@SA_NPBDAAUTSpecialFXXMLPreCacher@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x101e67c0 ??$XML_DeserializeFromResource@UTMeshAttachmentInfo@@@TXMLDataLoader@@SA_NPBDAAUTMeshAttachmentInfo@@AAUTArchive@@HABUTFileName@@I_N@Z
// FUNCTION: SHH 0x101e7020 ??$XML_DeserializeFromResource@UTMeshCapsuleInfo@@@TXMLDataLoader@@SA_NPBDAAUTMeshCapsuleInfo@@AAUTArchive@@HABUTFileName@@I_N@Z
// FUNCTION: SHH 0x101e7a30 ??$XML_DeserializeDelegate@UTSpecialFXXMLPreCacher@@@TXMLDataLoader@@SA_NPBDAAUTSpecialFXXMLPreCacher@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x101e7f50 ??$XML_SerializeBinaryOnlyIfNeeded@UTSpecialFXXMLPreCacher@@@TXMLDataLoader@@SAXAAUTSpecialFXXMLPreCacher@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x101e89d0 ??$XML_SerializeBinaryOnlyIfNeeded@UTMeshAttachmentInfo@@@TXMLDataLoader@@SAXAAUTMeshAttachmentInfo@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x101e90c0 ??$XML_SerializeBinaryOnlyIfNeeded@UTMeshCapsuleInfo@@@TXMLDataLoader@@SAXAAUTMeshCapsuleInfo@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x101dde80 ??1TGameStatus@@QAE@XZ
// FUNCTION: SHH 0x101ddea0 ?GetInstance@TGameNetDebugServer@@SAPAU1@XZ
// FUNCTION: SHH 0x101e1eb0 ?IsResourceValid@?$TResource@UTRndModel@@@@QBE_NXZ
template bool TResource<TRndModel>::IsResourceValid() const;
// FUNCTION: SHH 0x101de0d0 ?VisualHint_Tint@TRndRenderable@@QAEXMABUTRGB@@0_N@Z
// FUNCTION: SHH 0x101de1c0 ??0TRndVisualHint_Tint@@QAE@MABUTRGB@@0_N@Z
// FUNCTION: SHH 0x101de340 ?Duplicate@TRndVisualHint@@MAEPAU1@XZ
// FUNCTION: SHH 0x101de360 ??1TRndVisualHint@@MAE@XZ
// FUNCTION: SHH 0x101de380 ??_GTRndVisualHint@@MAEPAXI@Z
// FUNCTION: SHH 0x101de530 ??3TRndVisualHint_Tint@@SAXPAX@Z
// FUNCTION: SHH 0x101de540 ??_GTRndVisualHint_Tint@@UAEPAXI@Z
// FUNCTION: SHH 0x101de570 ?SetOpacityStateFlag@TRndRenderable@@IAEXMI@Z
// FUNCTION: SHH 0x101de720 ?SetMatrix@TRndCameraBase@@QAEXABUTMatrix4@@@Z
// FUNCTION: SHH 0x101de810 ??1TVariableDefinition@@QAE@XZ
// FUNCTION: SHH 0x101de640 ?SetFOV@TRndCameraBase@@QAEXM@Z
// FUNCTION: SHH 0x101de3c0 ?Init@TRndVisualHint_Tint@@AAEXMABUTRGBA@@0_N@Z
