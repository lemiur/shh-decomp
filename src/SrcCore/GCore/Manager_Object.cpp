#include "StdDynArray.hpp"
#include "StdContainerManager.h"
#include "Slayer/standard/StdHashString.h"
#include "IObject.h"
#include "StdHash.h"
#include "GWatchState.h"
#include "IEntity.h"
#include "StdRTTI.h"
#include "TInstRenderData.h"
#include "StdSequenceOptimizers.hpp"
#include "Manager_Object.h"
#include "StdTime.h"
struct IObject;
struct TClassType;
struct TRTTI;
struct TSectorStatus;
struct TWatchText;
// include: c:\slayer\PC
#include "gameexec.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "StdFuncProfiler.h"
#include "../../Slayer/Tools/HavokTools/HavokSystem.h"
#undef GetObject
#include "GObjects/InstanceManager.h"

struct TSectorStatus
{
	TSectorStatus* pNextInList;
	int iRenderSector;
};
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#include "GObjects/ILevelProperties.h"
// include: c:\slayer\PC\SrcCore\GHavokPhysics
#include <HavokPhysicsManager.h>
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"

#include <stdio.h>
#include "GObjects/ISectorInfo.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h" 
#include "GameMapManager.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
#include "../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"













static int L_GetLowestBitIndex(unsigned int v, int startAtIndex) // FUNCTION: SHH 0x10241180 static L_GetLowestBitIndex
{
	if (!v)
		return -1;

	unsigned int mask = 1 << startAtIndex;
	int index = startAtIndex;
	while (!(v & mask))
	{
		mask <<= 1;
		index++;
	}
	return index;
}










static bool L_ListIn(IObject* pObject, TDListFields* pObjectDList, TObjectLinkedList& fullList) // FUNCTION: SHH 0x10241b50 static L_ListIn
{
	int offsetAddress = (char*)pObjectDList - (char*)pObject;
	ASSERT(offsetAddress >= 0 && offsetAddress < sizeof(IObject));
	IObject* pCur = fullList.pHead;
	while (pCur)
	{
		if (pCur == pObject)
			return true;
		TDListFields* pCurDList = reinterpret_cast<TDListFields*>(reinterpret_cast<char*>(pCur) + offsetAddress);
		pCur = pCurDList->pNext;
	}
	return false;
}


static void L_ListAdd(IObject* pObject, TDListFields* pObjectDList, TObjectLinkedList& fullList, bool addToTail) // FUNCTION: SHH 0x10241990 static L_ListAdd
{
	int offsetAddress = (char*)pObjectDList - (char*)pObject;
	ASSERT(offsetAddress >= 0 && offsetAddress < sizeof(IObject));
	ASSERT(!L_ListIn(pObject, pObjectDList, fullList));

	ASSERT(!pObjectDList->inList);
	pObjectDList->inList = true;
	if (addToTail)
	{
		pObjectDList->pPrev = fullList.pTail;
		pObjectDList->pNext = 0;
		if (fullList.pTail)
		{
			TDListFields* pTailDList = reinterpret_cast<TDListFields*>(reinterpret_cast<char*>(fullList.pTail) + offsetAddress);
			pTailDList->pNext = pObject;
		}
		fullList.pTail = pObject;
		if (!fullList.pHead)
			fullList.pHead = pObject;
	}
	else
	{
		pObjectDList->pNext = fullList.pHead;
		pObjectDList->pPrev = 0;
		if (fullList.pHead)
		{
			TDListFields* pHeadDList = reinterpret_cast<TDListFields*>(reinterpret_cast<char*>(fullList.pHead) + offsetAddress);
			pHeadDList->pPrev = pObject;
		}
		fullList.pHead = pObject;
		if (!fullList.pTail)
			fullList.pTail = pObject;
	}
	fullList.length++;
	pObjectDList->listBack = addToTail;

	ASSERT(L_ListIn(pObject, pObjectDList, fullList));
}
static void L_ListRemove(IObject* pObject, TDListFields* pObjectDList, TObjectLinkedList& fullList) // FUNCTION: SHH 0x10241bd0 static L_ListRemove
{
	int offsetAddress = (char*)pObjectDList - (char*)pObject;
	ASSERT(offsetAddress >= 0 && offsetAddress < sizeof(IObject));
	ASSERT(pObjectDList->inList);
	ASSERT(L_ListIn(pObject, pObjectDList, fullList));
	pObjectDList->inList = false;
	if (pObjectDList->pPrev)
	{
		TDListFields* pPrevDList = reinterpret_cast<TDListFields*>(reinterpret_cast<char*>(pObjectDList->pPrev) + offsetAddress);
		pPrevDList->pNext = pObjectDList->pNext;
	}
	else
	{

		ASSERT(fullList.pHead == pObject);
		fullList.pHead = pObjectDList->pNext;
	}
	if (pObjectDList->pNext)
	{
		TDListFields* pNextDList = reinterpret_cast<TDListFields*>(reinterpret_cast<char*>(pObjectDList->pNext) + offsetAddress);
		pNextDList->pPrev = pObjectDList->pPrev;
	}
	else
	{

		ASSERT(fullList.pTail == pObject);
		fullList.pTail = pObjectDList->pPrev;
	}
	pObjectDList->Reset();
	fullList.length--;

	ASSERT(!L_ListIn(pObject, pObjectDList, fullList));
}

























static const double worldUnitsPerPixel = 0.2f;

TDebugRender::TDebugRender(const TString& name) // FUNCTION: SHH 0x1023e230
{
	this->name = name;
	pNext = 0;
	valid = false;
	fullPath.SetFile(TString("CommonAssets\\ToolImages\\%s", *name));
	if (!handle.IsPtrValid())
		return;

	valid = true;
	worldWidth = static_cast<float>(width) * worldUnitsPerPixel;
	worldHeight = static_cast<float>(height) * worldUnitsPerPixel;
	worldRadius = MSqrt(worldWidth * worldWidth + worldHeight * worldHeight);
}










TDebugRender::~TDebugRender() // FUNCTION: SHH 0x1023e3f0
{
}




void TDebugRender::Render(IEntity* pEntity) // FUNCTION: SHH 0x1023e410
{
}













TManager_Object::TManager_Object(TGameStatus* pStatus) // FUNCTION: SHH 0x1023e420
	: TManager_Base(pStatus)
{
	m_pAllCallbackTimer = 0;
	m_timeIntoTick = 0.0f;
	m_tickCur = -1;
	m_ticking = false;
	m_dSleepInfoPerSector = 0;
	m_dObjectRenderBoundToSectorSecondary = 0;
	m_lastCameraSector = -1;
	m_allinitCalled = false;
	MemSet(curInput, 0, sizeof(curInput));
	MemSet(validInput, 0, sizeof(validInput));
	hashedInstances.SetDivisor(2717);
	m_validPhysics = false;
	m_physicsSystem = 0;
	m_shuttingDown = false;
	m_isMapUnloading = false;
	m_renderFrame = 0;
	m_okayToDelete = false;
	m_pDefaultDebugRender = m_pDebugRender = new TDebugRender("Weapon");
	m_pDefaultDebugRender->pNext = 0;
	m_inInterpolateMode = true;
	m_timeSinceLastRender = 0.0f;
	m_pListBySector = 0;
	m_nSector = 0;
	MemSet(m_pListPrioritized_Tick, 0, sizeof(m_pListPrioritized_Tick));
	MemSet(m_cachedTimer, 0, sizeof(m_cachedTimer));
	for (int i = 0; i < 26; i++)
	{
		switch (i)
		{
		case 0: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Other"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 1: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_FX, "T_FX"); m_cachedTimerGroup[i] = TIMERCAT_FX; break;
		case 2: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_CHARACTER, "T_Capsules"); m_cachedTimerGroup[i] = TIMERCAT_CHARACTER; break;
		case 3: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_CHARACTER, "T_Chars"); m_cachedTimerGroup[i] = TIMERCAT_CHARACTER; break;
		case 4: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Pickups"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 5: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_IMS"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 6: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Meshes"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 7: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Cloth"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 8: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_MovingProp"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 9: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Vermin"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 10: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Projectiles"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 11: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Fragments"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 12: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Chunks"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 13: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_FX, "T_ParticleSynth"); m_cachedTimerGroup[i] = TIMERCAT_FX; break;
		case 14: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_FX, "T_StripFX"); m_cachedTimerGroup[i] = TIMERCAT_FX; break;
		case 15: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Sequencer"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 16: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Investigation"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 17: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Cutscene"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 18: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Director"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 19: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_WoundManager"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 20: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_LoadSave"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 21: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_ScreenFilter"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 22: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Dialog"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 23: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_UI"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 24: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Decal"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;
		case 25: m_cachedTimer[i] = TTimerManager::CacheTimer(TIMERCAT_GAMEPLAY, "T_Camera"); m_cachedTimerGroup[i] = TIMERCAT_GAMEPLAY; break;






































































































		default:
			ASSERT(0);
			break;
		}

		ASSERT(m_cachedTimer[i]);
	}
	Reset();
}




TManager_Object::~TManager_Object() // FUNCTION: SHH 0x1023ee80
{
	ASSERT(m_dInitting.Length()== 0);
	if (m_pListBySector)
		delete[] (m_pListBySector - 1);
	for (int i = dObject.dObject.Length() - 1; i >= 0; i--)
	{
		IObject* pObject = dObject.dObject[i];
		if (pObject->m_ownership.parent)
			dObject.dObject.Remove(i);
	}
	for (int i = dObject.dObject.Length() - 1; i >= 0; i--)
	{
		if (dObject.dObject[i]->managerFlags & MANAGERFLAG_SINGLETON)
		{
			dObject.dObject[i]->CleanupSingleton();
			dObject.dObject.Remove(i);
		}
	}
	ClearAndDelete(dObject.dObject);
	while (m_pDebugRender)
	{
		TDebugRender* pNext = m_pDebugRender->pNext;
		if (m_pDebugRender != m_pDefaultDebugRender)
			delete m_pDebugRender;
		m_pDebugRender = pNext;
	}
	delete m_pDefaultDebugRender;
	m_pDefaultDebugRender = 0;
	delete[] m_dSleepInfoPerSector;
	m_dSleepInfoPerSector = 0;
	delete[] m_dObjectRenderBoundToSectorSecondary;
	m_dObjectRenderBoundToSectorSecondary = 0;
}


























int __cdecl L_SortGroup(TClassType* const* p1, TClassType* const* p2) // FUNCTION: SHH 0x1023f3f0
{
	int size1 = (*p1)->sizeTotal;
	int size2 = (*p2)->sizeTotal;
	if (size1 > size2)
		return -1;
	if (size1 < size2)
		return 1;
	return 0;
}
void TManager_Object::LogMemory() // FUNCTION: SHH 0x1023f430
{
	THashString<TClassType*, 71> dHash;
	for (int i = 0; i < dObject.dObject.Length(); i++)
	{
		IObject* pObject = dObject.dObject[i];
		const char* pName = pObject->GetScriptName();


		TClassType* pOutput = dHash.Find(pName);
		if (!pOutput)
		{
			TClassType* data = new TClassType;
			data->size = pObject->GetScriptSize();
			data->count = 0;
			data->countPlaced = 0;
			data->countDynamic = 0;
			data->pName = pName;
			data->sizeTotal = 0;

			dHash.Insert(pName, data);
			pOutput = dHash.Find(pName);
		}
		if (pObject->id >= 0x40000000)
			pOutput->countDynamic++;
		else
			pOutput->countPlaced++;
		unsigned int statusFlags = 0;
		if (pObject->Ghosted())
			statusFlags |= 1;
		if (pObject->Disabled())
			statusFlags |= 2;
		if (pObject->m_sleepData.Asleep())
			statusFlags |= 8;
		if (pObject->m_waitingForDeletion)
			statusFlags |= 4;
		pOutput->statusFlags.Add(statusFlags);
		if (pObject->spawnCategory == 3)
			pOutput->dSpawnedBy.Add(pObject->m_pClassSpawnedBy);
		pOutput->count++;
		pOutput->sizeTotal += pOutput->size;
	}
	TArray<TClassType*> dGroup;
	dHash.AccumulateData(dGroup);
	int totalCount = 0;
	int totalBytes = 0;
	for (int i = 0; i < dGroup.Length(); i++)
	{
		totalCount += dGroup[i]->count;
		totalBytes += dGroup[i]->sizeTotal;
	}

	Log(TString("================================================"));
	Log(TString(" Logging class counts (%d instances, %d kb)", totalCount, totalBytes >> 10));
	Log(TString("================================================"));

	Log(TString(" mem     isz  icount  dyn  name"));
	Log(TString("-----   ----- ------ ---- -------------------"));
	dGroup.Sort(L_SortGroup);
	for (int i = 0; i < dGroup.Length(); i++)
	{
		int n = dGroup[i]->countPlaced + dGroup[i]->countDynamic;
		Log(TString("%3d k = %5d x %3d  %.2f  %s", (dGroup[i]->size * n) >> 10, dGroup[i]->size, n, (float)dGroup[i]->countDynamic / (float)n, dGroup[i]->pName));


		if (dGroup[i]->dSpawnedBy.Length())
		{
			const char* dType[64];
			int dCount[64];
			int nCount = 0;
			for (int j = 0; j < dGroup[i]->dSpawnedBy.Length(); j++)
			{
				const char* pObject = dGroup[i]->dSpawnedBy[j];
				if (!pObject)
					pObject = "?";
				bool found = false;
				for (int k = 0; k < nCount; k++)
				{
					if (pObject == dType[k])
					{
						dCount[k]++;
						found = true;
						break;
					}
				}
				if (!found)
				{
					dCount[nCount] = 1;
					dType[nCount] = pObject;
					nCount++;
				}
			}
			for (int j = 0; j < nCount - 1; j++)
			{
				for (int k = j + 1; k < nCount; k++)
				{
					if (dCount[j] < dCount[k])
					{
						int tmp = dCount[k];
						dCount[k] = dCount[j];
						dCount[j] = tmp;
						const char* p = dType[k];
						dType[k] = dType[j];
						dType[j] = p;
					}
				}
			}
			if (nCount)
			{
				Log(TString("                           Spawned By"));
				for (int j = 0; j < nCount; j++)
				{
					Log(TString("                           [=> %3d] %s", dCount[j], dType[j]));
				}
			}
		}
		if (!dGroup[i]->statusFlags.IsEmpty())
		{
			int classCount[64];
			unsigned int classFlags[64];
			int classIndex = 0;
			for (int j = 0; j < dGroup[i]->statusFlags.Length(); j++)
			{
				bool found = false;
				unsigned int flags = dGroup[i]->statusFlags[j];
				for (int k = 0; k < classIndex; k++)
				{
					if (flags == classFlags[k])
					{
						classCount[k]++;
						found = true;
					}
				}
				if (!found)
				{
					classCount[classIndex] = 1;
					classFlags[classIndex] = flags;
					classIndex++;
				}
			}
			for (int j = 0; j < classIndex - 1; j++)
			{
				for (int k = j + 1; k < classIndex; k++)
				{
					if (classCount[j] < classCount[k])
					{
						{ int tmp = classCount[k]; classCount[k] = classCount[j]; classCount[j] = tmp; }
						{ unsigned int tmp = classFlags[k]; classFlags[k] = classFlags[j]; classFlags[j] = tmp; }
					}
				}
			}
			bool found = false;
			for (int j = 0; j < classIndex; j++)
			{
				if (classFlags[j] != 0)
				{
					found = true;
					break;
				}
			}
			if (found)
			{
				Log(TString("                           Status Flags"));
				for (int j = 0; j < classIndex; j++)
				{
					if (classFlags[j] == 0)
						continue;
					char flagDesc[64];
					flagDesc[0] = 0;
					if (classFlags[j] & 1)
						StrCat(flagDesc, "ghstd ");
					if (classFlags[j] & 2)
						StrCat(flagDesc, "disbld ");
					if (classFlags[j] & 8)
						StrCat(flagDesc, "sleep ");
					if (classFlags[j] & 4)
						StrCat(flagDesc, "delted ");
					Log(TString("                           [=> %3d] %s", classCount[j], flagDesc));
				}
			}
		}
	}


	ClearAndDelete(dGroup);
}





void TManager_Object::ReportInitFail(IObject* pObject) // FUNCTION: SHH 0x102407c0
{


	const char* pCategory[4] = { "Notadded", "Persistent", "Static", "Dynamic" };


	TString owner;

	if (pObject->m_ownership.parent)
		owner.Append(TString(" [owned by class %s, id %d]", pObject->m_ownership.parent->GetScriptName(), pObject->m_ownership.parent->id));


	if (pObject->m_pInitFailMessage)
		owner.Append(TString(" {%s}", pObject->m_pInitFailMessage));

	Warning(WARNING_LevelDesign, TString("[*** INITFAIL ***] (%s, %s, %d)%s", pObject->GetScriptName(), pCategory[pObject->spawnCategory], pObject->id, *owner));
}


void TManager_Object::SetSectorCount(int count) // FUNCTION: SHH 0x102409a0
{
	m_nSector = count;

	ASSERT(m_pListBySector == NULL);
	m_pListBySector = new TSectorList[count + 1];
	MemSet(m_pListBySector, 0, (count + 1) * sizeof(TSectorList));
	m_pListBySector++;

	ASSERT(m_dObjectRenderBoundToSectorSecondary == NULL);
	m_dObjectRenderBoundToSectorSecondary = new TArray<IObject *>[count];

	MemSet(m_pListPrioritized_Tick, 0, sizeof(m_pListPrioritized_Tick));

	ASSERT(m_dSleepInfoPerSector == NULL);
	m_dSleepInfoPerSector = new TSleepInfoPerSector[count];
	MemSet(m_dSleepInfoPerSector, 0, count * sizeof(TSleepInfoPerSector));
}

void TManager_Object::Push_Initializing(IObject* pObject) // FUNCTION: SHH 0x10240bf0
{
	ASSERT(m_dInitStack.Length() < 8);
	m_dInitStack.Add(pObject);
}
void TManager_Object::Pop_Initializing() // FUNCTION: SHH 0x10240c50
{
	ASSERT(m_dInitStack.Length());
	m_dInitStack.Pop();
}
void TManager_Object::Startup(TStartupParameters& params) // FUNCTION: SHH 0x10240cb0
{
}
void TManager_Object::Reset() // FUNCTION: SHH 0x10240cc0
{
	m_nextUniqueId = 0x40000000;
	m_nextSingularId = 0x70000000;
	m_nextPersistentId = 0x70001000;

	delete[] m_dObjectRenderBoundToSectorSecondary;
	m_dObjectRenderBoundToSectorSecondary = 0;

	delete[] m_dSleepInfoPerSector;
	m_dSleepInfoPerSector = 0;

	if (m_nSector)
		delete[] (m_pListBySector - 1);
	m_pListBySector = 0;


	m_nSector = 0;

}

void TManager_Object::QueueAddObject(IObject* pObject, bool ShouldInitialize) // FUNCTION: SHH 0x10240dd0
{
	AddToDirtySectorList(pObject);
	ASSERT(pObject->id != -1);
	if (dObject.Contains(pObject))
		return;
	if (ShouldInitialize)
		Physics_InitObject(pObject);
	if (m_ticking)
	{



		ASSERTMSG(!m_dAddable.Contains(pObject), "An object is being queued for world addition, but it is already in the add queue!");
		m_dAddable.Add(pObject);
		return;
	}
	pObject->m_disabled = 0;
	m_dDirtySector.Add(pObject);
	dObject.Add(pObject);
	pObject->Object_Add();
	unsigned int flags = pObject->managerFlags;
	int bit = 0;
	while (flags)
	{
		bit = L_GetLowestBitIndex(flags, bit);
		flags &= ~(1 << bit);
		dGroupByManagerFlag[bit].Add(pObject);
		bit++;
	}
	pObject->managerFlags_Registered = pObject->managerFlags;












	ASSERTMSG(!hashedInstances.Contains(pObject->id), TErrorString("Non-unique id (%08X) attempted to insert into tree!", pObject->id));
	ASSERTMSG(!hashedInstances.Contains(pObject), TErrorString("Object (%08X) already exists tree!", pObject->id));
	hashedInstances.Insert(pObject->id, pObject);
	pObject->m_registeredWithObjectManager = true;
}



void TManager_Object::SortPrioritizedObjects() // FUNCTION: SHH 0x102411d0
{






	TCrashDataContext saveContext = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, m_dDirtySector.Length(), "SortPrioritizedObjects"));
	TTimerManager::PushTimer(__FILE__, __LINE__, "AssignToSectors");




	bool save = m_ticking;

	m_ticking = false;

	for (int i = 0; i < m_dManagerFlagUpdateObject.Length(); i++)
		UpdateInstanceManagerFlags(m_dManagerFlagUpdateObject[i], false);







	m_dManagerFlagUpdateObject.Clear();

	m_ticking = save;

	TCollisionInterface* pCollision = IEngine()->pCollision;

	for (int i = 0; i < m_dDirtySector.Length(); i++)
	{


		IObject* pObject = m_dDirtySector[i];
		short iSector;

		m_objectsSortedIntoSectors++;
		bool exclude = pObject->Disabled() || pObject->m_sleepData.asleep;


		if (exclude)
		{

			if (pObject->m_lPrioritized_Tick.inList)
				L_ListRemove(pObject, &pObject->m_lPrioritized_Tick, m_pListPrioritized_Tick[pObject->managerSortOrder]);
			if (pObject->Disabled())
			{
				if (pObject->m_lInSector.inList)
				{
					TSectorList* pList = &m_pListBySector[pObject->m_sleepData.inSector];
					L_ListRemove(pObject, &pObject->m_lInSector, pObject->m_lInSector.listBack ? pList->asleep : pList->awake);

				}
				continue;
			}
		}
		else if (pObject->managerFlags_Registered & 8)
		{
			if (!pObject->m_lPrioritized_Tick.inList && (pObject->managerFlags_Registered & 8))
				L_ListAdd(pObject, &pObject->m_lPrioritized_Tick, m_pListPrioritized_Tick[pObject->managerSortOrder], (pObject->m_pParent || pObject->m_ownership.parent));
		} else ASSERTMSG(!pObject->m_lPrioritized_Tick.inList, TErrorString("Object name '%s' (id=%d) is in the tick list, but doesn't have any tick manager flags...  WTF?", pObject->GetScriptName(), pObject->id));





		if (pObject->m_tieToSector)
		{
			if (pObject->m_pTieToSector_Secondary)
			{
				if (m_lastCameraSector == pObject->m_pTieToSector_Secondary->indexSector)
					iSector = (short)m_lastCameraSector;
				else
					iSector = pObject->m_tieToSector->m_sleepData.inSector;
			}
			else
				iSector = pObject->m_tieToSector->m_sleepData.inSector;
		}
		else
			iSector = 0;










		bool listBack = pObject->m_lInSector.listBack != 0;


		if (iSector != pObject->m_sleepData.inSector || exclude != listBack)
		{
			if (pObject->m_lInSector.inList)
			{
				TSectorList* pList = &m_pListBySector[pObject->m_sleepData.inSector];
				L_ListRemove(pObject, &pObject->m_lInSector, pObject->m_lInSector.listBack ? pList->asleep : pList->awake);

			}
			ISectorInfo* pSectorTo = gGame->m_pManager_Map->GetSectorInfo(iSector);
			ISectorInfo* pSectorFrom = gGame->m_pManager_Map->GetSectorInfo(pObject->m_sleepData.inSector);
			pObject->Event_ChangeSector(pSectorTo, pSectorFrom);
			if (pSectorFrom) pSectorFrom->Event_ObjectExited(pObject, pSectorTo);
			if (pSectorTo) pSectorTo->Event_ObjectEntered(pObject, pSectorFrom);
			pObject->m_sleepData.inSector = iSector;


			ASSERTMSG(pObject->m_sleepData.inSector < m_nSector, TErrorString("Object in sector out of bounds! (sector %d, where count is %d)", pObject->m_sleepData.inSector, m_nSector));
			if (pObject->m_sleepData.inSector < m_nSector)
			{
				TSectorList* pList = &m_pListBySector[pObject->m_sleepData.inSector];
				L_ListAdd(pObject, &pObject->m_lInSector, exclude ? pList->asleep : pList->awake, exclude);

			}
		}
	}
	m_dDirtySector.Clear();
	if (m_dDirtySector.Capacity() > 200)
		m_dDirtySector.SetAllocLength(200);

	IStandard->base.pIF->PopCrashDataContext(saveContext);
	TTimerManager::PopTimer(__FILE__, __LINE__);
}

bool TManager_Object::ReAdd_Persistent(IObject* pObject) // FUNCTION: SHH 0x10241dd0
{


	pObject->id = -1;




	pObject->m_lPrioritized_Tick.Reset();
	pObject->m_lInSector.Reset();
	if (!Add_Persistent(pObject, false, true))
		return false;
	return true;
}



bool TManager_Object::Add_Persistent(IObject* pObject, bool deleteOnFail, bool ShouldInitialize) // FUNCTION: SHH 0x10241e60
{
	if (pObject->id == -1)
		pObject->id = m_nextPersistentId++;
	pObject->spawnCategory = 1;
	if (ShouldInitialize)
	{
		m_dAddingObject.Add(pObject);
		physics::SetAllocationMark(14);
		IEngine()->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName, TRACK_BEFORE_INIT);
		Push_Initializing(pObject);
		pObject->GetScriptDef()->Begin_Init();
		bool ok = pObject->InitRequest();
		pObject->GetScriptDef()->EndTime_Init();
		Pop_Initializing();
		IEngine()->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName, ok ? TRACK_AFTER_INIT : TRACK_ABORTED);
		physics::ClearAllocationMark();
		m_dAddingObject.RemoveItem(pObject);
		if (!ok)
		{
			ReportInitFail(pObject);
			if (deleteOnFail)
				delete pObject;
			return false;
		}
	}
	QueueAddObject(pObject, ShouldInitialize);
	return true;
}








bool TManager_Object::Add_Static(IObject* pObject) // FUNCTION: SHH 0x10242020
{
	ASSERT(pObject->id != -1);



	pObject->spawnCategory = SPAWNCATEGORY_STATIC;
	QueueAddObject(pObject, true);
	dUncheckedInstanceLinks.Add(pObject);
	return true;
}

bool TManager_Object::Add_Dynamic(IObject* pObject, bool deleteOnFail, bool allowInitInLevel) // FUNCTION: SHH 0x10242090
{
	if (!Mem_IsInLevelHeap())
		return Add_Persistent(pObject, deleteOnFail, true);
	if (pObject->id == -1)
		pObject->id = m_nextUniqueId++;
	m_dAddingObject.Add(pObject);
	pObject->spawnCategory = 3;
	if (m_dInitStack.Length())
		pObject->m_pClassSpawnedBy = m_dInitStack[m_dInitStack.Length() - 1]->GetScriptName();
	TObjectInitting init;
	init.id = pObject->id;
	init.pObject = pObject;
	int addIndex = m_dInitting.Add(init);
	physics::SetAllocationMark(14);
	IEngine()->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName, TRACK_BEFORE_INIT);
	Push_Initializing(pObject);
	pObject->GetScriptDef()->Begin_Init();
	bool bSuccess = pObject->InitRequest();
	pObject->GetScriptDef()->EndTime_Init();
	Pop_Initializing();
	IEngine()->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName, bSuccess ? TRACK_AFTER_INIT : TRACK_ABORTED);
	physics::ClearAllocationMark();
	if (!bSuccess)
	{
		m_dInitting.Remove(addIndex);
		ReportInitFail(pObject);
		m_dAddingObject.RemoveItem(pObject);
		if (deleteOnFail)
			delete pObject;
		return false;
	}
	physics::SetAllocationMark(14);
	if (m_allinitCalled && allowInitInLevel)
	{
		pObject->GetScriptDef()->Begin_InitInLevel();
		pObject->InitInLevel();
		pObject->GetScriptDef()->EndTime_InitInLevel();
	}
	physics::ClearAllocationMark();
	m_dInitting.Remove(addIndex);
	m_dAddingObject.RemoveItem(pObject);
	QueueAddObject(pObject, true);
	m_dDynamicSpawn.Add(pObject->id);
	return true;
}























bool TManager_Object::Add_Owned(IObject* pMe, IObject* pOwner) // FUNCTION: SHH 0x10242390
{
	bool bDynamic = false;
	if (pMe->id == -1)
	{
		switch (pOwner->spawnCategory)
		{
		case 1:
			pMe->id = m_nextPersistentId++;
			break;
		case 3:
			bDynamic = true;
		case 2:
			pMe->id = m_nextUniqueId++;
			break;
		default:
			ASSERT(0);
			break;
		}
	}
	pMe->spawnCategory = pOwner->spawnCategory;
	pMe->m_pClassSpawnedBy = pOwner->GetScriptName();
	m_dAddingObject.Add(pMe);
	TObjectInitting init;
	init.id = pMe->id;
	init.pObject = pMe;
	int addIndex = m_dInitting.Add(init);
	IEngine()->pRes->TrackObject(pMe->GetScriptName(), pMe->id, pMe->m_instanceName, TRACK_BEFORE_INIT);
	Push_Initializing(pMe);
	pMe->GetScriptDef()->Begin_Init();
	bool bSuccess = pMe->InitRequest();
	pMe->GetScriptDef()->EndTime_Init();
	Pop_Initializing();
	IEngine()->pRes->TrackObject(pMe->GetScriptName(), pMe->id, pMe->m_instanceName, bSuccess ? TRACK_AFTER_INIT : TRACK_ABORTED);
	if (!bSuccess)
	{
		m_dInitting.Remove(addIndex);
		ReportInitFail(pMe);
		m_dAddingObject.RemoveItem(pMe);
		return false;
	}
	if (m_tickCur >= 0)
	{
		pMe->GetScriptDef()->Begin_InitInLevel();
		pMe->InitInLevel();
		pMe->GetScriptDef()->EndTime_InitInLevel();
	}
	m_dInitting.Remove(addIndex);
	if (bDynamic)
		m_dDynamicSpawn.Add(pMe->id);
	m_dAddingObject.RemoveItem(pMe);
	if (pMe->m_ownership.parent)
	{















		ASSERTMSG(pMe->m_ownership.parent == pOwner, TErrorString("This game object was previously defined as having a previous different owner, and this can't be correct!"));
	}
	else
	{
		switch (pOwner->spawnCategory)
		{
		case 1:
			if (pMe->id == -1)
				pMe->id = m_nextPersistentId++;
			break;
		case 2:
		case 3:
			if (pMe->id == -1)
				pMe->id = m_nextUniqueId++;
			break;
		default:
			ASSERT(0);
			break;
		}
		pMe->m_ownership.parent = pOwner;
		pMe->m_ownership.sibling = pOwner->m_ownership.child;
		pOwner->m_ownership.child = pMe;
	}
	QueueAddObject(pMe, true);
	return true;
}





void TManager_Object::AddToDirtySectorList(IObject* pObject) // FUNCTION: SHH 0x102427e0
{
	if (!m_dDirtySector.Contains(pObject))
	{
		if (!pObject->m_registeredWithObjectManager)
			return;
		if (pObject->m_bindSector)
		{
			m_dDirtySector.Add(pObject);
			for (int i = 0; i < pObject->m_bindSector->dChild.Length(); i++)
				AddToDirtySectorList(pObject->m_bindSector->dChild[i]);
		}
		else
		{
			m_dDirtySector.Add(pObject);
		}
	}
}
void TManager_Object::Sleep_SectorSleep(TSectorList& sectorList) // FUNCTION: SHH 0x102428b0
{
}






















void TManager_Object::Sleep_SectorWake(TSectorList& list) // FUNCTION: SHH 0x102428c0
{
	for (IObject* pObject = list.asleep.pTail; pObject; pObject = pObject->m_lInSector.pPrev)
	{
		if (pObject->m_sleepData.asleep)
		{
			pObject->Event_Wake();
			pObject->m_sleepData.asleep = false;
			AddToDirtySectorList(pObject);
		}
	}
}
void TManager_Object::SetSectorOfCamera(int index) // FUNCTION: SHH 0x10242930
{
	if (index != m_lastCameraSector)
	{

		if (m_lastCameraSector != -1)
		{
			for (int i = 0; i < m_dObjectRenderBoundToSectorSecondary[m_lastCameraSector].Length(); i++)
				AddToDirtySectorList(m_dObjectRenderBoundToSectorSecondary[m_lastCameraSector][i]);
		}
		if (index != -1)
		{
			for (int i = 0; i < m_dObjectRenderBoundToSectorSecondary[index].Length(); i++)
				AddToDirtySectorList(m_dObjectRenderBoundToSectorSecondary[index][i]);
		}
		m_lastCameraSector = index;
	}
}
void TManager_Object::Sleep_InformRenderSectors(TArray<TSectorStatus *>& dList) { // FUNCTION: SHH 0x10242a40
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_SYSTEM);
	TTimerManager::PushTimer(__FILE__, __LINE__, "SleepManagement");
	Sleep_SectorWake(m_pListBySector[-1]);
	for (int i = 0; i < dList.Length(); i++)
	{
		int sector = dList[i]->iRenderSector;
		m_dSleepInfoPerSector[sector].m_timeSincePinged = 0.0f;
		Sleep_SectorWake(m_pListBySector[sector]);
		m_dSleepInfoPerSector[sector].m_hasBeenSleeped = false;
	}






































	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_SYSTEM);
}
void TManager_Object::Sleep_QueryStats(TSleepStats& stats, bool bGetAwake) // FUNCTION: SHH 0x10242b30
{
	if (!m_pListBySector)
		return;
	stats.nAwake = 0;
	stats.nAsleep = 0;
	stats.dType.Clear();
	for (int sector = -1; sector < m_nSector; sector++)
	{
		for (IObject* pObj = m_pListBySector[sector].awake.pHead; pObj; pObj = pObj->m_lInSector.pNext)
		{
			if (!pObj->m_sleepData.asleep)
			{
				stats.nAwake++;
				if (bGetAwake)
				{
					TString compare(pObj->GetScriptName());
					bool bFound = false;
					for (int i = 0; i < stats.dType.Length(); i++)
					{
						if (compare == stats.dType[i].className)
						{
							bFound = true;
							stats.dType[i].count++;
							break;
						}
					}
					if (!bFound)
					{
						TSleepStats::TType data;
						data.className = compare;
						data.count = 1;
						stats.dType.Add(data);
					}
				}
			}
		}
		for (IObject* pObj = m_pListBySector[sector].asleep.pHead; pObj; pObj = pObj->m_lInSector.pNext)
		{
			stats.nAsleep++;
			if (!bGetAwake)
			{
				TString compare(pObj->GetScriptName());
				bool bFound = false;
				for (int i = 0; i < stats.dType.Length(); i++)
				{
					if (compare == stats.dType[i].className)
					{
						bFound = true;
						stats.dType[i].count++;
						break;
					}
				}
				if (!bFound)
				{
					TSleepStats::TType data;
					data.className = compare;
					data.count = 1;
					stats.dType.Add(data);
				}
			}
		}
	}
}
TCallbackTimer* TManager_Object::CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat) // FUNCTION: SHH 0x10242ed0
{
	for (TCallbackTimer* pTimer = gGame->m_pManagerObject->m_pAllCallbackTimer; pTimer; )
	{
		if (pTimer->pObject == pObject && pTimer->handle == handle)
		{
			float spacing = milisecondDelay * 0.001f;
			pTimer->recur = continuallyRepeat;
			if (handle == -1 && spacing > pTimer->remainingDelay)
				; // a death timer already due sooner keeps its delay
			else
			{
				pTimer->spacing = spacing;
				pTimer->remainingDelay = spacing;
			}
			return pTimer;
		}
		pTimer = pTimer->pNext;
	}
	TCallbackTimer* pNewTimer = new TCallbackTimer;
	pNewTimer->pObject = pObject;
	pNewTimer->pNext = gGame->m_pManagerObject->m_pAllCallbackTimer;
	gGame->m_pManagerObject->m_pAllCallbackTimer = pNewTimer;
	pNewTimer->handle = handle;
	pNewTimer->recur = continuallyRepeat;
	pNewTimer->spacing = pNewTimer->remainingDelay = milisecondDelay * 0.001f;
	return pNewTimer;
}
void TManager_Object::CreateDeathTimer(IObject* pObject, int milisecondDelay, const TGDamage& damage) // FUNCTION: SHH 0x10243060
{
	TCallbackTimer* pTimer = CreateObjectTimer(pObject, -1, milisecondDelay, false);
	pTimer->damage = damage;
}
bool TManager_Object::DestroyObjectTimer(IObject* pObject, int handle) // FUNCTION: SHH 0x102430a0
{
	TCallbackTimer* pPrev = 0;
	TCallbackTimer* pTimer = gGame->m_pManagerObject->m_pAllCallbackTimer;
	while (pTimer)
	{
		if (pTimer->pObject == pObject && pTimer->handle == handle)
		{
			if (pPrev)
				pPrev->pNext = pTimer->pNext;
			else
				gGame->m_pManagerObject->m_pAllCallbackTimer = pTimer->pNext;

			delete pTimer;
			return true;
		}

		pPrev = pTimer;
		pTimer = pTimer->pNext;
	}

	return false;
}




void TManager_Object::SerializeObjectReference(TArchive& archive, IObject*& pObject) // FUNCTION: SHH 0x10243140 // Awaiting comparison of the archive and ID lookup calls.
{
	if (archive.IsReading())
	{
		int id;
		archive << id;
		pObject = ObjectById(id, false);
	}
	else
	{
		int id = pObject ? pObject->id : 0;
		archive << id;
	}
}
void TManager_Object::SerializeObjectReferenceArray(TArchive& archive, TArray<IObject *>& dArray) // FUNCTION: SHH 0x102431c0
{
	if (archive.IsReading())
	{
		TArray<int> dId;
		archive << dId;
		for (int i = 0; i < dId.Length(); i++)
		{
			IObject* pObject = ObjectById(dId[i], false);
			if (pObject)
				dArray.Add(pObject);
			else
				Log(TString("Trying to serialize in object of id %d, but not found!", dId[i]));
		}
	}
	else
	{
		TArray<int> dId;
		for (int i = 0; i < dArray.Length(); i++)
			dId.Add(dArray[i]->id);
		archive << dId;
	}
}

bool TManager_Object::DestroyObjectTimers(IObject* pObject) // FUNCTION: SHH 0x102433c0
{
	TCallbackTimer* pPrev = 0;
	TCallbackTimer* pTimer = gGame->m_pManagerObject->m_pAllCallbackTimer;
	while (pTimer)
	{
		if (pTimer->pObject == pObject)
		{
			if (pPrev)
				pPrev->pNext = pTimer->pNext;
			else
				gGame->m_pManagerObject->m_pAllCallbackTimer = pTimer->pNext;

			delete pTimer;
			return true;
		}

		pPrev = pTimer;
		pTimer = pTimer->pNext;
	}

	return false;
}
bool TManager_Object::FinalizeDelete(IObject* pObject) // FUNCTION: SHH 0x10243450
{
	int dirtyIdx = m_dDirtySector.Idx(pObject);
	if (dirtyIdx >= 0)
		m_dDirtySector.Remove(dirtyIdx);
	Physics_TermObject(pObject);
	if (pObject->m_ownership.child)
	{
		IObject* pChild = pObject->m_ownership.child;
		while (pChild)
		{
			IObject* pNext = pChild->m_ownership.sibling;
			Delete(pChild);
			pChild = pNext;
		}
	}
	DestroyObjectTimers(pObject);
	pObject->Object_Remove();
	pObject->GetScriptDef()->Object_Remove(pObject);
	unsigned int flags = pObject->managerFlags_Registered;
	int bit = 0;
	while (flags)
	{
		bit = L_GetLowestBitIndex(flags, bit);
		flags &= ~(1 << bit);
		dGroupByManagerFlag[bit].RemoveItem(pObject);
		bit++;
	}
	if (pObject->spawnCategory != 3 && !pObject->m_canDeleteIfStatic)
	{
		AddToDirtySectorList(pObject);
		pObject->SetDisabled(2);
		pObject->SetRenderEnabled(false);
		return true;
	}
	if (pObject->m_lInSector.inList)
	{
		TSectorList* pSector = &m_pListBySector[pObject->m_sleepData.inSector];
		TObjectLinkedList* pList = pObject->m_lInSector.listBack ? &pSector->asleep : &pSector->awake;
		L_ListRemove(pObject, &pObject->m_lInSector, *pList);
	}
	if (pObject->m_lPrioritized_Tick.inList)
	{
		L_ListRemove(pObject, &pObject->m_lPrioritized_Tick, m_pListPrioritized_Tick[pObject->managerSortOrder]);
	}
	pObject->managerFlags_Registered = 0;
	dObject.RemoveItem(pObject);
	hashedInstances.Remove(pObject->id);
	pObject->m_registeredWithObjectManager = false;
	IObject* pParent = pObject->m_ownership.parent;
	if (!pParent || pObject->m_canDeleteIfStatic)
	{
		if (pObject->Disabled() != 3)
			m_dDeletablePtr.Add(pObject);
	}
	return true;
}


















bool TManager_Object::Delete(IObject* pObject) { // FUNCTION: SHH 0x102436f0
	ASSERT(pObject != TGO::GetPlayer());
	pObject->SetWaitingForDeletion();
	pObject->SetRenderEnabled(false);
	if (m_okayToDelete)
	{
		if (!dObject.Contains(pObject))
			return false;
		return FinalizeDelete(pObject);
	}
	else
	{
		if (m_dDeletable.Contains(pObject))
		{
			return false;
		}
		else if (dObject.Contains(pObject))
		{











			ASSERT(pObject != TGO::GetPlayer());
			m_dDeletable.Add(pObject);
			if (pObject->spawnCategory == 3)
				hashedInstances.Remove(pObject->id);
			return true;
		}
		else if (m_dAddable.Contains(pObject))
		{
			m_dAddable.RemoveItem(pObject);
			return FinalizeDelete(pObject);
		}
		else if (pObject->m_ownership.parent)
		{
			if (pObject->spawnCategory == 3)
				hashedInstances.Remove(pObject->id);

			ASSERT(!TGO::GetObject( pObject->id ));
			delete pObject;
		}
		else
		{
			return false;
		}
	}
	return false;
}








void TManager_Object::ResetSingleton(IObject* pObject) // FUNCTION: SHH 0x10243940
{
	if (pObject->managerFlags & MANAGERFLAG_SINGLETON)
		pObject->CleanupSingleton();



	pObject->id = -1;
	pObject->m_lPrioritized_Tick.Reset();
	pObject->m_lInSector.Reset();
	AddToDirtySectorList(pObject);
	for (IObject* pScan = pObject->m_ownership.child; pScan; pScan = pScan->m_ownership.sibling) ResetSingleton(pScan);
}
void TManager_Object::DestroyAllOwned(IObject* pObject) // FUNCTION: SHH 0x10243a10
{
	TArray<IObject *> dDelete;
	for (IObject* pScan = pObject->m_ownership.child; pScan; pScan = pScan->m_ownership.sibling)
	{
		DestroyAllOwned(pScan);
		dDelete.Add(pScan);
	}
	ClearAndDelete(dDelete);
	pObject->m_ownership.child = 0;
}

bool TManager_Object::Delete_All(const TArray<IObject *>& dDoNotDelete) // FUNCTION: SHH 0x10243ab0
{
	int i;
	for (i = 0; i < 32; i++)
		dGroupByManagerFlag[i].RemoveAll(0);
	MemSet(m_pListPrioritized_Tick, 0, sizeof(m_pListPrioritized_Tick));
	TArray<IObject*> dList;
	dObject.RemoveAll(&dList);
	for (i = dList.Length() - 1; i >= 0; i--)
	{
		IObject* pObject = dList[i];
		if (pObject->m_lInSector.inList)
		{
			TSectorList* pSector = &m_pListBySector[pObject->m_sleepData.inSector];
			if (L_ListIn(pObject, &pObject->m_lInSector, pObject->m_lInSector.listBack ? pSector->asleep : pSector->awake))
				L_ListRemove(pObject, &pObject->m_lInSector, pObject->m_lInSector.listBack ? pSector->asleep : pSector->awake);
		}
		if (pObject->m_lPrioritized_Tick.inList)
		{
			if (L_ListIn(pObject, &pObject->m_lPrioritized_Tick, m_pListPrioritized_Tick[pObject->managerSortOrder]))
				L_ListRemove(pObject, &pObject->m_lPrioritized_Tick, m_pListPrioritized_Tick[pObject->managerSortOrder]);
		}
		DestroyObjectTimers(pObject);
		if (!Mem_DataIsInGlobalHeap(pObject))
		{
			pObject->Object_Remove();
			pObject->GetScriptDef()->Object_Remove(pObject);
		}
		else
		{
			pObject->GetScriptDef()->Object_Remove(pObject);
		}
		hashedInstances.Remove(pObject->id);
		pObject->m_registeredWithObjectManager = false;
		if (dList[i]->m_ownership.parent)
			dList.Remove(i);
	}
	if (true)
	{
		for (int j = 0; j < dList.Length(); j++)
		{
			if (dDoNotDelete.Contains(dList[j]))
			{
				dList[j]->ResetIntoNewLevel();
			}
			else if (dList[j]->managerFlags & 0x8000)
			{
				ResetSingleton(dList[j]);
			}
			else
			{
				delete dList[j];
			}
		}
	}
	else
	{
		ClearAndDelete(dList);
	}
	hashedInstances.Clear();
	m_dDirtySector.Clear();
	Reset();
	return true;
}




















void TManager_Object::OnHeapReset() // FUNCTION: SHH 0x10243f20
{
	int i;
	for (i = m_dDirtySector.Length() - 1; i >= 0; i--)
	{
		IObject* pObject = m_dDirtySector[i];
		if (!pObject->m_registeredWithObjectManager)
		{
			for (i = 0; i < 32; i++)
				dGroupByManagerFlag[i].RemoveItem(pObject);

			pObject->m_lPrioritized_Tick.Reset();
			pObject->m_lInSector.Reset();
			m_dDirtySector.RemoveItem(pObject);
			dObject.RemoveItem(pObject);
			Add_Persistent(pObject, false, false);
		}
	}
}








void TManager_Object::AddQueuedInstances() // FUNCTION: SHH 0x10244060 // Awaiting comparison of the array access and queue call.
{
	for (int i = 0; i < m_dAddable.Length(); ++i)
	{
		QueueAddObject(m_dAddable[i], true);
	}
	m_dAddable.Clear();
}

bool TManager_Object::SetTickOrder(IObject* pFirst, IObject* pSecond) // FUNCTION: SHH 0x102440d0
{
	if (pFirst->m_lPrioritized_Tick.inList && pSecond->m_lPrioritized_Tick.inList)
	{
		if (!pSecond->m_lPrioritized_Tick.listBack && pFirst->m_lPrioritized_Tick.pNext != pSecond)
		{
			L_ListRemove(pFirst, &pFirst->m_lPrioritized_Tick, m_pListPrioritized_Tick[pFirst->managerSortOrder]);
			L_ListAdd(pFirst, &pFirst->m_lPrioritized_Tick, m_pListPrioritized_Tick[pFirst->managerSortOrder], false);
		}
		return true;
	}
	return false;
}

void TManager_Object::ClearDeletableInstances() // FUNCTION: SHH 0x10244180
{
	m_okayToDelete = true;
	int count = 0;
	while (m_dDeletable.Length())
	{
		char buffer[256];
		sprintf(buffer, "ClearDeletable A (%s)", m_dDeletable[m_dDeletable.Length() - 1]->GetScriptName());
		TCrashDataContext oldContext = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, m_dDeletable[m_dDeletable.Length() - 1]->id, buffer));
		Delete(m_dDeletable.Pop());
		IStandard->base.pIF->PopCrashDataContext(oldContext);
		count++;
	}
	m_okayToDelete = false;
	for (int i = 0; i < m_dDeletablePtr.Length(); i++)
	{
		IObject* pObject = m_dDeletablePtr[i];
		IObject* pParent = pObject->m_ownership.parent;
		if (pParent)
		{
			IObject* pPrev = 0;
			for (IObject* pCur = pParent->m_ownership.child; pCur; pCur = pCur->m_ownership.sibling)
			{
				if (pCur == pObject)
				{
					if (!pPrev)
						pParent->m_ownership.child = pCur->m_ownership.sibling;
					else
						pPrev->m_ownership.sibling = pCur->m_ownership.sibling;
				}
				pPrev = pCur;
			}
		}
	}
	if (m_dDeletablePtr.Length())
	{
		for (int i = 0; i < m_dDeletablePtr.Length(); i++)
		{
			char buffer[256];
			sprintf(buffer, "ClearDeletable B (%s)", m_dDeletablePtr[i]->GetScriptName());
			TCrashDataContext oldContext = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, m_dDeletablePtr[i]->id, buffer));
			delete m_dDeletablePtr[i];
			IStandard->base.pIF->PopCrashDataContext(oldContext);
		}
		m_dDeletablePtr.Clear();
	}
}













void TManager_Object::AdditionalGameObjectTick(float elapsed) // FUNCTION: SHH 0x102446b0
{
	if (elapsed == 0.0)
		return;
	TArray<IObject*>& dObject = QueryGroup(0x400);
	TGTickParams tickParams;
	tickParams.elapsed = elapsed;
	tickParams.fixedTick = true;
	for (int i = 0; i < dObject.Length(); i++)
	{
		IObject* pObject = dObject[i];
		if ((pObject->managerFlags & 8) && !pObject->Ghosted())
		{
			IStandard->base.pIF->SetCrashInfo(CRASH_TICK, pObject->GetScriptName(), pObject->id);
			pObject->GetScriptName();
			IStandard->base.pIF->pRes->BeginStreamGroup(IObject::GetStreamGroupIndexForObject(pObject));
			pObject->Tick(tickParams);
			IStandard->base.pIF->pRes->EndStreamGroup();
			pObject->RenderSetup(tickParams);
		}
	}
	IStandard->base.pIF->SetCrashInfo(CRASH_UNDEFINED, "", 0);
}









TArray<IObject *>& TManager_Object::QueryGroup(unsigned int managerFlag) // FUNCTION: SHH 0x102448a0
{
	ASSERT(managerFlag);
	return dGroupByManagerFlag[L_GetLowestBitIndex(managerFlag, 0)].dObject;
}


void TManager_Object::FixupInstancePointers() // FUNCTION: SHH 0x10244900
{
	dUncheckedInstanceLinks.Reset();
	for (int i = 0; i < dObject.dObject.Length(); i++)
	{
		IObject* pObject = dObject.dObject[i];
		if (pObject->m_tieToSector.GetPtr())
		{
			IObject* pAttachTo = pObject->m_tieToSector.GetPtr();
			ASSERT(pAttachTo);
			if (!pAttachTo->m_bindSector)
				pAttachTo->m_bindSector = new TBindSectorChild();
			pAttachTo->m_bindSector->dChild.Add(pObject);
		}
		if (pObject->m_pTieToSector_Secondary.GetPtr())
		{
			int iSector = pObject->m_pTieToSector_Secondary.GetPtr()->indexSector;
			if (iSector != -1)
			{

				ASSERT(iSector >= 0 && iSector < m_nSector);
				if (!pObject->m_tieToSector)
				{
					Warning(WARNING_LevelDesign, TString("When you set the 'Secondary owning render sector' field, it is required that the 'Tie to sector' also be set!  Value ignored.  This is not followed for %s, id=%d", pObject->GetScriptName(), pObject->id));
				}
				else
				{
					m_dObjectRenderBoundToSectorSecondary[iSector].Add(pObject);
				}

			}
		}
		if (pObject->m_dChildren.Length())
		{
			TArray<IInstancePtr<IObject> >& dChildren = pObject->m_dChildren;
			for (int j = 0, n = dChildren.Length(); j < n; j++)
			{
				IObject* pChild = dChildren[j];
				if (!pChild)
				{
					Warning(WARNING_Programming, TErrorString("Object %s has a child with ID %d, which doesn't exist!", pObject->m_instanceName.ToCharPtr(), dChildren[j].GetInternalData()));
					continue;
				}




				ASSERT(pChild);
				ASSERTMSG(!pChild->m_pParent || pChild->Hier_GetParent() == pObject, TErrorString("Object %s is trying to set its parent when it already has one. Make sure you didnt set the Parent property and also use the Cinematic system to set the parent. The parent is %s and its trying to be set to %s.", *pChild->m_instanceName.ToString(), *pChild->Hier_GetParent()->m_instanceName.ToString(), *pObject->m_instanceName.ToString()));
				if (pChild->Hier_GetParent() != pObject)
					pChild->Hier_SetParent(pObject);
			}
		}
	}
}





void TManager_Object::RenderWatches(unsigned int mode) // FUNCTION: SHH 0x10244f30
{
	TArray<IObject*>& dObjects = QueryGroup(0x80);
	TArray<TWatchText> dText;
	float maxRange = IStandard->base.pIF->pDynamicParams->watchRange;
	maxRange *= maxRange;
	if (maxRange == 0.0f)
		maxRange = 1.0e38f;
	for (int i = 0; i < dObjects.Length(); i++)
	{
		IObject* pObject = dObjects[i];
		if (!TGO::RenderEnabled(pObject) && !IStandard->base.pIF->pDynamicParams->watchIfGosted)
			continue;
		if ((TGO::GetCamera()->Mtx_GetPosition() - pObject->Mtx_GetPosition()).LengthSquared() > maxRange)
			continue;
		dText.Clear();
		TVector position;
		if (pObject->GetDebugWatchInfo(dText, mode, position))
		{
			TVector2 pos;
			if (TGO::WorldToScreen(pos, position, false))
			{
				int x = (int)pos.x;
				int y = (int)pos.y - (dText.Length() * 20) / 2;
				float w, h;
				TRndDeviceManager::GetCanvasResolution(w, h, 0);
				float scale = (float)(18.0 / TRndFont::GetHeight(0, 1.0f));
				for (int j = 0; j < dText.Length() && y < h; j++)
				{
					int halfW = (int)TRndFont::GetASCIIStringWidth(0, *dText[j].string, scale) >> 1;
					TRndFont::DrawASCIIString((float)(x - halfW), (float)y, *dText[j].string, TColor(dText[j].color), scale, scale, -1, -1);
					y += 20;
				}
			}
		}
	}
}








void TManager_Object::RenderEntities() // FUNCTION: SHH 0x102453d0
{
	for (int i = 0; i < dObject.dObject.Length(); i++)
	{
		IEntity* pEntity = rtti_cast<IEntity>(dObject.dObject[i]);
		if (!pEntity)
			continue;
		if (!pEntity->IsEditorType())
			continue;
		RenderSingleEntity(pEntity);
	}
}





void TManager_Object::RenderSingleEntity(IEntity* pEntity) // STUB: SHH 0x10245460 equal through the second corner; retail declines the third and fourth corners' operator* (budget), ours expands the third // /Ob1 probe: frame 0x2b0 vs retail 0x290; retail frame with a 16-store inline call first in the body (+16 IL charged before the first site)
{
	TResource<TRndTexture> texture;
	TString textureName("");

	if (const char* pSpriteID = pEntity->SlayEd_QueryDrawSpriteID())
		textureName.Set(pSpriteID);
	else
	{
		TArray<TInstRenderData*> dRenderData;
		pEntity->SlayEd_QueryDrawInfo(dRenderData);
		for (int i = 0; i < dRenderData.Length(); i++)
		{
			if (TInstRenderDataSprite* pSprite = rtti_cast<TInstRenderDataSprite>(dRenderData[i]))
			{
				textureName = pSprite->name;
				break;
			}
		}
	}

	if (textureName == TString(""))
		return;


	IStandard->base.pIF->pRes->BeginDebugLock();
	texture = TRndTexture::CreateFromAsset(textureName.GetBufPtr());
	IStandard->base.pIF->pRes->EndDebugLock();
	if (!texture.IsPtrValid())
		return;


	IObject* pCamera = TGO::GetCamera();
	if (!pCamera)
		return;

	TMatrix4 mCamera = pCamera->Mtx_GetWorld();
	TMatrix4 mEntity = pEntity->Mtx_GetWorld();

	TVector vUp(mCamera.ry);
	vUp.Normalize();
	TVector vToCamera = mCamera.rl - mEntity.rl;
	TVector vRight = vToCamera % vUp;
	vRight.Normalize();




	TColor color(255, 255, 255, 255);
	TRndImm::SetMaterial(texture, 4, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
	TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 1, 4, RND3DCOORD, 3);
	if (pVtx)
	{



		TVector v0 = mEntity.rl + vUp * 10.0f + vRight * 10.0f;
		TVector v1 = mEntity.rl - vUp * 10.0f + vRight * 10.0f;
		TVector v2 = mEntity.rl + vUp * 10.0f - vRight * 10.0f;
		TVector v3 = mEntity.rl - vUp * 10.0f - vRight * 10.0f;

		pVtx->SetPosition(v0.x, v0.y, v0.z);
		pVtx->SetColor(color);
		pVtx->SetUV(0.0f, 0.0f);
		pVtx->Next();

		pVtx->SetPosition(v1.x, v1.y, v1.z);
		pVtx->SetColor(color);
		pVtx->SetUV(0.0f, 1.0f);
		pVtx->Next();

		pVtx->SetPosition(v2.x, v2.y, v2.z);
		pVtx->SetColor(color);
		pVtx->SetUV(1.0f, 0.0f);
		pVtx->Next();

		pVtx->SetPosition(v3.x, v3.y, v3.z);
		pVtx->SetColor(color);
		pVtx->SetUV(1.0f, 1.0f);
		pVtx->Next();

		TRndImm::End();
	}
	if (!pVtx)
		ASSERT(FALSE);


}

float TManager_Object::QueryTimeToTickSynch() const // FUNCTION: SHH 0x10245f10
{
	float timeToSync = static_cast<double>(TTickTime::m_tickTime) - static_cast<double>(m_timeIntoTick);
	return timeToSync;
}



void TManager_Object::TickApply(float elapsed) { // FUNCTION: SHH 0x10245f40
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_SYSTEM);
	TTimerManager::SetTimer("TickManager");
	int i;
	if (!IStandard->base.pIF->pDynamicParams->conRenderOptions.collision)
	{
		for (i = 0; i < m_nSector; i++)
		{
			m_dSleepInfoPerSector[i].m_timeSincePinged += elapsed;
			if (m_dSleepInfoPerSector[i].m_timeSincePinged > 5.0)
			{
				Sleep_SectorSleep(m_pListBySector[i]);
				m_dSleepInfoPerSector[i].m_timeSincePinged = 0.0f;
				m_dSleepInfoPerSector[i].m_hasBeenSleeped = true;
			}
		}
	}
	m_objectsSortedIntoSectors = 0;
	m_timeSinceLastRender = elapsed;







	TTimerManager::PushTimer(__FILE__, __LINE__, "CommandManager");
	bool bTickCmd = !IStandard->base.pIF->lpConsole->GetActive() && (!m_pGameStatus->input_holdingAlt | m_pGameStatus->input_holdingControl);
	if (bTickCmd)
	{
		((TCommandManager*)TCommandManager::GetSingleton())->Tick(elapsed);
	}




	TTimerManager::PopTimer(__FILE__, __LINE__);
	TGTickParams params;
	params.elapsed = elapsed;
	params.fixedTick = false;
	if (ILevelProperties::GetGlobalInstance())
		ILevelProperties::GetGlobalInstance()->Tick(params);
	if (m_tickCur < 0)
	{
		CallAllTick(m_pListPrioritized_Tick, 0.0f, false, false, 0.0f);
		m_tickCur = 0;
		m_timeIntoTick = 0.0f;
	}
	CallAllTick(m_pListPrioritized_Tick, elapsed, false, false, 0.0f);
	physics::TPhysicsManager::Instance()->EndFrame(elapsed);
	if (!IStandard->base.pIF->pDynamicParams->conRenderOptions.entities)
		RenderEntities();
	TTimerManager::PopGroup(TIMERCAT_SYSTEM);
}

















































void TManager_Object::Frame_Tick(float elapsed) // FUNCTION: SHH 0x10246230
{
	if (elapsed > 0)
	{
		static int count = 0;
		count++;
		if (count > 1 && IStandard->base.pIF->pFunctionProfilers)
			IStandard->base.pIF->pFunctionProfilers->AdvanceFrame();
	}

	if (TGO::Cine_IsCutsceneFastForwarding())
	{
		float totalElapsed = 0;
		for (;;)
		{



			totalElapsed += elapsed;
			TickApply(elapsed);

			if (!TGO::Cine_IsCutsceneFastForwarding())
				break;
			elapsed *= 1.4f;
			if (elapsed > 0.08f)
				elapsed = 0.08f;
			if (totalElapsed > 250.0f)
				Abort("We're in cutscene fast-forward mode, but after 250 seconds of elapsed time it still isn't done...");
		}
	}
	else
	{
		TickApply(elapsed);
	}
}








void TManager_Object::CallAllTick(TObjectLinkedList* dListPrioritized, float elapsed, bool fixedTick, bool lastFixedTick, float interpolateElapsed) // FUNCTION: SHH 0x102463a0
{
	fixedTick = false;
	lastFixedTick = false;
	m_ticking = true;
	m_inInterpolateMode = false;
	TGTickParams tickParams;
	tickParams.elapsed = elapsed;
	tickParams.interpolateElapsed = interpolateElapsed;
	if (TGO::PlayerOnly())
	{
		TGO::GetPlayer()->Tick(tickParams);
		TGO::GetPlayer()->RenderSetup(tickParams);
		TGO::GetCamera()->Tick(tickParams);
		TGO::GetCamera()->RenderSetup(tickParams);
		return;
	}
	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "SortPrioritized 1", 0);
	SortPrioritizedObjects();
	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "ObjectTimers", 0);
	ProcessObjectTimers(elapsed);
	IStandard->base.pIF->tickCrashArea = CRASH_TICK;
	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "TickLoop", 0);
	int* pCrashId = &IStandard->base.pIF->tickCrashId;
	physics::SetAllocationMark(14);
	int i;
	for (i = 0; i < 7; i++)
	{
		IObject* pObject = dListPrioritized[i].pHead;
		while (pObject)
		{
			IStandard->base.pIF->SetCrashInfo(CRASH_TICK, pObject->GetScriptName(), pObject->id);
			unsigned __int64 clocks = TTimerManager::GetClocks();
			*pCrashId = pObject->id;
			IStandard->base.pIF->pTickCrashName = pObject->GetScriptName();
			pObject->GetScriptName();








































			TTimerManager::PushGroup(__FILE__, __LINE__, m_cachedTimerGroup[pObject->m_timerGroup]);
			TTimerManager::MakeTimerActive(m_cachedTimer[pObject->m_timerGroup]);
			IStandard->base.pIF->pRes->BeginStreamGroup(IObject::GetStreamGroupIndexForObject(pObject));
			pObject->Tick(tickParams);
			IStandard->base.pIF->pRes->EndStreamGroup();


			TTimerManager::PushTimer(__FILE__, __LINE__, "RenderSetup");
			pObject->RenderSetup(tickParams);
			TTimerManager::PopTimer(__FILE__, __LINE__);
			TTimerManager::PopGroup(m_cachedTimerGroup[pObject->m_timerGroup]);
			pObject->GetScriptDef()->m_tickProfile.Accum((float)(TTimerManager::ConvertClocksToMs(TTimerManager::GetClocks() - clocks) * 1000.0), pObject->id);
			pObject = pObject->m_lPrioritized_Tick.pNext;
		}
	}
	physics::ClearAllocationMark();
	*pCrashId = 0;
	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "SortPrioritized 2", 0);
	SortPrioritizedObjects();
	m_ticking = false;
	IStandard->base.pIF->SetCrashInfo(CRASH_USER, "ClearDeletable", 0);
	ClearDeletableInstances();
	IStandard->base.pIF->SetCrashInfo(CRASH_UNDEFINED, "", 0);
	AddQueuedInstances();
	m_inInterpolateMode = true;
	if (!fixedTick)
	{



















		TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_HAVOK); physics::TPhysicsManager::Instance()->StepSimulation(elapsed); TTimerManager::PopGroup(TIMERCAT_HAVOK); } }
void TManager_Object::ProcessObjectTimers(float elapsed) // FUNCTION: SHH 0x102469c0
{
	TCallbackTimer* pPrev = 0;
	TCallbackTimer* pTimer = m_pAllCallbackTimer;

	m_dFunctionTemp.Clear();
	while (pTimer)
	{
		pTimer->remainingDelay -= elapsed;
		if (pTimer->remainingDelay <= 0.0f)
		{









			if (pTimer->handle == -1)
				m_dFunctionTemp.Add(pTimer->pObject);

			TEventParams_Timer params;
			params.handle = pTimer->handle;

			params.requestedDelay = (int)(pTimer->spacing * 1000.0f);
			params.actualDelay = (int)((pTimer->spacing - pTimer->remainingDelay) * 1000.0f);
			if (!pTimer->pObject->Event_Timer(params) || !pTimer->recur)
			{
				if (pPrev)
					pPrev->pNext = pTimer->pNext;
				else
					m_pAllCallbackTimer = pTimer->pNext;
				TCallbackTimer* pDelete = pTimer;
				pTimer = pTimer->pNext;
				delete pDelete;
				continue;
			}

			pTimer->remainingDelay = pTimer->spacing;
		}
		pPrev = pTimer;
		pTimer = pTimer->pNext;
	}

	for (int i = 0; i < m_dFunctionTemp.Length(); i++)
		TGO::Object_Destroy(m_dFunctionTemp[i], 0, TGDamage(), false);
}

void TManager_Object::Physics_Init() // FUNCTION: SHH 0x10246bc0
{
	TArray<IObject *>& dObjects = QueryGroup(MANAGERFLAG_UNK40);
	for (int i = 0; i < dObjects.Length(); i++)
		Physics_InitObject(dObjects[i]);
}





void TManager_Object::Physics_Term() // FUNCTION: SHH 0x10246c20
{
	TArray<IObject *>& dObjects = QueryGroup(MANAGERFLAG_UNK40);
	for (int i = 0; i < dObjects.Length(); i++)
		Physics_TermObject(dObjects[i]);
}




IObject* TManager_Object::ObjectById(int id, bool bIncludeDisabled) // FUNCTION: SHH 0x10246c80
{
	if (id == 0 || id == -1)
		return 0;
	if (m_shuttingDown)
		return 0;




	IObject* pObject = hashedInstances.Find(id);
	if (pObject)
	{
		if (!bIncludeDisabled && pObject->Disabled())
			return 0;
		return pObject;
	}

	for (int i = 0; i < m_dAddingObject.Length(); i++)
		if (m_dAddingObject[i]->id == id)
			return m_dAddingObject[i];

	for (int i = 0; i < m_dInitting.Length(); i++)
		if (m_dInitting[i].id == id)
			return m_dInitting[i].pObject;

	for (int i = 0; i < m_dAddable.Length(); i++)
		if (m_dAddable[i]->id == id)
			return m_dAddable[i];

	return 0;
}
bool TManager_Object::IsObjectInDeleteList(IObject* pObject) // FUNCTION: SHH 0x10246e20
{
	return m_dDeletable.Contains(pObject);
}
bool TManager_Object::IsObjectPersistent(IObject* pObject) // FUNCTION: SHH 0x10246e40
{
	return pObject && pObject->id >= 0x70000000;
}




void TManager_Object::Physics_GlobalReEnable(bool valid) // FUNCTION: SHH 0x10246e80
{
	if (valid)
		m_validPhysics = false;
	Physics_GlobalEnable(valid);
}



void TManager_Object::Physics_GlobalEnable(bool valid) // FUNCTION: SHH 0x10246eb0
{
	if (valid == m_validPhysics)
		return;
	m_validPhysics = valid;
	if (m_validPhysics)
		Physics_Init();
	else
		Physics_Term();
}











#include "../GHavokPhysics/HavokCollisionSystem.h"
#include "../GHavokPhysics/HavokRigidBodyApi.h"

void TManager_Object::Physics_InitObject(IObject* pObject) // FUNCTION: SHH 0x10246f00
{
	if (!m_validPhysics)
		return;
	if (!(pObject->managerFlags & MANAGERFLAG_UNK40))
		return;
	if (pObject->Disabled())
		return;

	enum { ObjectPhysicsAllocation = 14 };
	physics::SetAllocationMark(ObjectPhysicsAllocation);
	if (pObject->m_physicsRep)
		pObject->m_physicsRep->Init();
	physics::ClearAllocationMark();
}




void TManager_Object::Physics_TermObject(IObject* pObject) // FUNCTION: SHH 0x10246f70
{
	delete pObject->GetPhysics();
	pObject->m_physicsRep = 0;
}

















void TManager_Object::UpdateInstanceManagerFlags(IObject* instance, bool bForceUpdate) // FUNCTION: SHH 0x10246fe0
{
	unsigned int newFlags = instance->managerFlags;
	if (!dObject.Contains(instance))
		return;

	ASSERT(instance);
	if (bForceUpdate)
		instance->managerFlags_Registered = 0;
	if ((newFlags ^ instance->managerFlags_Registered) & 8)
	{
		if (m_ticking)
		{
			m_dManagerFlagUpdateObject.Add(instance);
			return;
		}





		ASSERTMSG(!m_ticking, "You can't change tick instance manager flags in your 'tick' function!");
		if (instance->m_lPrioritized_Tick.inList)
			L_ListRemove(instance, &instance->m_lPrioritized_Tick, m_pListPrioritized_Tick[instance->managerSortOrder]);
		AddToDirtySectorList(instance);
	}
	unsigned int oldFlags = instance->managerFlags_Registered;
	instance->managerFlags_Registered = newFlags;
	unsigned int diff = newFlags ^ oldFlags;
	int i;
	for (i = 0; i < 32 && diff; i++)
	{
		unsigned int bit = 1 << i;
		if (diff & bit)
		{
			if (oldFlags & bit)
			{
				if (bit == 0x40)
					Physics_TermObject(instance);
				T_TriSortList<IObject>& list = dGroupByManagerFlag[i];
				list.RemoveItem(instance);
			}
			else
			{
				if (bit == 0x40)
					Physics_InitObject(instance);
				T_TriSortList<IObject>& list = dGroupByManagerFlag[i];
				list.Add(instance);
			}
			diff &= ~(1 << i);
		}
	}
}










TDebugRender* TManager_Object::GetCachedTexture(const TString& name) // FUNCTION: SHH 0x10247250
{
	for (TDebugRender* pDebug = m_pDebugRender; pDebug; pDebug = pDebug->pNext)
	{
		if (pDebug->name == name)
			return pDebug;
	}

	TDebugRender* pNew = new TDebugRender(name);
	if (!pNew->valid)
	{
		delete pNew;
		return m_pDefaultDebugRender;
	}
	else
	{
		pNew->pNext = m_pDebugRender;
		m_pDebugRender = pNew;
		return pNew;
	}
}














// FUNCTION: SHH 0x1024a1d0 ?Free@?$THashAllocator@PAUTClassType@@@@QAEPAU?$THashNode@PAUTClassType@@@@PAU2@@Z
// FUNCTION: SHH 0x10249bf0 ?Insert@?$THashString@PAUTClassType@@$0EH@@@QAEXPBDPAUTClassType@@@Z
// FUNCTION: SHH 0x1024a250 ?Idx@?$TArray@PAUIObject@@@@QBEHABQAUIObject@@@Z
// FUNCTION: SHH 0x1024a2b0 ?Pop@?$TArray@PAUIObject@@@@QAEPAUIObject@@XZ
// FUNCTION: SHH 0x1024aaa0 ??1?$THash@PAUIObject@@@@QAE@XZ
// FUNCTION: SHH 0x1024aaf0 ?SetDivisor@?$THash@PAUIObject@@@@QAEXI@Z
// FUNCTION: SHH 0x1024ae70 ?Remove@?$THash@PAUIObject@@@@QAE_NI@Z
// FUNCTION: SHH 0x1024af30 ?Clear@?$THash@PAUIObject@@@@QAEXXZ
// FUNCTION: SHH 0x1024b450 ??$ClearAndDelete@U?$TArray@PAUIObject@@@@@@YAXAAU?$TArray@PAUIObject@@@@@Z
// FUNCTION: SHH 0x1024b510 ??1?$TArray@PAUTClassType@@@@UAE@XZ
// FUNCTION: SHH 0x1024b600 ?OnHeapSwitch@?$TArray@PAUTClassType@@@@UAEXXZ
// FUNCTION: SHH 0x1024b640 ?OnHeapReset@?$TArray@PAUTClassType@@@@UAEXXZ
// FUNCTION: SHH 0x1024b700 ?Add@?$TArray@PAUTClassType@@@@QAEHABQAUTClassType@@@Z
// FUNCTION: SHH 0x1024b860 ?Sort@?$TArray@PAUTClassType@@@@QAEXP6AHPBQAUTClassType@@0@Z@Z
// FUNCTION: SHH 0x1024b9b0 ??1?$TArray@UTWatchText@@@@UAE@XZ
// FUNCTION: SHH 0x1024bab0 ?Clear@?$TArray@UTWatchText@@@@QAEXXZ
// FUNCTION: SHH 0x1024bb40 ?OnHeapSwitch@?$TArray@UTWatchText@@@@UAEXXZ
// FUNCTION: SHH 0x1024bb80 ?OnHeapReset@?$TArray@UTWatchText@@@@UAEXXZ
// FUNCTION: SHH 0x1024bc50 ??$rtti_cast@UIEntity@@@@YAPAUIEntity@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1024bcc0 ??$rtti_cast@UTInstRenderDataSprite@@@@YAPAUTInstRenderDataSprite@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1024bd70 ??_G?$TArray@PAUTClassType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1024bdb0 ??_G?$TArray@UTWatchText@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1024bdf0 ??0iterator@?$THash@PAUIObject@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x1024be40 ??Eiterator@?$THash@PAUIObject@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x1024beb0 ??Eiterator@?$THash@PAUIObject@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1024bf80 ?InsertAtIndex@?$TArray@PAUIObject@@@@QAEXHABQAUIObject@@@Z
// FUNCTION: SHH 0x1024c330 ?FreeNode@?$THash@PAUIObject@@@@IAEXPAUTHashNode@1@@Z
// FUNCTION: SHH 0x1024c730 ?Clear@?$TArray@PAUTClassType@@@@QAEXXZ
// FUNCTION: SHH 0x1024c7b0 ?At@?$TArray@PAUTClassType@@@@QAEAAPAUTClassType@@H@Z
// FUNCTION: SHH 0x1024c8a0 ?Sort@?$TArray@PAUTClassType@@@@QAEXHHP6AHPBQAUTClassType@@0@Z@Z
// FUNCTION: SHH 0x1024c9b0 ?Expand@?$TArray@PAUTClassType@@@@AAEXH@Z
// FUNCTION: SHH 0x1024ca50 ?MoveToNewBuffer@?$TArray@PAUTClassType@@@@AAEXXZ
// FUNCTION: SHH 0x1024cb00 ?At@?$TArray@PAUTSectorStatus@@@@QAEAAPAUTSectorStatus@@H@Z
// FUNCTION: SHH 0x1024cbf0 ?At@?$TArray@UTWatchText@@@@QAEAAUTWatchText@@H@Z
// FUNCTION: SHH 0x1024cce0 ??$Destroy@PAUTWatchText@@@opt@@YAXPAUTWatchText@@0@Z
// FUNCTION: SHH 0x1024d510 ?SetAllocLength@?$TArray@PAUTClassType@@@@QAEXH@Z
// FUNCTION: SHH 0x1024d6c0 ?Allocate@?$TArray@PAUTClassType@@@@CAPAPAUTClassType@@H@Z
// FUNCTION: SHH 0x1024d800 ?Erase@?$TArray@PAUTClassType@@@@QAEXPAPAUTClassType@@0@Z
template THashNode<TClassType*>* THashAllocator<TClassType*>::Free(THashNode<TClassType*>*);
template int TArray<IObject*>::Idx(IObject* const&)const ;
template IObject* TArray<IObject*>::Pop();
template THash<IObject*>::~THash();
template void THash<IObject*>::SetDivisor(unsigned int);
template bool THash<IObject*>::Remove(unsigned int);
template void THash<IObject*>::Clear();
template void ClearAndDelete<TArray<IObject*> >(TArray<IObject*>&);
template TArray<TClassType*>::~TArray();
template void TArray<TClassType*>::OnHeapSwitch();
template void TArray<TClassType*>::OnHeapReset();
template int TArray<TClassType*>::Add(TClassType* const&);
template void TArray<TClassType*>::Sort(int (__cdecl*)(TClassType* const*, TClassType* const*));
template TArray<TWatchText>::~TArray();
template void TArray<TWatchText>::Clear();
template void TArray<TWatchText>::OnHeapSwitch();
template void TArray<TWatchText>::OnHeapReset();
template IEntity* rtti_cast<IEntity>(TRTTI*);
template TInstRenderDataSprite* rtti_cast<TInstRenderDataSprite>(TRTTI*);
template THash<IObject*>::iterator::iterator(THash<IObject*> const*);
template THash<IObject*>::iterator THash<IObject*>::iterator::operator++(int);
template THash<IObject*>::iterator& THash<IObject*>::iterator::operator++();
template void TArray<IObject*>::InsertAtIndex(int, IObject* const&);
template void THash<IObject*>::FreeNode(THash<IObject*>::THashNode*);
template void TArray<TClassType*>::Clear();
template TClassType*& TArray<TClassType*>::At(int);
template void TArray<TClassType*>::Sort(int, int, int (__cdecl*)(TClassType* const*, TClassType* const*));
template void TArray<TClassType*>::Expand(int);
template void TArray<TClassType*>::MoveToNewBuffer();
template TSectorStatus*& TArray<TSectorStatus*>::At(int);
template TWatchText& TArray<TWatchText>::At(int);
template void opt::Destroy<TWatchText*>(TWatchText*, TWatchText*);
template void TArray<TClassType*>::SetAllocLength(int);
template TClassType** TArray<TClassType*>::Allocate(int);
template void TArray<TClassType*>::Erase(TClassType**, TClassType**);
// FUNCTION: SHH 0x1024a310 ?Clear@?$TArray@UTType@TSleepStats@@@@QAEXXZ
template void TArray<TSleepStats::TType>::Clear();
// FUNCTION: SHH 0x1024a3a0 ?Add@?$TArray@UTType@TSleepStats@@@@QAEHABUTType@TSleepStats@@@Z
template int TArray<TSleepStats::TType>::Add(TSleepStats::TType const&);
// FUNCTION: SHH 0x1024c080 ?Expand@?$TArray@UTType@TSleepStats@@@@AAEXH@Z
template void TArray<TSleepStats::TType>::Expand(int);
// FUNCTION: SHH 0x1024c120 ?MoveToNewBuffer@?$TArray@UTType@TSleepStats@@@@AAEXXZ
template void TArray<TSleepStats::TType>::MoveToNewBuffer();
// FUNCTION: SHH 0x1024d000 ?SetAllocLength@?$TArray@UTType@TSleepStats@@@@QAEXH@Z
template void TArray<TSleepStats::TType>::SetAllocLength(int);
// FUNCTION: SHH 0x1024d170 ?Allocate@?$TArray@UTType@TSleepStats@@@@CAPAUTType@TSleepStats@@H@Z
template TSleepStats::TType* TArray<TSleepStats::TType>::Allocate(int);
// FUNCTION: SHH 0x1024d710 ?Erase@?$TArray@UTType@TSleepStats@@@@QAEXPAUTType@TSleepStats@@0@Z
template void TArray<TSleepStats::TType>::Erase(TSleepStats::TType*, TSleepStats::TType*);
// FUNCTION: SHH 0x10249a70 ??1?$THashString@PAUTClassType@@$0EH@@@UAE@XZ
template THashString<TClassType*, 71>::~THashString();
// FUNCTION: SHH 0x10249b30 ?Find@?$THashString@PAUTClassType@@$0EH@@@QBEPAUTClassType@@PBD@Z
template TClassType* THashString<TClassType*, 71>::Find(char const*)const ;
// FUNCTION: SHH 0x10249e90 ?HashKey@?$THashString@PAUTClassType@@$0EH@@@QBEIPBD@Z
template unsigned int THashString<TClassType*, 71>::HashKey(char const*)const ;
// FUNCTION: SHH 0x10249f60 ?Clear@?$THashString@PAUTClassType@@$0EH@@@QAEXXZ
template void THashString<TClassType*, 71>::Clear();
// FUNCTION: SHH 0x1024a0b0 ??1?$THashAllocator@PAUTClassType@@@@QAE@XZ
template THashAllocator<TClassType*>::~THashAllocator();
// FUNCTION: SHH 0x1024acd0 ?Insert@?$THash@PAUIObject@@@@QAE_NIPAUIObject@@@Z
template bool THash<IObject*>::Insert(unsigned int, IObject*);
// FUNCTION: SHH 0x1024afd0 ??0?$TArray@UTObjectInitting@TManager_Object@@@@QAE@XZ
template TArray<TManager_Object::TObjectInitting>::TArray();
// FUNCTION: SHH 0x1024b050 ??1?$TArray@UTObjectInitting@TManager_Object@@@@UAE@XZ
template TArray<TManager_Object::TObjectInitting>::~TArray();
// FUNCTION: SHH 0x1024b160 ?OnHeapSwitch@?$TArray@UTObjectInitting@TManager_Object@@@@UAEXXZ
template void TArray<TManager_Object::TObjectInitting>::OnHeapSwitch();
// FUNCTION: SHH 0x1024b1a0 ?OnHeapReset@?$TArray@UTObjectInitting@TManager_Object@@@@UAEXXZ
template void TArray<TManager_Object::TObjectInitting>::OnHeapReset();
// FUNCTION: SHH 0x1024b280 ?Add@?$TArray@UTObjectInitting@TManager_Object@@@@QAEHABUTObjectInitting@TManager_Object@@@Z
template int TArray<TManager_Object::TObjectInitting>::Add(TManager_Object::TObjectInitting const&);
// FUNCTION: SHH 0x1024b3e0 ?Remove@?$TArray@UTObjectInitting@TManager_Object@@@@QAE_NH@Z
template bool TArray<TManager_Object::TObjectInitting>::Remove(int);
// FUNCTION: SHH 0x1024b890 ??$ClearAndDelete@U?$TArray@PAUTClassType@@@@@@YAXAAU?$TArray@PAUTClassType@@@@@Z
template void ClearAndDelete<TArray<TClassType*> >(TArray<TClassType*>&);
// FUNCTION: SHH 0x1024c3c0 ?At@?$TArray@UTObjectInitting@TManager_Object@@@@QAEAAUTObjectInitting@TManager_Object@@H@Z
template TManager_Object::TObjectInitting& TArray<TManager_Object::TObjectInitting>::At(int);
// FUNCTION: SHH 0x1024c4b0 ?Erase@?$TArray@UTObjectInitting@TManager_Object@@@@QAEXPAUTObjectInitting@TManager_Object@@0@Z
template void TArray<TManager_Object::TObjectInitting>::Erase(TManager_Object::TObjectInitting*, TManager_Object::TObjectInitting*);
// FUNCTION: SHH 0x1024c5b0 ?Expand@?$TArray@UTObjectInitting@TManager_Object@@@@AAEXH@Z
template void TArray<TManager_Object::TObjectInitting>::Expand(int);
// FUNCTION: SHH 0x1024c650 ?MoveToNewBuffer@?$TArray@UTObjectInitting@TManager_Object@@@@AAEXXZ
template void TArray<TManager_Object::TObjectInitting>::MoveToNewBuffer();
// FUNCTION: SHH 0x1024d290 ?SetAllocLength@?$TArray@UTObjectInitting@TManager_Object@@@@QAEXH@Z
template void TArray<TManager_Object::TObjectInitting>::SetAllocLength(int);
// FUNCTION: SHH 0x1024d4c0 ?Allocate@?$TArray@UTObjectInitting@TManager_Object@@@@CAPAUTObjectInitting@TManager_Object@@H@Z
template TManager_Object::TObjectInitting* TArray<TManager_Object::TObjectInitting>::Allocate(int);
// FUNCTION: SHH 0x10249e50 ??_E?$THashString@PAUTClassType@@$0EH@@@UAEPAXI@Z
// FUNCTION: SHH 0x1024bd30 ??_E?$TArray@UTObjectInitting@TManager_Object@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1024d1c0 ??$UninitializedCopy@PAUTType@TSleepStats@@PAU12@@opt@@YAXPAUTType@TSleepStats@@00@Z
// FUNCTION: SHH 0x1024d8e0 ??$MoveOpt@PAUTType@TSleepStats@@PAU12@@detail@opt@@YAXPAUTType@TSleepStats@@00U?$IsPODTag@$0A@@01@@Z
template void T_TriSortList<IObject>::OnHeapSwitch();
template void T_TriSortList<IObject>::OnHeapReset();
template void T_TriSortList<IObject>::Add(IObject*);
template bool T_TriSortList<IObject>::Contains(IObject*);
template void T_TriSortList<IObject>::RemoveAll(TArray<IObject*>*);
// FUNCTION: SHH 0x1024a110 ?Allocate@?$THashAllocator@PAUTClassType@@@@QAEPAU?$THashNode@PAUTClassType@@@@XZ
template THashNode<TClassType*>* THashAllocator<TClassType*>::Allocate();
// FUNCTION: SHH 0x1024ad60 ?Contains@?$THash@PAUIObject@@@@QAE_NI@Z
template bool THash<IObject*>::Contains(unsigned int);
// FUNCTION: SHH 0x1024ade0 ?Find@?$THash@PAUIObject@@@@QAEPAUIObject@@I@Z
template IObject* THash<IObject*>::Find(unsigned int);
// FUNCTION: SHH 0x1024c1a0 ?FindItem@?$THash@PAUIObject@@@@QBE?AUiterator@1@I@Z
template THash<IObject*>::iterator THash<IObject*>::FindItem(unsigned int) const;
// FUNCTION: SHH 0x1024c2b0 ?AllocNode@?$THash@PAUIObject@@@@IAEPAUTHashNode@1@XZ
template THash<IObject*>::THashNode* THash<IObject*>::AllocNode();
// FUNCTION: SHH 0x1024cd40 ?Insert@?$TArray@PAUIObject@@@@QAEPAPAUIObject@@PAPAU2@ABQAU2@@Z
template IObject** TArray<IObject*>::Insert(IObject**, IObject* const&);
// FUNCTION: SHH 0x10249810 ??_GTManager_Object@@UAEPAXI@Z
// FUNCTION: SHH 0x10249850 ??_E?$TArray@PAUIObject@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10249960 ??0?$T_TriSortList@UIObject@@@@QAE@XZ
// FUNCTION: SHH 0x102499f0 ??1?$T_TriSortList@UIObject@@@@UAE@XZ
// FUNCTION: SHH 0x10249db0 ??_E?$T_TriSortList@UIObject@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1024c260 ?Purge@?$THash@PAUIObject@@@@QAEXXZ
template void THash<IObject*>::Purge();
