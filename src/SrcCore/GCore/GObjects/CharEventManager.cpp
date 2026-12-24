#include "StdContainerManager.h"
#include "Slayer\standard\StdHashString.h"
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
#include "StdGlobalResource.h"
// GLOBAL: SHH 0x11aa0364
TArray<TCharEventTree*> TCharEventTreeSerializer::m_treeCache;
#include "XMLDataLoader.h"
#include "StdFileName.h"
// include: c:\slayer\PC
TCharEventManager::TSoundSetLoadCache* TCharEventManager::s_pCachedSoundByNameEvents = 0; // GLOBAL: SHH 0x11aa0360
TXMLPropertyArchiveHandler* TCharEventTreeSerializer::m_pPropHandler; // GLOBAL: SHH 0x11aa035c
TCharEventTree::~TCharEventTree() // FUNCTION: SHH 0x10715110
{
	for (int i = 0; i < m_events.Length(); ++i)
		delete m_events[i];
	m_events.Clear();
}


// Preloads what the events need, such as particle effects.
void TCharEventTree::PreCache() // FUNCTION: SHH 0x107151e0
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->PreCache();
}



// Creates what each event needs for the character of pParent and registers it there. Sounds are loaded only the
// first time; later characters with the same event file get them from the cache.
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








// Lets each event finish its setup once the character is in the level, such as attaching effects.
void TCharEventTree::InitInLevel(TCharEventManager* pParent) // FUNCTION: SHH 0x10715310
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->InitInLevel(pParent);
}


// Passes an animation frame on to all top-level events.
void TCharEventTree::FrameTick(int tick, TCharEventManager* pParent) // FUNCTION: SHH 0x10715370
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->FrameTick(tick, pParent);
}














// Reads or writes the list of events; TCharEventController creates the right type for each entry.
void TCharEventTree::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x107153e0
{
	formatter.XML_ElementInstanceList(TCharEventController(), m_events, INT_MAX);
}
// Returns the path of the XML file that the events came from.
TString TCharEventTree::GetSourceName() const // FUNCTION: SHH 0x10715420
{
	return m_name;
}
// Saves the events to their XML file if the editor changed them. False means the file could not be written.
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







// Deletes the event trees that were loaded for the level. Trees in the global heap stay in the cache.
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

// Returns the event tree for a file, loading and preloading it on first use. Returns null when the file can't
// be read. The cache keeps ownership of the tree.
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

// Saves all changed event trees; returns true only when every one was written.
bool TCharEventTreeSerializer::SerializeTreesToXML() // FUNCTION: SHH 0x107157c0
{
	bool bSuccess = true;
	for (int i = m_treeCache.Length() - 1; i >= 0; --i)
		bSuccess &= m_treeCache[i]->SerializeToXML();

	return bSuccess;
}
// Lists the files whose events were changed in the editor and are not saved yet.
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
// Saves one event tree by its file name. Returns false for an unknown file or a failed write.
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




// Loads an event file into the cache, so that Create later finds it there instead of reading the file.
void TCharEventManager::PreCache(const TFileName& resource) // FUNCTION: SHH 0x107159c0
{
	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);
	IStandard->base.pIF->pRes->Push_DepartmentWarningCategory(WARNING_Scripting);
	TCharEventTreeSerializer::Lock(resource);
	IStandard->base.pIF->pRes->Pop_DepartmentWarningCategory();
	Mem_PopCategory("CharEventSystem");
}

// Creates the event manager of a character from an event file, or returns null when the file fails to load.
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



// Sets up the events, sounds and effects of a character and builds the look-up tables by name. No sequence is
// active in any of the 33 slots at first.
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

// Releases an effect handle when the table of effects is cleared.
struct TFreeFXHandle
{
	void operator()(TFXHandle* pHandle) const
	{
		IFXHandleManager::ReleaseHandle(pHandle, false);
	}
};
// Releases the character's effect handles. The sounds stay, because other characters share them.
TCharEventManager::~TCharEventManager() // FUNCTION: SHH 0x10715c90
{
	TArray<TFXHandle**> dpHandles;
	dpHandles.Reserve(m_fxTable.m_table.TableSize());
	m_fxTable.m_table.AccumulateDataPointers(dpHandles);
	for (unsigned int iHandle = 0; iHandle < dpHandles.Length(); ++iHandle)
	{
		IFXHandleManager::ReleaseHandle(*dpHandles[iHandle], false);
	}
	ClearAndDelete(m_fxTable.m_table, TFreeFXHandle());

	m_soundByNameTable.m_pairs.Reset();
	m_soundByNameTable.m_table.Clear();
}

// Deletes the shared sounds and sound tables that were loaded for the level; keeps the global ones.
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


// Finishes the setup of the events once the character is in the level.
void TCharEventManager::InitInLevel() // FUNCTION: SHH 0x107161f0
{
	m_pEventTree->InitInLevel(this);
}








// Makes the events of a sequence and of its animation current in a slot, and fires the sequence's "enter"
// events. The "enter" events of the animation are not fired.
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


// Starts the events for a script sequence and the animation it plays.
void TCharEventManager::EnterSequence(const scripting::TSequence* pSequence, int slot) // FUNCTION: SHH 0x107162c0
{
	EnterSequence(pSequence->GetName(), pSequence->GetAnimName(), slot);
}

// Fires the "exit" events and clears the slot. The animation's "exit" events only fire when the slot has no
// sequence events.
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












// Registers a sound under its cue name. GetSound finds it only after the sound table is rebuilt.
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



// Registers the events of a sequence under the sequence's name, for EnterSequence to find.
void TCharEventManager::AddSequenceLink(const char* seqName, TCharEvent_Sequence* pSeqEvent) // FUNCTION: SHH 0x107164d0
{
	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);
	m_sequenceTable.Add(seqName, pSeqEvent);
	pSeqEvent->m_pParent = m_pEventTree;
	Mem_PopCategory("CharEventSystem");
}






// Registers the events of an animation, which apply to every sequence that plays it.
void TCharEventManager::AddAnimLink(const char* animName, TCharEvent_Sequence* pAnimEvent) // FUNCTION: SHH 0x10716530
{
	Mem_PushCategory("CharEventSystem", MEMORYGROUP_PROGRAMMING);
	m_animTable.Add(animName, pAnimEvent);
	pAnimEvent->m_pParent = m_pEventTree;
	Mem_PopCategory("CharEventSystem");
}




// Finds a loaded sound by its cue name; returns null when it is unknown or name is null.
GSound* TCharEventManager::GetSound(const char* name) const // FUNCTION: SHH 0x10716590
{
	if (name)
		return m_soundByNameTable.GetHash().Find(name);
	return 0;
}



// Finds one of the character's effects by its reference name, or returns null.
TFXHandle* TCharEventManager::GetFX(const char* refID) const // FUNCTION: SHH 0x107165c0
{
	return m_fxTable.GetHash().Find(refID);
}





// Sets up the events and collects their sounds. The first character with an event file fills a cache of its
// sounds; later characters take the sounds from that cache.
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

// Adds an event that was created in the sequence editor, and marks the file as changed.
void TCharEventManager::AddEventToEventTree(TCharEventNode* pNode) // FUNCTION: SHH 0x10716850
{
	if (!m_pEventTree)
		return;
	m_pEventTree->AddEvent(pNode);
	TCharEvent_Sequence* pSeq = rtti_cast<TCharEvent_Sequence>(pNode);
	if (pSeq)
		pSeq->m_pParent = m_pEventTree;
}





// Rebuilds the table of sequences by name after the editor added one. Animation events are left out.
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
// Lists the loaded sounds for the editor; shows an error for an entry without a sound, not for an unknown cue.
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
// Rebuilds the table of sounds by cue name after the editor added a sound.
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









































// FUNCTION: SHH 0x10717760 ??1?$THashString@PAUGSound@@$0GF@@@UAE@XZ

// FUNCTION: SHH 0x10717820 ?Find@?$THashString@PAUGSound@@$0GF@@@QBEPAUGSound@@PBD@Z

// FUNCTION: SHH 0x107178e0 ?Clear@?$THashString@PAUGSound@@$0GF@@@QAEXXZ

// FUNCTION: SHH 0x10717b70 ??1?$THashString@PAUTFXHandle@@$0GF@@@UAE@XZ

// FUNCTION: SHH 0x10717ca0 ?Find@?$THashString@PAUTFXHandle@@$0GF@@@QBEPAUTFXHandle@@PBD@Z

// FUNCTION: SHH 0x10718110 ?HashKey@?$THashString@PAUGSound@@$0GF@@@QBEIPBD@Z

// FUNCTION: SHH 0x107181e0 ?HashKey@?$THashString@PAUTFXHandle@@$0GF@@@QBEIPBD@Z

// FUNCTION: SHH 0x107182b0 ?Clear@?$THashString@PAUTFXHandle@@$0GF@@@QAEXXZ

// FUNCTION: SHH 0x10718460 ??1?$THashAllocator@PAUGSound@@@@QAE@XZ

// FUNCTION: SHH 0x10718540 ??1?$THashAllocator@PAUTFXHandle@@@@QAE@XZ

// FUNCTION: SHH 0x10717e70 ??_G?$THashString@PAUGSound@@$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10717eb0 ??_E?$THashString@PAUTFXHandle@@$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10721c90 ?Add@?$TArray@PAUTCharEventNode@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10720800 ??4?$TArray@PAUTCharEventNode@@@@QAEAAU0@ABU0@@Z


struct GSound;
struct TCharEvent_Sequence;
struct TFXHandle;
struct TLoadedSoundInfo;

// FUNCTION: SHH 0x10717d60 ??Eiterator@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEAAU01@XZ

// FUNCTION: SHH 0x107185a0 ??Eiterator@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE?AU01@H@Z

// FUNCTION: SHH 0x10718d30 ??0?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAE@XZ

// FUNCTION: SHH 0x10718db0 ??1?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@UAE@XZ

// FUNCTION: SHH 0x10718ec0 ?OnHeapSwitch@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@UAEXXZ

// FUNCTION: SHH 0x10718f00 ?OnHeapReset@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@UAEXXZ

// FUNCTION: SHH 0x107191f0 ??0?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAE@XZ

// FUNCTION: SHH 0x10719270 ??1?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@UAE@XZ

// FUNCTION: SHH 0x10719380 ?Reset@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEXXZ

// FUNCTION: SHH 0x10719450 ?OnHeapSwitch@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@UAEXXZ

// FUNCTION: SHH 0x10719490 ?OnHeapReset@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@UAEXXZ

// FUNCTION: SHH 0x10719570 ?Add@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEHABUTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@Z

// FUNCTION: SHH 0x107196d0 ?SetAllocLength@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEXH@Z

// FUNCTION: SHH 0x10719b10 ??0?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAE@XZ

// FUNCTION: SHH 0x10719b90 ??1?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@UAE@XZ

// FUNCTION: SHH 0x10719ca0 ?OnHeapSwitch@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@UAEXXZ

// FUNCTION: SHH 0x10719ce0 ?OnHeapReset@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@UAEXXZ

// FUNCTION: SHH 0x1071b3c0 ??1?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@UAE@XZ

// FUNCTION: SHH 0x1071b4b0 ?Clear@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXXZ

// FUNCTION: SHH 0x1071b530 ?OnHeapSwitch@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@UAEXXZ

// FUNCTION: SHH 0x1071b570 ?OnHeapReset@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@UAEXXZ

// FUNCTION: SHH 0x1071b630 ?Add@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEHABQAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@Z

// FUNCTION: SHH 0x1071b790 ??0?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE@I@Z

// FUNCTION: SHH 0x1071b810 ?Insert@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE_NIPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@Z

// FUNCTION: SHH 0x1071b930 ??0iterator@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x1071b980 ?Remove@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAE_NI@Z

// FUNCTION: SHH 0x1071bc60 ?Clear@?$TArray@UTLoadedSoundInfo@@@@QAEXXZ

// FUNCTION: SHH 0x1071bcf0 ?Add@?$TArray@UTLoadedSoundInfo@@@@QAEHABUTLoadedSoundInfo@@@Z

// FUNCTION: SHH 0x1071d390 ?Reset@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEXXZ

// FUNCTION: SHH 0x1071d460 ?Add@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEHABUTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@Z

// FUNCTION: SHH 0x1071d5c0 ?At@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEAAUTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@H@Z

// FUNCTION: SHH 0x1071d6b0 ?Erase@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@QAEXPAUTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@0@Z

// FUNCTION: SHH 0x1071d7b0 ?Expand@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@AAEXH@Z

// FUNCTION: SHH 0x1071d850 ?Allocate@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@CAPAUTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@H@Z

// FUNCTION: SHH 0x1071d8a0 ?MoveToNewBuffer@?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@AAEXXZ

// FUNCTION: SHH 0x1071d980 ?Reset@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEXXZ

// FUNCTION: SHH 0x1071da50 ?Add@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEHABUTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@Z

// FUNCTION: SHH 0x1071fe30 ?At@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEAAPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@H@Z

// FUNCTION: SHH 0x1071ff20 ?SetAllocLength@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXH@Z

// FUNCTION: SHH 0x107200d0 ?Expand@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@AAEXH@Z

// FUNCTION: SHH 0x10720170 ?MoveToNewBuffer@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@AAEXXZ

// FUNCTION: SHH 0x10720220 ?SetDivisor@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXI@Z

// FUNCTION: SHH 0x10720540 ?FreeNode@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x107205d0 ?Expand@?$TArray@UTLoadedSoundInfo@@@@AAEXH@Z

// FUNCTION: SHH 0x10720670 ?MoveToNewBuffer@?$TArray@UTLoadedSoundInfo@@@@AAEXXZ

// FUNCTION: SHH 0x107206f0 ??$Destroy@PAUTLoadedSoundInfo@@@opt@@YAXPAUTLoadedSoundInfo@@0@Z

// FUNCTION: SHH 0x10720ce0 ?At@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEAAUTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@H@Z

// FUNCTION: SHH 0x10720dd0 ?Expand@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@AAEXH@Z

// FUNCTION: SHH 0x10720e70 ?MoveToNewBuffer@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@AAEXXZ

// FUNCTION: SHH 0x10720f50 ?At@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEAAUTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@H@Z

// FUNCTION: SHH 0x10721040 ?Expand@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@AAEXH@Z

// FUNCTION: SHH 0x107210e0 ?MoveToNewBuffer@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@AAEXXZ

// FUNCTION: SHH 0x10721770 ?Erase@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXPAPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@0@Z

// FUNCTION: SHH 0x10721850 ?Allocate@?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@CAPAPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@H@Z

// FUNCTION: SHH 0x107218a0 ?Clear@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXXZ

// FUNCTION: SHH 0x10721940 ?SetAllocLength@?$TArray@UTLoadedSoundInfo@@@@QAEXH@Z

// FUNCTION: SHH 0x10721ab0 ?Allocate@?$TArray@UTLoadedSoundInfo@@@@CAPAUTLoadedSoundInfo@@H@Z

// FUNCTION: SHH 0x10721e00 ?SetAllocLength@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEXH@Z

// FUNCTION: SHH 0x10722030 ?Allocate@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@CAPAUTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@H@Z

// FUNCTION: SHH 0x10722080 ?SetAllocLength@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEXH@Z

// FUNCTION: SHH 0x107222b0 ?Allocate@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@CAPAUTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@H@Z

// FUNCTION: SHH 0x10722700 ?Erase@?$TArray@UTLoadedSoundInfo@@@@QAEXPAUTLoadedSoundInfo@@0@Z

// FUNCTION: SHH 0x10722840 ?Erase@?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@QAEXPAUTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@0@Z

// FUNCTION: SHH 0x10722940 ?Erase@?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@QAEXPAUTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@0@Z

// FUNCTION: SHH 0x10717290 ??_G?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEPAXI@Z
// FUNCTION: SHH 0x1071bf70 ??_G?$TArray@UTPair@?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071bfb0 ??_G?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071bff0 ??_E?$TArray@UTPair@?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1071c070 ??_G?$TArray@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107174a0 ??1?$THashString@PAUTCharEvent_Sequence@@$0GF@@@UAE@XZ

// FUNCTION: SHH 0x10717560 ?Find@?$THashString@PAUTCharEvent_Sequence@@$0GF@@@QBEPAUTCharEvent_Sequence@@PBD@Z

// FUNCTION: SHH 0x10717e30 ??_E?$THashString@PAUTCharEvent_Sequence@@$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10717ef0 ?HashKey@?$THashString@PAUTCharEvent_Sequence@@$0GF@@@QBEIPBD@Z

// FUNCTION: SHH 0x10717fc0 ?Clear@?$THashString@PAUTCharEvent_Sequence@@$0GF@@@QAEXXZ

// FUNCTION: SHH 0x10718400 ??1?$THashAllocator@PAUTCharEvent_Sequence@@@@QAE@XZ

// FUNCTION: SHH 0x10719fd0 ??$rtti_cast@UTCharEvent_LoadSound@@@@YAPAUTCharEvent_LoadSound@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1071bbf0 ??$rtti_cast@UTCharEvent_Sequence@@@@YAPAUTCharEvent_Sequence@@PAUTRTTI@@@Z

// Creates a sequence, sound or effect entry from its XML element; returns null for an unknown name.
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

// FUNCTION: SHH 0x10717440 ??1?$THashTemplate@PAUTCharEvent_Sequence@@@TCharEventManager@@QAE@XZ

// FUNCTION: SHH 0x10717620 ??0?$THashTemplate@PAUGSound@@@TCharEventManager@@QAE@XZ

// FUNCTION: SHH 0x10717700 ??1?$THashTemplate@PAUGSound@@@TCharEventManager@@QAE@XZ

// FUNCTION: SHH 0x10717a30 ??0?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@QAE@XZ

// FUNCTION: SHH 0x10717b10 ??1?$THashTemplate@PAUTFXHandle@@@TCharEventManager@@QAE@XZ

// FUNCTION: SHH 0x1071ea30 ??$XML_SerializeBinary@UTCharEventTree@@@TXMLDataLoader@@SA_NAAUTCharEventTree@@ABUTFileName@@@Z
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x1071ec20 ??$XML_SerializeText@UTCharEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCharEventTree@@ABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1071eea0 ??$Res_DeserializeBinary@UTCharEventTree@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1071f3b0 ??$Res_DeserializeText@UTCharEventTree@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x107211c0 ??$XML_SerializeBinary@UTCharEventTree@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCharEventTree@@AAUTArchive@@@Z

// FUNCTION: SHH 0x107212c0 ??$XML_DeserializeBinary@UTCharEventTree@@@TXMLPropertyArchiveHandler@@QAE_NAAUTCharEventTree@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10721510 ??$XML_DeserializeText@UTCharEventTree@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCharEventTree@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10722300 ??$Serialize@UTCharEventTree@@@TXMLPropertyFormatter@@AAEXPBDAAUTCharEventTree@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10722410 ??$SerializeMain@UTCharEventTree@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTCharEventTree@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10722610 ??$XML_DeserializeText@UTCharEventTree@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTCharEventTree@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10722ba0 ??$Deserialize@UTCharEventTree@@@TXMLPropertyFormatter@@AAEXPBDAAUTCharEventTree@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1071a1a0 ??$XML_Serialize@UTCharEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCharEventTree@@ABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1071a230 ??$XML_Deserialize@UTCharEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCharEventTree@@ABUTFileName@@_N@Z

// FUNCTION: SHH 0x1071f040 ??$XML_DeserializeDelegate@UTCharEventTree@@@TXMLDataLoader@@SA_NPBDAAUTCharEventTree@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z

// FUNCTION: SHH 0x1071f570 ??$XML_SerializeBinaryOnlyIfNeeded@UTCharEventTree@@@TXMLDataLoader@@SAXAAUTCharEventTree@@ABUTFileName@@I@Z

// FUNCTION: SHH 0x1071b8a0 ?Find@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEPAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@I@Z

// FUNCTION: SHH 0x1071c5f0 ?Allocate@?$THashAllocator@PAUTCharEvent_Sequence@@@@QAEPAU?$THashNode@PAUTCharEvent_Sequence@@@@XZ

// FUNCTION: SHH 0x1071c6b0 ?PreAllocate@?$THashAllocator@PAUTCharEvent_Sequence@@@@QAEXH@Z

// FUNCTION: SHH 0x1071c8b0 ?Allocate@?$THashAllocator@PAUGSound@@@@QAEPAU?$THashNode@PAUGSound@@@@XZ

// FUNCTION: SHH 0x1071c970 ?PreAllocate@?$THashAllocator@PAUGSound@@@@QAEXH@Z

// FUNCTION: SHH 0x1071cb70 ?Allocate@?$THashAllocator@PAUTFXHandle@@@@QAEPAU?$THashNode@PAUTFXHandle@@@@XZ

// FUNCTION: SHH 0x1071cc30 ?PreAllocate@?$THashAllocator@PAUTFXHandle@@@@QAEXH@Z

// FUNCTION: SHH 0x10720400 ?FindItem@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QBE?AUiterator@1@I@Z

// FUNCTION: SHH 0x1071ba40 ?OnMapUnload@?$THash@PAU?$TArray@UTPair@?$THashTemplate@PAUGSound@@@TCharEventManager@@@@@@QAEXXZ

// FUNCTION: SHH 0x1071c0b0 ?Insert@?$THashString@PAUTCharEvent_Sequence@@$0GF@@@QAEXPBDPAUTCharEvent_Sequence@@@Z

// FUNCTION: SHH 0x1071c270 ?Insert@?$THashString@PAUGSound@@$0GF@@@QAEXPBDPAUGSound@@@Z

// FUNCTION: SHH 0x1071c430 ?Insert@?$THashString@PAUTFXHandle@@$0GF@@@QAEXPBDPAUTFXHandle@@@Z

// FUNCTION: SHH 0x107207a0 ??4TCharEventTree@@QAEAAU0@ABU0@@Z
