#ifndef ICINEMATICLOADER_H
#define ICINEMATICLOADER_H

#include "IEntity.h"

struct IStreamedCinematicManager;
struct TSynchronizationEvent;
struct TTrivialMemoryPool;

struct ICinematicLoader : public IEntity
{
	INSTANCE_DECLARE(ICinematicLoader, IEntity, false)
	int GetCurrentCinematic();
	virtual void InitInLevel(); // override, icinematicloader.cpp:88
	bool LoadNext(int cinematicIndex, bool bAllowAsync); // icinematicloader.cpp:217
	void EnsureLoaded(int cinematicIndex); // icinematicloader.cpp:147
	virtual void CleanupSingleton(); // override, icinematicloader.cpp:71
	virtual void Tick(const TGTickParams& params); // override, icinematicloader.cpp:197
	virtual bool SerializePersistentData(TArchive& aArchive); // override, icinematicloader.cpp:62
	static bool IsLoading();
	ICinematicLoader(); // icinematicloader.cpp:44
	virtual ~ICinematicLoader(); // override, icinematicloader.cpp:51
private:
	static void AsyncStreamFunc(const TIDString& jobID, void* pUserData); // icinematicloader.cpp:173
	TTrivialMemoryPool* GetMemoryPool(); // icinematicloader.h:42
	bool CreateMemoryPool(); // icinematicloader.cpp:272
	void CalculatePoolSize(); // icinematicloader.cpp:292
	void FinalizeAsyncLoad(); // icinematicloader.cpp:204
	static volatile bool s_bAnimsAreLoading; // volatile: observed across the asynchronous load.
	static volatile bool s_bAsyncLoadFailed; // volatile: published by the asynchronous load.
	static IStreamedCinematicManager* s_pFinalizeCinematic;
	static TSynchronizationEvent* s_pLoadSync;
	TArray<IStreamedCinematicManager *> m_Cinematics; /* +0x210 */
	int m_CurrentCinematic; /* +0x230 */
	unsigned int m_MemorySize; /* +0x234 */
	TTrivialMemoryPool* m_MemoryPool; /* +0x238 */
	static volatile bool s_bWaitingOnStreamTask; // volatile: The PC map records this flag shared with the streaming task.
}; // PC members follow the larger IEntity base.
ICinematicLoader* GetCinematicLoader();
#endif
