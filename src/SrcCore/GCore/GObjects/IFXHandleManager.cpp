#include "IFXHandleManager.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "StdMem_Track.h"
#include "StdTimer.h"
// GLOBAL: SHH 0x11aa0470
TFXIDStringTable* IFXHandleManager::m_pIDTable;










































































void TObjectVerificationList::OnMapUnload() // FUNCTION: SHH 0x1072da00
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



















































void TObjectVerificationList::Remove(TObjectVerificationNode* pNode) // FUNCTION: SHH 0x1072d980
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




TFXIDStringTable::TFXIDStringTable() // STUB: SHH 0x1072ade0 // The string-table initialization and sort call sequence still differs from retail.
	: m_stringTableID(1)
{
	if (!IStandard->base.pIF->pStringTable)
		TStringTable::Init();

	m_stringTableID = IStandard->base.pIF->pStringTable->LoadNameTable("fx_strings", m_stringTableID);

	if (m_stringTableID < 0)
	{
		IStandard->base.pError(TErrorString("Could not load FX string table, check your GameInfo\\strings directory for the fx_strings file.").GetBuffer());
	}
	else
	{
		IStandard->base.pIF->pStringTable->GetNameIDList(m_fxIDList, m_stringTableID);
		TIDString empty;
		m_fxIDList.Add(empty);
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
// STUB: SHH 0x1072db60 ?Find@?$THash@PAUTFXHandle@@@@QAEPAUTFXHandle@@I@Z // The shared THash expansion differs from this retail instance.
template TFXHandle* THash<TFXHandle*>::Find(unsigned int);

// FUNCTION: SHH 0x1072de90 ?CreateInstance@?$TScriptDefTemplate@UIFXHandleManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IFXHandleManager>::CreateInstance();
// FUNCTION: SHH 0x1072e010 ?GetTypeInfo@?$TScriptDefTemplate@UIFXHandleManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IFXHandleManager>::GetTypeInfo();
// FUNCTION: SHH 0x1072e040 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFXHandleManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IFXHandleManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x1072e1e0 ??_E?$TScriptDefTemplate@UIFXHandleManager@@@@UAEPAXI@Z
