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
	virtual void Startup(TStartupParameters& params); // vtbl slot 1, manager_base.h:132
	virtual void PreShutdown(); // vtbl slot 2, manager_base.h:133
	virtual void Shutdown(); // vtbl slot 3, manager_base.h:134
	virtual void Map_PreLoad(); // vtbl slot 4, manager_base.h:136
	virtual void Map_ManageInstances(TMapSetParameters& params); // vtbl slot 5, manager_base.h:137
	virtual void Map_InstancesSet(TMapSetParameters& params); // vtbl slot 6, manager_base.h:138
	virtual void Map_Loaded(TMapSetParameters& params); // vtbl slot 7, manager_base.h:139
	virtual void Map_PreInitInLevel(); // vtbl slot 8, manager_base.h:140
	virtual void Map_PostInitInLevel(); // vtbl slot 9, manager_base.h:141
	virtual void Map_PreInit(); // vtbl slot 10, manager_base.h:142
	virtual void Map_PostInit(); // vtbl slot 11, manager_base.h:143
	virtual void Map_PreUnload(); // vtbl slot 12, manager_base.h:148
	virtual void Map_Unloaded(); // vtbl slot 13, manager_base.h:149
	virtual void Map_Completed(); // vtbl slot 14, manager_base.h:150
	virtual void Map_Ended(); // vtbl slot 15, manager_base.h:151
	virtual void Frame_Enter(float& elapsed); // vtbl slot 16, manager_base.h:153
	virtual void Frame_PreRender(); // vtbl slot 17, manager_base.h:155
	virtual void Frame_Render(); // vtbl slot 18, manager_base.h:156
	virtual void Frame_PostRender(); // vtbl slot 19, manager_base.h:157
	virtual void Frame_Cleanup(); // vtbl slot 20, manager_base.h:159
	virtual void Frame_Tick(float elapsed); // vtbl slot 21, manager_base.h:160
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
