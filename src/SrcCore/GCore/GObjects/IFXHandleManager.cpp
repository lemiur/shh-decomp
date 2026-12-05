#include <IFXHandleManager.h>
#include "GO.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "StdMem_Track.h"
#include "StdTimer.h"
// GLOBAL: SHH 0x11aa0470
TFXIDStringTable* IFXHandleManager::m_pIDTable;
#include "IFXGroup.h"
#include "../gameexec.h"
#include "../Manager_Object.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXInstanceManager.h"










static void AssertFXGroup(const char* groupName, const char* ownerTypeName, int groupId, int state) // FUNCTION: SHH 0x1072b640 static AssertFXGroup
{
	bool ret1 = rtti_cast<IFXGroup>(TGO::GetObject(groupId, false)) != 0;
	bool ret2 = state == FX_STATE_ACTIVE;
	if (!ret1 || !ret2)
		Warning(WARNING_Programming, TString("FXHandle that has been released is being used ('%s', '%s')!. (%d, %d)", groupName, ownerTypeName, ret1 != false, ret2 != false));
}











































inline void TObjectVerificationNode::Validate() // FUNCTION: SHH 0x1072d690
{
	m_validated = false;
	IObject* pObj = TGO::GetObject(m_objectID, false);
	if (pObj)
		m_validated = !pObj->WaitingForDeletion();
}

inline void TObjectVerificationList::OnMapUnload() // FUNCTION: SHH 0x1072da00
{
	TObjectVerificationNode* pNode = m_pList;
	TObjectVerificationNode* pPrev = 0;

	while (pNode)
	{
		TObjectVerificationNode* pNext = pNode->m_pNext;
		if (!Mem_DataIsInGlobalHeap(pNode))
		{
			if (pPrev)
			{
				pPrev->m_pNext = pNext;
				if (pNext)
					pNext->m_pPrev = pPrev;
			}
			else
			{
				m_pList = pNext;
				if (pNext)
					pNext->m_pPrev = 0;
			}

			delete pNode;
		}
		else
		{
			pPrev = pNode;
		}
		pNode = pNext;
	}
}




















inline TObjectVerificationList::~TObjectVerificationList()
{
	TObjectVerificationNode* pNode = m_pList;
	while (pNode)
	{
		TObjectVerificationNode* pNext = pNode->m_pNext;
		delete pNode;
		pNode = pNext;
	}
	m_pList = 0;
}

inline void TObjectVerificationList::LinkHandle(TFXHandle* pHandle) // FUNCTION: SHH 0x1072d820
{
	if (pHandle->m_ownerID)
	{
		TObjectVerificationNode* pNode = Find(pHandle->m_ownerID);
		if (pNode)
		{
			pHandle->m_pVerificationNode = pNode;
			++pNode->m_refCount;
		}
		else
		{
			TObjectVerificationNode* pNewNode = new TObjectVerificationNode(pHandle->m_ownerID);
			pHandle->m_pVerificationNode = pNewNode;
			Add(pNewNode);
		}
	}
}

inline void TObjectVerificationList::Remove(TObjectVerificationNode* pNode) // FUNCTION: SHH 0x1072d980
{
	if (pNode->m_pPrev)
		pNode->m_pPrev->m_pNext = pNode->m_pNext;
	if (pNode->m_pNext)
		pNode->m_pNext->m_pPrev = pNode->m_pPrev;

	if (m_pList == pNode)
		m_pList = pNode->m_pNext;
	delete pNode;
}








static int L_CmpStr(const TIDString* p1, const TIDString* p2) // FUNCTION: SHH 0x1072af30 static L_CmpStr
{
	return StrICmp(p1->ToCharPtr(), p2->ToCharPtr());
}




TFXIDStringTable::TFXIDStringTable() // FUNCTION: SHH 0x1072ade0
	: m_stringTableID(1)
{
	if (!IStandard->base.pIF->pStringTable)
		TStringTable::Init();

	m_stringTableID = IStandard->base.pIF->pStringTable->LoadNameTable("fx_strings", m_stringTableID);

	if (m_stringTableID < 0)
	{
		Abort("Could not load FX string table, check your GameInfo\\strings directory for the fx_strings file.");
	}
	else
	{
		IStandard->base.pIF->pStringTable->GetNameIDList(m_fxIDList, m_stringTableID);
		TIDString none;
		m_fxIDList.Add(none);
		m_fxIDList.Sort(L_CmpStr);
	}
}




const char* TFXIDStringTable::GetGroupFilePath(const TIDString& fxID) const // FUNCTION: SHH 0x1072af50
{
	return IStandard->base.pIF->pStringTable->GetName(fxID, m_stringTableID);
}



void TFXIDStringTable::Reset() // FUNCTION: SHH 0x1072af90
{
	m_fxIDList.Reset();
}






TFXHandle::TFXHandle() // FUNCTION: SHH 0x1072afb0
	: m_ownerTypeName(0)
{
	m_active = false;
	m_ghosted = false;
	m_persistent = false;
	m_ownerID = 0;
	m_pFXGroup = 0;
	m_pVerificationNode = 0;
	m_state = 0;
}


TFXHandle::~TFXHandle() // FUNCTION: SHH 0x1072b010
{
	Release();
}
bool TFXHandle::Init(const TIDString& fxID, const char* groupFile, IObject* pOwner, bool persistent) // FUNCTION: SHH 0x1072b060
{
	m_active = false;
	m_ghosted = false;
	m_persistent = false;
	m_ownerID = 0;
	m_pFXGroup = 0;
	m_pVerificationNode = 0;

	if (pOwner)
		gGame->m_pManagerObject->Push_Initializing(pOwner);
	m_pFXGroup = IFXGroup::Alloc(groupFile, fxID);
	if (pOwner)
		gGame->m_pManagerObject->Pop_Initializing();

	if (!m_pFXGroup)
		return false;

	m_lastFXGroupName = m_pFXGroup->GetGroupName();
	m_active = true;
	m_persistent = persistent;
	m_fxGroupID = m_pFXGroup->GetID();
	if (pOwner)
	{
		m_ownerID = pOwner->GetID();
		m_pFXGroup->SetOwnerNameDebug(pOwner->GetScriptName());
		m_ownerTypeName = pOwner->GetScriptName();
	}
	else
	{
		m_ownerID = 0;
		m_ownerTypeName = 0;
	}

	TFXEvent createEvent(PEM_CREATION);
	ProcEvent(createEvent);
	return true;
}

bool TFXHandle::Init(IFXGroup* pGroup, IObject* pOwner, bool persistent) // FUNCTION: SHH 0x1072b260
{
	ASSERTMSG(pGroup, TString("Attempted to spawn an FX handle with a NULL FX group."));
	m_active = false;
	m_ghosted = false;
	m_persistent = false;
	m_ownerID = 0;
	m_pFXGroup = 0;
	m_pVerificationNode = 0;

	m_pFXGroup = pGroup;
	m_active = true;
	m_persistent = persistent;
	m_fxGroupID = m_pFXGroup->GetID();
	m_lastFXGroupName = m_pFXGroup->GetGroupName();
	if (pOwner)
	{
		m_ownerID = pOwner->GetID();
		m_pFXGroup->SetOwnerNameDebug(pOwner->GetScriptName());
		m_ownerTypeName = pOwner->GetScriptName();
	}
	else
	{
		m_ownerID = 0;
		m_ownerTypeName = 0;
	}

	TFXEvent createEvent(PEM_CREATION);
	ProcEvent(createEvent);
	return true;
}



// TFXHandle::Tick
void TFXHandle::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1072b4c0
{
	if (!m_persistent)
	{
		if (!IsEffectActive())
			m_active = false;
	}
	else if (m_pVerificationNode && !m_pVerificationNode->Validated())
	{
		m_active = false;
	}
}




// TFXHandle::ForceTick
void TFXHandle::ForceTick() // FUNCTION: SHH 0x1072b520
{
	TGTickParams params;
	params.elapsed = 1.0f / 60.0f;
	m_pFXGroup->Tick(params);
}

// TFXHandle::Release
void TFXHandle::Release() // FUNCTION: SHH 0x1072b580
{
	if (m_pFXGroup && !TGO::GameShuttingDown() && !TGO::IsMapUnloading())
		TGO::Object_Delete(m_pFXGroup);
	m_active = false;
	m_ghosted = false;
	m_persistent = false;
	m_ownerID = 0;
	m_pFXGroup = 0;
	m_pVerificationNode = 0;
	m_id = 0;
}

void TFXHandle::Validate() // FUNCTION: SHH 0x1072b600
{
	AssertFXGroup(*m_lastFXGroupName, m_ownerTypeName, m_fxGroupID, m_state);
}







void TFXHandle::SetGhosted(bool ghosted) // FUNCTION: SHH 0x1072b760
{
	AssertFXGroup(*m_lastFXGroupName, m_ownerTypeName, m_fxGroupID, m_state);
	if (ghosted != m_ghosted)
	{
		m_ghosted = ghosted;
		if (m_ghosted)
			m_pFXGroup->Ghost();
		else
			m_pFXGroup->UnGhost();
	}
}


void TFXHandle::ProcEvent(const TFXEvent& event) // FUNCTION: SHH 0x1072b7f0
{
	AssertFXGroup(*m_lastFXGroupName, m_ownerTypeName, m_fxGroupID, m_state);
	if (m_pFXGroup)
		m_pFXGroup->SendEvent(event);
}
void TFXHandle::SetPosition(const TVector& pos) { if (m_pFXGroup) m_pFXGroup->SetAbsPosition(pos); } // FUNCTION: SHH 0x1072b850

void TFXHandle::SetPosition(const TMatrix4& pos) { if (m_pFXGroup) m_pFXGroup->SetAbsPosition(pos); } // FUNCTION: SHH 0x1072b880

void TFXHandle::UpdatePosition(const TVector& pos) { if (m_pFXGroup) m_pFXGroup->UpdatePosition(pos); } // FUNCTION: SHH 0x1072b8b0

void TFXHandle::UpdatePosition(const TMatrix4& pos) { if (m_pFXGroup) m_pFXGroup->UpdatePosition(pos); } // FUNCTION: SHH 0x1072b8e0

void TFXHandle::SetProgrammableModulator(int programIdx, float val) { if (m_pFXGroup) m_pFXGroup->SetProgrammableModulator(programIdx, val); } // FUNCTION: SHH 0x1072b910


bool TFXHandle::IsEffectActive() const // FUNCTION: SHH 0x1072b940
{
	AssertFXGroup(*m_lastFXGroupName, m_ownerTypeName, m_fxGroupID, m_state);
	if (!m_pFXGroup)
		return false;
	return m_pFXGroup->IsActive();
}









INSTANCE_IMPLEMENT(IFXHandleManager, IEntity) // FUNCTION: SHH 0x1072b990 // FUNCTION: SHH 0x1072b9a0 // FUNCTION: SHH 0x1072b9b0 // FUNCTION: SHH 0x1072b9c0 // FUNCTION: SHH 0x1072b9d0


IFXHandleManager::IFXHandleManager() // FUNCTION: SHH 0x1072ba10
	: m_activeFXTable(101), m_pVerificationList(0)
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	Sleep_Allow(false);
	m_timerGroup = TIMERCAT_SYSTEM;
}





IFXHandleManager::~IFXHandleManager() // FUNCTION: SHH 0x1072bb00
{
	delete m_pIDTable;
}

bool IFXHandleManager::Init() // FUNCTION: SHH 0x1072bc10
{
	if (!IEntity::Init())
		return false;

	if (m_activeFX.Length() > 0)
		m_activeFX.Clear();

	LoadStringTable();
	if (!m_pVerificationList)
		m_pVerificationList = new TObjectVerificationList;

	return true;
}

void IFXHandleManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1072bcb0
{
	m_pVerificationList->Validate();

	for (int i = m_activeFX.Length() - 1; i >= 0; --i)
	{
		TFXHandle* pHandle = m_activeFX[i];
		pHandle->Tick(params);
		if (!pHandle->IsActive())
		{
			FreeHandle(pHandle);
			m_activeFX.Remove(i);
		}
	}
}

















TFXHandle* IFXHandleManager::SpawnTransientEffect(const TIDString& fxID) // FUNCTION: SHH 0x1072bd70
{
	if (fxID.IsEmpty())
	{
		return 0;
	}

	return static_cast<IFXHandleManager*>(GetSingleton())->SpawnTransientEffectImpl(fxID, GetStringTable()->GetGroupFilePath(fxID));
}
TFXHandle* IFXHandleManager::SpawnTransientEffectByFile(const char* groupFile) // FUNCTION: SHH 0x1072bdd0
{
	return static_cast<IFXHandleManager*>(GetSingleton())->SpawnTransientEffectImpl(TIDString(), groupFile);
}



TFXHandle* IFXHandleManager::SpawnHandle(const TIDString& fxID, IObject* pOwner) // FUNCTION: SHH 0x1072be40
{
	if (fxID.IsEmpty())
	{
		return 0;
	}

	return static_cast<IFXHandleManager*>(GetSingleton())->SpawnHandleImpl(fxID, GetStringTable()->GetGroupFilePath(fxID), pOwner);
}
TFXHandle* IFXHandleManager::SpawnHandle(IFXGroup* pGroup, IObject* pOwner) // FUNCTION: SHH 0x1072bea0
{
	if (!pGroup)
	{
		return 0;
	}

	return static_cast<IFXHandleManager*>(GetSingleton())->SpawnHandleImpl(pGroup, pOwner);
}
TFXHandle* IFXHandleManager::SpawnHandleByFile(const char* groupFile, IObject* pOwner) // FUNCTION: SHH 0x1072bed0
{
	return static_cast<IFXHandleManager*>(GetSingleton())->SpawnHandleImpl(TIDString(), groupFile, pOwner);
}



void IFXHandleManager::ReleaseHandle(TFXHandle*& pFX, bool forceRelease) // FUNCTION: SHH 0x1072bf40
{
	static_cast<IFXHandleManager*>(GetSingleton())->ReleaseHandleImpl(pFX, forceRelease);
}



void IFXHandleManager::ReleaseOwnedHandles(int ownerId) // FUNCTION: SHH 0x1072bf60
{
	static_cast<IFXHandleManager*>(GetSingleton())->ReleaseOwnedHandlesImpl(ownerId);
}







TFXHandle* IFXHandleManager::GetHandle(unsigned int id) // FUNCTION: SHH 0x1072bf80
{
	TFXHandle* handle = static_cast<IFXHandleManager*>(GetSingleton())->m_activeFXTable.Find(id);
	if (handle)
		ASSERTMSG(handle->GetFXGroup(), TString("Handle does not have an FX group associated with it! Tell Dave. (%s)", handle->m_ownerTypeName, handle->m_id));
	return handle;
}

TFXHandle* IFXHandleManager::SpawnTransientEffectImpl(const TIDString& fxID, const char* groupName) // FUNCTION: SHH 0x1072c090
{
	if (!groupName || !StrLen(groupName))
		return 0;

	TFXHandle* pHandle = AllocateHandle();
	if (pHandle)
	{
		if (!pHandle->Init(fxID, groupName, 0, false))
		{
			Warning(WARNING_FXArt, TString("Init failed on TFXHandle id='%s' file='%s'", fxID.ToCharPtr(), groupName));
			m_fxHandlePool.Free(pHandle);
			return 0;
		}
		m_activeFX.Add(pHandle);
		pHandle->GetFXGroup()->SetSleeper(false);
		pHandle->GetFXGroup()->SetAlwaysTickOffscreen(true);
		return pHandle;
	}
	return 0;
}

TFXHandle* IFXHandleManager::SpawnHandleImpl(const TIDString& fxID, const char* groupName, IObject* pOwner) // FUNCTION: SHH 0x1072c210
{
	if (!groupName || !StrLen(groupName))
		return 0;

	TFXHandle* pHandle = AllocateHandle();
	if (pHandle)
	{
		if (!pHandle->Init(fxID, groupName, pOwner, true))
		{
			Warning(WARNING_FXArt, TString("Init failed on TFXHandle id='%s' file='%s'", fxID.ToCharPtr(), groupName));
			m_fxHandlePool.Free(pHandle);
			return 0;
		}
		m_activeFX.Add(pHandle);
		m_pVerificationList->LinkHandle(pHandle);
		return pHandle;
	}
	return 0;
}

TFXHandle* IFXHandleManager::SpawnHandleImpl(IFXGroup* pGroup, IObject* pOwner) // FUNCTION: SHH 0x1072c380
{
	TFXHandle* pHandle = AllocateHandle();
	if (pHandle)
	{
		if (!pHandle->Init(pGroup, pOwner, true))
		{
			Warning(WARNING_FXArt, TString("Init failed on pre-owned TFXHandle file='%s'", *pGroup->GetGroupName()));
			m_fxHandlePool.Free(pHandle);
			return 0;
		}
		m_activeFX.Add(pHandle);
		m_pVerificationList->LinkHandle(pHandle);
		return pHandle;
	}
	return 0;
}

void IFXHandleManager::ReleaseHandleImpl(TFXHandle*& pFX, bool forceRelease) // FUNCTION: SHH 0x1072c4d0
{
	if (!pFX)
		return;

	TFXEvent stopEvent(PEM_FINISH);
	pFX->ProcEvent(stopEvent);

	if (!forceRelease && !TGO::GameShuttingDown())
	{
		pFX->SetPersistent(false);
	}
	else
	{
		FreeHandle(pFX);
		TArray<TFXHandle*>& activeFX = m_activeFX;
		activeFX.Remove(activeFX.Idx(pFX));
	}
	pFX = 0;
}
















































































void IFXHandleManager::ReleaseOwnedHandlesImpl(int ownerId) // FUNCTION: SHH 0x1072c570
{
	if (!ownerId)
		return;

	for (int i = m_activeFX.Length() - 1; i >= 0; --i)
	{
		TFXHandle* pHandle = m_activeFX.At(i);
		if (pHandle->m_ownerID == ownerId)
		{
			FreeHandle(pHandle);
			m_activeFX.Remove(i);
		}
	}
}

TFXHandle* IFXHandleManager::AllocateHandle() // FUNCTION: SHH 0x1072c5f0
{
	TFXHandle* pHandle = m_fxHandlePool.Alloc();
	if (!pHandle)
	{
		Abort(TErrorString("Could not allocate TFXHandle, pool size reached max of %d items.", TFXHandlePool::MaxHandles));
		return 0;
	}

	static unsigned int fxHandle = 0;
	pHandle->m_id = ++fxHandle;
	m_activeFXTable.Insert(pHandle->m_id, pHandle);
	return pHandle;
}

void IFXHandleManager::FreeHandle(TFXHandle* pHandle) // FUNCTION: SHH 0x1072c710
{
	if (pHandle->m_state == FX_STATE_ACTIVE)
	{
		m_activeFXTable.Remove(pHandle->m_id);
		m_pVerificationList->UnlinkHandle(pHandle);
		pHandle->Release();
		m_fxHandlePool.Free(pHandle);
	}
}
bool IFXHandleManager::PreCacheEffect(const TIDString& fxID) // FUNCTION: SHH 0x1072c7a0
{
	if (fxID.IsEmpty())
		return false;

	const char* groupFile = GetStringTable()->GetGroupFilePath(fxID);
	if (!groupFile || !StrLen(groupFile))
	{
		if (!TGO::RunningEditor())
		{
			Warning(WARNING_FXArt, TString("Couldn't find particle template id '%s', make sure you have the latest fx_strings.str file from VSS!", fxID.ToCharPtr()));
		}
		return false;
	}

	IStandard->base.pIF->pRes->Push_DepartmentWarningCategory(WARNING_FXArt);
	bool result = IFXGroup::PreCache(groupFile, fxID);
	IStandard->base.pIF->pRes->Pop_DepartmentWarningCategory();
	return result;
}

bool IFXHandleManager::PreCacheEffectByFile(const char* groupFile) // FUNCTION: SHH 0x1072c910
{
	if (!groupFile || !StrLen(groupFile))
		return false;
	return IFXGroup::PreCache(groupFile, TIDString(groupFile));
}











void IFXHandleManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x1072ca30
{
	if (eEvent != IObject::MAPEVENT_Unload)
		return;

	for (unsigned int i = 0; i < (unsigned int)m_activeFX.Length(); ++i)
	{
		TFXHandle* pHnd = m_activeFX[i];
		Log(TString("Leaked FX: %s", *pHnd->GetFXGroup()->GetGroupName()));
	}

	m_pIDTable->Reset();
	m_fxHandlePool.Reset();
	m_activeFX.Reset();
	m_activeFXTable.Clear();

	if (m_pVerificationList)
		m_pVerificationList->OnMapUnload();

	if (!Mem_DataIsInGlobalHeap(m_pVerificationList))
	{
		delete m_pVerificationList;
		m_pVerificationList = 0;
	}

	TFXEffectsInstanceManager::Reset();
}

// TFXHandlePool::Reset
void TFXHandlePool::Reset() // FUNCTION: SHH 0x1072cc70
{
	for (unsigned int i = 0; i < MaxHandles; ++i)
	{
		if (m_pool[i].GetFXGroup())
		{
			IFXGroup* pFXGroup = m_pool[i].GetFXGroup();
			pFXGroup->KillParticles();
			pFXGroup->GetGroupInstance().Clear();
			pFXGroup->Reset();
		}
		m_pool[i].Release();
		m_pool[i].m_state = FX_STATE_FREE;
		m_freeList[i] = &m_pool[i];
	}
	m_numFree = MaxHandles;
}







const TFXIDStringTable* IFXHandleManager::GetStringTable() // FUNCTION: SHH 0x1072c9a0
{
	LoadStringTable();
	return m_pIDTable;
}



void IFXHandleManager::LoadStringTable() // FUNCTION: SHH 0x1072c9b0
{
	if (!m_pIDTable)
	{
		m_pIDTable = new TFXIDStringTable;
	}
}

#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "IFXHandleManager.h"
#include "StdHash.h"

struct TIDString;
struct TFXHandle;

// FUNCTION: SHH 0x1072dac0 ?Sort@?$TArray@UTIDString@@@@QAEXP6AHPBUTIDString@@0@Z@Z
// FUNCTION: SHH 0x1072daf0 ?Remove@?$TArray@PAUTFXHandle@@@@QAE_NH@Z
// FUNCTION: SHH 0x1072dd20 ?Sort@?$TArray@UTIDString@@@@QAEXHHP6AHPBUTIDString@@0@Z@Z
// FUNCTION: SHH 0x1072de30 ?Idx@?$TArray@PAUTFXHandle@@@@QBEHABQAUTFXHandle@@@Z

template void TArray<TIDString>::Sort(int (__cdecl*)(TIDString const*, TIDString const*));
template bool TArray<TFXHandle*>::Remove(int);
template void TArray<TIDString>::Sort(int, int, int (__cdecl*)(TIDString const*, TIDString const*));
template int TArray<TFXHandle*>::Idx(TFXHandle* const&)const ;
// FUNCTION: SHH 0x1072dbf0 ?Remove@?$THash@PAUTFXHandle@@@@QAE_NI@Z
template bool THash<TFXHandle*>::Remove(unsigned int);

// FUNCTION: SHH 0x1072d650 ??_GIFXHandleManager@@UAEPAXI@Z
// FUNCTION: SHH 0x1072db60 ?Find@?$THash@PAUTFXHandle@@@@QAEPAUTFXHandle@@I@Z
template TFXHandle* THash<TFXHandle*>::Find(unsigned int);

// FUNCTION: SHH 0x1072de90 ?CreateInstance@?$TScriptDefTemplate@UIFXHandleManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IFXHandleManager>::CreateInstance();
// FUNCTION: SHH 0x1072e010 ?GetTypeInfo@?$TScriptDefTemplate@UIFXHandleManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IFXHandleManager>::GetTypeInfo();
// FUNCTION: SHH 0x1072e040 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFXHandleManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IFXHandleManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x1072e1e0 ??_E?$TScriptDefTemplate@UIFXHandleManager@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1072dcb0 ??$rtti_cast@UIFXGroup@@@@YAPAUIFXGroup@@PAUTRTTI@@@Z
template IFXGroup* rtti_cast<IFXGroup>(TRTTI*);
