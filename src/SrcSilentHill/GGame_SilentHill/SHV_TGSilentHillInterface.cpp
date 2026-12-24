// include: c:\slayer\pc\srccore\gcore
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "SHV_TGSilentHillInterface.h"
#include "SHV_AIDatabaseSHV.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include "StdString.h"
#include "TXMLPropertyFormatter.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "SHV_TSilentHillOptions.h"
#include "GO.h"
#include "ICharacter.h"
#include "SHV_DialogueTreeSystem.h"
#include "StdFileName.h"
#include <stdio.h>
#include "SHV_SilentHillConsoleCommands.h"
#include "../../Slayer/Engine/eShellManager/gamemanager.h"
#include "../../SrcCore/GCore/gameexec.h"
#include "StdGlobalResource.h"
#include "../GScript_SilentHill/SHV_SequenceCategories.h"
#include "../../SrcCore/GScriptCore/ScriptBind.h"
#include "SHV_IType.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#undef GetObject
#include "SHV_IMasterCameraSilentHill.h"
#include "SHV_AIEnumStringsSHV.h"
#include "SHV_AIEnumValues.h"
#include "SHV_Main.h"
#include "SHV_WpncomSHVInfo.h"
#include "SHV_WpnComWallRecoil.h"
#include "SHV_WpnComSHVWear.h"
#include "ILevelProperties.h"
#include "../../SrcCore/GCore/GameMapManager.h"
#include "StdArchive.h"
#include "InstanceManager.h"
#include "TWeaponManager.h"
#include "SHV_AIGoalDestroyBreakable.h"
#include "SHV_AIGoalFollow.h"
#include "SHV_AIGoalDodgeGunfire.h"
#include "SHV_AIStateFeralStalk.h"
#include "SHV_AIMovementControllerFormationScript.h"
#include "SHV_AIMovementControllerMelee.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdAssert.h"
#include "SHV_TFlashlight.h"
#include "SHV_CamComInvestigation.h"
#include "TGameFacialAnimation.h"
#include "SHV_IInvestigation.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "SHV_AIActionDestroyBreakables.h"
#include "SHV_AIActionFollow.h"
#include "SHV_AIActionDodgeStrafe.h"
#include "SHV_AIActionEvadeBackpedal.h"
#include "SHV_AIActionGotoEnemyVisiblePosition.h"
#include "SHV_AIActionRushPosition.h"
#include "SHV_AIActionGotoRetreatPosition.h"
#include "SHV_AIActionNeedlerCeilingJump.h"
#include "SHV_AISensorBreakable.h"
#include "SHV_AISensorPartnerPosition.h"
#include "SHV_AISensorNurseHearDisturbance.h"
#include "SHV_AISensorNurseSeeCharacter.h"
#include "SHV_AISensorApproachingCharacter.h"
#include "SHV_AISensorEnemyVisiblePosition.h"
#include "SHV_AISensorSafeFirePosition.h"
#include "SHV_AISensorLights.h"
#include "SHV_AISensorNeedlerFleshSack.h"
#include "SHV_AISensorPartnerIsInCombat.h"
#include "SHV_AISensorNeedlerRetreatPosition.h"
struct TResource_Base;
void GameManager_CreateSilentHill(float& elapse, unsigned int& flags);
void* SlayEdScene_Serialize(TArchive& archive, int resourceType, const TFileName& name, void* data);
// GLOBAL: SHH 0x11debd84
TGSilentHillInterface g_GSilentHillInterface;
unsigned int s_nBytesInUse; // GLOBAL: SHH 0x11debd80
// GLOBAL: SHH 0x118f9db8
const char* g_envAttackNames[8] =
{
	"None", "default", "Steam", "Fire", "Electrical", "Acid", "Explosion", 0
};
static const char* sg_ScriptBindTypeNames[] = { "Level", "Character", "IMS", "Weapon" };














static const int SHV_FIRST_STIMULUS_BIT = 13;



















#include "../../Slayer/StdGlobal/StdGlobalParams.h"
// Reads or writes the object behind an owned pointer. Newer archives can also store a null pointer.
template <class T>
inline TArchive& operator<<(TArchive& aArchive, T*& pElem)
{
	if (aArchive.version > 0x20048)
	{
		if (aArchive.version > 0x2004a)
		{
			unsigned char bValid = (pElem != 0);
			aArchive << bValid;
			if (bValid)
			{
				if (aArchive.IsReading())
					pElem = new T;
				pElem->Serialize(aArchive);
			}
			else
			{
				pElem = 0;
			}
		}
		else
		{
			bool bValid = (pElem != 0);
			aArchive << bValid;
			if (bValid)
			{
				if (aArchive.IsReading())
					pElem = new T;
				pElem->Serialize(aArchive);
			}
			else
			{
				pElem = 0;
			}
		}
	}
	else
	{
		if (aArchive.IsReading())
			pElem = new T;
		pElem->Serialize(aArchive);
	}
	return aArchive;
}





















































































































































































// Called by the resource system before a resource loads. The game has nothing to do at that point.
void ResourcePreLoadCallback(TResource_Base&) // FUNCTION: SHH 0x10de7170
{















}

// Called by the resource system after a resource has loaded. The game has nothing to do at that point.
void ResourcePostLoadCallback(TResource_Base&) // FUNCTION: SHH 0x10de7180
{


















}

// Startup step of the game module: routes engine warnings and aborts through TGame, creates the Silent Hill
// manager and the global TGame object, then hooks the resource load callbacks.
void GameManager_CreateSilentHill(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10de7190
{
	g_GSilentHillInterface.ScriptAllocatorInit(IStandard, TString(""));
	TGCoreInterface::CoreInterfaceCreate(IStandard);
	TManager_Base::Game_SetManager(new TManager_SilentHill);
	gGame = new TGame;
	gGame->InitGameInstance();
	if (IStandard->base.pIF->pRes)
	{
		IStandard->base.pIF->pRes->SetResourcePreLoadCallback(ResourcePreLoadCallback);
		IStandard->base.pIF->pRes->SetResourcePostLoadCallback(ResourcePostLoadCallback);
	}
}





// Last loading step of the game module. Silent Hill has nothing left to do here.
void GameManager_CompleteSilentHillLoad(float&, unsigned int&) {} // FUNCTION: SHH 0x10de7300

// Shutdown step of the game module: writes the performance log, if there is one, and deletes the global TGame
// object. The core interface itself stays.
void GameManager_TermSilentHill(float&, unsigned int&) // FUNCTION: SHH 0x10de7310
{
	TGCoreInterface::CoreInterfaceDestroy();
}

// Runs one game frame, and asks the game manager for a reload if the game has been set to relaunch.
void GameManager_TickSilentHill(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10de7320 // Awaits comparison against the retail callback.
{
	if (gGame)
	{
		if (!gGame->ExecFrame(elapse, true))
			flags |= GAME_MANAGEMENT_RELOAD;
	}
}


// Loads a level file: reads its level properties and its object instances, and hands them to the map manager.
// Returns the map manager, which becomes the data of the scene resource. The older format without file chunks
// is still coded here but never chosen.
void* SlayEdScene_Serialize(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x10de7360
{
	bool isEIFFFile = true;
	Mem_PushCategory("SlayEdSerialize", MEMORYGROUP_LEVEL_DESIGN);
	TArray<IInstance*> dInstance;
	if (isEIFFFile)
	{
		archive.BeginEIFFMode();
		archive.ChunkBegin("LVLP", -1, 0xff, false);
		Mem_PushCategory("LevelProps", MEMORYGROUP_LEVEL_DESIGN);
		ILevelProperties* pLevelProperties;
		archive << pLevelProperties;
		ILevelProperties::SetGlobalInstance(pLevelProperties);
		Mem_PopCategory("LevelProps");
		archive.ChunkEnd("LVLP");

		archive.ChunkBegin("INST", -1, 0xff, false);
		archive << dInstance;
		archive.ChunkEnd("INST");
		dInstance.InsertAtIndex(0, pLevelProperties);

		archive.ChunkBegin("PATH", -1, 0xff, false);
		archive.ChunkEnd("PATH");

		int nDepend;
		TEIFFFileDependency* pDepend;
		archive.FileDependencies(nDepend, pDepend);
		delete pDepend;
		archive.EndEIFFMode();
	}
	else
	{
		archive << archive.version;
		IInstance::SetSceneArchiveVersion(archive.version);
		archive << dInstance;
	}
	Mem_PushCategory("SetInstances", MEMORYGROUP_LEVEL_DESIGN);
	gGame->m_pManager_Map->ManageMap_SetInstances(dInstance);
	Mem_PopCategory("SetInstances");
	gGame->m_sceneVersion = archive.version;
	Mem_PopCategory("SlayEdSerialize");
	return gGame->m_pManager_Map;
}




























// Plugs the Silent Hill create, finish, shut-down and tick steps into the engine's "GAME" module, and registers
// the loader for level files.
bool TGameManager::SetupGameSpecificModules() // FUNCTION: SHH 0x10de7580 // Awaits comparison of the loader callbacks and asset registration.
{
	m_loaders.Modify("GAME", GameManager_CreateSilentHill);
	m_loaders.Modify("COMPLETELOAD", GameManager_CompleteSilentHillLoad);
	m_unLoaders.Modify("GAME", GameManager_TermSilentHill);
	m_tickers.Modify("GAME", GameManager_TickSilentHill);

	TResourceManager::RegisterAssetType(RESOURCETYPE_SLAYEDSCENE, false, SlayEdScene_Serialize, 0, 0, 0, 0, 0);

	return true;
}


// Makes this object the interface through which the shared game core reaches Silent Hill code. The console
// options are created later, in InitConsole.
TGSilentHillInterface::TGSilentHillInterface() // FUNCTION: SHH 0x10de7600
{
	SetGCoreInterface(this);
	m_pSilentHillOptions = 0;
}


// Unregisters the interface from the game core and frees the console options.
TGSilentHillInterface::~TGSilentHillInterface() // FUNCTION: SHH 0x10de7670
{
	SetGCoreInterface(0);
	if (m_pSilentHillOptions)
		delete m_pSilentHillOptions;
}



// Lets a game choose the order in which singleton objects start up. Silent Hill keeps the order it is given.
void TGSilentHillInterface::SortSingletonsForInit(TArray<IObject*>& dObject) // FUNCTION: SHH 0x10de7720
{}



// Sets up the game core, then adds the counter that script binds use to see which characters and interactive
// meshes are in the level. Also lowers the default strength of facial animation to 0.45.
void TGSilentHillInterface::Init() // FUNCTION: SHH 0x10de7730 // Verify counter construction and registration.
{
	TGCoreInterface::Init();

	TScriptBindInstanceCounter* pCounter = new TScriptBindInstanceCounter;
	TScriptBindSystem::GetSingleton()->SetInstanceCounter(pCounter);

	if (IStandard->base.pIF->pDynamicParams)
	{
		IStandard->base.pIF->pDynamicParams->facialAnimMaxWeight = 0.45f;
	}
}

// Clears all popup messages and subtitles when a level is unloaded, so none carry over to the next one.
void TGSilentHillInterface::OnMapUnload() // FUNCTION: SHH 0x10de7820
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_ClearAll();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Subtitle_ClearAll();
}
// Shuts down the game core. Silent Hill has nothing of its own to release here.
void TGSilentHillInterface::DeInit() // FUNCTION: SHH 0x10de7860
{
	TGCoreInterface::DeInit();
}
// Prepares the game core for the level editor. All it does is create the Silent Hill camera manager.
void TGSilentHillInterface::SlayEd_Init() // FUNCTION: SHH 0x10de7880
{
	TGCoreInterface::SlayEd_Init();
}
// Meant to shut down the game core in the level editor. It has no effect, as the core does nothing.
void TGSilentHillInterface::SlayEd_Deinit() // FUNCTION: SHH 0x10de78a0
{
	TGCoreInterface::SlayEd_Deinit();
}

// Points this module at the engine's standard interface and starts the core's game systems. The game name is
// not used.
void TGSilentHillInterface::ScriptAllocatorInit(TIF_Standard* pStandard, const TString& gameName) // FUNCTION: SHH 0x10de78c0
{
	StdInterfaceAssign(pStandard->base);
	TGCoreInterface::ScriptAllocatorInit(pStandard, gameName);
}


// Shuts down the core's game systems, then reassigns the engine's standard interface.
void TGSilentHillInterface::ScriptAllocatorDeinit(TIF_Standard* pStandard) // FUNCTION: SHH 0x10de78f0
{
	TGCoreInterface::ScriptAllocatorDeinit(pStandard);
	StdInterfaceAssign(pStandard->base);
}















// Empty body of the "test" console command, a spare slot for trying out code. Always reports success.
bool TConsoleCommandTest::Execute(const TArray<TString>&) // FUNCTION: SHH 0x10de7920
{
	return true;
}


// Returns the kinds of thing a script bind can depend on: level, character, interactive mesh (IMS) or weapon.
void TGSilentHillInterface::GetScriptBindTypeNames(const char**& ppszTypeNames, int& lNumTypes) const // FUNCTION: SHH 0x10de7930
{
	ppszTypeNames = sg_ScriptBindTypeNames;
	lNumTypes = sizeof(sg_ScriptBindTypeNames) / sizeof(*sg_ScriptBindTypeNames);
}

// Matches no bind type of its own, so a bind passed here loads its sequence only if it is an exclude bind.
void TGSilentHillInterface::LevelInitScriptBind(TScriptBind& rBind) // FUNCTION: SHH 0x10de7950
{
	bool bStringsMatch = false;
	unsigned int __ulTestLength = 0;
	bool bNegate = false;
	TString bindString(rBind.m_strBindString);
	if (bindString.Length() && (*bindString)[0] == '!')
	{
		bNegate = true;
		bindString = rBind.m_strBindString.Mid(1, rBind.m_strBindString.Length() - 1);
	}
	if (bindString.GetLastChar() == '*')
		__ulTestLength = bindString.Length() - 1;
	const char* __pszBindString = *bindString;
	rBind.m_bLoadSequence = bStringsMatch ^ rBind.m_bExclude;
}

// Creates the Silent Hill debug options and registers the game's console commands and variables: spawning,
// story-ending flags, splines, vermin, aiming, stun values, the flashlight, the investigation camera and
// puzzles.
void TGSilentHillInterface::InitConsole() // FUNCTION: SHH 0x10de7a60
{
	m_pSilentHillOptions = new TSilentHillOptions;

	TConsoleCommandSpawnNew* pCommand = new TConsoleCommandSpawnNew;
	pCommand->m_pOldCmd = static_cast<TConsoleCommandSpawn*>(IStandard->base.pIF->lpConsole->Commands().Get("s"));
	IStandard->base.pIF->lpConsole->Commands().AddCommand("s", pCommand, true, false);

	pCommand = new TConsoleCommandSpawnNew;
	pCommand->m_pOldCmd = static_cast<TConsoleCommandSpawn*>(IStandard->base.pIF->lpConsole->Commands().Get("spawn"));
	IStandard->base.pIF->lpConsole->Commands().AddCommand("spawn", pCommand, true, false);

	IStandard->base.pIF->lpConsole->Commands().AddCommand("Havok_Snapshot", new TConsoleCommandPhysicsSnapshot, true, true);
	IStandard->base.pIF->lpConsole->Commands().AddCommand("CreateMapScreenshots", new TConsoleCommandCreateMapScreenshots, true, true);
	IStandard->base.pIF->lpConsole->Commands().AddCommand("emo", new TConsoleCommandEmo, true, true);
	IStandard->base.pIF->lpConsole->Commands().AddCommand("resetdialoguetrees", new TConsoleCommandResetDialogueTrees, true, true);
	IStandard->base.pIF->lpConsole->Commands().AddCommand("setMomKilled", new TConsoleCommandSetMomKilled, true, true);
	IStandard->base.pIF->lpConsole->Commands().AddCommand("setDadForgiven", new TConsoleCommandSetDadForgiven, true, true);
	IStandard->base.pIF->lpConsole->Commands().AddCommand("setWheelerSaved", new TConsoleCommandSetWheelerSaved, true, true);
	IStandard->base.pIF->lpConsole->Commands().AddCommand("showEndingVars", new TConsoleCommandShowEndingVars, true, true);
	IStandard->base.pIF->lpConsole->Commands().AddCommand("loadCinIndex", new TConsoleCommandLoadCinematic, true, true);
	IStandard->base.pIF->lpConsole->Commands().AddCommand("test", new TConsoleCommandTest);

	IStandard->base.pIF->lpConsole->Variables().AddVariable("DrawSpline", &m_pSilentHillOptions->m_DrawSpline, "Draw Splines or not", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("SplineIncrement", &m_pSilentHillOptions->m_SplineIncrement, "Spline increment", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("SplineAccuracy", &m_pSilentHillOptions->m_SplineAccuracy, "Spline Accuracy", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("VerminSystemDebug", &m_pSilentHillOptions->m_bVerminSystemDebug, "Debug Vermin System", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("VerminDebug", &m_pSilentHillOptions->m_bVerminDebug, "Debug Vermin", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("TipsActive", &m_pSilentHillOptions->m_bTipsActive, "Tips Active", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("headMinSpeed", &m_pSilentHillOptions->m_headMinSpeed, "precision mode: minHeadSpeed", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("headMaxSpeed", &m_pSilentHillOptions->m_headMaxSpeed, "precision mode: maxHeadSpeed", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("headMaxSpeedAtDist", &m_pSilentHillOptions->m_headMaxSpeedAtDist, "precision mode: maxHeadSpeedAtDist", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("bodyMinSpeed", &m_pSilentHillOptions->m_bodyMinSpeed, "precision mode: minbodySpeed", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("bodyMaxSpeed", &m_pSilentHillOptions->m_bodyMaxSpeed, "precision mode: maxbodySpeed", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("bodyMaxSpeedAtDist", &m_pSilentHillOptions->m_bodyMaxSpeedAtDist, "precision mode: maxbodySpeedAtDist", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("maxLagDist", &m_pSilentHillOptions->m_maxLagDist, "precision mode: max lag distance", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("drawAimingSpheres", &m_pSilentHillOptions->m_bDrawAimingSpheres, "set to true to render head follow (red) and body follow (blue) spheres.", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("stun", &IStandard->base.pIF->pDynamicParams->dummy, "Player stun", ICharacter::SetPlayerStun, false, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("maxstun", &IStandard->base.pIF->pDynamicParams->dummy, "Player max stun", ICharacter::SetPlayerMaxStun, false, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("targetstun", &IStandard->base.pIF->pDynamicParams->dummy, "Target stun", ICharacter::SetTargetStun, false, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("targetmaxstun", &IStandard->base.pIF->pDynamicParams->dummy, "Target max stun", ICharacter::SetTargetMaxStun, false, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("difficulty", &IStandard->base.pIF->pDynamicParams->nDifficultyLevel, "Current game difficulty", 0, false, 0, 1);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("flashrange", &TFlashlight::s_fOverrideRange, "range of the flashlight", 0, false, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("invnofade", &TCamComInvestigation::m_bNoFade, "Do not hide character", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("invtrans", &TCamComInvestigation::m_bTransformDirection, "Transform stick direction", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("invhidehead", &TCamComInvestigation::m_bHideHead, "Hide the head after camera reaches player", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("invdrawview", &TCamComInvestigation::m_bDrawView, "Draw camera view line", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("invdrawmap", &TCamComInvestigation::m_bDrawViewMap, "Draw camera view map debugging", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("invdrawspline", &TCamComInvestigation::m_bDrawSpline, "Draw camera spline", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("testhair", &TCamComInvestigation::m_bTestHair, "Hide expensive head quickly as a test", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("invstupid", &TCamComInvestigation::m_bKeepLowerBodyHidden, "Keep the lower body hidden", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("headtrackdebug", &TGameFacialAnimation::m_bHeadTrackDebug, "Draw debugging", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("facialdebug", &TGameFacialAnimation::m_bFacialDebug, "Draw debugging", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("invshowrig", &IInvestigation::m_bShowRig, "Show Investigation rig", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("puzzleDebug", &IInvestigationPuzzleController::m_bDrawDebug, "Draw puzzles debug info", 0, false);
}














































// Creates the objects the game core needs per game instance, which is the weapon manager.
void TGSilentHillInterface::InstanceInit() // FUNCTION: SHH 0x10de8ef0
{
	TGCoreInterface::InstanceInit();
}



// Creates the camera manager that adds the Silent Hill cameras. The caller owns it.
ICameraControlManager* TGSilentHillInterface::CreateCameraManager() // FUNCTION: SHH 0x10de8f10
{
	return new ICameraControlManagerSilentHill;
}

// Creates a character from its class name, with or without the leading "I". An unknown or unusable class logs a
// warning and gives an Alex instead, so the result is never null.
ICharacter* TGSilentHillInterface::CreateCharacter(const char* ClassName) // FUNCTION: SHH 0x10de8f90
{
	IInstance* pCharacterInst = 0;
	if (ClassName && ClassName[0])
	{
		pCharacterInst = TInstanceManager::CreateInstance(TString("I%s", ClassName).GetBufPtr());
		if (!pCharacterInst)
			pCharacterInst = TInstanceManager::CreateInstance(ClassName);
	}
	ICharacter* pCharacter = rtti_cast<ICharacter>(pCharacterInst);
	if (pCharacter && !pCharacter->IsEditorType())
	{
		if (ClassName && ClassName[0])
		{
			Warning(WARNING_Programming, TString("Couldn't create character of type '%s', as this is not a leaf-level character class", pCharacter->GetScriptName()));
			delete pCharacter;
		}
		pCharacter = new IAlex;
	}
	if (!pCharacter)
	{
		if (ClassName && ClassName[0])
		{
			if (pCharacterInst)
				Warning(WARNING_Programming, TString("Character cannot be spawned of class '%s', using default", pCharacterInst->GetScriptName()));
			else
				Warning(WARNING_Programming, TString("Could not spawn character of type '%s'", ClassName));
		}
		pCharacter = new IAlex;
		pCharacter->m_instanceName = TIDString("IAlex");
	}
	return pCharacter;
}










// Creates the loading screen manager with the Silent Hill loading screens. The caller owns it.
_UI::ILoadingScreenManager* TGSilentHillInterface::CreateLoadingScreen() // FUNCTION: SHH 0x10de93e0
{
	return new _UI::ISilentHillLoadingScreenManager;
}

// Shows a line of dialogue: as a debug message through the core, and as a queued on-screen subtitle. Callers
// pass the speaker first and the spoken line second, despite the parameter names.
void TGSilentHillInterface::DisplayDialogText(int nPriority, localization::TText text, localization::TText speakerName, IObject* pSpeaker, int nSlot, const char* pszVoiceFile, float fDuration) // FUNCTION: SHH 0x10de9460
{
	TGCoreInterface::DisplayDialogText(nPriority, text, speakerName, pSpeaker, nSlot, pszVoiceFile, fDuration);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Subtitle_Queue(text, speakerName, nSlot, fDuration);
}



// Does nothing. Silent Hill adds no extra parameters when the game relaunches itself.
void TGSilentHillInterface::AddRelaunchParameters(const TString&) // FUNCTION: SHH 0x10de9610
{
}


// Collects the command line used when the game restarts itself for another map. Uses the core's list unchanged.
void TGSilentHillInterface::GetRelaunchParameters(TArray<TString>& dOutputParam, TArray<TString>& dClearParam, const TString& mapname) // FUNCTION: SHH 0x10de9620
{
	TGCoreInterface::GetRelaunchParameters(dOutputParam, dClearParam, mapname);
}

// Gives the path of Alex's high-detail mesh. The level editor draws it to show where a cinematic player object
// stands.
bool TGSilentHillInterface::GetDefaultPlayerMeshPath(TFileName& playerMeshFileName) // FUNCTION: SHH 0x10de9650
{
	playerMeshFileName.Clear();
	playerMeshFileName.SetPath("Chars");
	playerMeshFileName.SetFile(Info_Alex.m_dMeshData[0].m_pMeshNameHR);
	return true;
}

// Gives "SilentHill" as the default player script. Returning true makes the editor offer the animation preview
// of a cinematic player object. The callers do not use the name itself.
bool TGSilentHillInterface::GetDefaultPlayerScript(TString& data) // FUNCTION: SHH 0x10de96a0
{
	data = "SilentHill";
	return true;
}


// Returns the names of the environmental attack types, such as steam, fire and acid. The list ends with a null.
const char** TGSilentHillInterface::GetEnvAttackNames() { return g_envAttackNames; } // FUNCTION: SHH 0x10de96c0






// Returns the single game interface object.
TGSilentHillInterface* TGSilentHillInterface::GetInterface() { return &g_GSilentHillInterface; } // FUNCTION: SHH 0x10de96d0

// Shortcut to the engine interface.
static inline TEInterface* IEngine() { return IStandard->base.pIF; }


// Creates a weapon by type name and places it in the world in front of the player, or of the camera when there
// is no player. Shows a message on screen. Returns null if the type is unknown.
IWeapon* TGSilentHillInterface::SpawnWeapon(const char* TypeName) // FUNCTION: SHH 0x10de96e0
{
	IWeapon* pWeaponCreated = 0;
	IEngine()->pRes->BeginDebugLock();
	int id = TWeaponManager::GetInstance()->GetWeaponIDAdd(TypeName);
	if (id != -1)
	{
		pWeaponCreated = TWeaponManager::GetInstance()->GetWeaponClone(id);
		ASSERT(pWeaponCreated);
	}
	IEngine()->pRes->EndDebugLock();
	if (!pWeaponCreated)
		return 0;
	IObject* pPlayer = TGO::GetPrimaryCharacter();
	TMatrix4 Matrix;
	if (pPlayer)
		Matrix = pPlayer->Mtx_GetWorld();
	else if (TGO::GetCamera())
		Matrix = TGO::GetCamera()->Mtx_GetWorld();
	else
		Matrix.Identity();
	Matrix.rl += Matrix.rz * 36.0f;
	Matrix.rx = -Matrix.rx;
	Matrix.rz = -Matrix.rz;
	Matrix.rl.y += 48.0f;
	TString Message("Spawned instance of type: IWeapon for %s, Mesh %s", TypeName, pWeaponCreated->mesh.m_file.GetFile(REMOVE_EXT));
	TGO::UIMessage(Message, false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
	pWeaponCreated->Mtx_SetWorld(Matrix, true);
	pWeaponCreated->UnGhost();
	return pWeaponCreated;
}











// Spawns the weapon named by the first argument of a console command.
IWeapon* TGSilentHillInterface::SpawnWeapon(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10de9b60
{
	return SpawnWeapon(dArgs[1].GetBufPtr());
}

// One line per component in the Xbox 360 line tables; the macro names are ours.
#define CONSTRUCT_WEAPON_COMPONENT(Component, Name) if (!StrICmp(name, Name)) { Component* p = new Component; p->XML_Serialize(f); return p; }
#define PRECACHE_WEAPON_COMPONENT(Component, Name) if (!StrICmp(name, Name)) { Component* p = new Component; p->PreCache(f); delete p; return 0; }
// Creates and loads the weapon components that exist only in this game. Returns null for any other name.
TWeaponComponentBase* TGSilentHillInterface::ConstructCustomWeaponComponents(TXMLPropertyFormatter& f, const char* name) // FUNCTION: SHH 0x10de9b90
{
	CONSTRUCT_WEAPON_COMPONENT(TWeaponComponentSHVInfo, "SHVInfo")
	CONSTRUCT_WEAPON_COMPONENT(TWeaponComponentWallRecoil, "WeaponRecoil")
	CONSTRUCT_WEAPON_COMPONENT(TWeaponComponentAmmoSource, "AmmoSource")
	CONSTRUCT_WEAPON_COMPONENT(TWeaponComponentSHVWear, "SHVWear")
	return 0;
}
// Loads the resources of an "SHVInfo" weapon component ahead of time. Always returns null.
TWeaponComponentBase* TGSilentHillInterface::PrecacheCustomWeaponComponents(TXMLPropertyFormatter& f, const char* name) // FUNCTION: SHH 0x10de9da0
{
	PRECACHE_WEAPON_COMPONENT(TWeaponComponentSHVInfo, "SHVInfo")
	return 0;
}


// Lists the game modes with their bit values: 1 for the shell, 2 for the game, 3 for both.
void TGSilentHillInterface::GetGameModeNames(TArray<TString>& modeNames, TArray<int>& modeFlags) // FUNCTION: SHH 0x10de9e80
{
	modeNames.Add("Shell");
	modeFlags.Add(1);
	modeNames.Add("Game");
	modeFlags.Add(2);
	modeNames.Add("All");
	modeFlags.Add(3);
}

// Returns the version text found between the first pair of quotes in version.txt, at most 15 characters. The
// file is read only once; the result is empty if it is missing.
char* TGSilentHillInterface::GetVersionNumber() // FUNCTION: SHH 0x10de9f80
{
	static char versionStr[16];
	static bool bCached = false;
	int i = 0;
	if (!bCached)
	{
		char verFileName[128];

		StrCpy(verFileName, TFileName::GetRoot());
		StrCat(verFileName, "version.txt");

		if (FILE* pFile = fopen(verFileName, "r"))
		{
			while (true)
			{
				char c = fgetc(pFile);
				if (feof(pFile)) break;
				if (c == '"')
				{
					while (true)
					{
						char ch = fgetc(pFile);
						if (feof(pFile)) break;
						if (ch == '"') break;
						versionStr[i] = ch;
						i++;
						if (i >= static_cast<int>(sizeof(versionStr)) - 1) break;
					}
					break;
				}
			}
			fclose(pFile);
		}
		versionStr[i] = 0;
		bCached = true;
	}
	return versionStr;
}




// Returns the memory budget of each memory category. The two platform flags have no effect.
const float* TGSilentHillInterface::QueryMemoryBudgets(bool forcePS2, bool forceXbox) // FUNCTION: SHH 0x10dea0e0
{
	return S_GetEp3Budgets(forcePS2, forceXbox);
}



// Returns the fixed table of memory budgets, one entry per category. Both platform flags are ignored.
const float* TGSilentHillInterface::S_GetEp3Budgets(bool, bool) // FUNCTION: SHH 0x10dea100
{
	static float s_Budgets[13] = { 133, 30, 25, 3, 5, 15, 20, 15, 0, 0, 0 };
	return s_Budgets;
}
// Creates one of the game's own AI actions, such as Follow or RushPosition, or asks the core for the others.
TAIActionBase* TGSilentHillInterface::AI_AllocateAction(int eAction) // FUNCTION: SHH 0x10dea110
{
	switch (eAction)
	{
#define AI_ALLOC_ACTION(Name) case ACTIONTYPE_##Name: { TAIActionBase* pNewAction = new TAIAction##Name; pNewAction->m_eActionType = (EAIActionType)ACTIONTYPE_##Name; return pNewAction; } break;
#include "SHV_AIEnumValues.h"
#undef AI_ALLOC_ACTION
	default:
		return TGCoreInterface::AI_AllocateAction(eAction);
	}
}
// Creates the DestroyBreakable, Follow or DodgeGunfire goal, and leaves every other goal to the core.
TAIGoalBase* TGSilentHillInterface::AI_AllocateGoal(int eGoal) // FUNCTION: SHH 0x10dea500
{
	switch (eGoal)
	{
#define AI_ALLOC_GOAL(Name) case GOALTYPE_##Name: { TAIGoalBase* pNewGoal = new TAIGoal##Name; pNewGoal->m_eGoalType = (EAIGoalType)GOALTYPE_##Name; return pNewGoal; } break;
#include "SHV_AIEnumValues.h"
#undef AI_ALLOC_GOAL
	default:
		return TGCoreInterface::AI_AllocateGoal(eGoal);
	}
}
// Creates one of the game's own AI sensors, such as those for lights and nurses, or asks the core for it.
TAISensorBase* TGSilentHillInterface::AI_AllocateSensor(int eSensor) // FUNCTION: SHH 0x10dea680
{
	switch (eSensor)
	{
#define AI_ALLOC_SENSOR(Name) case SENSORTYPE_##Name: { TAISensorBase* pNewSensor = new TAISensor##Name; pNewSensor->m_eSensorType = (EAISensorType)SENSORTYPE_##Name; return pNewSensor; } break;
#include "SHV_AIEnumValues.h"
#undef AI_ALLOC_SENSOR
	default:
		return TGCoreInterface::AI_AllocateSensor(eSensor);
	}
}



















































// Creates the AI states that are kept ready for reuse: those of the core, plus one feral stalk state.
void TGSilentHillInterface::AI_PreAllocateStates() // FUNCTION: SHH 0x10deac00
{
	TGCoreInterface::AI_PreAllocateStates();
	ASSERTMSG(STATE_Stalk < AI_GetNumberOfStates(), "State out of range!");
	TAIStateBase* pState = new TAIStateFeralStalk;
	pState->m_eStateType = STATE_Stalk;
	pState->m_sStateName = TIDStringLiteral("FeralStalk");
	m_dStateCache[STATE_Stalk].Add(pState);
}
// Finds a Silent Hill AI action by name, ignoring case. Names of core actions give ACTIONTYPE_INVALID.
EAIActionType TGSilentHillInterface::AI_ActionStringToEnum(const char* actionName) // FUNCTION: SHH 0x10dead60
{
	for (int i = ACTIONTYPE_MAX_CORE; i < ACTIONTYPE_MAX_SHV; i++)
	{
		if (!StrICmp(actionName, s_shvActionNames[i - ACTIONTYPE_MAX_CORE]))
			return static_cast<EAIActionType>(i);
	}
	return ACTIONTYPE_INVALID;
}


// Returns the name of a Silent Hill AI action, or an empty string for core actions and unknown values.
const char* TGSilentHillInterface::AI_ActionEnumToString(int eAction) // FUNCTION: SHH 0x10deadb0
{
	if (eAction >= ACTIONTYPE_MAX_CORE && eAction < ACTIONTYPE_MAX_SHV)
		return s_shvActionNames[eAction - ACTIONTYPE_MAX_CORE];
	return "";
}





// Finds a Silent Hill AI sensor by name, ignoring case. Names of core sensors give SENSORTYPE_INVALID.
EAISensorType TGSilentHillInterface::AI_SensorStringToEnum(const char* sensorName) // FUNCTION: SHH 0x10deade0
{
	for (unsigned short i = SENSORTYPE_MAX_CORE; i < SENSORTYPE_MAX_SHV; i++)
	{
		if (!StrICmp(sensorName, s_shvSensorNames[i - SENSORTYPE_MAX_CORE]))
			return static_cast<EAISensorType>(i);
	}
	return SENSORTYPE_INVALID;
}



// Returns the name of a Silent Hill AI sensor, or an empty string for core sensors and unknown values.
const char* TGSilentHillInterface::AI_SensorEnumToString(int eSensor) // FUNCTION: SHH 0x10deae40
{
	if (eSensor >= SENSORTYPE_MAX_CORE && eSensor < SENSORTYPE_MAX_SHV)
		return s_shvSensorNames[eSensor - SENSORTYPE_MAX_CORE];
	return "";
}



// Finds a Silent Hill AI goal by name, ignoring case. Names of core goals give GOALTYPE_INVALID.
EAIGoalType TGSilentHillInterface::AI_GoalStringToEnum(const char* goalName) // FUNCTION: SHH 0x10deae70
{
	for (unsigned short i = GOALTYPE_MAX_CORE; i < GOALTYPE_MAX_SHV; i++)
	{
		if (!StrICmp(goalName, s_shvGoalNames[i - GOALTYPE_MAX_CORE]))
			return static_cast<EAIGoalType>(i);
	}
	return GOALTYPE_INVALID;
}



// Returns the name of a Silent Hill AI goal, or an empty string for core goals and unknown values.
const char* TGSilentHillInterface::AI_GoalEnumToString(int eGoal) // FUNCTION: SHH 0x10deaed0
{
	if (eGoal >= GOALTYPE_MAX_CORE && eGoal < GOALTYPE_MAX_SHV)
		return s_shvGoalNames[eGoal - GOALTYPE_MAX_CORE];
	return "";
}


// Finds a Silent Hill stimulus by name, ignoring case, and returns its bit. The game's stimuli start at bit 13.
// An unknown name gives STIMTYPE_INVALID.
EAIStimulusType TGSilentHillInterface::AI_StimulusStringToEnum(const char* string) // FUNCTION: SHH 0x10deaf00
{
	for (int i = 0; s_shvStimTypeNames[i]; i++)
	{
		if (!StrICmp(s_shvStimTypeNames[i], string))
			return static_cast<EAIStimulusType>(1u << (i + SHV_FIRST_STIMULUS_BIT));
	}
	return STIMTYPE_INVALID;
}


// Returns the name of a Silent Hill stimulus from its single bit, or an empty string if the game does not
// define it.
const char* TGSilentHillInterface::AI_StimulusEnumToString(int eStimType) // FUNCTION: SHH 0x10deaf60
{
	for (int i = 0; s_shvStimTypeNames[i]; i++)
	{
		if ((1 << (i + SHV_FIRST_STIMULUS_BIT)) == eStimType)
			return s_shvStimTypeNames[i];
	}
	return "";
}



// Creates the attribute set list that reads the game's AI attributes from XML. The caller owns it.
TAIXMLAttributeSetList* TGSilentHillInterface::AI_AllocateAttributeXmlTemplate() // FUNCTION: SHH 0x10deafc0
{
	return new TAIXMLAttributeSetListSHV;
}
// Creates an AI attribute record that has the extra Silent Hill fields. The caller owns it.
TAIDB_AttributeSetRecord* TGSilentHillInterface::AI_AllocateAttributeDBRecord() // FUNCTION: SHH 0x10deb060
{
	return new TAIDB_AttributeSetRecordSHV;
}
// Creates an AI constants record that has the extra Silent Hill fields. The caller owns it.
TAIDB_ConstantsRecord* TGSilentHillInterface::AI_AllocateConstantsRecord() // FUNCTION: SHH 0x10deb0e0
{
	return new TAIDB_ConstantsRecordSHV;
}
// Creates the scripted-formation or melee movement controller, and leaves the other types to the core.
TAIMovementControllerBase* TGSilentHillInterface::AI_AllocateMovementController(int eController) // FUNCTION: SHH 0x10deb1b0
{
	switch (eController)
	{
	case MOVEMENTCONTROLLER_FormationScript:
		{
			TAIMovementControllerFormationScript* pCtrl = new TAIMovementControllerFormationScript;
			pCtrl->m_eController = (EAIMovementController)MOVEMENTCONTROLLER_FormationScript;
			return pCtrl;
		}
		break;
	case MOVEMENTCONTROLLER_Melee:
		{
			TAIMovementControllerMelee* pCtrl = new TAIMovementControllerMelee;
			pCtrl->m_eController = (EAIMovementController)MOVEMENTCONTROLLER_Melee;
			return pCtrl;
		}
		break;
	default:
		return TGCoreInterface::AI_AllocateMovementController(eController);
	}
}
// Returns the number of AI actions, counting those of the core.
int TGSilentHillInterface::AI_GetNumberOfActions() // FUNCTION: SHH 0x10deb2d0
{
	return 62;
}












// Returns the number of AI sensors, counting those of the core.
int TGSilentHillInterface::AI_GetNumberOfSensors() // FUNCTION: SHH 0x10deb2e0
{
	return 29;
}


// Returns the number of AI goals, counting those of the core.
int TGSilentHillInterface::AI_GetNumberOfGoals() // FUNCTION: SHH 0x10deb2f0
{
	return 27;
}


// Returns the number of properties in an AI world state, counting those of the core.
int TGSilentHillInterface::AI_GetNumberOfWorldStateProps() // FUNCTION: SHH 0x10deb300
{
	return 22;
}
// Returns the number of AI character classes. The core defines none, so all of them are Silent Hill's.
int TGSilentHillInterface::AI_GetNumberOfCharacterClasses() // FUNCTION: SHH 0x10deb310
{
	return 26;
}
// Finds an AI character class by name, ignoring case. An unknown name gives CHARCLASS_INVALID.
EAICharClass TGSilentHillInterface::AI_CharacterClassStringToEnum(const char* characterClassName) // FUNCTION: SHH 0x10deb320
{
	for (unsigned int i = CHARCLASS_MAX_CORE; i < CHARCLASS_MAX_SHV; i++)
	{
		if (!StrICmp(s_shvCharClassNames[i], characterClassName))
			return static_cast<EAICharClass>(i);
	}
	return CHARCLASS_INVALID;
}



// Returns the name of an AI character class, or an empty string for a value out of range.
const char* TGSilentHillInterface::AI_CharacterClassEnumToString(int eCharClass) // FUNCTION: SHH 0x10deb370
{
	if (eCharClass < CHARCLASS_MAX_CORE || eCharClass >= CHARCLASS_MAX_SHV)
		return "";
	return s_shvCharClassNames[eCharClass];
}


// Finds a Silent Hill movement controller by name, ignoring case. Names of core controllers give
// MOVEMENTCONTROLLER_INVALID.
EAIMovementController TGSilentHillInterface::AI_MovementControllerStringToEnum(const char* movementControllerName) // FUNCTION: SHH 0x10deb3a0
{
	for (unsigned int i = MOVEMENTCONTROLLER_MAX_CORE; i < MOVEMENTCONTROLLER_MAX_SHV; i++)
	{
		if (!StrICmp(s_shvMovementControllerNames[i - MOVEMENTCONTROLLER_MAX_CORE], movementControllerName))
			return static_cast<EAIMovementController>(i);
	}
	return MOVEMENTCONTROLLER_INVALID;
}



// Returns the name of a Silent Hill movement controller, or an empty string for core and unknown values.
const char* TGSilentHillInterface::AI_MovementControllerEnumToString(int eController) // FUNCTION: SHH 0x10deb3f0
{
	if (eController < MOVEMENTCONTROLLER_MAX_CORE || eController >= MOVEMENTCONTROLLER_MAX_SHV)
		return "";
	return s_shvMovementControllerNames[eController - MOVEMENTCONTROLLER_MAX_CORE];
}





// Meant to play the outro movie set in the startup parameters, if one is set and the player is alive. It has no
// effect: the game manager works out the file name but never plays the movie.
void TGSilentHillInterface::PlayOutroMovie() // FUNCTION: SHH 0x10deb420
{
	if (TGO::GetPlayer() && TGO::GetPlayer()->m_health.current > 0.0f)
	{
		TString& strOutro = IStandard->base.pIF->pStaticParams->strOutroMovie;
		if (!strOutro.IsEmpty())
		{
			TManager_SilentHill::Instance()->PlayOutroMovie(*strOutro);
		}
	}
}
// Returns true while a conversation with dialogue choices is running.
bool TGSilentHillInterface::DialogTreeActive() // FUNCTION: SHH 0x10deb4b0
{
	return IDialogueTreeManager::Instance()->IsDialogueTreeActive();
}

// Spawns the named type, trying it as a weapon first and then through the original spawn command. Does nothing
// when no type is given.
bool TConsoleCommandSpawnNew::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x10deb4d0
{
	if (args.Length() < 2)
		return true;

	if (TGSilentHillInterface::SpawnWeapon(args))
		return true;

	if (m_pOldCmd)
		return m_pOldCmd->Execute(args);

	return false;
}




// Makes the controller rumble through the player character. Does nothing if there is no player.
void TGSilentHillInterface::PlayGlobalRumble(const char* rumbleName, float duration, float fadeUpTime, float fadeDownTime, bool loop, int rumbleSource, float range) // FUNCTION: SHH 0x10deb530
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pCharacter)
		pCharacter->Rumble(rumbleName, duration, fadeUpTime, fadeDownTime, loop, rumbleSource, range);
}









// Turns a character state name into its bit. Silent Hill adds no states, so the core's names are the only ones.
unsigned int TGSilentHillInterface::StateNameToBit(const char* StateName) // FUNCTION: SHH 0x10deb590
{
	return TGCoreInterface::StateNameToBit(StateName);
}













// Finds the category flag for an animation sequence category name, ignoring case. Covers the game's attack,
// defense and weapon-held categories first, then the core's.
unsigned int TGSilentHillInterface::SequenceCategoryToBit(const char* pCategoryName) // FUNCTION: SHH 0x10deb5b0
{
	if (!StrICmp(pCategoryName, "defenseOffer")) return _sqcat_defenseOffer;
	if (!StrICmp(pCategoryName, "blockBreaker")) return _sqcat_blockBreaker;
	if (!StrICmp(pCategoryName, "perfectDefense")) return _sqcat_perfectDefense;
	if (!StrICmp(pCategoryName, "openerAttack")) return _sqcat_openerAttack;
	if (!StrICmp(pCategoryName, "lightAttack")) return _sqcat_lightAttack;
	if (!StrICmp(pCategoryName, "heavyAttack")) return _sqcat_heavyAttack;
	if (!StrICmp(pCategoryName, "groundAttack")) return _sqcat_groundAttack;
	if (!StrICmp(pCategoryName, "dodgeAttack")) return _sqcat_dodgeAttack;
	if (!StrICmp(pCategoryName, "upAttack")) return _sqcat_upAttack;
	if (!StrICmp(pCategoryName, "downAttack")) return _sqcat_downAttack;
	if (!StrICmp(pCategoryName, "leftAttack")) return _sqcat_leftAttack;
	if (!StrICmp(pCategoryName, "rightAttack")) return _sqcat_rightAttack;
	if (!StrICmp(pCategoryName, "recoil")) return _sqcat_recoil;
	if (!StrICmp(pCategoryName, "Stalk_Left")) return _sqcat_Stalk_Left;
	if (!StrICmp(pCategoryName, "Stalk_Right")) return _sqcat_Stalk_Right;
	if (!StrICmp(pCategoryName, "knifeHeld")) return _sqcat_knifeHeld;
	if (!StrICmp(pCategoryName, "pipeHeld")) return _sqcat_pipeHeld;
	if (!StrICmp(pCategoryName, "axeHeld")) return _sqcat_axeHeld;
	if (!StrICmp(pCategoryName, "sawHeld")) return _sqcat_sawHeld;
	if (!StrICmp(pCategoryName, "pistolHeld")) return _sqcat_pistolHeld;
	if (!StrICmp(pCategoryName, "shotgunHeld")) return _sqcat_shotgunHeld;
	if (!StrICmp(pCategoryName, "rifleHeld")) return _sqcat_rifleHeld;
	if (!StrICmp(pCategoryName, "laserHeld")) return _sqcat_laserHeld;
	if (!StrICmp(pCategoryName, "amnBF")) return _sqcat_amnBF;
	if (!StrICmp(pCategoryName, "vulnerable")) return _sqcat_vulnerable;
	return TGCoreInterface::SequenceCategoryToBit(pCategoryName);
}
















// Lists the names of all categories set in the given bits, separated by commas. The core's own category names
// are added at the end, with no comma between the two groups.
TString TGSilentHillInterface::BitsToSequenceCategoryString(TBitField<96> cats) // FUNCTION: SHH 0x10deb8d0
{
	TString str;

	if (cats.IsSet(_sqcat_defenseOffer)) str.Append(TString("%s%s", str.Length() ? ", " : "", "defenseOffer"));
	if (cats.IsSet(_sqcat_blockBreaker)) str.Append(TString("%s%s", str.Length() ? ", " : "", "blockBreaker"));
	if (cats.IsSet(_sqcat_perfectDefense)) str.Append(TString("%s%s", str.Length() ? ", " : "", "perfectDefense"));
	if (cats.IsSet(_sqcat_openerAttack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "openerAttack"));
	if (cats.IsSet(_sqcat_lightAttack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "lightAttack"));
	if (cats.IsSet(_sqcat_heavyAttack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "heavyAttack"));
	if (cats.IsSet(_sqcat_groundAttack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "groundAttack"));
	if (cats.IsSet(_sqcat_dodgeAttack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "dodgeAttack"));
	if (cats.IsSet(_sqcat_upAttack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "upAttack"));
	if (cats.IsSet(_sqcat_downAttack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "downAttack"));
	if (cats.IsSet(_sqcat_leftAttack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "leftAttack"));
	if (cats.IsSet(_sqcat_rightAttack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "rightAttack"));
	if (cats.IsSet(_sqcat_recoil)) str.Append(TString("%s%s", str.Length() ? ", " : "", "recoil"));
	if (cats.IsSet(_sqcat_Stalk_Left)) str.Append(TString("%s%s", str.Length() ? ", " : "", "Stalk_Left"));
	if (cats.IsSet(_sqcat_Stalk_Right)) str.Append(TString("%s%s", str.Length() ? ", " : "", "Stalk_Right"));
	if (cats.IsSet(_sqcat_knifeHeld)) str.Append(TString("%s%s", str.Length() ? ", " : "", "knifeHeld"));
	if (cats.IsSet(_sqcat_pipeHeld)) str.Append(TString("%s%s", str.Length() ? ", " : "", "pipeHeld"));
	if (cats.IsSet(_sqcat_axeHeld)) str.Append(TString("%s%s", str.Length() ? ", " : "", "axeHeld"));
	if (cats.IsSet(_sqcat_sawHeld)) str.Append(TString("%s%s", str.Length() ? ", " : "", "sawHeld"));
	if (cats.IsSet(_sqcat_pistolHeld)) str.Append(TString("%s%s", str.Length() ? ", " : "", "pistolHeld"));
	if (cats.IsSet(_sqcat_shotgunHeld)) str.Append(TString("%s%s", str.Length() ? ", " : "", "shotgunHeld"));
	if (cats.IsSet(_sqcat_rifleHeld)) str.Append(TString("%s%s", str.Length() ? ", " : "", "rifleHeld"));
	if (cats.IsSet(_sqcat_laserHeld)) str.Append(TString("%s%s", str.Length() ? ", " : "", "laserHeld"));
	if (cats.IsSet(_sqcat_amnBF)) str.Append(TString("%s%s", str.Length() ? ", " : "", "amnBF"));
	if (cats.IsSet(_sqcat_vulnerable)) str.Append(TString("%s%s", str.Length() ? ", " : "", "vulnerable"));
	str.Append(TGCoreInterface::BitsToSequenceCategoryString(cats));
	return str;
}
















struct TAIStateBase;
struct IInstance;

// FUNCTION: SHH 0x10dee9c0 ??0?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAE@XZ
// FUNCTION: SHH 0x10deea40 ??1?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAE@XZ
// FUNCTION: SHH 0x10deeb70 ?OnHeapSwitch@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAEXXZ
// FUNCTION: SHH 0x10deebb0 ?OnHeapReset@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAEXXZ
// FUNCTION: SHH 0x10deecb0 ?InsertAtIndex@?$TArray@PAUIInstance@@@@QAEXHABQAUIInstance@@@Z
// FUNCTION: SHH 0x10def580 ??_G?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10def600 ?SetLength@?$TArray@PAUIInstance@@@@QAEXHABQAUIInstance@@@Z
// FUNCTION: SHH 0x10deedb0 ??0?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAE@XZ
// FUNCTION: SHH 0x10deee30 ??1?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAE@XZ
// FUNCTION: SHH 0x10deef30 ?OnHeapSwitch@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAEXXZ
// FUNCTION: SHH 0x10deef70 ?OnHeapReset@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAEXXZ
// FUNCTION: SHH 0x10def9c0 ?At@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEAAUTAIDB_AttributeSetRecordSHV@@H@Z
// FUNCTION: SHH 0x10defac0 ??$Destroy@PAUTAIDB_AttributeSetRecordSHV@@@opt@@YAXPAUTAIDB_AttributeSetRecordSHV@@0@Z
// FUNCTION: SHH 0x10defc00 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
// FUNCTION: SHH 0x10defdd0 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
// FUNCTION: SHH 0x10deff30 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
// FUNCTION: SHH 0x10df0100 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
// FUNCTION: SHH 0x10df01c0 ?SetLength@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEXHABUTAIDB_AttributeSetRecordSHV@@@Z
// FUNCTION: SHH 0x10df0360 ?Add@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEHABUTAIDB_AttributeSetRecordSHV@@@Z
// FUNCTION: SHH 0x10df06a0 ?Erase@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEXPAUTAIDB_AttributeSetRecordSHV@@0@Z
// FUNCTION: SHH 0x10df07d0 ?SetAllocLength@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEXH@Z
// FUNCTION: SHH 0x10df0950 ?Expand@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@AAEXH@Z
// FUNCTION: SHH 0x10df09f0 ?Allocate@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@CAPAUTAIDB_AttributeSetRecordSHV@@H@Z
// FUNCTION: SHH 0x10df0a40 ?MoveToNewBuffer@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@AAEXXZ
// FUNCTION: SHH 0x10def5c0 ??_G?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee0f0 ??_ETGSilentHillInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee130 ??1TGCoreInterface@@QAE@XZ
// FUNCTION: SHH 0x10dee640 ??_E?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee920 ?XML_Serialize@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10dee970 ?GetNumAttribSets@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEHXZ
// FUNCTION: SHH 0x10dee990 ?GetRecordByIndex@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEPAUTAIDB_AttributeSetRecord@@H@Z
// FUNCTION: SHH 0x10dee180 ??1TScriptBindNameList@@QAE@XZ // Needs the script-bind type and its registration helpers.
// FUNCTION: SHH 0x10dee4c0 ??_GTAIActionEvadeBackpedal@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee500 ??_GTAISensorPartnerPosition@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee540 ??_GTAISensorApproachingCharacter@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee580 ??_GTAISensorNeedlerRetreatPosition@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee5c0 ??_GTAIXMLAttributeSetListSHV@@UAEPAXI@Z // Needs the retail record serializer or its remaining special-member expansion.
// FUNCTION: SHH 0x10dee8e0 ??_GTAIMovementControllerFormationScript@@UAEPAXI@Z
// FUNCTION: SHH 0x10def040 ??$?6UILevelProperties@@@@YAAAUTArchive@@AAU0@AAPAUILevelProperties@@@Z
// FUNCTION: SHH 0x10def2f0 ??$?6PAUIInstance@@@@YAAAUTArchive@@AAU0@AAU?$TArray@PAUIInstance@@@@@Z
// FUNCTION: SHH 0x10def410 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
// FUNCTION: SHH 0x10def700 ?Insert@?$TArray@PAUIInstance@@@@QAEPAPAUIInstance@@PAPAU2@ABQAU2@@Z
// FUNCTION: SHH 0x10defb40 ??$WriteArrayHeader@PAUIInstance@@@detail@@YAXAAUTArchive@@ABU?$TArray@PAUIInstance@@@@@Z
// FUNCTION: SHH 0x10df0190 ??1TAIDB_AttributeSetRecordSHV@@QAE@XZ // Needs the retail record serializer or its remaining special-member expansion.
// FUNCTION: SHH 0x10df0ac0 ??$UninitializedCopy@PAUTAIDB_AttributeSetRecordSHV@@PAU1@@opt@@YAXPAUTAIDB_AttributeSetRecordSHV@@00@Z // Needs the retail record serializer or its remaining special-member expansion.
// FUNCTION: SHH 0x10df0bd0 ??$MoveOpt@PAUTAIDB_AttributeSetRecordSHV@@PAU1@@detail@opt@@YAXPAUTAIDB_AttributeSetRecordSHV@@00U?$IsPODTag@$0A@@01@@Z // Needs the retail record serializer or its remaining special-member expansion.
