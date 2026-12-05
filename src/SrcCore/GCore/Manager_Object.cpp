#include "StdDynArray.hpp"
#include "StdContainerManager.h"
#include "StdHashString.h"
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

#include "gameexec.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "StdFuncProfiler.h"







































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






















































































































































































bool TManager_Object::ReAdd_Persistent(IObject* pObject) // FUNCTION: SHH 0x10241dd0
{


	pObject->id = -1;




	pObject->m_lPrioritized_Tick.Reset();
	pObject->m_lInSector.Reset();
	if (!Add_Persistent(pObject, false, true))
		return false;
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



























































































































































































void TManager_Object::Sleep_SectorSleep(TSectorList& sectorList) // FUNCTION: SHH 0x102428b0
{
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
















































































































void TManager_Object::AddQueuedInstances() // FUNCTION: SHH 0x10244060 // Awaiting comparison of the array access and queue call.
{
	for (int i = 0; i < m_dAddable.Length(); ++i)
	{
		QueueAddObject(m_dAddable[i], true);
	}
	m_dAddable.Clear();
}

















































































































TArray<IObject *>& TManager_Object::QueryGroup(unsigned int managerFlag) // FUNCTION: SHH 0x102448a0
{
	ASSERT(managerFlag);
	return dGroupByManagerFlag[L_GetLowestBitIndex(managerFlag, 0)].dObject;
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






























































































float TManager_Object::QueryTimeToTickSynch() const // FUNCTION: SHH 0x10245f10
{
	float timeToSync = static_cast<double>(TTickTime::m_tickTime) - static_cast<double>(m_timeIntoTick);
	return timeToSync;
}
















































































































void TManager_Object::Frame_Tick(float elapsed) // STUB: SHH 0x10246230 // one temp too many: retail reads the TErrorString buffer into a single char* temp, the GetBuffer call on a temporary adds a this temp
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
				IStandard->base.pAbort(TErrorString("We're in cutscene fast-forward mode, but after 250 seconds of elapsed time it still isn't done...").GetBuffer());
		}
	}
	else
	{
		TickApply(elapsed);
	}
}



































































































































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
// STUB: SHH 0x1024a110 ?Allocate@?$THashAllocator@PAUTClassType@@@@QAEPAU?$THashNode@PAUTClassType@@@@XZ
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
