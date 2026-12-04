#include "SHV_Main.h"
#include "SHV_IPersistentData.h"
#include "GO.h"
#include "../../SrcCore/GCore/GObjects/GPhysicsInterface.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/Engine/eShellManager/input/input.h"
#include <dinput.h>


































// GLOBAL: SHH 0x11debd40
TManager_SilentHill* TManager_SilentHill::m_pInstance;


TManager_SilentHill::TManager_SilentHill() : TManager_Base(0) // FUNCTION: SHH 0x10dd90b0
{
	m_pInstance = this;

	physics::system::Init();

	TAnimationAPI::Initialize();
}



TManager_SilentHill::~TManager_SilentHill() // FUNCTION: SHH 0x10dd9120
{
	TAnimationAPI::Shutdown();
}

bool IntroMoviePlayingCallback() // STUB: SHH 0x10dd9170 // The input-interface inline chain still emits different temporary loads.
{
	TInputDevice* pKeyboard = IStandard->base.pIF->Input()->GetDevice(INPUT_DEVICE_KEYBOARD, 0);
	if (pKeyboard)
	{
		IStandard->base.pIF->Input()->Poll();
		IStandard->base.pIF->Input()->Update(10);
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
void TManager_SilentHill::Startup(TStartupParameters& params) // STUB: SHH 0x10dd9280
{

	// Pending the startup parameter handling and movie configuration.



































}



void TManager_SilentHill::PreShutdown() // FUNCTION: SHH 0x10dd93b0
{
}



void TManager_SilentHill::Shutdown() // FUNCTION: SHH 0x10dd93c0
{
}



void TManager_SilentHill::Map_PreLoad() // FUNCTION: SHH 0x10dd93d0
{







}



void TManager_SilentHill::Map_ManageInstances(TMapSetParameters& params) // FUNCTION: SHH 0x10dd93e0
{
}



void TManager_SilentHill::Map_InstancesSet(TMapSetParameters& params) // FUNCTION: SHH 0x10dd93f0
{
	params.applySpawnPoint = true;
}



void TManager_SilentHill::Map_PreInitInLevel() // FUNCTION: SHH 0x10dd9410
{

}



void TManager_SilentHill::Map_PostInitInLevel() // FUNCTION: SHH 0x10dd9420
{

}



void TManager_SilentHill::Map_PreInit() // STUB: SHH 0x10dd9430
{
	// Pending the player setup and character preload calls.



}



void TManager_SilentHill::Map_PostInit() // FUNCTION: SHH 0x10dd9550
{
	TGO::EnableHUD(true);
}




void TManager_SilentHill::Map_Loaded(TMapSetParameters& params) // FUNCTION: SHH 0x10dd9570
{
	if (TGO::GetPlayer())

		TGO::DisableDefaultPlayerSpawn();









}



void TManager_SilentHill::Map_Unloaded() // FUNCTION: SHH 0x10dd9590
{
	TSilentHillPersistentDataManager::DestroyInstance();
}



void TManager_SilentHill::Map_Completed() // FUNCTION: SHH 0x10dd95a0
{

}



void TManager_SilentHill::Map_Ended() // STUB: SHH 0x10dd95b0
{
	// Pending the map transition and persistent data handling.

















}



void TManager_SilentHill::Frame_Enter(float& elapsed) // FUNCTION: SHH 0x10dd9670
{
	m_pGameStatus->renderGame = true;
}



void TManager_SilentHill::Frame_PreRender() // STUB: SHH 0x10dd9690
{
	// Pending the camera and rendering state setup.





































}



void TManager_SilentHill::Frame_Render() // FUNCTION: SHH 0x10dd9940
{
}



void TManager_SilentHill::Frame_PostRender() // FUNCTION: SHH 0x10dd9950
{
}



void TManager_SilentHill::Frame_Cleanup() // FUNCTION: SHH 0x10dd9960
{
}



void TManager_SilentHill::Frame_Tick(float elapsed) // FUNCTION: SHH 0x10dd9970
{

}







void TManager_SilentHill::PlayOutroMovie(const char* outroMovie) // STUB: SHH 0x10dd9980
{
	// Pending the movie playback and outro callback.

















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd9c90 ??_ETManager_SilentHill@@UAEPAXI@Z
// STUB: SHH 0x10dd9cd0 ??1TTriggerMessage@@UAE@XZ // Pending the shared TTriggerMessage definition.
