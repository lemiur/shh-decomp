#ifndef MANAGER_OBJECT_H
#define MANAGER_OBJECT_H

#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/Standard/StdString.h"
#include "StdHash.h"
#include "../../Slayer/Standard/StdTimer.h"
#include "GObjects/Manager_Base.h"
#include "GObjects/CommandManager.h"
#include "GObjects/GOTypes.h"
// How many objects are awake and asleep, with a count per class for one of the two groups.
struct TSleepStats
{
	struct TType
	{
		TString className;
		int count;
	};

	int nAwake;
	int nAsleep;
	TArray<TType> dType;

	TSleepStats() : nAwake(0), nAsleep(0) {}
	~TSleepStats() {}
};
// The number of objects of one class and the memory they take, collected for the memory log.
struct TClassType
{
	int countPlaced; /* +0x000 */
	int countDynamic; /* +0x004 */
	int count; /* +0x008 */
	int size; /* +0x00C */
	int sizeTotal; /* +0x010 */
	const char* pName; /* +0x014 */
	TArray<unsigned int> statusFlags; /* +0x018 */
	TArray<char const *> dSpawnedBy; /* +0x038 */
}; // sizeof 0x58
// A doubly linked list of objects. The links are stored in the objects themselves.
struct TObjectLinkedList
{
	IObject* pHead; /* +0x000 */
	IObject* pTail; /* +0x004 */
	int length; /* +0x008 */
}; // sizeof 0xC
// The objects of one sector: the awake ones and the sleeping ones. Disabled objects are in neither list.
struct TSectorList
{
	TObjectLinkedList awake; /* +0x000 */
	TObjectLinkedList asleep; /* +0x00C */
}; // sizeof 0x18
// A list of objects sorted by origin: persistent ones first, then those placed in the map, then spawned ones.
template <class T>
struct T_TriSortList : public TStdContainerManaged
{
	TArray<T*> dObject; /* +0x008 */
	int nStatic; /* +0x028 */
	int nStatic_Persistent; /* +0x02C */
	T_TriSortList() : nStatic(0), nStatic_Persistent(0) {}
	virtual ~T_TriSortList() { Managed_UnRegister(); }
	void Add(T* value);
	void RemoveItem(T* value);
	bool Contains(T* value);
	void RemoveAll(TArray<T*>* pArray);
	virtual void OnHeapSwitch();
	virtual void OnHeapReset();
}; // sizeof 0x30

struct TSectorStatus;
struct TSectorList;
struct TCallbackTimer
{
	TCallbackTimer* pNext;
	IObject* pObject;
	bool recur;
	int handle;
	float spacing;
	float remainingDelay;
	TGDamage damage;
};
struct TArchive;
struct IEntity;
struct TDebugRender;
struct TTimer;
struct TPCollisionSystem;
// Owns all game objects: adds, ticks, wakes and deletes them, and finds them by ID or manager flag.
struct TManager_Object : public TManager_Base /* +0x0 */
{
	TCommandState curInput[4]; /* +0x008 */
	bool validInput[4]; /* +0x048 */
	TManager_Object(TGameStatus* pStatus); // manager_object.cpp:249
	virtual ~TManager_Object(); // override, manager_object.cpp:422
	void Reset(); // manager_object.cpp:735
	virtual void Startup(TStartupParameters& params); // override, manager_object.cpp:732
	void LogMemory(); // manager_object.cpp:490
	void SetSectorCount(int count); // manager_object.cpp:703
	void ReportInitFail(IObject* pObject); // manager_object.cpp:683
	void Push_Initializing(IObject* pObject); // manager_object.cpp:722
	void Pop_Initializing(); // manager_object.cpp:727
	int AllocSingularId() { return m_nextSingularId++; } // manager_object.h:179
	bool Add_Persistent(IObject* pObject, bool deleteOnFail, bool ShouldInitialize); // manager_object.cpp:954
	bool ReAdd_Persistent(IObject* pObject); // manager_object.cpp:937
	bool Add_Static(IObject* pObject); // manager_object.cpp:992
	bool Add_Dynamic(IObject* pObject, bool deleteOnFail, bool allowInitInLevel); // manager_object.cpp:1003
	bool Add_Owned(IObject* pMe, IObject* pOwner); // manager_object.cpp:1073
	void OnHeapReset(); // manager_object.cpp:1722
	void AddToDirtySectorList(IObject* pObject); // manager_object.cpp:1172
	void Sleep_InformRenderSectors(TArray<TSectorStatus *>& dList); // manager_object.cpp:1244
	void Sleep_QueryStats(TSleepStats& stats, bool bGetAwake); // manager_object.cpp:1297
	void Sleep_SectorSleep(TSectorList& list); // manager_object.cpp:1190
	void Sleep_SectorWake(TSectorList& list); // manager_object.cpp:1214
	void SetSectorOfCamera(int index); // manager_object.cpp:1226
	static TCallbackTimer* CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat); // manager_object.cpp:1362
	static void CreateDeathTimer(IObject* pObject, int milisecondDelay, const TGDamage& damage); // manager_object.cpp:1390
	static bool DestroyObjectTimer(IObject* pObject, int handle); // manager_object.cpp:1395
	static bool DestroyObjectTimers(IObject* pObject); // manager_object.cpp:1457
	void SerializeObjectReference(TArchive& archive, IObject*& pObject); // manager_object.cpp:1419
	void SerializeObjectReferenceArray(TArchive& archive, TArray<IObject *>& dArray); // manager_object.cpp:1433
	bool Delete(IObject* pObject); // manager_object.cpp:1556
	bool FinalizeDelete(IObject* pObject); // manager_object.cpp:1481
	bool Delete_All(const TArray<IObject *>& dDoNotDelete); // manager_object.cpp:1638
	void ResetSingleton(IObject* pObject); // manager_object.cpp:1614
	void DestroyAllOwned(IObject* pObject); // manager_object.cpp:1627
	TArray<IObject *>& QueryGroup(unsigned int managerFlag); // manager_object.cpp:1871
	TArray<IObject *>& QueryObjects() { return dObject.dObject; } // manager_object.h:212
	void FixupInstancePointers(); // manager_object.cpp:1877
	void RenderWatches(unsigned int mode); // manager_object.cpp:1937
	void RenderEntities(); // manager_object.cpp:1983
	void RenderSingleEntity(IEntity* pEntity); // manager_object.cpp:2000
	void RenderFrameIncrement();
	void AdditionalGameObjectTick(float elapsed); // manager_object.cpp:1837
	float QueryTimeToTickSynch() const; // manager_object.cpp:2089
	virtual void Frame_Tick(float elapsed); // override, manager_object.cpp:2206
	void UpdateInstanceManagerFlags(IObject* instance, bool bForceUpdate); // manager_object.cpp:2554
	IObject* ObjectById(int id, bool bIncludeDisabled); // manager_object.cpp:2443
	bool IsObjectInDeleteList(IObject* pObject); // manager_object.cpp:2475
	THash<IObject *>* HashedInstances() { return &hashedInstances; } // manager_object.h:230
	bool IsObjectPersistent(IObject* pObject); // manager_object.cpp:2479
	void Physics_GlobalEnable(bool valid); // manager_object.cpp:2496
	void Physics_GlobalReEnable(bool valid); // manager_object.cpp:2487
	void Physics_InitObject(IObject* pObject); // manager_object.cpp:2520
	void Physics_TermObject(IObject* pObject); // manager_object.cpp:2539
	int GetRenderFrame();
	int GetSectorCount();
	void SortPrioritizedObjects(); // manager_object.cpp:806
	void ClearDeletableInstances(); // manager_object.cpp:1774
	bool SetTickOrder(IObject* pFirst, IObject* pSecond); // manager_object.cpp:1758
	bool m_inInterpolateMode; /* +0x04C */
	bool m_shuttingDown; /* +0x04D */
	bool m_isMapUnloading; /* +0x04E */
	bool m_allinitCalled; /* +0x04F */
	TArray<int> m_dDynamicSpawn; /* +0x050 */
	int m_objectsSortedIntoSectors; /* +0x070 */
	struct TObjectInitting
	{
		int id; /* +0x000 */
		IObject* pObject; /* +0x004 */
	}; // sizeof 0x8
protected: friend struct TGame;
	T_TriSortList<IObject> dGroupByManagerFlag[32]; /* +0x074 */
	T_TriSortList<IObject> dObject; /* +0x674 */
	struct TSleepInfoPerSector
	{
		float m_timeSincePinged; /* +0x000 */
		bool m_hasBeenSleeped; /* +0x004 */
	}; // sizeof 0x8
	TManager_Object::TSleepInfoPerSector* m_dSleepInfoPerSector; /* +0x6A4 */
	float m_timeSinceLastRender; /* +0x6A8 */
	int m_nSector; /* +0x6AC */
	THash<IObject *> m_pSectorChildLink; /* +0x6B0 */
	TObjectLinkedList m_pListPrioritized_Tick[7]; /* +0x6CC */
	TSectorList* m_pListBySector; /* +0x720 */
	TArray<IObject *>* m_dObjectRenderBoundToSectorSecondary; /* +0x724 */
	TArray<IObject *> m_dInitStack; /* +0x728 */
	THash<IObject *> hashedInstances; /* +0x748 */
	TArray<IObject *> dUncheckedInstanceLinks; /* +0x764 */
	TArray<IObject *> m_dAddable; /* +0x784 */
	TArray<IObject *> m_dDeletable; /* +0x7A4 */
	TArray<IObject *> m_dDeletablePtr; /* +0x7C4 */
	TArray<IObject *> m_dDirtySector; /* +0x7E4 */
	TArray<IObject *> m_dManagerFlagUpdateObject; /* +0x804 */
	TArray<IObject *> m_dLaterTick; /* +0x824 */
	TArray<IObject *> m_dFunctionTemp; /* +0x844 */
	TCallbackTimer* m_pAllCallbackTimer; /* +0x864 */
	TArray<TManager_Object::TObjectInitting> m_dInitting; /* +0x868 */
	int m_nextUniqueId; /* +0x888 */
	int m_nextSingularId; /* +0x88C */
	int m_nextPersistentId; /* +0x890 */
	int iInputUsedCount; /* +0x894 */
	bool m_okayToDelete; /* +0x898 */
	TDebugRender* m_pDebugRender; /* +0x89C */
	TDebugRender* m_pDefaultDebugRender; /* +0x8A0 */
	bool m_validPhysics; /* +0x8A4 */
	TArray<IObject *> m_dAddingObject; /* +0x8A8 */
	TTimer* m_cachedTimer[26]; /* +0x8C8 */
	ETimerGroup m_cachedTimerGroup[26]; /* +0x930 */
	void Physics_Init(); // manager_object.cpp:2422
	void Physics_Term(); // manager_object.cpp:2433
	void TickApply(float elapsed); // manager_object.cpp:2096
	void QueueAddObject(IObject* pObject, bool ShouldInitialize); // manager_object.cpp:756
	void CallAllTick(TObjectLinkedList* dListPrioritized, float elapsed, bool fixedTick, bool lastFixedTick, float interpolateElapsed); // manager_object.cpp:2242
	void ProcessObjectTimers(float elapsed); // manager_object.cpp:2372
	void AddQueuedInstances(); // manager_object.cpp:1750
	TDebugRender* GetCachedTexture(const TString& name); // manager_object.cpp:2619
private:
	int m_tickCur; /* +0x998 */
	int m_renderFrame; /* +0x99C */
	int m_lastCameraSector; /* +0x9A0 */
	float m_timeIntoTick; /* +0x9A4 */
	bool m_ticking; /* +0x9A8 */
	TPCollisionSystem* m_physicsSystem; /* +0x9AC */
}; // sizeof 0x9B0

#include "../../Slayer/Standard/StdFileName.h"
#include "StdGlobalResource.h"

struct TRndTexture;
// A debug image named after a file in CommonAssets\ToolImages. It is never loaded, and Render() is empty.
struct TDebugRender
{
	bool valid;
	TDebugRender* pNext;
	TString name;

	TDebugRender(const TString& name);
	~TDebugRender();
	void Render(IEntity* pEntity);
	TResource<TRndTexture>& GetTextureHandle();

protected:
	TFileName fullPath;
	int width;
	int height;
	float worldWidth;
	float worldHeight;
	float worldRadius;
	TResource<TRndTexture> handle;
};





































































































































// Adds an object in the section for its spawn category: persistent objects go to the front, map objects behind
// the last static one, and spawned objects to the end.
template <class T> inline void T_TriSortList<T>::Add(T* value) // FUNCTION: SHH 0x1024a590
{
	Managed_Register();
	switch (value->spawnCategory)
	{
	case 1:
		dObject.InsertAtIndex(0, value);
		nStatic++;
		break;
	case 2:
		dObject.InsertAtIndex(nStatic++, value);
		break;
	case 3:
		dObject.Add(value);
		break;
	default: ASSERT(0); break;
	}
}

// Removes an object, searching only the section for its spawn category. Does nothing if it isn't there.
template <class T> inline void T_TriSortList<T>::RemoveItem(T* value) // FUNCTION: SHH 0x1024a690
{
	int i;
	switch (value->spawnCategory)
	{
	case 1:
	case 2:
		for (i = 0; i < nStatic; i++)
		{
			if (dObject[i] == value)
			{
				nStatic--;
				dObject.Remove(i);
				return;
			}
		}
		break;
	case 3:
		for (i = nStatic; i < dObject.Length(); i++)
		{
			if (dObject[i] == value)
			{
				dObject.Remove(i);
				return;
			}
		}
		break;
	default: ASSERT(0); break;
	}
}















// Returns whether the object is in the list. Searches only where its spawn category belongs, so an object
// without a category is never found.
template <class T> inline bool T_TriSortList<T>::Contains(T* value) // FUNCTION: SHH 0x1024a800
{
	int i;
	switch (value->spawnCategory)
	{
	case 1:
		for (i = 0; i < nStatic; i++)
		{
			if (dObject[i] == value) return true;
			if (dObject[i]->spawnCategory != 1) return false;
		}
		return false;
	case 2:
		for (i = nStatic - 1; i >= 0; i--)
		{
			if (dObject[i] == value) return true;
		}
		return false;
	case 3:
		for (i = nStatic; i < dObject.Length(); i++)
		{
			if (dObject[i] == value) return true;
		}
		return false;
	case 0:
		return false;
	default:




		ASSERT(0);
		return false;
	}
}
// Empties the list. If pArray is given, the objects are appended to it first.
template <class T> inline void T_TriSortList<T>::RemoveAll(TArray<T*>* pArray) // FUNCTION: SHH 0x1024a9e0
{
	if (pArray)
	{
		for (int i = 0; i < dObject.Length(); i++)
			pArray->Add(dObject[i]);
	}
	dObject.Clear();
	nStatic = 0;
}

// Remembers the current number of static objects, for OnHeapReset() to go back to.
template <class T>
void T_TriSortList<T>::OnHeapSwitch() // FUNCTION: SHH 0x1024aa60
{
	nStatic_Persistent = nStatic;
}
// Sets the number of static objects back to what it was at the last heap switch.
template <class T>
void T_TriSortList<T>::OnHeapReset() // FUNCTION: SHH 0x1024aa80
{
	nStatic = nStatic_Persistent;
}

#endif
