#include "StdContainerManager.h"
#include "Slayer/standard/StdHashString.h"
#include "StdDynArray.hpp"
#include "../GSound.h"
#include "IFXHandleManager.h"
#include "CharEventManager.h"
#include "StdHash.h"
#include "StdSequenceOptimizers.hpp"
#include "CharEvents.h"
struct GSound;
struct TCharEvent_Sequence;
struct TFXHandle;
struct TCharEventNode;
struct TCharEventTree;
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "StdMem_Track.h"
#include "../../GScriptCore/Scripting.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
// GLOBAL: SHH 0x11aa0364
TArray<TCharEventTree*> TCharEventTreeSerializer::m_treeCache;
#include "XMLDataLoader.h"
#include "StdFileName.h"
// include: c:\slayer\PC
TCharEventManager::TSoundSetLoadCache* TCharEventManager::s_pCachedSoundByNameEvents = 0; // GLOBAL: SHH 0x11aa0360

TCharEventTree::~TCharEventTree() // FUNCTION: SHH 0x10715110
{
	for (int i = 0; i < m_events.Length(); ++i)
		delete m_events[i];
	m_events.Clear();
}



void TCharEventTree::PreCache() // FUNCTION: SHH 0x107151e0
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->PreCache();
}





void TCharEventTree::Init(TCharEventManager* pParent) // FUNCTION: SHH 0x10715240
{
	for (int i = 0; i < m_events.Length(); ++i)
	{
		if (!m_loadedOnce)
			m_events[i]->Init(pParent);
		else if (!rtti_cast<TCharEvent_LoadSound>(m_events[i]))
			m_events[i]->Init(pParent);
	}
	m_loadedOnce = true;
}









void TCharEventTree::InitInLevel(TCharEventManager* pParent) // FUNCTION: SHH 0x10715310
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->InitInLevel(pParent);
}



void TCharEventTree::FrameTick(int tick, TCharEventManager* pParent) // FUNCTION: SHH 0x10715370
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->FrameTick(tick, pParent);
}















void TCharEventTree::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x107153e0
{
	formatter.XML_ElementInstanceList(TCharEventController(), m_events, INT_MAX);
}

TString TCharEventTree::GetSourceName() const // FUNCTION: SHH 0x10715420
{
	return m_name;
}

bool TCharEventTree::SerializeToXML() // FUNCTION: SHH 0x10715460
{
	if (!m_bUpdated)
		return true;

	const bool bSaved = TXMLDataLoader::XML_Serialize("AnimEventTree", *this, m_name);

	if (bSaved)
	{
		m_bUpdated = false;
		return true;
	}
	return false;
}
void TCharEventTree::AddEvent(TCharEventNode* pNode) // FUNCTION: SHH 0x10715500
{
	m_events.Add(pNode);
	SetUpdated();
}








void TCharEventTreeSerializer::OnMapUnload() // FUNCTION: SHH 0x10715530
{
	int i = m_treeCache.Length();
	while (i--)
	{
		TCharEventTree* pTree = m_treeCache.At(i);
		if (!Mem_DataIsInGlobalHeap(pTree))
		{
			delete pTree;
			m_treeCache.Remove(i);
		}
	}
}



TCharEventTree* TCharEventTreeSerializer::Lock(const TFileName& resource) // FUNCTION: SHH 0x107155c0
{
	TString fullName(resource.GetFullFilePath());

	for (int i = 0; i < m_treeCache.Length(); ++i)
	{
		if (StrICmp(m_treeCache[i]->m_name.GetBufPtr(), fullName.GetBufPtr()) == 0)
			return m_treeCache[i];
	}



	TCharEventTree* pTree = new TCharEventTree(fullName.GetBufPtr());
	if (!TXMLDataLoader::XML_Deserialize("AnimEventTree", *pTree, resource, true))
	{
		delete pTree;
		return 0;
	}

	m_treeCache.Add(pTree);
	pTree->PreCache();
	return pTree;
}


bool TCharEventTreeSerializer::SerializeTreesToXML() // FUNCTION: SHH 0x107157c0
{
	bool bSuccess = true;
	for (int i = m_treeCache.Length() - 1; i >= 0; --i)
		bSuccess &= m_treeCache[i]->SerializeToXML();

	return bSuccess;
}

void TCharEventTreeSerializer::GetFileNameList(TArray<TString>& dFileNames) // FUNCTION: SHH 0x10715820
{
	dFileNames.Clear();
	for (int i = m_treeCache.Length() - 1; i >= 0; --i)
	{
		if (m_treeCache[i]->GetUpdated())
		{
			dFileNames.Add(m_treeCache[i]->GetSourceName());
		}
	}
}

bool TCharEventTreeSerializer::SerializeTreeToXML(const TString& fileName) // FUNCTION: SHH 0x107158f0
{
	for (int i = m_treeCache.Length() - 1; i >= 0; --i)
	{
		const bool bSameName = m_treeCache[i]->GetSourceName() == fileName;
		if (bSameName)
			return m_treeCache[i]->SerializeToXML();
	}
	return false;
}





void TCharEventManager::PreCache(const TFileName& resource) // FUNCTION: SHH 0x107159c0
{
	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);
	IStandard->base.pIF->pRes->Push_DepartmentWarningCategory(WARNING_Scripting);
	TCharEventTreeSerializer::Lock(resource);
	IStandard->base.pIF->pRes->Pop_DepartmentWarningCategory();
	Mem_PopCategory("CharEventSystem");
}


TCharEventManager* TCharEventManager::Create(const TFileName& resource, ICharacter* pParent) // FUNCTION: SHH 0x10715a10
{
	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);

	TCharEventTree* pTree = TCharEventTreeSerializer::Lock(resource);
	if (pTree)
	{
		TCharEventManager* pManager = new TCharEventManager(pTree, pParent);
		Mem_PopCategory("CharEventSystem");
		return pManager;
	}

	Mem_PopCategory("CharEventSystem");
	return 0;
}





TCharEventManager::TCharEventManager(TCharEventTree* pEventTree, ICharacter* pParent) // FUNCTION: SHH 0x10715ae0
	: m_elapsed(0.0f)
	, m_pParent(pParent)
	, m_pEventTree(pEventTree)
{
	Mem_PushCategory("CharEventInstances", MEMORYGROUP_PROGRAMMING);
	LoadResources(m_pEventTree);
	Mem_PopCategory("CharEventInstances");

	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);
	m_sequenceTable.CreateHash();
	m_animTable.CreateHash();
	m_soundByNameTable.CreateHash();
	m_fxTable.CreateHash();
	for (int i = 0; i < 33; ++i)
	{
		m_lastTick[i] = -1;
		m_pCurrentSeqEvent[i] = 0;
		m_pCurrentAnimEvent[i] = 0;
	}
	Mem_PopCategory("CharEventSystem");
}


struct TFreeFXHandle
{
	void operator()(TFXHandle* pHandle) const
	{
		IFXHandleManager::ReleaseHandle(pHandle, false);
	}
};

TCharEventManager::~TCharEventManager() // STUB: SHH 0x10715c90 // Frame bc/b4: retail gapB=80 (ours 96=28 CD+24 Reset+20 Clear+24 ~TA), C/D/E=8/0/8 (ours 0/0/8; X360 d gapB=68, C/D/E=8/0/8). Swept all 12 callees: only skipping ClearAndDelete (+170..180) + X360 braced Clear (stdhashstring.h:477..511 nested if(m_copyStrings) + braced allocator if/else) hits exact 180/80/8/0/8/-76 while keeping CreateHash 140 (Reset skip breaks CreateHash 140->116). Non-inline CD + X360 Clear hits 176/72/8/0/8/-80 (At pulled in by 1 IL), but Slayer_d/r PDBs have flags 0x220 (inline, confirmed VC8 /Zi) on CD, Reset, Clear, ~TA. Next: reproduce X360 d gapB=68/C=8 with XDK 6534 or find why VC8 skips inline ClearAndDelete in dtor.
{
	TArray<TFXHandle**> dpHandles;
	dpHandles.Reserve(m_fxTable.m_table.TableSize());
	m_fxTable.m_table.AccumulateDataPointers(dpHandles);
	for (unsigned int iHandle = 0; iHandle < dpHandles.Length(); ++iHandle)
	{
		IFXHandleManager::ReleaseHandle(*dpHandles[iHandle], false);
	}
	m_fxTable.m_table.ClearAndDelete(TFreeFXHandle());

	m_soundByNameTable.m_pairs.Reset();
	m_soundByNameTable.m_table.Clear();
}


void TCharEventManager::OnMapUnload() // FUNCTION: SHH 0x10715e80
{
	TArray<TSoundSetTable*> dSoundDeleteItems;
	dSoundDeleteItems.Reserve(10);

	if (s_pCachedSoundByNameEvents)
	{
		TSoundSetLoadCache::iterator it = s_pCachedSoundByNameEvents->begin();
		while (it != s_pCachedSoundByNameEvents->end())
		{
			TSoundSetTable* pSoundSetTable = it.second();
			if (pSoundSetTable)
			{
				for (unsigned int i = 0, nCount = pSoundSetTable->Length(); i < nCount; ++i)
				{
					THashTemplate<GSound*>::TPair& pair = (*pSoundSetTable)[i];
					GSound* pSound = pair.m_value;
					if (pSound && !Mem_DataIsInGlobalHeap(pSound))
					{
						delete pSound;
						pair.m_value = 0;
					}
				}
			}

			if (!Mem_DataIsInGlobalHeap(pSoundSetTable))
			{
				dSoundDeleteItems.Add(pSoundSetTable);
				s_pCachedSoundByNameEvents->Remove(it.first());
				it = s_pCachedSoundByNameEvents->begin();
			}
			else
			{
				++it;
			}
		}

		if (!Mem_DataIsInGlobalHeap(s_pCachedSoundByNameEvents))
		{
			delete s_pCachedSoundByNameEvents;
			s_pCachedSoundByNameEvents = 0;
		}
		else
		{
			s_pCachedSoundByNameEvents->OnMapUnload();
		}
	}

	for (unsigned int i = 0; i < (unsigned int)dSoundDeleteItems.Length(); ++i)
	{
		delete dSoundDeleteItems[i];
	}
	dSoundDeleteItems.Clear();
}



void TCharEventManager::InitInLevel() // FUNCTION: SHH 0x107161f0
{
	m_pEventTree->InitInLevel(this);
}










void TCharEventManager::EnterSequence(const char* strSequence, const char* strAnimation, int slot) // FUNCTION: SHH 0x10716210
{
	m_pCurrentSeqEvent[slot] = m_sequenceTable.GetHash().Find(strSequence);
	m_pCurrentAnimEvent[slot] = m_animTable.GetHash().Find(strAnimation);
	m_lastTick[slot] = -1;


	if (m_pCurrentSeqEvent[slot] == m_pCurrentAnimEvent[slot])
		m_pCurrentAnimEvent[slot] = 0;

	if (m_pCurrentSeqEvent[slot])
		m_pCurrentSeqEvent[slot]->OnEnter(this);
}



void TCharEventManager::EnterSequence(const scripting::TSequence* pSequence, int slot) // FUNCTION: SHH 0x107162c0
{
	EnterSequence(pSequence->GetName(), pSequence->GetAnimName(), slot);
}



void TCharEventManager::ExitSequence(int slot) // FUNCTION: SHH 0x10716300
{
	if (m_pCurrentSeqEvent[slot])
		m_pCurrentSeqEvent[slot]->OnExit(this);
	else if (m_pCurrentAnimEvent[slot])
		m_pCurrentAnimEvent[slot]->OnExit(this);
	m_pCurrentAnimEvent[slot] = 0;
	m_pCurrentSeqEvent[slot] = 0;
}
void TCharEventManager::ExecuteFrame(int frame, const int slot) // FUNCTION: SHH 0x10716380
{
	if (frame != m_lastTick[slot])
	{
		if (m_pCurrentSeqEvent[slot])
			m_pCurrentSeqEvent[slot]->FrameTick(frame, this);
		if (m_pCurrentAnimEvent[slot])
			m_pCurrentAnimEvent[slot]->FrameTick(frame, this);
		m_lastTick[slot] = frame;
	}
}













void TCharEventManager::AddSound(GSound* pSound) // FUNCTION: SHH 0x10716420
{
	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);
	m_soundByNameTable.Add(pSound->GetCueName().GetBufPtr(), pSound);
	Mem_PopCategory("CharEventSystem");
}
void TCharEventManager::AddFX(const char* refID, TFXHandle* pFX) // FUNCTION: SHH 0x10716480
{
	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);
	m_fxTable.Add(refID, pFX);
	Mem_PopCategory("CharEventSystem");
}




void TCharEventManager::AddSequenceLink(const char* seqName, TCharEvent_Sequence* pSeqEvent) // FUNCTION: SHH 0x107164d0
{
	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);
	m_sequenceTable.Add(seqName, pSeqEvent);
	pSeqEvent->m_pParent = m_pEventTree;
	Mem_PopCategory("CharEventSystem");
}







void TCharEventManager::AddAnimLink(const char* animName, TCharEvent_Sequence* pAnimEvent) // FUNCTION: SHH 0x10716530
{
	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);
	m_animTable.Add(animName, pAnimEvent);
	pAnimEvent->m_pParent = m_pEventTree;
	Mem_PopCategory("CharEventSystem");
}





GSound* TCharEventManager::GetSound(const char* name) const // FUNCTION: SHH 0x10716590
{
	if (name)
		return m_soundByNameTable.GetHash().Find(name);
	return 0;
}




TFXHandle* TCharEventManager::GetFX(const char* refID) const // FUNCTION: SHH 0x107165c0
{
	return m_fxTable.GetHash().Find(refID);
}







void TCharEventManager::LoadResources(TCharEventTree* pTree) // FUNCTION: SHH 0x107165f0
{
	if (!s_pCachedSoundByNameEvents)
		s_pCachedSoundByNameEvents = new TSoundSetLoadCache(31);

	pTree->Init(this);

	unsigned int treeHash = pTree->GetSourceName().GetBetterHash();
	TSoundSetTable* pSoundSetTable = s_pCachedSoundByNameEvents->Find(treeHash);
	if (!pSoundSetTable)
	{
		pSoundSetTable = new TSoundSetTable();
		pSoundSetTable->SetAllocLength(m_soundByNameTable.m_pairs.Length());
		for (unsigned int i = 0; i < (unsigned int)m_soundByNameTable.m_pairs.Length(); ++i)
		{
			THashTemplate<GSound*>::TPair thisPair(m_soundByNameTable.m_pairs[i].m_key, m_soundByNameTable.m_pairs[i].m_value);
			pSoundSetTable->Add(thisPair);
		}
		s_pCachedSoundByNameEvents->Insert(treeHash, pSoundSetTable);
	}
	else
	{
		for (unsigned int i = 0; i < (unsigned int)pSoundSetTable->Length(); ++i)
		{
			AddSound((*pSoundSetTable)[i].m_value);
		}
	}
}


void TCharEventManager::AddEventToEventTree(TCharEventNode* pNode) // FUNCTION: SHH 0x10716850
{
	if (!m_pEventTree)
		return;
	m_pEventTree->AddEvent(pNode);
	TCharEvent_Sequence* pSeq = rtti_cast<TCharEvent_Sequence>(pNode);
	if (pSeq)
		pSeq->m_pParent = m_pEventTree;
}






void TCharEventManager::ReCreateSequenceHashTable() // FUNCTION: SHH 0x107168b0
{
	for (int i = m_pEventTree->m_events.Length() - 1; i >= 0; --i)
	{
		TCharEvent_Sequence* pSeq = rtti_cast<TCharEvent_Sequence>(m_pEventTree->m_events[i]);
		if (pSeq && !pSeq->IsAnim())
		{
			m_sequenceTable.Add(pSeq->GetName().GetBufPtr(), pSeq);
		}
	}
	m_sequenceTable.CreateHash();
}

void TCharEventManager::GetLoadedSoundInfo(TArray<TLoadedSoundInfo>& dLoadedSoundInfo) // FUNCTION: SHH 0x10716980
{
	dLoadedSoundInfo.Clear();
	for (int i = m_pEventTree->m_events.Length() - 1; i >= 0; --i)
	{
		TCharEvent_LoadSound* pLoadSound = rtti_cast<TCharEvent_LoadSound>(m_pEventTree->m_events[i]);
		if (pLoadSound)
		{
			if (pLoadSound->m_pSound)
			{
				TLoadedSoundInfo newInfo;
				newInfo.m_soundName = pLoadSound->m_soundCueName;
				dLoadedSoundInfo.Add(newInfo);
			}
			else
			{
				TInGameSequenceEditor::Instance()->ErrorMessage(TString("Unable to load sound %s please check cue name", pLoadSound->m_soundCueName), 180);
			}
		}
	}
}

void TCharEventManager::ReCreateSoundHashTable() // FUNCTION: SHH 0x10716ad0
{
	for (int i = m_pEventTree->m_events.Length() - 1; i >= 0; --i)
	{
		TCharEvent_LoadSound* pLoadSound = rtti_cast<TCharEvent_LoadSound>(m_pEventTree->m_events[i]);
		if (pLoadSound && pLoadSound->m_pSound)
		{
			m_soundByNameTable.Add(pLoadSound->m_pSound->GetCueName().GetBufPtr(), pLoadSound->m_pSound);
		}
	}
	m_soundByNameTable.CreateHash();
}

// FUNCTION: SHH 0x10717c30 ?AccumulateDataPointers@?$THashString@PAUTFXHandle@@$0GF@@@QBEXAAU?$TArray@PAPAUTFXHandle@@@@@Z
// FUNCTION: SHH 0x10718fe0 ?CreateHash@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@QAEXXZ
// FUNCTION: SHH 0x10719900 ?CreateHash@?$THashTemplate@PAUGSound@@@TCharEventManager@@QAEXXZ
// FUNCTION: SHH 0x10719dc0 ?CreateHash@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@QAEXXZ
// FUNCTION: SHH 0x1071fcd0 ??$ClearAndDelete@UTFreeFXHandle@@@?$THashString@PAUTFXHandle@@$0GF@@@QAEXABUTFreeFXHandle@@@Z

// FUNCTION: SHH 0x107184c0 ?Free@?$THashAllocator@PAUGSound@@@@QAEPAU?$THashNode@PAUGSound@@@@PAU2@@Z
// FUNCTION: SHH 0x10718610 ?Free@?$THashAllocator@PAUTCharEvent_Sequence@@@@QAEPAU?$THashNode@PAUTCharEvent_Sequence@@@@PAU2@@Z
// FUNCTION: SHH 0x10718690 ?Free@?$THashAllocator@PAUTFXHandle@@@@QAEPAU?$THashNode@PAUTFXHandle@@@@PAU2@@Z
// FUNCTION: SHH 0x10718710 ??0?$TArray@PAUTCharEventNode@@@@QAE@XZ
// FUNCTION: SHH 0x10718790 ??1?$TArray@PAUTCharEventNode@@@@UAE@XZ
// FUNCTION: SHH 0x10718880 ?Clear@?$TArray@PAUTCharEventNode@@@@QAEXXZ
// FUNCTION: SHH 0x10718900 ?OnHeapSwitch@?$TArray@PAUTCharEventNode@@@@UAEXXZ
// FUNCTION: SHH 0x10718940 ?OnHeapReset@?$TArray@PAUTCharEventNode@@@@UAEXXZ
// FUNCTION: SHH 0x10718a00 ?Add@?$TArray@PAUTCharEventNode@@@@QAEHABQAUTCharEventNode@@@Z
// FUNCTION: SHH 0x10718b60 ?Add@?$TArray@PAUTCharEventTree@@@@QAEHABQAUTCharEventTree@@@Z
// FUNCTION: SHH 0x10718cc0 ?Remove@?$TArray@PAUTCharEventTree@@@@QAE_NH@Z
// FUNCTION: SHH 0x1071aff0 ??0?$TArray@PAPAUTFXHandle@@@@QAE@XZ
// FUNCTION: SHH 0x1071b070 ??1?$TArray@PAPAUTFXHandle@@@@UAE@XZ
// FUNCTION: SHH 0x1071b160 ?OnHeapSwitch@?$TArray@PAPAUTFXHandle@@@@UAEXXZ
// FUNCTION: SHH 0x1071b1a0 ?OnHeapReset@?$TArray@PAPAUTFXHandle@@@@UAEXXZ
// FUNCTION: SHH 0x1071b260 ?Add@?$TArray@PAPAUTFXHandle@@@@QAEHABQAPAUTFXHandle@@@Z
// FUNCTION: SHH 0x1071bf30 ??_E?$TArray@PAUTCharEventNode@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071c030 ??_G?$TArray@PAPAUTFXHandle@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071ce30 ?At@?$TArray@PAUTCharEventNode@@@@QAEAAPAUTCharEventNode@@H@Z
// FUNCTION: SHH 0x1071cf20 ?Expand@?$TArray@PAUTCharEventNode@@@@AAEXH@Z
// FUNCTION: SHH 0x1071cfc0 ?MoveToNewBuffer@?$TArray@PAUTCharEventNode@@@@AAEXXZ
// FUNCTION: SHH 0x1071d070 ?At@?$TArray@PAUTCharEventTree@@@@QAEAAPAUTCharEventTree@@H@Z
// FUNCTION: SHH 0x1071d160 ?Erase@?$TArray@PAUTCharEventTree@@@@QAEXPAPAUTCharEventTree@@0@Z
// FUNCTION: SHH 0x1071d240 ?Expand@?$TArray@PAUTCharEventTree@@@@AAEXH@Z
// FUNCTION: SHH 0x1071d2e0 ?MoveToNewBuffer@?$TArray@PAUTCharEventTree@@@@AAEXXZ
// FUNCTION: SHH 0x1071f8e0 ?At@?$TArray@PAPAUTFXHandle@@@@QAEAAPAPAUTFXHandle@@H@Z
// FUNCTION: SHH 0x1071f9d0 ?SetAllocLength@?$TArray@PAPAUTFXHandle@@@@QAEXH@Z
// FUNCTION: SHH 0x1071fb80 ?Expand@?$TArray@PAPAUTFXHandle@@@@AAEXH@Z
// FUNCTION: SHH 0x1071fc20 ?MoveToNewBuffer@?$TArray@PAPAUTFXHandle@@@@AAEXXZ
// FUNCTION: SHH 0x107208e0 ?SetAllocLength@?$TArray@PAUTCharEventNode@@@@QAEXH@Z
// FUNCTION: SHH 0x10720a90 ?Allocate@?$TArray@PAUTCharEventNode@@@@CAPAPAUTCharEventNode@@H@Z
// FUNCTION: SHH 0x10720ae0 ?SetAllocLength@?$TArray@PAUTCharEventTree@@@@QAEXH@Z
// FUNCTION: SHH 0x10720c90 ?Allocate@?$TArray@PAUTCharEventTree@@@@CAPAPAUTCharEventTree@@H@Z
// FUNCTION: SHH 0x10721640 ?Erase@?$TArray@PAPAUTFXHandle@@@@QAEXPAPAPAUTFXHandle@@0@Z
// FUNCTION: SHH 0x10721720 ?Allocate@?$TArray@PAPAUTFXHandle@@@@CAPAPAPAUTFXHandle@@H@Z
// FUNCTION: SHH 0x10721be0 ?Reset@?$TArray@PAUTCharEventNode@@@@QAEXXZ
// FUNCTION: SHH 0x10721d20 ?Erase@?$TArray@PAUTCharEventNode@@@@QAEXPAPAUTCharEventNode@@0@Z
// FUNCTION: SHH 0x10722800 ??$Add@PBQAUTCharEventNode@@@?$TArray@PAUTCharEventNode@@@@QAEXPBQAUTCharEventNode@@0@Z
// FUNCTION: SHH 0x10722e90 ??0?$TArray@PAUTCharEventTree@@@@QAE@XZ
// FUNCTION: SHH 0x10722f10 ?OnHeapSwitch@?$TArray@PAUTCharEventTree@@@@UAEXXZ
// FUNCTION: SHH 0x10722f50 ?OnHeapReset@?$TArray@PAUTCharEventTree@@@@UAEXXZ
// FUNCTION: SHH 0x10723010 ??_E?$TArray@PAUTCharEventTree@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10723050 ??1?$TArray@PAUTCharEventTree@@@@UAE@XZ

template THashNode<GSound*>* THashAllocator<GSound*>::Free(THashNode<GSound*>*);
template THashNode<TCharEvent_Sequence*>* THashAllocator<TCharEvent_Sequence*>::Free(THashNode<TCharEvent_Sequence*>*);
template THashNode<TFXHandle*>* THashAllocator<TFXHandle*>::Free(THashNode<TFXHandle*>*);
template TArray<TCharEventNode*>::TArray();
template TArray<TCharEventNode*>::~TArray();
template void TArray<TCharEventNode*>::Clear();
template void TArray<TCharEventNode*>::OnHeapSwitch();
template void TArray<TCharEventNode*>::OnHeapReset();
template int TArray<TCharEventNode*>::Add(TCharEventNode* const&);
template int TArray<TCharEventTree*>::Add(TCharEventTree* const&);
template bool TArray<TCharEventTree*>::Remove(int);
template TArray<TFXHandle**>::TArray();
template TArray<TFXHandle**>::~TArray();
template void TArray<TFXHandle**>::OnHeapSwitch();
template void TArray<TFXHandle**>::OnHeapReset();
template int TArray<TFXHandle**>::Add(TFXHandle** const&);
template TCharEventNode*& TArray<TCharEventNode*>::At(int);
template void TArray<TCharEventNode*>::Expand(int);
template void TArray<TCharEventNode*>::MoveToNewBuffer();
template TCharEventTree*& TArray<TCharEventTree*>::At(int);
template void TArray<TCharEventTree*>::Erase(TCharEventTree**, TCharEventTree**);
template void TArray<TCharEventTree*>::Expand(int);
template void TArray<TCharEventTree*>::MoveToNewBuffer();
template TFXHandle**& TArray<TFXHandle**>::At(int);
template void TArray<TFXHandle**>::SetAllocLength(int);
template void TArray<TFXHandle**>::Expand(int);
template void TArray<TFXHandle**>::MoveToNewBuffer();
template void TArray<TCharEventNode*>::SetAllocLength(int);
template TCharEventNode** TArray<TCharEventNode*>::Allocate(int);
template void TArray<TCharEventTree*>::SetAllocLength(int);
template TCharEventTree** TArray<TCharEventTree*>::Allocate(int);
template void TArray<TFXHandle**>::Erase(TFXHandle***, TFXHandle***);
template TFXHandle*** TArray<TFXHandle**>::Allocate(int);
template void TArray<TCharEventNode*>::Reset();
template void TArray<TCharEventNode*>::Erase(TCharEventNode**, TCharEventNode**);
template void TArray<TCharEventNode*>::Add<TCharEventNode* const*>(TCharEventNode* const*, TCharEventNode* const*);
template TArray<TCharEventTree*>::TArray();
template void TArray<TCharEventTree*>::OnHeapSwitch();
template void TArray<TCharEventTree*>::OnHeapReset();
template TArray<TCharEventTree*>::~TArray();
// FUNCTION: SHH 0x10717760 ??1?$THashString@PAUGSound@@$0GF@@@UAE@XZ
template THashString<GSound*, 101>::~THashString();
// FUNCTION: SHH 0x10717820 ?Find@?$THashString@PAUGSound@@$0GF@@@QBEPAUGSound@@PBD@Z
template GSound* THashString<GSound*, 101>::Find(char const*)const ;
// FUNCTION: SHH 0x107178e0 ?Clear@?$THashString@PAUGSound@@$0GF@@@QAEXXZ
template void THashString<GSound*, 101>::Clear();
// FUNCTION: SHH 0x10717b70 ??1?$THashString@PAUTFXHandle@@$0GF@@@UAE@XZ
template THashString<TFXHandle*, 101>::~THashString();
// FUNCTION: SHH 0x10717ca0 ?Find@?$THashString@PAUTFXHandle@@$0GF@@@QBEPAUTFXHandle@@PBD@Z
template TFXHandle* THashString<TFXHandle*, 101>::Find(char const*)const ;
// FUNCTION: SHH 0x10718110 ?HashKey@?$THashString@PAUGSound@@$0GF@@@QBEIPBD@Z
template unsigned int THashString<GSound*, 101>::HashKey(char const*)const ;
// FUNCTION: SHH 0x107181e0 ?HashKey@?$THashString@PAUTFXHandle@@$0GF@@@QBEIPBD@Z
template unsigned int THashString<TFXHandle*, 101>::HashKey(char const*)const ;
// FUNCTION: SHH 0x107182b0 ?Clear@?$THashString@PAUTFXHandle@@$0GF@@@QAEXXZ
template void THashString<TFXHandle*, 101>::Clear();
// FUNCTION: SHH 0x10718460 ??1?$THashAllocator@PAUGSound@@@@QAE@XZ
template THashAllocator<GSound*>::~THashAllocator();
// FUNCTION: SHH 0x10718540 ??1?$THashAllocator@PAUTFXHandle@@@@QAE@XZ
template THashAllocator<TFXHandle*>::~THashAllocator();
// FUNCTION: SHH 0x10717e70 ??_G?$THashString@PAUGSound@@$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10717eb0 ??_E?$THashString@PAUTFXHandle@@$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10721c90 ?Add@?$TArray@PAUTCharEventNode@@@@QAEXABU1@@Z
template void TArray<TCharEventNode*>::Add(TArray<TCharEventNode*> const&);
// FUNCTION: SHH 0x10720800 ??4?$TArray@PAUTCharEventNode@@@@QAEAAU0@ABU0@@Z
template TArray<TCharEventNode*>& TArray<TCharEventNode*>::operator=(TArray<TCharEventNode*> const&);

struct GSound;
struct TCharEvent_Sequence;
struct TFXHandle;
struct TLoadedSoundInfo;

// FUNCTION: SHH 0x10717d60 ??Eiterator@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEAAU01@XZ
template THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::iterator& THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::iterator::operator++();
// FUNCTION: SHH 0x107185a0 ??Eiterator@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE?AU01@H@Z
template THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::iterator THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::iterator::operator++(int);
// FUNCTION: SHH 0x10718d30 ??0?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAE@XZ
template TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::TArray();
// FUNCTION: SHH 0x10718db0 ??1?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@UAE@XZ
template TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::~TArray();
// FUNCTION: SHH 0x10718ec0 ?OnHeapSwitch@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@UAEXXZ
template void TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::OnHeapSwitch();
// FUNCTION: SHH 0x10718f00 ?OnHeapReset@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@UAEXXZ
template void TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::OnHeapReset();
// FUNCTION: SHH 0x107191f0 ??0?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAE@XZ
template TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::TArray();
// FUNCTION: SHH 0x10719270 ??1?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@UAE@XZ
template TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::~TArray();
// FUNCTION: SHH 0x10719380 ?Reset@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEXXZ
template void TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::Reset();
// FUNCTION: SHH 0x10719450 ?OnHeapSwitch@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@UAEXXZ
template void TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::OnHeapSwitch();
// FUNCTION: SHH 0x10719490 ?OnHeapReset@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@UAEXXZ
template void TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::OnHeapReset();
// FUNCTION: SHH 0x10719570 ?Add@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEHABUTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@Z
template int TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::Add(TCharEventManager::THashTemplate<GSound*>::TPair const&);
// FUNCTION: SHH 0x107196d0 ?SetAllocLength@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEXH@Z
template void TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::SetAllocLength(int);
// FUNCTION: SHH 0x10719b10 ??0?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAE@XZ
template TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::TArray();
// FUNCTION: SHH 0x10719b90 ??1?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@UAE@XZ
template TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::~TArray();
// FUNCTION: SHH 0x10719ca0 ?OnHeapSwitch@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@UAEXXZ
template void TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::OnHeapSwitch();
// FUNCTION: SHH 0x10719ce0 ?OnHeapReset@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@UAEXXZ
template void TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::OnHeapReset();
// FUNCTION: SHH 0x1071b3c0 ??1?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@UAE@XZ
template TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::~TArray();
// FUNCTION: SHH 0x1071b4b0 ?Clear@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXXZ
template void TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::Clear();
// FUNCTION: SHH 0x1071b530 ?OnHeapSwitch@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@UAEXXZ
template void TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::OnHeapSwitch();
// FUNCTION: SHH 0x1071b570 ?OnHeapReset@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@UAEXXZ
template void TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::OnHeapReset();
// FUNCTION: SHH 0x1071b630 ?Add@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEHABQAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@Z
template int TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::Add(TArray<TCharEventManager::THashTemplate<GSound*>::TPair>* const&);
// FUNCTION: SHH 0x1071b790 ??0?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE@I@Z
template THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::THash(unsigned int);
// FUNCTION: SHH 0x1071b810 ?Insert@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE_NIPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@Z
template bool THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::Insert(unsigned int, TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*);
// FUNCTION: SHH 0x1071b930 ??0iterator@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE@PBU1@@Z
template THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::iterator::iterator(THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*> const*);
// FUNCTION: SHH 0x1071b980 ?Remove@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE_NI@Z
template bool THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::Remove(unsigned int);
// FUNCTION: SHH 0x1071bc60 ?Clear@?$TArray@UTLoadedSoundInfo@@@@QAEXXZ
template void TArray<TLoadedSoundInfo>::Clear();
// FUNCTION: SHH 0x1071bcf0 ?Add@?$TArray@UTLoadedSoundInfo@@@@QAEHABUTLoadedSoundInfo@@@Z
template int TArray<TLoadedSoundInfo>::Add(TLoadedSoundInfo const&);
// FUNCTION: SHH 0x1071d390 ?Reset@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEXXZ
template void TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::Reset();
// FUNCTION: SHH 0x1071d460 ?Add@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEHABUTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@Z
template int TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::Add(TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair const&);
// FUNCTION: SHH 0x1071d5c0 ?At@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEAAUTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@H@Z
template TCharEventManager::THashTemplate<GSound*>::TPair& TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::At(int);
// FUNCTION: SHH 0x1071d6b0 ?Erase@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEXPAUTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@0@Z
template void TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::Erase(TCharEventManager::THashTemplate<GSound*>::TPair*, TCharEventManager::THashTemplate<GSound*>::TPair*);
// FUNCTION: SHH 0x1071d7b0 ?Expand@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@AAEXH@Z
template void TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::Expand(int);
// FUNCTION: SHH 0x1071d850 ?Allocate@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@CAPAUTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@H@Z
template TCharEventManager::THashTemplate<GSound*>::TPair* TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::Allocate(int);
// FUNCTION: SHH 0x1071d8a0 ?MoveToNewBuffer@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@AAEXXZ
template void TArray<TCharEventManager::THashTemplate<GSound*>::TPair>::MoveToNewBuffer();
// FUNCTION: SHH 0x1071d980 ?Reset@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEXXZ
template void TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::Reset();
// FUNCTION: SHH 0x1071da50 ?Add@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEHABUTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@Z
template int TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::Add(TCharEventManager::THashTemplate<TFXHandle*>::TPair const&);
// FUNCTION: SHH 0x1071fe30 ?At@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEAAPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@H@Z
template TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*& TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::At(int);
// FUNCTION: SHH 0x1071ff20 ?SetAllocLength@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXH@Z
template void TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::SetAllocLength(int);
// FUNCTION: SHH 0x107200d0 ?Expand@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@AAEXH@Z
template void TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::Expand(int);
// FUNCTION: SHH 0x10720170 ?MoveToNewBuffer@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@AAEXXZ
template void TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10720220 ?SetDivisor@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXI@Z
template void THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10720540 ?FreeNode@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@IAEXPAUTHashNode@1@@Z
template void THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::FreeNode(THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::THashNode*);
// FUNCTION: SHH 0x107205d0 ?Expand@?$TArray@UTLoadedSoundInfo@@@@AAEXH@Z
template void TArray<TLoadedSoundInfo>::Expand(int);
// FUNCTION: SHH 0x10720670 ?MoveToNewBuffer@?$TArray@UTLoadedSoundInfo@@@@AAEXXZ
template void TArray<TLoadedSoundInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x107206f0 ??$Destroy@PAUTLoadedSoundInfo@@@opt@@YAXPAUTLoadedSoundInfo@@0@Z
template void opt::Destroy<TLoadedSoundInfo*>(TLoadedSoundInfo*, TLoadedSoundInfo*);
// FUNCTION: SHH 0x10720ce0 ?At@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEAAUTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@H@Z
template TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair& TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::At(int);
// FUNCTION: SHH 0x10720dd0 ?Expand@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@AAEXH@Z
template void TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::Expand(int);
// FUNCTION: SHH 0x10720e70 ?MoveToNewBuffer@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@AAEXXZ
template void TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::MoveToNewBuffer();
// FUNCTION: SHH 0x10720f50 ?At@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEAAUTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@H@Z
template TCharEventManager::THashTemplate<TFXHandle*>::TPair& TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::At(int);
// FUNCTION: SHH 0x10721040 ?Expand@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@AAEXH@Z
template void TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::Expand(int);
// FUNCTION: SHH 0x107210e0 ?MoveToNewBuffer@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@AAEXXZ
template void TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::MoveToNewBuffer();
// FUNCTION: SHH 0x10721770 ?Erase@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXPAPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@0@Z
template void TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::Erase(TArray<TCharEventManager::THashTemplate<GSound*>::TPair>**, TArray<TCharEventManager::THashTemplate<GSound*>::TPair>**);
// FUNCTION: SHH 0x10721850 ?Allocate@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@CAPAPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@H@Z
template TArray<TCharEventManager::THashTemplate<GSound*>::TPair>** TArray<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::Allocate(int);
// FUNCTION: SHH 0x107218a0 ?Clear@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXXZ
template void THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::Clear();
// FUNCTION: SHH 0x10721940 ?SetAllocLength@?$TArray@UTLoadedSoundInfo@@@@QAEXH@Z
template void TArray<TLoadedSoundInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x10721ab0 ?Allocate@?$TArray@UTLoadedSoundInfo@@@@CAPAUTLoadedSoundInfo@@H@Z
template TLoadedSoundInfo* TArray<TLoadedSoundInfo>::Allocate(int);
// FUNCTION: SHH 0x10721e00 ?SetAllocLength@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEXH@Z
template void TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::SetAllocLength(int);
// FUNCTION: SHH 0x10722030 ?Allocate@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@CAPAUTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@H@Z
template TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair* TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::Allocate(int);
// FUNCTION: SHH 0x10722080 ?SetAllocLength@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEXH@Z
template void TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::SetAllocLength(int);
// FUNCTION: SHH 0x107222b0 ?Allocate@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@CAPAUTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@H@Z
template TCharEventManager::THashTemplate<TFXHandle*>::TPair* TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::Allocate(int);
// FUNCTION: SHH 0x10722700 ?Erase@?$TArray@UTLoadedSoundInfo@@@@QAEXPAUTLoadedSoundInfo@@0@Z
template void TArray<TLoadedSoundInfo>::Erase(TLoadedSoundInfo*, TLoadedSoundInfo*);
// FUNCTION: SHH 0x10722840 ?Erase@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEXPAUTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@0@Z
template void TArray<TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair>::Erase(TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair*, TCharEventManager::THashTemplate<TCharEvent_Sequence*>::TPair*);
// FUNCTION: SHH 0x10722940 ?Erase@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEXPAUTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@0@Z
template void TArray<TCharEventManager::THashTemplate<TFXHandle*>::TPair>::Erase(TCharEventManager::THashTemplate<TFXHandle*>::TPair*, TCharEventManager::THashTemplate<TFXHandle*>::TPair*);
// FUNCTION: SHH 0x10717290 ??_G?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEPAXI@Z
// FUNCTION: SHH 0x1071bf70 ??_G?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071bfb0 ??_G?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071bff0 ??_E?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071c070 ??_G?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107174a0 ??1?$THashString@PAUTCharEvent_Sequence@@$0GF@@@UAE@XZ
template THashString<TCharEvent_Sequence*, 101>::~THashString();
// FUNCTION: SHH 0x10717560 ?Find@?$THashString@PAUTCharEvent_Sequence@@$0GF@@@QBEPAUTCharEvent_Sequence@@PBD@Z
template TCharEvent_Sequence* THashString<TCharEvent_Sequence*, 101>::Find(const char*) const;
// FUNCTION: SHH 0x10717e30 ??_E?$THashString@PAUTCharEvent_Sequence@@$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10717ef0 ?HashKey@?$THashString@PAUTCharEvent_Sequence@@$0GF@@@QBEIPBD@Z
template unsigned int THashString<TCharEvent_Sequence*, 101>::HashKey(const char*) const;
// FUNCTION: SHH 0x10717fc0 ?Clear@?$THashString@PAUTCharEvent_Sequence@@$0GF@@@QAEXXZ
template void THashString<TCharEvent_Sequence*, 101>::Clear();
// FUNCTION: SHH 0x10718400 ??1?$THashAllocator@PAUTCharEvent_Sequence@@@@QAE@XZ
template THashAllocator<TCharEvent_Sequence*>::~THashAllocator();
// FUNCTION: SHH 0x10719fd0 ??$rtti_cast@UTCharEvent_LoadSound@@@@YAPAUTCharEvent_LoadSound@@PAUTRTTI@@@Z
template TCharEvent_LoadSound* rtti_cast<TCharEvent_LoadSound>(TRTTI*);
// FUNCTION: SHH 0x1071bbf0 ??$rtti_cast@UTCharEvent_Sequence@@@@YAPAUTCharEvent_Sequence@@PAUTRTTI@@@Z
template TCharEvent_Sequence* rtti_cast<TCharEvent_Sequence>(TRTTI*);

inline TCharEventNode* TCharEventController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x1071dca0
{
	if (StrICmp(name, "CharEvent_Sequence") == 0)
	{
		TCharEvent_Sequence* p = new TCharEvent_Sequence;
		p->XML_Serialize(f);
		return p;
	}
	if (StrICmp(name, "CharEvent_LoadSound") == 0)
	{
		TCharEvent_LoadSound* p = new TCharEvent_LoadSound;
		p->XML_Serialize(f);
		return p;
	}
	if (StrICmp(name, "CharEvent_LoadFX") == 0)
	{
		TCharEvent_LoadFX* p = new TCharEvent_LoadFX;
		p->XML_Serialize(f);
		return p;
	}
	return 0;
}
// FUNCTION: SHH 0x1071dee0 ?GetTypeInfo@TCharEventNode@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1071df10 ?IsTypeOf@TCharEventNode@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1071dfb0 ?GetParentTypeInfo@TCharEventNode@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1071dfe0 ?GetTypeName@TCharEventNode@@UAEPBDXZ
// FUNCTION: SHH 0x1071e0a0 ??_ETCharEventNode@@UAEPAXI@Z
// FUNCTION: SHH 0x1071e0e0 ??1TCharEventNode@@UAE@XZ
// FUNCTION: SHH 0x1071e100 ?GetTypeInfo@TCharEvent_LoadSound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1071e130 ?IsTypeOf@TCharEvent_LoadSound@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1071e1b0 ?GetParentTypeInfo@TCharEvent_LoadSound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1071e1e0 ?GetTypeName@TCharEvent_LoadSound@@UAEPBDXZ
// FUNCTION: SHH 0x1071e220 ??_GTCharEvent_LoadSound@@UAEPAXI@Z
// FUNCTION: SHH 0x1071e3e0 ?GetTypeInfo@TCharEvent_LoadFX@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1071e410 ?IsTypeOf@TCharEvent_LoadFX@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1071e490 ?GetParentTypeInfo@TCharEvent_LoadFX@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1071e4c0 ?GetTypeName@TCharEvent_LoadFX@@UAEPBDXZ
// FUNCTION: SHH 0x1071e500 ??_ETCharEvent_LoadFX@@UAEPAXI@Z
// FUNCTION: SHH 0x1071e540 ??1TCharEvent_LoadFX@@UAE@XZ

// FUNCTION: SHH 0x10722a40 ??$Serialize@UTCharEventTree@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTCharEventTree@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TCharEventTree>(TXMLPropertyFormatter&, char const*, TCharEventTree&, TArchive&);

// FUNCTION: SHH 0x10717250 ??_ETCharEventTree@@UAEPAXI@Z

// FUNCTION: SHH 0x10717300 ??1TLoadedSoundInfo@@QAE@XZ
// FUNCTION: SHH 0x1071a040 ??$XML_ElementInstanceList@UTCharEventNode@@UTCharEventController@@@TXMLPropertyFormatter@@QAEXABUTCharEventController@@AAU?$TArray@PAUTCharEventNode@@@@H@Z
// FUNCTION: SHH 0x1071dbb0 ??$XML_ElementInstanceList@UTCharEventNode@@UTCharEventController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCharEventController@@AAU?$TArray@PAUTCharEventNode@@@@H@Z
// FUNCTION: SHH 0x1071e5e0 ??$XML_ElementInstanceList@UTCharEventNode@@UTCharEventController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCharEventController@@AAU?$TArray@PAUTCharEventNode@@@@H@Z
// FUNCTION: SHH 0x1071e700 ??$XML_ElementInstanceList@UTCharEventNode@@UTCharEventController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCharEventController@@AAU?$TArray@PAUTCharEventNode@@@@H@Z
// FUNCTION: SHH 0x1071e900 ??$XML_ElementInstanceList@UTCharEventNode@@UTCharEventController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCharEventController@@AAU?$TArray@PAUTCharEventNode@@@@H@Z
// FUNCTION: SHH 0x107204c0 ?AllocNode@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x10721b00 ??$UninitializedCopy@PAUTLoadedSoundInfo@@PAU1@@opt@@YAXPAUTLoadedSoundInfo@@00@Z
// FUNCTION: SHH 0x10722d80 ??$MoveOpt@PAUTLoadedSoundInfo@@PAU1@@detail@opt@@YAXPAUTLoadedSoundInfo@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x10717360 ??0?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@QAE@XZ
template TCharEventManager::THashTemplate<TCharEvent_Sequence*>::THashTemplate();
// FUNCTION: SHH 0x10717440 ??1?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@QAE@XZ
template TCharEventManager::THashTemplate<TCharEvent_Sequence*>::~THashTemplate();
// FUNCTION: SHH 0x10717620 ??0?$THashTemplate@PAUGSound@@@TCharEventManager@@QAE@XZ
template TCharEventManager::THashTemplate<GSound*>::THashTemplate();
// FUNCTION: SHH 0x10717700 ??1?$THashTemplate@PAUGSound@@@TCharEventManager@@QAE@XZ
template TCharEventManager::THashTemplate<GSound*>::~THashTemplate();
// FUNCTION: SHH 0x10717a30 ??0?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@QAE@XZ
template TCharEventManager::THashTemplate<TFXHandle*>::THashTemplate();
// FUNCTION: SHH 0x10717b10 ??1?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@QAE@XZ
template TCharEventManager::THashTemplate<TFXHandle*>::~THashTemplate();
// FUNCTION: SHH 0x1071ea30 ??$XML_SerializeBinary@UTCharEventTree@@@TXMLDataLoader@@SA_NAAUTCharEventTree@@ABUTFileName@@@Z
#include "XMLDataLoader.hpp"
template bool TXMLDataLoader::XML_SerializeBinary<TCharEventTree>(TCharEventTree&, TFileName const&);
// FUNCTION: SHH 0x1071ec20 ??$XML_SerializeText@UTCharEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCharEventTree@@ABUTFileName@@PAX@Z
template bool TXMLDataLoader::XML_SerializeText<TCharEventTree>(char const*, TCharEventTree&, TFileName const&, void*);
// FUNCTION: SHH 0x1071eea0 ??$Res_DeserializeBinary@UTCharEventTree@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TCharEventTree>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1071f3b0 ??$Res_DeserializeText@UTCharEventTree@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TCharEventTree>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x107211c0 ??$XML_SerializeBinary@UTCharEventTree@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCharEventTree@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TCharEventTree>(TCharEventTree&, TArchive&);
// FUNCTION: SHH 0x107212c0 ??$XML_DeserializeBinary@UTCharEventTree@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCharEventTree@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TCharEventTree>(TCharEventTree&, TArchive&);
// FUNCTION: SHH 0x10721510 ??$XML_DeserializeText@UTCharEventTree@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCharEventTree@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCharEventTree>(char const*, TCharEventTree&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10722300 ??$Serialize@UTCharEventTree@@@TXMLPropertyFormatter@@AAEXPBDAAUTCharEventTree@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TCharEventTree>(char const*, TCharEventTree&, TArchive&);
// FUNCTION: SHH 0x10722410 ??$SerializeMain@UTCharEventTree@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTCharEventTree@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::SerializeMain<TCharEventTree>(char const*, TCharEventTree&, TString const&, TFileName const&, TSaxParserInterface*);
// FUNCTION: SHH 0x10722610 ??$XML_DeserializeText@UTCharEventTree@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCharEventTree@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TCharEventTree>(char const*, TCharEventTree&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10722ba0 ??$Deserialize@UTCharEventTree@@@TXMLPropertyFormatter@@AAEXPBDAAUTCharEventTree@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TCharEventTree>(char const*, TCharEventTree&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1071a1a0 ??$XML_Serialize@UTCharEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCharEventTree@@ABUTFileName@@PAX@Z
template bool TXMLDataLoader::XML_Serialize<TCharEventTree>(const char*, TCharEventTree&, const TFileName&, void*);
// FUNCTION: SHH 0x1071a230 ??$XML_Deserialize@UTCharEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCharEventTree@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TCharEventTree>(const char*, TCharEventTree&, const TFileName&, bool);
// FUNCTION: SHH 0x1071f040 ??$XML_DeserializeDelegate@UTCharEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCharEventTree@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TCharEventTree>(const char*, TCharEventTree&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x1071f570 ??$XML_SerializeBinaryOnlyIfNeeded@UTCharEventTree@@@TXMLDataLoader@@SAXAAUTCharEventTree@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TCharEventTree>(TCharEventTree&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x1071b8a0 ?Find@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@I@Z
template TArray<TCharEventManager::THashTemplate<GSound*>::TPair>* THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::Find(unsigned int);
// FUNCTION: SHH 0x1071c5f0 ?Allocate@?$THashAllocator@PAUTCharEvent_Sequence@@@@QAEPAU?$THashNode@PAUTCharEvent_Sequence@@@@XZ
template THashNode<TCharEvent_Sequence*>* THashAllocator<TCharEvent_Sequence*>::Allocate();
// FUNCTION: SHH 0x1071c6b0 ?PreAllocate@?$THashAllocator@PAUTCharEvent_Sequence@@@@QAEXH@Z
template void THashAllocator<TCharEvent_Sequence*>::PreAllocate(int);
// FUNCTION: SHH 0x1071c8b0 ?Allocate@?$THashAllocator@PAUGSound@@@@QAEPAU?$THashNode@PAUGSound@@@@XZ
template THashNode<GSound*>* THashAllocator<GSound*>::Allocate();
// FUNCTION: SHH 0x1071c970 ?PreAllocate@?$THashAllocator@PAUGSound@@@@QAEXH@Z
template void THashAllocator<GSound*>::PreAllocate(int);
// FUNCTION: SHH 0x1071cb70 ?Allocate@?$THashAllocator@PAUTFXHandle@@@@QAEPAU?$THashNode@PAUTFXHandle@@@@XZ
template THashNode<TFXHandle*>* THashAllocator<TFXHandle*>::Allocate();
// FUNCTION: SHH 0x1071cc30 ?PreAllocate@?$THashAllocator@PAUTFXHandle@@@@QAEXH@Z
template void THashAllocator<TFXHandle*>::PreAllocate(int);
// FUNCTION: SHH 0x10720400 ?FindItem@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QBE?AUiterator@1@I@Z
template THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::iterator THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::FindItem(unsigned int)const ;
// FUNCTION: SHH 0x1071ba40 ?OnMapUnload@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXXZ
template void THash<TArray<TCharEventManager::THashTemplate<GSound*>::TPair>*>::OnMapUnload();
// FUNCTION: SHH 0x1071c0b0 ?Insert@?$THashString@PAUTCharEvent_Sequence@@$0GF@@@QAEXPBDPAUTCharEvent_Sequence@@@Z
template void THashString<TCharEvent_Sequence*, 101>::Insert(const char*, TCharEvent_Sequence*);
// FUNCTION: SHH 0x1071c270 ?Insert@?$THashString@PAUGSound@@$0GF@@@QAEXPBDPAUGSound@@@Z
template void THashString<GSound*, 101>::Insert(const char*, GSound*);
// FUNCTION: SHH 0x1071c430 ?Insert@?$THashString@PAUTFXHandle@@$0GF@@@QAEXPBDPAUTFXHandle@@@Z
template void THashString<TFXHandle*, 101>::Insert(const char*, TFXHandle*);
// FUNCTION: SHH 0x107207a0 ??4TCharEventTree@@QAEAAU0@ABU0@@Z
