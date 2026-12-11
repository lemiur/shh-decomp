#ifndef MANAGER_BASE_H
#define MANAGER_BASE_H

#include "StdString.h"
#include "StdDynArray.h"

struct ICharacter;
struct ICameraControlManager;
struct IObject;

struct TStandardPersistent {
	int m_idMasterCamera; /* +0x000 */
	ICharacter* pCharacter; /* +0x004 */
	ICameraControlManager* m_pCameraManager; /* +0x008 */
	struct TPair {
		int id; /* +0x000 */
		IObject* pObject; /* +0x004 */
		TPair();
		TPair(int, IObject*);
	}; // sizeof 0x8
	TArray<TStandardPersistent::TPair> dPair; /* +0x00C */
	TStandardPersistent() : m_idMasterCamera(0), pCharacter(0), m_pCameraManager(0) {} // manager_base.h:69
	void Create(const TString& playerClass, int playerMesh); // manager_base.cpp:58
	void Create(); // manager_base.cpp:46
	void AddAndInit(); // manager_base.cpp:82
	void ReAddToLevel(TArray<IObject *>& dEntities); // manager_base.cpp:132
	void FinishLoad(); // manager_base.cpp:143
	void Singleton_OnMapEvent(const char* szMapName, unsigned int eEvent, unsigned int flags); // manager_base.cpp:148
	void GetPersistedEntities(TArray<IObject *>& dPersistentEntities); // manager_base.cpp:161
	void PreCacheLevelSpecific(); // manager_base.cpp:98
	void InitLevelSpecific(); // manager_base.cpp:107
	void Clear();
	static TStandardPersistent* Get(bool required); // manager_base.cpp:39
}; // sizeof 0x2C

struct TGameStatus
{
	bool renderGame; /* +0x000 */
	bool mapLoaded; /* +0x001 */
	TString mapName; /* +0x004 */
	bool mapCompleted; /* +0x008 */
	bool gamePaused; /* +0x009 */
	float timeScale; /* +0x00C */
	bool input_holdingControl; /* +0x010 */
	bool input_holdingAlt; /* +0x011 */
	TGameStatus() // FUNCTION: SHH 0x101dde20
		: renderGame(true), mapLoaded(false), gamePaused(false), timeScale(1.0f), input_holdingControl(false), input_holdingAlt(false)
	{
	}
}; // sizeof 0x14
struct TStartupParameters {
	bool loadMapSequencer; /* +0x000 */
	bool loadShellMap; /* +0x001 */
	bool flagLoadComplete; /* +0x002 */
	const char* pLoadMap; /* +0x004 */
	TStartupParameters() { loadMapSequencer = true; loadShellMap = false; pLoadMap = 0; flagLoadComplete = true; } // manager_base.h:44
}; // sizeof 0x8
struct TStartupParameters;
struct TMapSetParameters;
struct TString;
struct TFileName;
struct TStandardPersistent;
struct TManager_Base {
	friend struct TStandardPersistent; friend struct TGame;
	// vfptr /* +0x000 */, 22-slot vtable
	TManager_Base(TGameStatus* pStatus); // manager_base.cpp:202
	virtual ~TManager_Base(); // vtbl slot 0, manager_base.cpp:211
	virtual void Startup(TStartupParameters& params) {} // FUNCTION: SHH 0x1023da10
	virtual void PreShutdown() {} // FUNCTION: SHH 0x1023da20
	virtual void Shutdown() {} // FUNCTION: SHH 0x1023da30
	virtual void Map_PreLoad() {} // FUNCTION: SHH 0x1023da40
	virtual void Map_ManageInstances(TMapSetParameters& params) {} // FUNCTION: SHH 0x1023da50
	virtual void Map_InstancesSet(TMapSetParameters& params) {} // FUNCTION: SHH 0x1023da60
	virtual void Map_Loaded(TMapSetParameters& params) {} // FUNCTION: SHH 0x1023da70
	virtual void Map_PreInitInLevel() {} // FUNCTION: SHH 0x1023da80
	virtual void Map_PostInitInLevel() {} // FUNCTION: SHH 0x1023da90
	virtual void Map_PreInit() {} // FUNCTION: SHH 0x1023daa0
	virtual void Map_PostInit() {} // FUNCTION: SHH 0x1023dab0
	virtual void Map_PreUnload() {} // FUNCTION: SHH 0x1023dac0
	virtual void Map_Unloaded() {} // FUNCTION: SHH 0x1023dad0
	virtual void Map_Completed() {} // FUNCTION: SHH 0x1023dae0
	virtual void Map_Ended() {} // FUNCTION: SHH 0x1023daf0
	virtual void Frame_Enter(float& elapsed) {} // FUNCTION: SHH 0x1023db00
	virtual void Frame_PreRender() {} // FUNCTION: SHH 0x1023db10
	virtual void Frame_Render() {} // FUNCTION: SHH 0x1023db20
	virtual void Frame_PostRender() {} // FUNCTION: SHH 0x1023db30
	virtual void Frame_Cleanup() {} // FUNCTION: SHH 0x1023db40
	virtual void Frame_Tick(float elapsed) {} // FUNCTION: SHH 0x1023db50
	static void LoadMapSequencer();
	static bool ConvertMapName(const TString& inputName, TFileName& outputName); // manager_base.cpp:239
	static void Game_SetManager(TManager_Base* pValue); // manager_base.cpp:282
	static TManager_Base* Game_GetManager(); // manager_base.cpp:286
	static void CreatePersistent(const TString& playerName, int playerMesh); // manager_base.cpp:215
	static void CreatePersistent_CameraOnly(); // manager_base.cpp:222
	static void RemovePersistent(); // manager_base.cpp:228
protected:
	TGameStatus* m_pGameStatus; /* +0x004 */
	static TManager_Base* s_pManager;
	static TStandardPersistent* s_pPersistent;
}; // sizeof 0x8

struct IInstance;
struct TMapSetParameters
{
	const char* pMapName;
	const char* pPreviousMapName;
	TArray<IInstance*> dObject;
	bool applySpawnPoint;

	TMapSetParameters() { pMapName = pPreviousMapName = NULL; applySpawnPoint = true; } // manager_base.h:30
};

#endif
