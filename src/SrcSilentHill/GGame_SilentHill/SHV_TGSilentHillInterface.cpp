// include: c:\slayer\pc\srccore\gcore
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
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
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
struct TResource_Base;
void GameManager_CreateSilentHill(float& elapse, unsigned int& flags);
void* SlayEdScene_Serialize(TArchive& archive, int resourceType, const TFileName& name, void* data);
// GLOBAL: SHH 0x11debd84
TGSilentHillInterface g_GSilentHillInterface;

// GLOBAL: SHH 0x118f9db8
const char* g_envAttackNames[8] =
{
	"None", "default", "Steam", "Fire", "Electrical", "Acid", "Explosion", 0
};

static const char* sg_ScriptBindTypeNames[] = { "Level", "Character", "IMS", "Weapon" };

// GLOBAL: SHH 0x118f9cf0
static const char* s_shvCharClassNames[] =
{
	"Default", "Alex", "Elle", "Sheriff", "Doctor", "Curtis", "Joshua", "Adam",
	"Mayor", "Judge", "Lillian", "Order", "Feral", "AxeHead", "Lurker", "Swarm",
	"Smog", "Needler", "Nurse", "Siam", "PyramidHead", "Sepulcher", "Meatsack",
	"BloodBoss", "Asphyxia", "Amnion", 0
};
































static const int SHV_FIRST_STIMULUS_BIT = 13;



















#include "../../Slayer/StdGlobal/StdGlobalParams.h"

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






































































































































































































void ResourcePreLoadCallback(TResource_Base&) // FUNCTION: SHH 0x10de7170
{















}


void ResourcePostLoadCallback(TResource_Base&) // FUNCTION: SHH 0x10de7180
{


















}
















void GameManager_CompleteSilentHillLoad(float&, unsigned int&) {} // FUNCTION: SHH 0x10de7300



void GameManager_TermSilentHill(float&, unsigned int&) // FUNCTION: SHH 0x10de7310
{
	TGCoreInterface::CoreInterfaceDestroy();
}


void GameManager_TickSilentHill(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10de7320 // Awaits comparison against the retail callback.
{
	if (gGame)
	{
		if (!gGame->ExecFrame(elapse, true))
			flags |= GAME_MANAGEMENT_RELOAD;
	}
}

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


































bool TGameManager::SetupGameSpecificModules() // FUNCTION: SHH 0x10de7580 // Awaits comparison of the loader callbacks and asset registration.
{
	m_loaders.Modify("GAME", GameManager_CreateSilentHill);
	m_loaders.Modify("COMPLETELOAD", GameManager_CompleteSilentHillLoad);
	m_unLoaders.Modify("GAME", GameManager_TermSilentHill);
	m_tickers.Modify("GAME", GameManager_TickSilentHill);

	TResourceManager::RegisterAssetType(RESOURCETYPE_SLAYEDSCENE, false, SlayEdScene_Serialize, 0, 0, 0, 0, 0);

	return true;
}













TGSilentHillInterface::TGSilentHillInterface() // FUNCTION: SHH 0x10de7600
{
	SetGCoreInterface(this);
	m_pSilentHillOptions = 0;
}
void TGSilentHillInterface::SortSingletonsForInit(TArray<IObject*>& dObject) // FUNCTION: SHH 0x10de7720
{}

TGSilentHillInterface::~TGSilentHillInterface() // FUNCTION: SHH 0x10de7670
{
	SetGCoreInterface(0);
	if (m_pSilentHillOptions)
		delete m_pSilentHillOptions;
}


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












void TGSilentHillInterface::DeInit() // FUNCTION: SHH 0x10de7860
{
	TGCoreInterface::DeInit();
}



void TGSilentHillInterface::SlayEd_Init() // FUNCTION: SHH 0x10de7880
{
	TGCoreInterface::SlayEd_Init();
}



void TGSilentHillInterface::SlayEd_Deinit() // FUNCTION: SHH 0x10de78a0
{
	TGCoreInterface::SlayEd_Deinit();
}



void TGSilentHillInterface::ScriptAllocatorInit(TIF_Standard* pStandard, const TString& gameName) // FUNCTION: SHH 0x10de78c0
{
	StdInterfaceAssign(pStandard->base);
	TGCoreInterface::ScriptAllocatorInit(pStandard, gameName);
}



void TGSilentHillInterface::ScriptAllocatorDeinit(TIF_Standard* pStandard) // FUNCTION: SHH 0x10de78f0
{
	TGCoreInterface::ScriptAllocatorDeinit(pStandard);
	StdInterfaceAssign(pStandard->base);
}

#include "SHV_TFlashlight.h"
#include "SHV_CamComInvestigation.h"
#include "TGameFacialAnimation.h"
#include "SHV_IInvestigation.h"
#include "SHV_IInvestigationPuzzleController.h"


bool TConsoleCommandTest::Execute(const TArray<TString>&) // FUNCTION: SHH 0x10de7920
{
	return true;
}



void TGSilentHillInterface::GetScriptBindTypeNames(const char**& ppszTypeNames, int& lNumTypes) const // FUNCTION: SHH 0x10de7930
{
	ppszTypeNames = sg_ScriptBindTypeNames;
	lNumTypes = sizeof(sg_ScriptBindTypeNames) / sizeof(*sg_ScriptBindTypeNames);
}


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















































void TGSilentHillInterface::InstanceInit() // FUNCTION: SHH 0x10de8ef0
{
	TGCoreInterface::InstanceInit();
}
ICameraControlManager* TGSilentHillInterface::CreateCameraManager() // FUNCTION: SHH 0x10de8f10
{
	return new ICameraControlManagerSilentHill;
}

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











_UI::ILoadingScreenManager* TGSilentHillInterface::CreateLoadingScreen() // FUNCTION: SHH 0x10de93e0
{
	return new _UI::ISilentHillLoadingScreenManager;
}
















void TGSilentHillInterface::AddRelaunchParameters(const TString&) // FUNCTION: SHH 0x10de9610
{
}



void TGSilentHillInterface::GetRelaunchParameters(TArray<TString>& dOutputParam, TArray<TString>& dClearParam, const TString& mapname) // FUNCTION: SHH 0x10de9620
{
	TGCoreInterface::GetRelaunchParameters(dOutputParam, dClearParam, mapname);
}



bool TGSilentHillInterface::GetDefaultPlayerMeshPath(TFileName& playerMeshFileName) // FUNCTION: SHH 0x10de9650
{
	playerMeshFileName.Clear();
	playerMeshFileName.SetPath("Chars");
	playerMeshFileName.SetFile(Info_Alex.m_dMeshData[0].m_pMeshNameHR);
	return true;
}



bool TGSilentHillInterface::GetDefaultPlayerScript(TString& data) // FUNCTION: SHH 0x10de96a0
{
	data = "SilentHill";
	return true;
}



const char** TGSilentHillInterface::GetEnvAttackNames() { return g_envAttackNames; } // FUNCTION: SHH 0x10de96c0
TGSilentHillInterface* TGSilentHillInterface::GetInterface() { return &g_GSilentHillInterface; } // FUNCTION: SHH 0x10de96d0

static inline TEInterface* IEngine() { return IStandard->base.pIF; }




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






















IWeapon* TGSilentHillInterface::SpawnWeapon(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10de9b60
{
	return SpawnWeapon(dArgs[1].GetBufPtr());
}





















void TGSilentHillInterface::GetGameModeNames(TArray<TString>& modeNames, TArray<int>& modeFlags) // FUNCTION: SHH 0x10de9e80
{
	modeNames.Add("Shell");
	modeFlags.Add(1);
	modeNames.Add("Game");
	modeFlags.Add(2);
	modeNames.Add("All");
	modeFlags.Add(3);
}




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





const float* TGSilentHillInterface::QueryMemoryBudgets(bool forcePS2, bool forceXbox) // FUNCTION: SHH 0x10dea0e0
{
	return S_GetEp3Budgets(forcePS2, forceXbox);
}




const float* TGSilentHillInterface::S_GetEp3Budgets(bool, bool) // FUNCTION: SHH 0x10dea100
{
	static const float s_Budgets[] = { 133, 30, 25, 3, 5, 15, 20, 15, 0, 0, 0 };
	return s_Budgets;
}














































































void TGSilentHillInterface::AI_PreAllocateStates() // FUNCTION: SHH 0x10deac00
{
	TGCoreInterface::AI_PreAllocateStates();
	ASSERTMSG(STATE_Stalk < AI_GetNumberOfStates(), "State out of range!");
	TAIStateBase* pState = new TAIStateFeralStalk;
	pState->m_eStateType = STATE_Stalk;
	pState->m_sStateName = TIDStringLiteral("FeralStalk");
	m_dStateCache[STATE_Stalk].Add(pState);
}

EAIActionType TGSilentHillInterface::AI_ActionStringToEnum(const char* actionName) // FUNCTION: SHH 0x10dead60
{
	for (int i = ACTIONTYPE_MAX_CORE; i < ACTIONTYPE_MAX_SHV; i++)
	{
		if (!StrICmp(actionName, s_shvActionNames[i - ACTIONTYPE_MAX_CORE]))
			return static_cast<EAIActionType>(i);
	}
	return ACTIONTYPE_INVALID;
}






const char* TGSilentHillInterface::AI_ActionEnumToString(int eAction) // FUNCTION: SHH 0x10deadb0
{
	if (eAction >= ACTIONTYPE_MAX_CORE && eAction < ACTIONTYPE_MAX_SHV)
		return s_shvActionNames[eAction - ACTIONTYPE_MAX_CORE];
	return "";
}






EAISensorType TGSilentHillInterface::AI_SensorStringToEnum(const char* sensorName) // FUNCTION: SHH 0x10deade0
{
	for (unsigned short i = SENSORTYPE_MAX_CORE; i < SENSORTYPE_MAX_SHV; i++)
	{
		if (!StrICmp(sensorName, s_shvSensorNames[i - SENSORTYPE_MAX_CORE]))
			return static_cast<EAISensorType>(i);
	}
	return SENSORTYPE_INVALID;
}




const char* TGSilentHillInterface::AI_SensorEnumToString(int eSensor) // FUNCTION: SHH 0x10deae40
{
	if (eSensor >= SENSORTYPE_MAX_CORE && eSensor < SENSORTYPE_MAX_SHV)
		return s_shvSensorNames[eSensor - SENSORTYPE_MAX_CORE];
	return "";
}




EAIGoalType TGSilentHillInterface::AI_GoalStringToEnum(const char* goalName) // FUNCTION: SHH 0x10deae70
{
	for (unsigned short i = GOALTYPE_MAX_CORE; i < GOALTYPE_MAX_SHV; i++)
	{
		if (!StrICmp(goalName, s_shvGoalNames[i - GOALTYPE_MAX_CORE]))
			return static_cast<EAIGoalType>(i);
	}
	return GOALTYPE_INVALID;
}




const char* TGSilentHillInterface::AI_GoalEnumToString(int eGoal) // FUNCTION: SHH 0x10deaed0
{
	if (eGoal >= GOALTYPE_MAX_CORE && eGoal < GOALTYPE_MAX_SHV)
		return s_shvGoalNames[eGoal - GOALTYPE_MAX_CORE];
	return "";
}




EAIStimulusType TGSilentHillInterface::AI_StimulusStringToEnum(const char* string) // FUNCTION: SHH 0x10deaf00
{
	for (int i = 0; s_shvStimTypeNames[i]; i++)
	{
		if (!StrICmp(s_shvStimTypeNames[i], string))
			return static_cast<EAIStimulusType>(1u << (i + SHV_FIRST_STIMULUS_BIT));
	}
	return STIMTYPE_INVALID;
}




const char* TGSilentHillInterface::AI_StimulusEnumToString(int eStimType) // FUNCTION: SHH 0x10deaf60
{
	for (int i = 0; s_shvStimTypeNames[i]; i++)
	{
		if ((1 << (i + SHV_FIRST_STIMULUS_BIT)) == eStimType)
			return s_shvStimTypeNames[i];
	}
	return "";
}





TAIXMLAttributeSetList* TGSilentHillInterface::AI_AllocateAttributeXmlTemplate() // FUNCTION: SHH 0x10deafc0
{
	return new TAIXMLAttributeSetListSHV;
}

TAIDB_AttributeSetRecord* TGSilentHillInterface::AI_AllocateAttributeDBRecord() // FUNCTION: SHH 0x10deb060
{
	return new TAIDB_AttributeSetRecordSHV;
}

TAIDB_ConstantsRecord* TGSilentHillInterface::AI_AllocateConstantsRecord() // FUNCTION: SHH 0x10deb0e0
{
	return new TAIDB_ConstantsRecordSHV;
}














int TGSilentHillInterface::AI_GetNumberOfActions() // FUNCTION: SHH 0x10deb2d0
{
	return 62;
}























int TGSilentHillInterface::AI_GetNumberOfSensors() // FUNCTION: SHH 0x10deb2e0
{
	return 29;
}



int TGSilentHillInterface::AI_GetNumberOfGoals() // FUNCTION: SHH 0x10deb2f0
{
	return 27;
}



int TGSilentHillInterface::AI_GetNumberOfWorldStateProps() // FUNCTION: SHH 0x10deb300
{
	return 22;
}

int TGSilentHillInterface::AI_GetNumberOfCharacterClasses() // FUNCTION: SHH 0x10deb310
{
	return 26;
}
EAICharClass TGSilentHillInterface::AI_CharacterClassStringToEnum(const char* characterClassName) // FUNCTION: SHH 0x10deb320
{
	for (unsigned int i = CHARCLASS_MAX_CORE; i < CHARCLASS_MAX_SHV; i++)
	{
		if (!StrICmp(s_shvCharClassNames[i], characterClassName))
			return static_cast<EAICharClass>(i);
	}
	return CHARCLASS_INVALID;
}




const char* TGSilentHillInterface::AI_CharacterClassEnumToString(int eCharClass) // FUNCTION: SHH 0x10deb370
{
	if (eCharClass < CHARCLASS_MAX_CORE || eCharClass >= CHARCLASS_MAX_SHV)
		return "";
	return s_shvCharClassNames[eCharClass];
}




EAIMovementController TGSilentHillInterface::AI_MovementControllerStringToEnum(const char* movementControllerName) // FUNCTION: SHH 0x10deb3a0
{
	for (unsigned int i = MOVEMENTCONTROLLER_MAX_CORE; i < MOVEMENTCONTROLLER_MAX_SHV; i++)
	{
		if (!StrICmp(s_shvMovementControllerNames[i - MOVEMENTCONTROLLER_MAX_CORE], movementControllerName))
			return static_cast<EAIMovementController>(i);
	}
	return MOVEMENTCONTROLLER_INVALID;
}




const char* TGSilentHillInterface::AI_MovementControllerEnumToString(int eController) // FUNCTION: SHH 0x10deb3f0
{
	if (eController < MOVEMENTCONTROLLER_MAX_CORE || eController >= MOVEMENTCONTROLLER_MAX_SHV)
		return "";
	return s_shvMovementControllerNames[eController - MOVEMENTCONTROLLER_MAX_CORE];
}



















bool TGSilentHillInterface::DialogTreeActive() // FUNCTION: SHH 0x10deb4b0
{
	return IDialogueTreeManager::Instance()->IsDialogueTreeActive();
}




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





void TGSilentHillInterface::PlayGlobalRumble(const char* rumbleName, float duration, float fadeUpTime, float fadeDownTime, bool loop, int rumbleSource, float range) // FUNCTION: SHH 0x10deb530
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pCharacter)
		pCharacter->Rumble(rumbleName, duration, fadeUpTime, fadeDownTime, loop, rumbleSource, range);
}










unsigned int TGSilentHillInterface::StateNameToBit(const char* StateName) // FUNCTION: SHH 0x10deb590
{
	return TGCoreInterface::StateNameToBit(StateName);
}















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

template TArray<TArray<TAIStateBase*> >::TArray();
template TArray<TArray<TAIStateBase*> >::~TArray();
template void TArray<TArray<TAIStateBase*> >::OnHeapSwitch();
template void TArray<TArray<TAIStateBase*> >::OnHeapReset();
template void TArray<IInstance*>::InsertAtIndex(int, IInstance* const&);
template void TArray<IInstance*>::SetLength(int, IInstance* const&);

// FUNCTION: SHH 0x10deedb0 ??0?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAE@XZ
template TArray<TAIDB_AttributeSetRecordSHV>::TArray();
// FUNCTION: SHH 0x10deee30 ??1?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAE@XZ
template TArray<TAIDB_AttributeSetRecordSHV>::~TArray();
// FUNCTION: SHH 0x10deef30 ?OnHeapSwitch@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAEXXZ
template void TArray<TAIDB_AttributeSetRecordSHV>::OnHeapSwitch();
// FUNCTION: SHH 0x10deef70 ?OnHeapReset@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAEXXZ
template void TArray<TAIDB_AttributeSetRecordSHV>::OnHeapReset();
// FUNCTION: SHH 0x10def9c0 ?At@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEAAUTAIDB_AttributeSetRecordSHV@@H@Z
template TAIDB_AttributeSetRecordSHV& TArray<TAIDB_AttributeSetRecordSHV>::At(int);
// FUNCTION: SHH 0x10defac0 ??$Destroy@PAUTAIDB_AttributeSetRecordSHV@@@opt@@YAXPAUTAIDB_AttributeSetRecordSHV@@0@Z
template void opt::Destroy<TAIDB_AttributeSetRecordSHV*>(TAIDB_AttributeSetRecordSHV*, TAIDB_AttributeSetRecordSHV*);
// FUNCTION: SHH 0x10defc00 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIDB_AttributeSetRecordSHV>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecordSHV>&, int);
// FUNCTION: SHH 0x10defdd0 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIDB_AttributeSetRecordSHV>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecordSHV>&, int);
// FUNCTION: SHH 0x10deff30 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIDB_AttributeSetRecordSHV>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecordSHV>&, int);
// FUNCTION: SHH 0x10df0100 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIDB_AttributeSetRecordSHV>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecordSHV>&, int);
// FUNCTION: SHH 0x10df01c0 ?SetLength@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEXHABUTAIDB_AttributeSetRecordSHV@@@Z
template void TArray<TAIDB_AttributeSetRecordSHV>::SetLength(int, TAIDB_AttributeSetRecordSHV const&);
// FUNCTION: SHH 0x10df0360 ?Add@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEHABUTAIDB_AttributeSetRecordSHV@@@Z
template int TArray<TAIDB_AttributeSetRecordSHV>::Add(TAIDB_AttributeSetRecordSHV const&);
// FUNCTION: SHH 0x10df06a0 ?Erase@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEXPAUTAIDB_AttributeSetRecordSHV@@0@Z
template void TArray<TAIDB_AttributeSetRecordSHV>::Erase(TAIDB_AttributeSetRecordSHV*, TAIDB_AttributeSetRecordSHV*);
// FUNCTION: SHH 0x10df07d0 ?SetAllocLength@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEXH@Z
template void TArray<TAIDB_AttributeSetRecordSHV>::SetAllocLength(int);
// FUNCTION: SHH 0x10df0950 ?Expand@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@AAEXH@Z
template void TArray<TAIDB_AttributeSetRecordSHV>::Expand(int);
// FUNCTION: SHH 0x10df09f0 ?Allocate@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@CAPAUTAIDB_AttributeSetRecordSHV@@H@Z
template TAIDB_AttributeSetRecordSHV* TArray<TAIDB_AttributeSetRecordSHV>::Allocate(int);
// FUNCTION: SHH 0x10df0a40 ?MoveToNewBuffer@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@AAEXXZ
template void TArray<TAIDB_AttributeSetRecordSHV>::MoveToNewBuffer();
// FUNCTION: SHH 0x10def5c0 ??_G?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10dee0f0 ??_ETGSilentHillInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee130 ??1TGCoreInterface@@QAE@XZ
// FUNCTION: SHH 0x10dee640 ??_E?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee920 ?XML_Serialize@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10dee970 ?GetNumAttribSets@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEHXZ
// FUNCTION: SHH 0x10dee990 ?GetRecordByIndex@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEPAUTAIDB_AttributeSetRecord@@H@Z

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

void TGSilentHillInterface::OnMapUnload() // FUNCTION: SHH 0x10de7820
{
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_ClearAll();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Subtitle_ClearAll();
}




void TGSilentHillInterface::DisplayDialogText(int nPriority, localization::TText text, localization::TText speakerName, IObject* pSpeaker, int nSlot, const char* pszVoiceFile, float fDuration) // FUNCTION: SHH 0x10de9460
{
	TGCoreInterface::DisplayDialogText(nPriority, text, speakerName, pSpeaker, nSlot, pszVoiceFile, fDuration);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Subtitle_Queue(text, speakerName, nSlot, fDuration);
}


TWeaponComponentBase* TGSilentHillInterface::ConstructCustomWeaponComponents(TXMLPropertyFormatter& formatter, const char* pComponentName) // FUNCTION: SHH 0x10de9b90
{
	if (!StrICmp(pComponentName, "SHVInfo"))
	{
		TWeaponComponentSHVInfo* pComp = new TWeaponComponentSHVInfo;
		pComp->XML_Serialize(formatter);
		return pComp;
	}
	if (!StrICmp(pComponentName, "WeaponRecoil"))
	{
		TWeaponComponentWallRecoil* pComp = new TWeaponComponentWallRecoil;
		pComp->XML_Serialize(formatter);
		return pComp;
	}
	if (!StrICmp(pComponentName, "AmmoSource"))
	{
		TWeaponComponentAmmoSource* pComp = new TWeaponComponentAmmoSource;
		pComp->XML_Serialize(formatter);
		return pComp;
	}
	if (!StrICmp(pComponentName, "SHVWear"))
	{
		TWeaponComponentSHVWear* pComp = new TWeaponComponentSHVWear;
		pComp->XML_Serialize(formatter);
		return pComp;
	}
	return 0;
}
TWeaponComponentBase* TGSilentHillInterface::PrecacheCustomWeaponComponents(TXMLPropertyFormatter& formatter, const char* pComponentName) // FUNCTION: SHH 0x10de9da0
{
	if (!StrICmp(pComponentName, "SHVInfo"))
	{
		TWeaponComponentSHVInfo* pComp = new TWeaponComponentSHVInfo;
		pComp->PreCache(formatter);
		delete pComp;
		return 0;
	}
	return 0;
}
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

TAIActionBase* TGSilentHillInterface::AI_AllocateAction(int eActionType) // FUNCTION: SHH 0x10dea110
{
	switch (eActionType)
	{
	case ACTIONTYPE_DestroyBreakables:
		{
			TAIActionDestroyBreakables* pAction = new TAIActionDestroyBreakables;
			pAction->m_eActionType = (EAIActionType)ACTIONTYPE_DestroyBreakables;
			return pAction;
		}
		break;
	case ACTIONTYPE_Follow:
		{
			TAIActionFollow* pAction = new TAIActionFollow;
			pAction->m_eActionType = (EAIActionType)ACTIONTYPE_Follow;
			return pAction;
		}
		break;
	case ACTIONTYPE_DodgeStrafe:
		{
			TAIActionDodgeStrafe* pAction = new TAIActionDodgeStrafe;
			pAction->m_eActionType = (EAIActionType)ACTIONTYPE_DodgeStrafe;
			return pAction;
		}
		break;
	case ACTIONTYPE_EvadeBackpedal:
		{
			TAIActionEvadeBackpedal* pAction = new TAIActionEvadeBackpedal;
			pAction->m_eActionType = (EAIActionType)ACTIONTYPE_EvadeBackpedal;
			return pAction;
		}
		break;
	case ACTIONTYPE_GotoEnemyVisiblePosition:
		{
			TAIActionGotoEnemyVisiblePosition* pAction = new TAIActionGotoEnemyVisiblePosition;
			pAction->m_eActionType = (EAIActionType)ACTIONTYPE_GotoEnemyVisiblePosition;
			return pAction;
		}
		break;
	case ACTIONTYPE_RushPosition:
		{
			TAIActionRushPosition* pAction = new TAIActionRushPosition;
			pAction->m_eActionType = (EAIActionType)ACTIONTYPE_RushPosition;
			return pAction;
		}
		break;
	case ACTIONTYPE_GotoRetreatPosition:
		{
			TAIActionGotoRetreatPosition* pAction = new TAIActionGotoRetreatPosition;
			pAction->m_eActionType = (EAIActionType)ACTIONTYPE_GotoRetreatPosition;
			return pAction;
		}
		break;
	case ACTIONTYPE_NeedlerCeilingJump:
		{
			TAIActionNeedlerCeilingJump* pAction = new TAIActionNeedlerCeilingJump;
			pAction->m_eActionType = (EAIActionType)ACTIONTYPE_NeedlerCeilingJump;
			return pAction;
		}
		break;
	default:
		return TGCoreInterface::AI_AllocateAction(eActionType);
	}
}
TAIGoalBase* TGSilentHillInterface::AI_AllocateGoal(int eGoalType) // FUNCTION: SHH 0x10dea500
{
	switch (eGoalType)
	{
	case GOALTYPE_DestroyBreakable:
		{
			TAIGoalDestroyBreakable* pGoal = new TAIGoalDestroyBreakable;
			pGoal->m_eGoalType = (EAIGoalType)GOALTYPE_DestroyBreakable;
			return pGoal;
		}
		break;
	case GOALTYPE_Follow:
		{
			TAIGoalFollow* pGoal = new TAIGoalFollow;
			pGoal->m_eGoalType = (EAIGoalType)GOALTYPE_Follow;
			return pGoal;
		}
		break;
	case GOALTYPE_DodgeGunfire:
		{
			TAIGoalDodgeGunfire* pGoal = new TAIGoalDodgeGunfire;
			pGoal->m_eGoalType = (EAIGoalType)GOALTYPE_DodgeGunfire;
			return pGoal;
		}
		break;
	default:
		return TGCoreInterface::AI_AllocateGoal(eGoalType);
	}
}
TAISensorBase* TGSilentHillInterface::AI_AllocateSensor(int eSensorType) // FUNCTION: SHH 0x10dea680
{
	switch (eSensorType)
	{
	case SENSORTYPE_Breakables:
		{
			TAISensorBreakables* pSensor = new TAISensorBreakables;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_Breakables;
			return pSensor;
		}
		break;
	case SENSORTYPE_PartnerPosition:
		{
			TAISensorPartnerPosition* pSensor = new TAISensorPartnerPosition;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_PartnerPosition;
			return pSensor;
		}
		break;
	case SENSORTYPE_NurseHearDisturbance:
		{
			TAISensorNurseHearDisturbance* pSensor = new TAISensorNurseHearDisturbance;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_NurseHearDisturbance;
			return pSensor;
		}
		break;
	case SENSORTYPE_NurseSeeCharacter:
		{
			TAISensorNurseSeeCharacter* pSensor = new TAISensorNurseSeeCharacter;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_NurseSeeCharacter;
			return pSensor;
		}
		break;
	case SENSORTYPE_ApproachingCharacter:
		{
			TAISensorApproachingCharacter* pSensor = new TAISensorApproachingCharacter;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_ApproachingCharacter;
			return pSensor;
		}
		break;
	case SENSORTYPE_EnemyVisiblePosition:
		{
			TAISensorEnemyVisiblePosition* pSensor = new TAISensorEnemyVisiblePosition;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_EnemyVisiblePosition;
			return pSensor;
		}
		break;
	case SENSORTYPE_SafeFirePosition:
		{
			TAISensorSafeFirePosition* pSensor = new TAISensorSafeFirePosition;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_SafeFirePosition;
			return pSensor;
		}
		break;
	case SENSORTYPE_Lights:
		{
			TAISensorLights* pSensor = new TAISensorLights;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_Lights;
			return pSensor;
		}
		break;
	case SENSORTYPE_NeedlerFleshSack:
		{
			TAISensorNeedlerFleshSack* pSensor = new TAISensorNeedlerFleshSack;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_NeedlerFleshSack;
			return pSensor;
		}
		break;
	case SENSORTYPE_PartnerIsInCombat:
		{
			TAISensorPartnerIsInCombat* pSensor = new TAISensorPartnerIsInCombat;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_PartnerIsInCombat;
			return pSensor;
		}
		break;
	case SENSORTYPE_NeedlerRetreatPosition:
		{
			TAISensorNeedlerRetreatPosition* pSensor = new TAISensorNeedlerRetreatPosition;
			pSensor->m_eSensorType = (EAISensorType)SENSORTYPE_NeedlerRetreatPosition;
			return pSensor;
		}
		break;
	default:
		return TGCoreInterface::AI_AllocateSensor(eSensorType);
	}
}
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
