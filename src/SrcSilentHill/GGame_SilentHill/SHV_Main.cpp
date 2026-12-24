#include "RenderAPI.h"
#include "SHV_Main.h"
#include "SHV_IPersistentData.h"
#include "GO.h"
#include "../../SrcCore/GCore/GObjects/GPhysicsInterface.h"
#include "SceneBoneAnimAPI.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "input.h"
#include <dinput.h>
#include "IMapTrigger.h"
#include "../../SrcCore/GCore/AITestBed.h"
#include "CommandManager.h"
#include "SHV_IRadio.h"
#include "IMessenger.h"
#include "../../SrcCore/GCore/gameexec.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "SHV_CharClassNames.h"




















// GLOBAL: SHH 0x118f99cc
EGameMode TManager_SilentHill::m_gameMode = GAMEMODE_Game;
// GLOBAL: SHH 0x11debd40
TManager_SilentHill* TManager_SilentHill::m_pInstance;
// GLOBAL: SHH 0x11debd44
bool TManager_SilentHill::s_bIsCinematicLevel = false;
TManager_SilentHill::TManager_SilentHill() : TManager_Base(0) // FUNCTION: SHH 0x10dd90b0
{
	m_pInstance = this;

	physics::system::Init();

	TAnimationAPI::Initialize();
}


// Shuts the animation system down.
TManager_SilentHill::~TManager_SilentHill() // FUNCTION: SHH 0x10dd9120
{
	TAnimationAPI::Shutdown();
}
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
bool IntroMoviePlayingCallback() // FUNCTION: SHH 0x10dd9170
{
	TInputDevice* pKeyboard = IEngine()->pInput->GetDevice(INPUT_DEVICE_KEYBOARD, 0);
	if (pKeyboard)
	{
		IEngine()->pInput->Poll();
		IEngine()->pInput->Update(10);
		bool bSkipIntro = false;
		TObjectState* pState;

		pState = pKeyboard->GetObjectState(INPUT_OBJECT_KEY, DIK_BACK);
		if (pState->m_lOn)
			bSkipIntro = true;
		pState = pKeyboard->GetObjectState(INPUT_OBJECT_KEY, DIK_ESCAPE);
		if (pState->m_lOn)
			bSkipIntro = true;
		pState = pKeyboard->GetObjectState(INPUT_OBJECT_KEY, DIK_SPACE);
		if (pState->m_lOn)
			bSkipIntro = true;
		pState = pKeyboard->GetObjectState(INPUT_OBJECT_KEY, DIK_RETURN);
		if (pState->m_lOn)
			bSkipIntro = true;
		if (bSkipIntro)
			return false;
	}
	return true;
}
void TManager_SilentHill::Startup(TStartupParameters& params) // FUNCTION: SHH 0x10dd9280
{
	AITests();
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream(0, true);
	m_gameMode = GAMEMODE_Game;
	if (!params.pLoadMap || !params.pLoadMap[0] || !StrICmp(params.pLoadMap, "shell"))
	{
		TEInterface* pIF = IStandard->base.pIF;
		pIF->pStaticParams->strLevelName = "shell";
		m_gameMode = GAMEMODE_Shell;
		params.pLoadMap = "shell";
	}
	ISilentHillRadio::s_globalRadioVolume = 0.9f;
	if (!TSilentHillPersistentDataManager::GetInstance())
	{
		TSilentHillPersistentDataManager::CreateInstance();
		if (m_gameMode == GAMEMODE_Shell)
		{
			TSilentHillPersistentDataManager::GetInstance()->ClearCheckpoint();
			IStandard->base.pIF->pStaticParams->loadPersistentData = false;
		}
		TSilentHillPersistentDataManager::GetInstance()->ReadInData();
	}
	if (!TGO::GetPlayer())
	{
		TManager_Base::CreatePersistent(IStandard->base.pIF->pStaticParams->strPlayerName, -1);
		gGame->BindPlayerToInputStream((unsigned char)IStandard->base.pIF->pDynamicParams->inputstream);
	}
}


// Does nothing. Called first when the game shuts down.
void TManager_SilentHill::PreShutdown() // FUNCTION: SHH 0x10dd93b0
{
}


// Does nothing. Called during shutdown, before the map is cleared and the manager is deleted.
void TManager_SilentHill::Shutdown() // FUNCTION: SHH 0x10dd93c0
{
}


// Does nothing. Called early in a map load, before the level's data is read.
void TManager_SilentHill::Map_PreLoad() // FUNCTION: SHH 0x10dd93d0
{







}


// Does nothing. Called once the map's objects exist, before Map_InstancesSet.
void TManager_SilentHill::Map_ManageInstances(TMapSetParameters& params) // FUNCTION: SHH 0x10dd93e0
{
}


// Makes the player start at a spawn point. This is already the default, and nothing reads the setting.
void TManager_SilentHill::Map_InstancesSet(TMapSetParameters& params) // FUNCTION: SHH 0x10dd93f0
{
	params.applySpawnPoint = true;
}


// Does nothing. Called before the map's objects are initialized in the level.
void TManager_SilentHill::Map_PreInitInLevel() // FUNCTION: SHH 0x10dd9410
{

}


// Does nothing. Called after the map's objects have been initialized in the level.
void TManager_SilentHill::Map_PostInitInLevel() // FUNCTION: SHH 0x10dd9420
{

}

// Notes if this is a cutscene level, where characters do not collide, and hands out the saved game data.
void TManager_SilentHill::Map_PreInit() // FUNCTION: SHH 0x10dd9430
{
	s_bIsCinematicLevel = false;
	TString fullLevelName;
	TGO::Map_QueryName(fullLevelName);
	if (StrIStr(*fullLevelName, "m15_") || StrIStr(*fullLevelName, "m09_050a_town") || StrIStr(*fullLevelName, "m09_050b_lake")
		|| StrIStr(*fullLevelName, "m03_030") || StrIStr(*fullLevelName, "m09_020") || StrIStr(*fullLevelName, "m14_049"))
		s_bIsCinematicLevel = true;
	if (TSilentHillPersistentDataManager::GetInstance())
		TSilentHillPersistentDataManager::GetInstance()->DistributePersistentData();
}
void TManager_SilentHill::Map_PostInit() // FUNCTION: SHH 0x10dd9550
{
	TGO::EnableHUD(true);
}



// Has no effect: it only asks for the default player spawn setting and ignores the answer.
void TManager_SilentHill::Map_Loaded(TMapSetParameters& params) // FUNCTION: SHH 0x10dd9570
{
	if (TGO::GetPlayer())

		TGO::DisableDefaultPlayerSpawn();









}


// Deletes the persistent data manager, along with the data it holds.
void TManager_SilentHill::Map_Unloaded() // FUNCTION: SHH 0x10dd9590
{
	TSilentHillPersistentDataManager::DestroyInstance();
}


// Does nothing. What a completed map needs is done in Map_Ended.
void TManager_SilentHill::Map_Completed() // FUNCTION: SHH 0x10dd95a0
{

}

// Passes game data on to the next map: everything if the map was completed, or else only the settings. Gathers
// nothing new when leaving "m14_lair".
void TManager_SilentHill::Map_Ended() // FUNCTION: SHH 0x10dd95b0
{
	if (TSilentHillPersistentDataManager::GetInstance())
	{
		TString fullLevelName;
		TGO::Map_QueryName(fullLevelName);


		if (StrICmp(*fullLevelName, "m14_lair") != 0)
		{

			if (IMapTrigger::MapWasCompleted())
				TSilentHillPersistentDataManager::GetInstance()->SaveCheckpoint();
			else
				TSilentHillPersistentDataManager::GetInstance()->GatherSettings();
		}

		TSilentHillPersistentDataManager::GetInstance()->WriteOutData();
		TSilentHillPersistentDataManager::DestroyInstance();
	}
}


// Turns the drawing of the game back on at the start of every frame.
void TManager_SilentHill::Frame_Enter(float& elapsed) // FUNCTION: SHH 0x10dd9670
{
	m_pGameStatus->renderGame = true;
}

// Draws the letterbox bars, if they are on, and asks the player character to draw the flashlight. The upper bar
// is only one pixel high and the lower one sits one bar height too far up.
void TManager_SilentHill::Frame_PreRender() // FUNCTION: SHH 0x10dd9690
{
	if (IStandard->base.pIF->pStaticParams->useLetterbox)
	{
		float screenW, screenH;
		TRndDeviceManager::GetDisplayResolution(screenW, screenH, 0);
		int aspectH = (int)(screenW * 0.5625);
		int barH = (int)((screenH - (float)aspectH) / 2.0);
		if (barH > 2)
		{
			TRectangle rect1(0.0f, 0.0f, screenW, 1.0f);
			TRectangle rect2(0.0f, (float)(screenH - (float)barH - (float)barH), screenW, (float)barH);
			TRnd2DPrim::Rectangle(rect1, true, TColor(TRGBA(1.0f, 0.0f, 0.0f, 0.0f)), false, 0.0f, true, -1);
			TRnd2DPrim::Rectangle(rect2, true, TColor(TRGBA(1.0f, 0.0f, 0.0f, 0.0f)), false, 0.0f, true, -1);
		}
	}
	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer)
	{
		TTriggerMessage msgRenderFlash(TIDStringLiteral("RENDER_FLASHLIGHT"));
		pPlayer->ReceiveMessage(&msgRenderFlash);
	}
}


// Does nothing. Called at the end of drawing a frame.
void TManager_SilentHill::Frame_Render() // FUNCTION: SHH 0x10dd9940
{
}


// Does nothing. Called after a frame has been drawn.
void TManager_SilentHill::Frame_PostRender() // FUNCTION: SHH 0x10dd9950
{
}


// Does nothing. Called once a frame, after everything has been drawn.
void TManager_SilentHill::Frame_Cleanup() // FUNCTION: SHH 0x10dd9960
{
}


// Does nothing. Called every frame while a map is running.
void TManager_SilentHill::Frame_Tick(float elapsed) // FUNCTION: SHH 0x10dd9970
{

}






// Has no effect: works out the name of the movie file if the map was completed, but never plays it.
void TManager_SilentHill::PlayOutroMovie(const char* outroMovie) // FUNCTION: SHH 0x10dd9980
{
	if (!IMapTrigger::MapWasCompleted())
		return;

	TString movie(outroMovie);
	movie.Path_StripExt();
	movie.Append(TString(".sfd"));












}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd9c90 ??_ETManager_SilentHill@@UAEPAXI@Z
// FUNCTION: SHH 0x10dd9cd0 ??1TTriggerMessage@@UAE@XZ
