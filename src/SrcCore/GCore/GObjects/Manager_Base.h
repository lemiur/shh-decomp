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
	TStandardPersistent(); // manager_base.h:69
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
	TGameStatus() // STUB: SHH 0x101dde20 // The reconstructed callers do not emit this inline game-status constructor.
		: renderGame(true), mapLoaded(false), gamePaused(false), timeScale(1.0f), input_holdingControl(false), input_holdingAlt(false)
	{
	}
}; // sizeof 0x14
struct TStartupParameters;
struct TMapSetParameters;
struct TString;
struct TFileName;
struct TStandardPersistent;
struct TManager_Base {
	// vfptr /* +0x000 */, 22-slot vtable
	TManager_Base(TGameStatus* pStatus); // manager_base.cpp:202
	virtual ~TManager_Base(); // vtbl slot 0, manager_base.cpp:211
	virtual void Startup(TStartupParameters& params) {} // STUB: SHH 0x1023da10
	virtual void PreShutdown() {} // STUB: SHH 0x1023da20
	virtual void Shutdown() {} // STUB: SHH 0x1023da30
	virtual void Map_PreLoad() {} // STUB: SHH 0x1023da40
	virtual void Map_ManageInstances(TMapSetParameters& params) {} // STUB: SHH 0x1023da50
	virtual void Map_InstancesSet(TMapSetParameters& params) {} // STUB: SHH 0x1023da60
	virtual void Map_Loaded(TMapSetParameters& params) {} // STUB: SHH 0x1023da70
	virtual void Map_PreInitInLevel() {} // STUB: SHH 0x1023da80
	virtual void Map_PostInitInLevel() {} // STUB: SHH 0x1023da90
	virtual void Map_PreInit() {} // STUB: SHH 0x1023daa0
	virtual void Map_PostInit() {} // STUB: SHH 0x1023dab0
	virtual void Map_PreUnload() {} // STUB: SHH 0x1023dac0
	virtual void Map_Unloaded() {} // STUB: SHH 0x1023dad0
	virtual void Map_Completed() {} // STUB: SHH 0x1023dae0
	virtual void Map_Ended() {} // STUB: SHH 0x1023daf0
	virtual void Frame_Enter(float& elapsed) {} // STUB: SHH 0x1023db00
	virtual void Frame_PreRender() {} // STUB: SHH 0x1023db10
	virtual void Frame_Render() {} // STUB: SHH 0x1023db20
	virtual void Frame_PostRender() {} // STUB: SHH 0x1023db30
	virtual void Frame_Cleanup() {} // STUB: SHH 0x1023db40
	virtual void Frame_Tick(float elapsed) {} // STUB: SHH 0x1023db50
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

#endif
