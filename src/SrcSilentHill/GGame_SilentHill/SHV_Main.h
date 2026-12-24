#ifndef SHV_MAIN_H
#define SHV_MAIN_H

#include "Manager_Base.h"

enum EGameMode
{
	GAMEMODE_Shell = 0,
	GAMEMODE_Game = 1
};










// The game's own manager. Picks the game mode, carries saved data from map to map and draws the letterbox.
struct TManager_SilentHill : public TManager_Base
{
	TManager_SilentHill();
	virtual ~TManager_SilentHill();
	virtual void Startup(TStartupParameters& params);
	virtual void PreShutdown();
	virtual void Shutdown();
	virtual void Map_PreLoad();
	virtual void Map_ManageInstances(TMapSetParameters& params);
	virtual void Map_InstancesSet(TMapSetParameters& params);
	virtual void Map_Loaded(TMapSetParameters& params);
	virtual void Map_PreInitInLevel();
	virtual void Map_PostInitInLevel();
	virtual void Map_PreInit();
	virtual void Map_PostInit();







	// Does nothing. Called just before a map is unloaded.
	virtual void Map_PreUnload() {} // FUNCTION: SHH 0x10dd9c80
	virtual void Map_Unloaded();
	virtual void Map_Completed();
	virtual void Map_Ended();
	virtual void Frame_Enter(float& elapsed);
	virtual void Frame_PreRender();
	virtual void Frame_Render();
	virtual void Frame_PostRender();
	virtual void Frame_Cleanup();
	virtual void Frame_Tick(float elapsed);
	void PlayOutroMovie(const char* outroMovie);


	static bool IsCinematicLevel() { return s_bIsCinematicLevel; }
	static TManager_SilentHill* Instance() { return m_pInstance; }
	static EGameMode GameMode() { return m_gameMode; }
private:
	static bool s_bIsCinematicLevel;

	static EGameMode m_gameMode;
	static TManager_SilentHill* m_pInstance;
};

#endif
