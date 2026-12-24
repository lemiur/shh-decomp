// include: c:\slayer\PC
#include "StdRtti.h"
#include "InstanceManager.h"
#include "TInstancePropertyTemplate.h"
#include "StdHash.h"
#include "StdHashString.h"
#include "TProperty.h"
#include "StdContainerManager.h"
#include "StdDynArray.hpp"
#include "InstanceProperties.h"
#include "../../GMesh/GMMeshSpec.h"
#include "../IInstancePtr.hpp"
#include "IInstance.h"
#include "StdSequenceOptimizers.hpp"
#include "StdSimple.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "StdTimer.h"
#include "TCine_EventsDef.h"
struct TProperty;
struct TGMMeshSpec;
struct TTypeInfoPrim;
struct TProperty_FlagBit;
struct IInstance;
#include "StdFile.h"
#include "IObject.h"
#include "XMLHeader.h"
// include: c:\slayer\PC\Slayer\standard
TScriptDef* TInstanceManager::sm_pScriptDefRoot = 0;
TScriptDef* TInstanceManager::sm_pScriptDefLast = 0;
THashString<TProperty*, 1513>* TInstanceManager::sm_property = 0;
THash<TScriptDef*>* TInstanceManager::sm_scriptDefLookup = 0;
THashString<TScriptDef*, 237>* TInstanceManager::sm_scriptDefStringLookup = 0;
TArray<TScriptDef*>* TInstanceManager::sm_dAllScriptDef = 0;
TScriptDef* TScriptDef::sm_pScriptDefProp = 0;
int TScriptDef::sm_nPropertyCount = 0;
TProperty* TScriptDef::sm_pPropertyFirst = 0;
// Returns the root of the class definition tree; until the tree is built it heads a flat list.
TScriptDef* TInstanceManager::GetScriptDefRoot() { // FUNCTION: SHH 0x10310ae0
	return sm_pScriptDefRoot;
}

// Appends a class definition to the flat list that ReassembleScriptDefTree later turns into a tree.
void TInstanceManager::AddScriptDef(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10310af0
{
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefLast->m_pScriptDefNextSibling = pScriptDef;
		sm_pScriptDefLast = pScriptDef;
	}
	else
	{
		sm_pScriptDefRoot = pScriptDef;
		sm_pScriptDefLast = pScriptDef;
	}
}
// Creates an instance of the same class with a copy of the original's state; leaks the temporary buffer.
IInstance* TInstanceManager::DuplicateInstance(IInstance* pInstance) { // FUNCTION: SHH 0x10310b30 // Awaiting byte verification of the local scopes.
	IInstance* pDuplicate = CreateInstance(pInstance->GetTypeInfo());

	if (pDuplicate)
	{
		int nSize;

		unsigned char* data = GetInstanceData(pInstance, nSize);

		if (data)
			SetInstanceData(pDuplicate, data, nSize);
	}

	return pDuplicate;
}
// Serializes the instance into a new buffer that the caller must delete; null if no memory file opens.
unsigned char* TInstanceManager::GetInstanceData(IInstance* pInstance, int& nSize) // FUNCTION: SHH 0x10310b90
{


	unsigned char* pReturn = 0;
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);

	if (!StdFile::GetError(fileHandle))
	{
		TArchiveWriteFile aArchive(fileHandle, false);
		pInstance->Serialize(aArchive);

		nSize = StdFile::Length(fileHandle);

		StdFile::MemoryFileGetData(fileHandle, pReturn, (unsigned int&)nSize);
		StdFile::MemoryFileClose(fileHandle);
	}
	return pReturn;
}
// Loads the instance's state from a GetInstanceData buffer; false if the memory file cannot be opened.
bool TInstanceManager::SetInstanceData(IInstance* pInstance, unsigned char* pData, int nSize) // FUNCTION: SHH 0x10310c60
{


	bool bSuccess = false;
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, pData, nSize);

	if (!StdFile::GetError(fileHandle))
	{
		TArchiveReadFile aArchive(fileHandle, false);


		pInstance->Serialize(aArchive);


		bSuccess = true;
		StdFile::MemoryFileClose(fileHandle);
	}
	return bSuccess;
}
// Like GetInstanceData, but stores the class name too, so that the receiver can create the instance.
unsigned char* TInstanceManager::GetInstanceDataForTransmission(IInstance* pInstance, int& nSize) // FUNCTION: SHH 0x10310d10
{


	unsigned char* pReturn = 0;
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);

	if (!StdFile::GetError(fileHandle))
	{
		TArchiveWriteFile aArchive(fileHandle, false);
		aArchive << pInstance;

		nSize = StdFile::Length(fileHandle);

		StdFile::MemoryFileGetData(fileHandle, pReturn, (unsigned int&)nSize);
		StdFile::MemoryFileClose(fileHandle);
	}
	return pReturn;
}
// Creates the instance stored in a GetInstanceDataForTransmission buffer, or returns null.
IInstance* TInstanceManager::CreateInstanceFromTransmissionData(unsigned char* pData, int nSize) // FUNCTION: SHH 0x10310de0
{


	IInstance* pNewInst = 0;
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, pData, nSize);

	if (!StdFile::GetError(fileHandle))
	{




		TArchiveReadFile aArchive(fileHandle, false);

		aArchive << pNewInst;
		StdFile::MemoryFileClose(fileHandle);
	}
	return pNewInst;
}

// Creates an instance of the class with this name; warns and returns null if there is no such class.
IInstance* TInstanceManager::CreateInstance(const char* pszScript) // FUNCTION: SHH 0x10310e90
{

	IInstance* pInstance = 0;
	TScriptDef* pScriptDef = FindScriptDef(pszScript);

	if (pScriptDef)
		pInstance = pScriptDef->CreateInstance();
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to create IInstance - unknown type: %s", pszScript));
	}

	return pInstance;
}
// Creates an instance of this runtime type; returns null for an unknown type, silently for the null type.
IInstance* TInstanceManager::CreateInstance(TTypeInfoPrim nRuntimeID) // FUNCTION: SHH 0x10310f90
{

	IInstance* pInstance = 0;
	TScriptDef* pScriptDef = FindScriptDef(nRuntimeID);

	if (pScriptDef)
	{
		pInstance = pScriptDef->CreateInstance();
	}
	else if (nRuntimeID != TTypeInfoPrim())
	{
		Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", nRuntimeID));
	}


	return pInstance;
}

// Creates an instance of this class. A null definition is not safe: the warning code dereferences it.
IInstance* TInstanceManager::CreateInstance(TScriptDef* pDef) // FUNCTION: SHH 0x103110d0
{
	if (pDef)
		return pDef->CreateInstance();
	else
	{
		if (pDef->GetTypeInfo() != TTypeInfoPrim())
		{
			Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", pDef->GetTypeInfo()));
		}
	}

	return 0;
}

// Callback for ForEachScriptDef: adds every class definition to the array passed as pAppData.
static bool S_GatherAll(TScriptDef* pDef, int depth, void* pAppData) // FUNCTION: SHH 0x10311350 static S_GatherAll
{
	TArray<TScriptDef*>& dAll = *(TArray<TScriptDef*>*)pAppData;
	dAll.Add(pDef);
	return true;
}
// Finds a class definition by name, or returns null. The first call builds the name lookup table.
TScriptDef* TInstanceManager::FindScriptDef(const char* pszScript) // FUNCTION: SHH 0x10311210
{
	if (!sm_scriptDefStringLookup)
	{
		TArray<TScriptDef*> dAll;
		TScriptDef::ForEachScriptDef(S_GatherAll, &dAll, 0, 0);

		sm_scriptDefStringLookup = new THashString<TScriptDef*, 237>(false, dAll.Length());
		for (int i = 0; i < dAll.Length(); ++i)

			sm_scriptDefStringLookup->Insert(dAll[i]->m_szScript, dAll[i]);

	}

	return sm_scriptDefStringLookup->Find(pszScript);
}

// Finds the class, among those derived from the given types, whose name is most like the given text.
TScriptDef* TInstanceManager::FindEstimatedScriptDef(const char* pszScript, const TArray<TTypeInfoPrim>& dTypes) // FUNCTION: SHH 0x10311370
{
	TScriptDef* pBestDef = 0;
	int bestScore = 0;
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->FindEstimatedScriptDef(pszScript, &bestScore, &pBestDef, dTypes);
	}
	return pBestDef;
}

// Builds the table for finding class definitions by runtime type; does nothing if it exists already.
void TInstanceManager::BuildScriptDefLookup() // FUNCTION: SHH 0x103113c0 // Awaiting comparison of allocation and unwind code.
{
	if (!sm_scriptDefLookup)
	{
		sm_scriptDefLookup = new THash<TScriptDef*>(1009);
		if (sm_pScriptDefRoot)
		{
			for (TScriptDef* pDef = sm_pScriptDefRoot; pDef; pDef = pDef->m_pScriptDefNextSibling)
			{
				FillScriptDefLookup(pDef);
			}
		}
	}
}
// Adds a class definition and all definitions below it to the runtime type lookup table.
void TInstanceManager::FillScriptDefLookup(TScriptDef* pDef) // FUNCTION: SHH 0x10311480
{
	sm_scriptDefLookup->Insert(reinterpret_cast<unsigned int>(pDef->GetTypeInfo().m_nID), pDef);
	if (pDef->m_pScriptDefChild)
	{
		for (TScriptDef* pChild = pDef->m_pScriptDefChild; pChild; pChild = pChild->m_pScriptDefNextSibling)
		{
			FillScriptDefLookup(pChild);
		}
	}
}
TScriptDef* TInstanceManager::FindScriptDef(TTypeInfoPrim nRuntimeID) // FUNCTION: SHH 0x103114f0
{
	if (nRuntimeID != TTypeInfoPrim())
	{

		if (!sm_scriptDefLookup)
			BuildScriptDefLookup();


		TScriptDef* pRetVal = sm_scriptDefLookup->Find(reinterpret_cast<unsigned int>(nRuntimeID.m_nID));

		if (pRetVal)
			return pRetVal;


		ASSERTMSG(pRetVal != NULL, TErrorString("Unable to create IInstance - unknown runtime ID: %d", nRuntimeID));
		return 0;
	}
	return 0;
}
// Turns the flat list of class definitions into a tree by their parent names; siblings are sorted by name.
void TInstanceManager::ReassembleScriptDefTree() // FUNCTION: SHH 0x103115e0
{
	for (TScriptDef* pScriptDef = sm_pScriptDefRoot; pScriptDef; pScriptDef = pScriptDef->m_pScriptDefNextSibling)
	{
		if (!pScriptDef->m_pScriptDefParent && pScriptDef->m_szScriptParent[0])
		{
			pScriptDef->m_pScriptDefParent = FindScriptDef(pScriptDef->m_szScriptParent);
			ASSERTMSG(pScriptDef->m_pScriptDefParent, TErrorString("Couldn't find parent '%s' (for class %s)", pScriptDef->m_szScriptParent, pScriptDef->m_szScript));
		}
	}

	TScriptDef* pScriptDefRoot = 0;

	for (TScriptDef* pScriptDef = sm_pScriptDefRoot; pScriptDef; )
	{
		TScriptDef* pScriptDefNext = pScriptDef->m_pScriptDefNextSibling;
		if (pScriptDef->m_pScriptDefParent)
		{
			InsertScriptDef(pScriptDef->m_pScriptDefParent->m_pScriptDefChild, pScriptDef);
		}
		else
		{

			ASSERTMSG(!pScriptDefRoot, TErrorString("There are evidently two scriptdefs that have no parents, thus that may be the 'root'.  Class names are %s and %s", pScriptDefRoot->m_szScript, pScriptDef->m_szScript));
			InsertScriptDef(pScriptDefRoot, pScriptDef);
		}

		pScriptDef = pScriptDefNext;
	}

	sm_pScriptDefRoot = pScriptDefRoot;

	for (sm_pScriptDefLast = sm_pScriptDefRoot; sm_pScriptDefLast; sm_pScriptDefLast = sm_pScriptDefLast->m_pScriptDefNextSibling)
	{
		if (!sm_pScriptDefLast->m_pScriptDefNextSibling)
			break;
	}
}

// Inserts a definition into a list of siblings in alphabetical order, ignoring case. Updates the list's first
// pointer when the new definition goes to the front.
void TInstanceManager::InsertScriptDef(TScriptDef*& pScriptDefFirst, TScriptDef* pScriptDef) // FUNCTION: SHH 0x10311800
{
	pScriptDef->m_pScriptDefNextSibling = 0;

	TScriptDef* pPrev = 0;

	for (TScriptDef* pCur = pScriptDefFirst; pCur; pPrev = pCur, pCur = pCur->m_pScriptDefNextSibling)
	{
		if (StrICmp(pScriptDef->m_szScript, pCur->m_szScript) < 0)
		{
			pScriptDef->m_pScriptDefNextSibling = pCur;
			break;
		}
	}

	if (pPrev)
	{
		pPrev->m_pScriptDefNextSibling = pScriptDef;
	}
	else
	{
		pScriptDefFirst = pScriptDef;
	}
}

// Collects the properties of all classes again; with dynamicsOnly, only those of persistent classes.
void TInstanceManager::UpdateScriptDefProperties(bool dynamicsOnly) // FUNCTION: SHH 0x10311890
{
	delete sm_property;
	sm_property = new THashString<TProperty*, 1513>(false, 2600);
	sm_property->m_hashPointersOnly = true;

	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->UpdateScriptDefProperties(dynamicsOnly);
	}
}



// Releases the properties of every class, together with the table that lets classes share equal properties.
void TInstanceManager::ClearScriptDefProperties() // FUNCTION: SHH 0x10311970 // Awaiting comparison of property cleanup and destruction.
{
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->ClearProperties(true);
	}

	delete sm_property;
	sm_property = 0;

	TScriptDef::ClearAllProperties();
}
// Deletes the classes' default instances; persistent classes and singletons keep theirs unless forced.
void TInstanceManager::ClearDefaultInstances(bool forceDelete) // FUNCTION: SHH 0x103119e0
{
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->ClearDefaultInstances(forceDelete);
	}
}
void TInstanceManager::OnMapUnload() // FUNCTION: SHH 0x10311a10
{
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->OnMapUnload(true);
	}
	if (sm_property && !Mem_DataIsInGlobalHeap(sm_property))
	{
		delete sm_property;
		sm_property = 0;
	}

	else if (sm_property)
	{
		sm_property->OnMapUnload();
	}

	if (sm_scriptDefLookup && !Mem_DataIsInGlobalHeap(sm_scriptDefLookup))
	{
		delete sm_scriptDefLookup;
		sm_scriptDefLookup = 0;
	}

	else if (sm_scriptDefLookup)
	{
		sm_scriptDefLookup->OnMapUnload();
	}






}

// Drops all class data that need not persist; persistent classes get their properties back afterwards.
void TInstanceManager::RemoveNonPersistentData() { // FUNCTION: SHH 0x10311b10
	TTimerManager::PushTimer(__FILE__, __LINE__, "ReleaseMemory");
	Mem_PushCategory("InstanceManager", MEMORYGROUP_PROGRAMMING);




	ClearScriptDefProperties();
	UpdateScriptDefProperties(true);
	ClearDefaultInstances(false);








	Mem_PopCategory("InstanceManager");
	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Shares a property like the overload below, for callers that need not know if an equal one existed.
TProperty* TInstanceManager::ShareProperty(TProperty* pInput) // FUNCTION: SHH 0x10311b80
{
	bool bShared = false;
	return ShareProperty(pInput, bShared);
}

// Returns an equal registered property, or registers this one, copied if static. Flag 0x40 stops sharing.
TProperty* TInstanceManager::ShareProperty(TProperty* pProperty, bool& bShared) // FUNCTION: SHH 0x10311ba0
{
	bShared = false;

	if (!(pProperty->flags & 0x8000))
	{
		pProperty->Register();
	}

	if (pProperty->flags & 0x40)
	{
		if (pProperty->flags & 0x8000)
		{
			pProperty = pProperty->DuplicateProperty();
		}
	}
	else
	{
		TProperty* pFirst = sm_property->Find(pProperty->pszDesc);
		for (TProperty* pNext = pFirst; pNext; pNext = pNext->pHashNext)
		{
			if (pNext->Equals(pProperty, false))
			{
				if (!(pProperty->flags & 0x8000))
				{
					pProperty->Unregister();
				}
				pNext->Register();
				pProperty = pNext;
				bShared = true;
				break;
			}
		}

		if (!bShared)
		{
			if (pProperty->flags & 0x8000)
			{
				pProperty = pProperty->DuplicateProperty();
			}

			if (!pFirst)
			{
				sm_property->Insert(pProperty->pszDesc, pProperty);
			}
			else
			{
				pProperty->pHashNext = pFirst->pHashNext;
				pFirst->pHashNext = pProperty;
			}
		}
	}

	return pProperty;
}














// Records the names of the class and its parent and the instance size, and clears the links, timers and
// counters. Names must be shorter than 40 characters.
TScriptDef::TScriptDef(const char* pszScript, const char* pszScriptParent, unsigned int nScriptSize, int isMultiplayerInstance) // FUNCTION: SHH 0x10311ce0
{
	ASSERT(StrLen(pszScript) < sizeof(m_szScript));
	StrCpy(m_szScript, pszScript);
	if (pszScriptParent)
		StrCpy(m_szScriptParent, pszScriptParent);
	else
		m_szScriptParent[0] = 0;

	m_nScriptSize = nScriptSize;
	m_treeDepth = 0;
	m_spawnCount = 0;
	m_disabledByGameMode = false;
	m_initInLevelTime = 0.0f;
	m_initTime = 0.0f;
	m_initCount = 0;
	m_fileBytes = 0;
	m_fileCount = 0;
	m_memFrees = 0;
	m_memAllocs = 0;
	m_pScriptDefParent = 0;
	m_pScriptDefNextSibling = 0;
	m_pScriptDefChild = 0;
	m_isMultiplayerInstance = isMultiplayerInstance;
	m_pInstanceDefault = 0;
	m_bMayContainPropertyInstances = false;
	m_bIsPersistent = false;
}

















// Empty: default instances and properties are released by ClearDefaultInstances and ClearProperties, not here.
TScriptDef::~TScriptDef() // FUNCTION: SHH 0x10311f00
{















}


static TScriptDef* dScriptStack[16];
static unsigned __int64 dClockStack[16];
static unsigned __int64 dRemoveClocks[16];
static int nClockStack = 0;
// Adds the allocations and frees since the last call to a class (if any); the load counters are always 0.
static void L_AssignFileStats(TScriptDef* pDef) // FUNCTION: SHH 0x10312020 static L_AssignFileStats
{
	if (pDef)
	{
		pDef->m_fileBytes += *IStandard->base.m_memBytesLoaded_2;
		pDef->m_fileCount += *IStandard->base.m_memAtomsLoaded_2;
		pDef->m_memAllocs += *IStandard->base.m_memAllocs;
		pDef->m_memFrees += *IStandard->base.m_memFrees;
	}
	*IStandard->base.m_memBytesLoaded_2 = 0;
	*IStandard->base.m_memAtomsLoaded_2 = 0;
	*IStandard->base.m_memAllocs = 0;
	*IStandard->base.m_memFrees = 0;
}
// Starts timing the Init of one instance; nested timings are later subtracted from the outer ones.
void TScriptDef::Begin_Init() // FUNCTION: SHH 0x10311f90
{
	L_AssignFileStats(nClockStack ? dScriptStack[nClockStack - 1] : 0);
	dScriptStack[nClockStack] = this;
	dRemoveClocks[nClockStack] = 0;
	dClockStack[nClockStack] = TTimerManager::GetClocks();
	nClockStack++;
}
// Stops the Init timer, adds the time in ms without nested timings to the class total, and counts the Init.
void TScriptDef::EndTime_Init() // FUNCTION: SHH 0x103120e0
{
	L_AssignFileStats(dScriptStack[nClockStack - 1]);
	m_initCount++;
	nClockStack--;
	__int64 deltaClocks = TTimerManager::GetClocks() - dClockStack[nClockStack];
	m_initTime += TTimerManager::ConvertClocksToMs(deltaClocks - dRemoveClocks[nClockStack]);
	for (int i = 0; i < nClockStack; i++)
		dRemoveClocks[i] += deltaClocks;
}
// Starts timing the init-in-level step of one instance; works like Begin_Init.
void TScriptDef::Begin_InitInLevel() // FUNCTION: SHH 0x103121c0
{
	L_AssignFileStats(nClockStack ? dScriptStack[nClockStack - 1] : 0);
	dScriptStack[nClockStack] = this;
	dRemoveClocks[nClockStack] = 0;
	dClockStack[nClockStack] = TTimerManager::GetClocks();
	nClockStack++;
}
// Stops the init-in-level timer and adds the time in ms, without nested timings, to the class total.
void TScriptDef::EndTime_InitInLevel() // FUNCTION: SHH 0x10312250
{
	L_AssignFileStats(dScriptStack[nClockStack - 1]);
	nClockStack--;
	__int64 deltaClocks = TTimerManager::GetClocks() - dClockStack[nClockStack];
	m_initInLevelTime += TTimerManager::ConvertClocksToMs(deltaClocks - dRemoveClocks[nClockStack]);
	for (int i = 0; i < nClockStack; i++)
		dRemoveClocks[i] += deltaClocks;
}
static bool AccumInitTimers(TScriptDef* pDef, int depth, void* pData);
static int SortInitTimers(TScriptDef* const* a, TScriptDef* const* b);
void TScriptDef::LogInitTimers() // FUNCTION: SHH 0x10312320
{
	TArray<TScriptDef*> dTimerInfo;
	ForEachScriptDef(AccumInitTimers, &dTimerInfo, 0, 0);
	dTimerInfo.Sort(SortInitTimers);
	float fTotalInit = 0.0f;
	float fTotalInitInLevel = 0.0f;
	for (int i = 0; i < dTimerInfo.Length(); ++i)
	{
		fTotalInit += dTimerInfo[i]->m_initTime;
		fTotalInitInLevel += dTimerInfo[i]->m_initInLevelTime;
	}
	Log(TString("================================"));
	Log(TString(" INIT TIME"));
	Log(TString("================================"));
	Log(TString("Total init time          : %6.3f", fTotalInit * 0.001f));
	Log(TString("Total init-in-level time : %6.3f", fTotalInitInLevel * 0.001f));
	Log(TString("================================"));
	Log(TString("                                                                          -Total-        -Average-   "));
	Log(TString("  Class(count)                        Alloc Free   File# LoadK BytPr   Init   IILvl    Init   IILvl   Prcnt"));
	Log(TString("  ---------------------------         ----- -----  ----- ----- ----- | ------ ------ | ------ ------ | -----"));
	for (int i = 0; i < dTimerInfo.Length(); ++i)
	{
		TString display("%s(%d)", dTimerInfo[i]->m_szScript, dTimerInfo[i]->m_initCount);
		Log(TString("  %-34s  %5d %5d %6d %4dk %5d |%6.3f %6.3f  | %6.3f %6.3f | %5.3f", *display, dTimerInfo[i]->m_memAllocs, dTimerInfo[i]->m_memFrees, dTimerInfo[i]->m_fileCount, dTimerInfo[i]->m_fileBytes >> 10, dTimerInfo[i]->m_fileCount ? dTimerInfo[i]->m_fileBytes / dTimerInfo[i]->m_fileCount : 0, dTimerInfo[i]->m_initTime * 0.001f, dTimerInfo[i]->m_initInLevelTime * 0.001f, (dTimerInfo[i]->m_initTime * 0.001f) / (float)dTimerInfo[i]->m_initCount, (dTimerInfo[i]->m_initInLevelTime * 0.001f) / (float)dTimerInfo[i]->m_initCount, (dTimerInfo[i]->m_initInLevelTime + dTimerInfo[i]->m_initTime) / (fTotalInit + fTotalInitInLevel)));
	}
	Log(TString("================================"));
	Log(TString("================================"));
}
static bool AccumInitTimers(TScriptDef* pDef, int depth, void* pData) // FUNCTION: SHH 0x10312e70 static AccumInitTimers
{
	TArray<TScriptDef*>* pList = (TArray<TScriptDef*>*)pData;
	if (pDef->m_initCount)
		pList->Add(pDef);
	return true;
}
static int SortInitTimers(TScriptDef* const* a, TScriptDef* const* b) // FUNCTION: SHH 0x10312ea0 static SortInitTimers
{
	float totalA = (*a)->m_initTime + (*a)->m_initInLevelTime;
	float totalB = (*b)->m_initTime + (*b)->m_initInLevelTime;
	if (totalA > totalB)
		return -1;
	if (totalA < totalB)
		return 1;
	return 0;
}









// Scores how much the class name looks like the given text, ignoring case. Leading characters that match give
// 15 points each. From the first mismatch on, a character scores 3, 2 or 1 points for each time the name has it
// 0, 1 or 2 positions away. The first character is never compared.
int TScriptDef::NameMatchScore(const char* pszScript) // FUNCTION: SHH 0x10312f20
{
	TString myName(static_cast<const char*>(m_szScript));
	TString testName(pszScript);
	myName.ToLower();
	testName.ToLower();

	int score = 0;
	bool bInSynch = true;

	for (int n = 1; n < testName.Length(); n++)
	{
		if (bInSynch && n < myName.Length() && myName[n] == testName[n])
			score += 15;
		else
			bInSynch = false;

		if (!bInSynch)
		{
			for (int i = 1, end = myName.Length(); i < end; i++)
			{
				if (myName[i] == testName[n])
				{
					int diff = i - n;
					if (diff < 0)
						diff *= -1;
					if (diff < 4)
						score += 3 - diff;
				}
			}
		}
	}

	return score;
}
// Updates the best name match with this class (if its type is allowed), its children and later siblings.
void TScriptDef::FindEstimatedScriptDef(const char* pszScript, int* pBestScore, TScriptDef** pBestDef, const TArray<TTypeInfoPrim>& dTypes) // FUNCTION: SHH 0x10313090
{
	bool bMatchType = false;

	for (TScriptDef* pDef = this; pDef; pDef = pDef->m_pScriptDefParent)
	{
		for (int n = 0; n < dTypes.Length(); n++)
		{
			if (dTypes[n] == pDef->GetTypeInfo())
				bMatchType = true;
		}
	}

	if (bMatchType)
	{
		int score = NameMatchScore(pszScript);
		if (score > *pBestScore)
		{
			*pBestScore = score;
			*pBestDef = this;
		}
	}

	if (m_pScriptDefChild)
		m_pScriptDefChild->FindEstimatedScriptDef(pszScript, pBestScore, pBestDef, dTypes);

	if (m_pScriptDefNextSibling)
		m_pScriptDefNextSibling->FindEstimatedScriptDef(pszScript, pBestScore, pBestDef, dTypes);
}
void TScriptDef::RemoveNonPersistentData() // FUNCTION: SHH 0x103131d0
{
	if (!m_bIsPersistent)

		ClearProperties(false);


	if (m_pScriptDefNextSibling)

		m_pScriptDefNextSibling->RemoveNonPersistentData();


	if (m_pScriptDefChild)

		m_pScriptDefChild->RemoveNonPersistentData();


	delete sm_property;
	sm_property = 0;
}
bool TScriptDef::ForEachScriptDef(bool (*callback)(TScriptDef*, int, void*), void* pAppData, TScriptDef* pRoot, int depth) // FUNCTION: SHH 0x10313290
{
	if (sm_dAllScriptDef)
	{
		ASSERT(!pRoot || pRoot == GetScriptDefRoot());
		int count = sm_dAllScriptDef->Length();
		TScriptDef** pData = sm_dAllScriptDef->Begin();
		while (count)
		{
			TScriptDef* pEntry = *pData;
			if (!pEntry->m_disabledByGameMode && !callback(*pData, pEntry->m_treeDepth, pAppData))
				return false;
			pData++;
			count--;
		}
		return true;
	}
	else if (!pRoot)
	{
		TArray<TScriptDef*> dAll;
		ForEachScriptDef(S_GatherAll, &dAll, GetScriptDefRoot(), 0);
		sm_dAllScriptDef = new TArray<TScriptDef*>();
		*sm_dAllScriptDef = dAll;
		return ForEachScriptDef(callback, pAppData, 0, 0);
	}

	pRoot->m_treeDepth = depth;




	ASSERT(pRoot);
	if (!pRoot->m_disabledByGameMode && !callback(pRoot, depth, pAppData))
		return false;

	if (pRoot->m_pScriptDefChild)
		ForEachScriptDef(callback, pAppData, pRoot->m_pScriptDefChild, depth + 1);

	if (pRoot->m_pScriptDefNextSibling)
		ForEachScriptDef(callback, pAppData, pRoot->m_pScriptDefNextSibling, depth);

	return true;
}

// Finds a class by name among this definition, its later siblings and everything below them, or null.
TScriptDef* TScriptDef::Find(const char* pszScript) // FUNCTION: SHH 0x10313500
{

	for (TScriptDef* pDef = this; pDef; pDef = pDef->m_pScriptDefNextSibling)
	{
		if (StrICmp(pDef->m_szScript, pszScript) == 0)
			return pDef;

		if (pDef->m_pScriptDefChild)
		{
			TScriptDef* pFound = pDef->m_pScriptDefChild->Find(pszScript);
			if (pFound)
				return pFound;
		}
	}
	return 0;






















}
// Finds a class by runtime type in this definition, its later siblings and everything below them, or null.
TScriptDef* TScriptDef::Find(TTypeInfoPrim nRuntimeID) // FUNCTION: SHH 0x10313590
{

	for (TScriptDef* pDef = this; pDef; pDef = pDef->m_pScriptDefNextSibling)
	{
		if (pDef->GetTypeInfo() == nRuntimeID)
			return pDef;

		if (pDef->m_pScriptDefChild)
		{
			TScriptDef* pFound = pDef->m_pScriptDefChild->Find(nRuntimeID);
			if (pFound)
				return pFound;
		}
	}
	return 0;




















}

// Returns how many properties have been added so far, over all classes; the count is never reset.
int TScriptDef::GetPropertyCount() { // FUNCTION: SHH 0x10313640
	return sm_nPropertyCount;
}
// Collects this class's properties from its default instance, then does the same for siblings and children.
void TScriptDef::UpdateScriptDefProperties(bool dynamicsOnly) // FUNCTION: SHH 0x10313650
{
	bool create = false;
	if (!m_disabledByGameMode)
	{
		if (dynamicsOnly)
		{
			create = m_bIsPersistent;
		}
		else
		{
			create = true;
			m_pInstanceDefault = CreateDefaultInstance();
			if (m_pInstanceDefault->managerFlags & MANAGERFLAG_SINGLETON)
				m_spawnCount++;
		}
	}

	if (create)
	{
		UpdateProperties(m_pInstanceDefault);
		m_pInstanceDefault->Script_Setup();

		bool bValid = false;
		TArray<TProperty*>& aPropertyArray = GetPropertyArray();
		for (int ii = 0, nTotal = aPropertyArray.Length(); ii < nTotal; ii++)
		{
			TProperty* pProperty = aPropertyArray.At(ii);
			if (StrCmp(pProperty->pszDesc, "ID") == 0)
			{
				bValid = true;
				break;
			}
		}








		ASSERTMSG(bValid, TString("Invalid property serialization for %s!  IInstance::Prop_Serialize() was not called.", m_szScript));
	}



























	if (m_pScriptDefNextSibling)
		m_pScriptDefNextSibling->UpdateScriptDefProperties(dynamicsOnly);

	if (m_pScriptDefChild)
		m_pScriptDefChild->UpdateScriptDefProperties(dynamicsOnly);
}
// Drops the properties if the default instance has a different definition; can include siblings and children.
void TScriptDef::OnMapUnload(bool bRecursive) // FUNCTION: SHH 0x103138a0
{
	if (m_pInstanceDefault->GetScriptDef() != this)

		ClearProperties(bRecursive);


	if (bRecursive)
	{

		if (m_pScriptDefNextSibling)

			m_pScriptDefNextSibling->OnMapUnload(bRecursive);


		if (m_pScriptDefChild)

			m_pScriptDefChild->OnMapUnload(bRecursive);
	}

}
// Releases this class's properties and, when recursive, those of its later siblings and children.
void TScriptDef::ClearProperties(bool bRecursive) // FUNCTION: SHH 0x10313950
{
	m_aPropertyStack.Reset();
	TProperty::UnregisterPropertyArray(m_aPropertyArray);
	m_aPropertyArray.Reset();

	if (bRecursive)
	{

		if (m_pScriptDefNextSibling)

			m_pScriptDefNextSibling->ClearProperties(true);


		if (m_pScriptDefChild)

			m_pScriptDefChild->ClearProperties(true);
	}

}
void TScriptDef::ClearDefaultInstances(bool forceDelete) // FUNCTION: SHH 0x103139f0
{
	if (forceDelete || (!m_bIsPersistent && m_pInstanceDefault && !(m_pInstanceDefault->managerFlags & MANAGERFLAG_SINGLETON)))
	{
		delete m_pInstanceDefault;
		m_pInstanceDefault = 0;
	}


	if (m_pScriptDefNextSibling)

		m_pScriptDefNextSibling->ClearDefaultInstances(forceDelete);


	if (m_pScriptDefChild)

		m_pScriptDefChild->ClearDefaultInstances(forceDelete);

}

// Returns the instance that holds the class's default property values; null before creation or after deletion.
IInstance* TScriptDef::GetDefaultInstance() { // FUNCTION: SHH 0x10313ad0
	return m_pInstanceDefault;
}

// Unregisters every property on the global list until none is left, however many classes share it.
void TScriptDef::ClearAllProperties() // FUNCTION: SHH 0x10313af0
{
	while (GetFirstInstanceProperty())
	{
		TProperty* pNext = 0;
		for (TProperty* pProperty = GetFirstInstanceProperty(); pProperty; pProperty = pNext)
		{
			pNext = pProperty->m_pPropertyNext;
			pProperty->Unregister();
		}
	}
}
// Appends an object to this class's list of objects; it must not be on such a list yet.
void TScriptDef::Object_Add(IObject* pObject) // FUNCTION: SHH 0x10313b40
{


	ASSERT(!pObject->m_pObjectPrev);
	ASSERT(!pObject->m_pObjectNext);

	if (!m_pObjectFirst)
		m_pObjectFirst = pObject;

	if (m_pObjectLast)
	{
		m_pObjectLast->m_pObjectNext = pObject;
		pObject->m_pObjectPrev = m_pObjectLast;
	}

	m_pObjectLast = pObject;
}
// Unlinks an object from this class's list of objects.
void TScriptDef::Object_Remove(IObject* pObject) // FUNCTION: SHH 0x10313c10
{

	if (m_pObjectFirst == pObject)
	{
		m_pObjectFirst = pObject->m_pObjectNext;
	}

	if (m_pObjectLast == pObject)
	{
		m_pObjectLast = pObject->m_pObjectPrev;
	}

	if (pObject->m_pObjectNext)
	{
		pObject->m_pObjectNext->m_pObjectPrev = pObject->m_pObjectPrev;
	}

	if (pObject->m_pObjectPrev)
	{
		pObject->m_pObjectPrev->m_pObjectNext = pObject->m_pObjectNext;
	}

	pObject->m_pObjectNext = 0;
	pObject->m_pObjectPrev = 0;
}

// Appends the objects of this class and of all derived classes to the array; ignores bIncludeChildren.
void TScriptDef::Object_QueryList(TArray<IObject *>& aObjectList, bool bIncludeChildren) // FUNCTION: SHH 0x10313cb0
{
	enum { MAX_SCRIPTDEF = 256 };
	TScriptDef* dStack[MAX_SCRIPTDEF];
	int nStack = 0;

	dStack[nStack++] = this;

	while (nStack)
	{
		TScriptDef* pDef = dStack[--nStack];
		for (IObject* pObject = pDef->m_pObjectFirst; pObject; pObject = pObject->m_pObjectNext)
			aObjectList.Add(pObject);

		for (TScriptDef* pScriptDef = pDef->m_pScriptDefChild; pScriptDef; pScriptDef = pScriptDef->m_pScriptDefNextSibling)
		{
			dStack[nStack++] = pScriptDef;


			ASSERT(nStack < MAX_SCRIPTDEF);
		}
	}
}

// Starts property definition: until Prop_UndefineType, new properties go to this class.
void TScriptDef::Prop_DefineType(void* aPropertyDataPtr) { // FUNCTION: SHH 0x10313df0
	sm_pScriptDefProp = this;
	TPropertySystem::Prop_DefineType(aPropertyDataPtr);
}

// Ends the property definition that Prop_DefineType started.
void TScriptDef::Prop_UndefineType() // FUNCTION: SHH 0x10313e20
{
	TPropertySystem::Prop_UndefineType();
	sm_pScriptDefProp = 0;
}
// Not usable: it aborts at once, and the code behind the abort only walks the properties, printing nothing.
void TScriptDef::Prop_Log(int indent, const TProperty* pProperty, void* aPropertyDataPtr) // FUNCTION: SHH 0x10313e40
{
	Abort("!?!?");

	if (pProperty && pProperty->maxItem)
	{
		if (pProperty->GetListLength(aPropertyDataPtr))
			aPropertyDataPtr = reinterpret_cast<TArray<char>*>(static_cast<char*>(aPropertyDataPtr) + pProperty->offset)->Begin();
		else
			return;
	}

	if (!pProperty)
		return;

	TArray<TProperty*>* pChildren = const_cast<TProperty*>(pProperty)->GetChildren();
	if (pChildren)
	{
		const TProperty_Controller* pController = rtti_cast<const TProperty_Controller>(pProperty);
		if (pController)
		{
			for (int i = 0; i < pChildren->Length(); i++)
			{
				void* aPropertyDataPtr = 0;
				if (pController->dControllerHandlers[i].aConstructor)
					aPropertyDataPtr = pController->dControllerHandlers[i].aConstructor();

				Prop_Log(indent + 1, (*pChildren)[i], aPropertyDataPtr);

				if (aPropertyDataPtr && pController->dControllerHandlers[i].aDestructor)
					pController->dControllerHandlers[i].aDestructor(aPropertyDataPtr);
			}
		}
		else
		{
			for (int i = 0; i < pChildren->Length(); i++)
				Prop_Log(indent + 1, (*pChildren)[i], aPropertyDataPtr);
		}
	}
}




















// Returns the name under which the class was registered.
const char* TScriptDef::GetScriptName() { // FUNCTION: SHH 0x10314070
	return m_szScript;
}

// Returns a property shared with other classes when an equal one exists, instead of always making a copy.
TProperty* TScriptDef::DuplicateProperty(TProperty* pProperty) { // FUNCTION: SHH 0x10314090
	return ShareProperty(pProperty);
}
// Adds and counts a property, and notes when the class contains a reference to another instance.
bool TScriptDef::Prop_StandardPropertyAddData(TProperty*& pProperty, void* pItemData) // FUNCTION: SHH 0x103140b0
{
	switch (pProperty->GetPropType())
	{
	case 0x17: // the Instance property type (TInstancePropertyTemplate.h)

		GetWorkingScriptDef()->m_bMayContainPropertyInstances = true;
		break;
	}



	sm_nPropertyCount++;
	return TPropertySystem::Prop_StandardPropertyAddData(pProperty, pItemData);
}

// Returns the class whose properties are being defined at the moment, or this one if there is none.
TScriptDef* TScriptDef::GetWorkingScriptDef() { // FUNCTION: SHH 0x10314120
	return sm_pScriptDefProp ? sm_pScriptDefProp : this;
}

// Returns the stack of open property containers of the class being defined.
TArray<TPropertyInstanceInfo>& TScriptDef::GetPropertyStack() { // FUNCTION: SHH 0x10314150
	return GetWorkingScriptDef()->m_aPropertyStack;
}

// Returns the definition of the parent class, or null for the root class.
TPropertySystem* TScriptDef::GetParentPropertySystem() { // FUNCTION: SHH 0x10314170
	return m_pScriptDefParent;
}

// Returns the top-level properties of the class being defined, or of this class.
TArray<TProperty *>& TScriptDef::GetPropertyArray() { // FUNCTION: SHH 0x10314190
	return GetWorkingScriptDef()->m_aPropertyArray;
}

// Returns the head of the global list of registered properties, for use without a class definition.
TProperty* TScriptDef::GetFirstInstanceProperty() { // FUNCTION: SHH 0x103141b0
	return sm_pPropertyFirst;
}

// Returns the head of the global list of registered properties; one list serves all classes.
TProperty* TScriptDef::GetFirstProperty() { // FUNCTION: SHH 0x103141c0
	return sm_pPropertyFirst;
}

// Replaces the head of the global list of registered properties.
void TScriptDef::SetFirstProperty(TProperty* pProperty) { // FUNCTION: SHH 0x103141d0
	sm_pPropertyFirst = pProperty;
}

// True once the static start-up parameters exist: empty drop-down lists then no longer assert.
bool TScriptDef::IgnoreDropListAsserts() { // FUNCTION: SHH 0x103141f0 // Awaiting byte verification of the pointer-to-bool conversion.
	return static_cast<bool>(IStandard->base.pIF->pStaticParams);
}

// Adds a property for a transform matrix.
TProperty* TScriptDef::Prop_AddTfmInst(const char* pFieldName, TMatrix4& matrix, unsigned short flags) // FUNCTION: SHH 0x10314210 // Retail expands the transform-property destructor inline.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_TransformInstance aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &matrix, pFieldName, flags, 0);
	return pProperty;
}

// Adds a property for a list of transform matrices, with nMaxItems as the item limit.
TProperty* TScriptDef::Prop_AddTfmInstList(const char* pFieldName, TArray<TMatrix4>& matrix, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10314350 // Retail expands the transform-property destructor inline.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_TransformInstance aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &matrix, pFieldName, flags, nMaxItems);
	return pProperty;
}

// Adds a property for an instance of the given types. bID only affects how it is compared or replaced.
TProperty* TScriptDef::Prop_AddInst__(const char* pFieldName, int& field, bool bID, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x10314490
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Instance aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Instance*>(pProperty)->SetConstraints(aRuntimeIDList, bID);
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

// Adds a property for a list of instances of the given types. bID only affects comparing or replacing them.
TProperty* TScriptDef::Prop_AddInstList__(const char* pFieldName, TArray<int>& field, bool bID, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x10314610
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Instance aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Instance*>(pProperty)->SetConstraints(aRuntimeIDList, bID);
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// Adds a class property with no allowed classes: any class set by name turns into the undefined class.
TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags) // FUNCTION: SHH 0x10314790
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	return Prop_AddClass(pFieldName, field, flags, aRuntimeIDList);
}

// Adds a property whose value is a class, with one allowed class.
TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, TTypeInfoPrim typeInfo) // FUNCTION: SHH 0x10314810
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	aRuntimeIDList.Add(typeInfo);
	return Prop_AddClass(pFieldName, field, flags, aRuntimeIDList);
}


// Adds a class list property with no allowed classes: any class set by name turns into the undefined class.
TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10314890
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	return Prop_AddClassList(pFieldName, field, nMaxItems, flags, aRuntimeIDList);
}

// Adds a property for a list of classes, with one allowed class.
TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, TTypeInfoPrim typeInfo) // FUNCTION: SHH 0x10314910
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	aRuntimeIDList.Add(typeInfo);
	return Prop_AddClassList(pFieldName, field, nMaxItems, flags, aRuntimeIDList);
}

// Adds a property whose value is a class from the given list. With an empty list, any class set by name is
// rejected and becomes the undefined class.
TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x103149a0
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Class aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Class*>(pProperty)->SetConstraints(aRuntimeIDList);
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

// Adds a property for a list of classes, each of them from the given list of allowed classes.
TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList) // FUNCTION: SHH 0x10314b00
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Class aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Class*>(pProperty)->SetConstraints(aRuntimeIDList);
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// Adds a property for a model file (.mdl) below the given path.
TProperty* TScriptDef::Prop_AddMesh(const char* pFieldName, const char* pszPath, TGMMeshSpec& field, unsigned short flags) // FUNCTION: SHH 0x10314c60 // The mesh-property constructor and destructor boundaries differ.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Mesh aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Mesh*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Mesh*>(pProperty)->pszInitialFolder = "";
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

// Adds a property for a list of model files (.mdl) below the given path.
TProperty* TScriptDef::Prop_AddMeshList(const char* pFieldName, const char* pszPath, TArray<TGMMeshSpec>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10314dd0 // The mesh-property constructor and destructor boundaries differ.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Mesh aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Mesh*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Mesh*>(pProperty)->pszInitialFolder = "";
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// Adds a property for a map's model file; unlike other mesh properties, its file is never remapped.
TProperty* TScriptDef::Prop_AddMapMesh(const char* pFieldName, const char* pszPath, TGMMeshSpec& field, unsigned short flags) // FUNCTION: SHH 0x10314f40 // The map-mesh property constructor and destructor boundaries differ.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_MapMesh aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_MapMesh*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_MapMesh*>(pProperty)->pszInitialFolder = "";
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

// Adds a property for a sound bank file (.xsb), with a path and an initial folder.
TProperty* TScriptDef::Prop_AddSnd(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags) // FUNCTION: SHH 0x103150c0 // The sound-property constructor and destructor boundaries differ.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Sound aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Sound*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Sound*>(pProperty)->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

// Adds a property for a list of sound bank files (.xsb), with a path and an initial folder.
TProperty* TScriptDef::Prop_AddSndList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10315220 // The sound-property constructor and destructor boundaries differ.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Sound aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Sound*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Sound*>(pProperty)->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// Adds a property for a music file (.mp3), with a path and an initial folder.
TProperty* TScriptDef::Prop_AddMusic(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags) // FUNCTION: SHH 0x10315380 // The music-property constructor and destructor boundaries differ.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Music aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Music*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Music*>(pProperty)->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

// Adds a property for a list of music files (.mp3), with a path and an initial folder.
TProperty* TScriptDef::Prop_AddMusicList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x103154e0 // The music-property constructor and destructor boundaries differ.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Music aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Music*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_Music*>(pProperty)->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// Adds a property for a resource file with the given extension, stored as a string.
TProperty* TScriptDef::Prop_AddRes(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TString& field, unsigned short flags) // FUNCTION: SHH 0x10315640 // The resource-string property cleanup differs.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_ResourceString aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszInitialFolder = pszInitialFolder;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszExt = pszExt;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

// Adds a property for a list of resource files with the given extension, stored as strings.
TProperty* TScriptDef::Prop_AddResList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TArray<TString>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x103157a0 // The resource-string property cleanup differs.
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_ResourceString aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszPath = pszPath;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszInitialFolder = pszInitialFolder;
	static_cast<TInstanceProperty_ResourceString*>(pProperty)->pszExt = pszExt;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// Adds a property that names a scene component of one type, such as a sector, a light or a model.
TProperty* TScriptDef::Prop_AddComp(const char* pFieldName, TString& field, unsigned short flags, ESceneComponentType eSceneComponentType) // FUNCTION: SHH 0x10315900
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Component aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Component*>(pProperty)->m_eSceneComponentType = eSceneComponentType;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

// Adds a property for a list of names of scene components of one type.
TProperty* TScriptDef::Prop_AddCompList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, ESceneComponentType eSceneComponentType) // FUNCTION: SHH 0x10315a40
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_Component aProperty;
	TProperty* pProperty = &aProperty;
	static_cast<TInstanceProperty_Component*>(pProperty)->m_eSceneComponentType = eSceneComponentType;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// Adds a property of the type "Path Node Groups", stored as an integer. It cannot be set from text.
TProperty* TScriptDef::Prop_AddPNG(const char* pFieldName, int& field, unsigned short flags) // FUNCTION: SHH 0x10315b90
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_PathNodeGroups aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}

// Adds a list property of the type "Path Node Groups", with integer items. They cannot be set from text.
TProperty* TScriptDef::Prop_AddPNGList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x10315cd0
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TInstanceProperty_PathNodeGroups aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems);
	return pProperty;
}

// Adds one bit to the open flags property, or returns the existing bit if that property is a shared one.
TProperty* TScriptDef::Prop_AddFlgBit(const char* pFieldName, unsigned int& field, unsigned short flags, unsigned int nMask) // FUNCTION: SHH 0x10315e10
{
	if (m_ignoreFlagAdds)
	{
		ASSERT(m_flagsQuickProp);
		return verify_cast<TProperty_Flags>(m_flagsQuickProp)->dBitList[m_flagsQuickIdx++];
	}
	return TPropertySystem::Prop_AddFlgBit(pFieldName, field, flags, nMask);
}

// Opens a flags property. If an equal one was shared, the bits that follow are looked up instead of added.
TProperty* TScriptDef::Prop_AddFlg_Begin_(const char* pFieldName, unsigned int& field, unsigned short flags, const char* pFile, int line) // FUNCTION: SHH 0x10315f00
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TProperty_Flags aProperty(pFile, line);
	TProperty* pProperty = &aProperty;
	if (Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0))
	{
		GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, Prop_GetBeginOffset()));
		m_ignoreFlagAdds = false;
	}
	else
	{
		m_ignoreFlagAdds = true;
		m_flagsQuickProp = pProperty;
		m_flagsQuickIdx = 0;
	}
	return pProperty;
}

// Opens a property for a list of flag fields. If an equal one was shared, the bits that follow are looked up
// instead of added.
TProperty* TScriptDef::Prop_AddFlgList_Begin_(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, const char* pFile, int line) // FUNCTION: SHH 0x10316110
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TProperty_Flags aProperty(pFile, line);
	TProperty* pProperty = &aProperty;
	if (Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems))
	{
		GetPropertyStack().Push(TPropertyInstanceInfo(pProperty, Prop_GetBeginOffset()));
		m_ignoreFlagAdds = false;
	}
	else
	{
		m_ignoreFlagAdds = true;
		m_flagsQuickProp = pProperty;
		m_flagsQuickIdx = 0;
	}
	return pProperty;
}


// Closes a flags property. A shared one was never opened, so there is nothing to close in that case.
void TScriptDef::Prop_AddFlg_End() // FUNCTION: SHH 0x10316320
{
	if (!m_ignoreFlagAdds)
	{
		TPropertySystem::Prop_AddFlg_End();
	}
}



























































































// Start-up: sets up the cinematic events, builds the class tree, and creates every class's default instance and
// properties.
extern "C" void Inst_Init() // FUNCTION: SHH 0x10316350
{
	Mem_PushCategory("InstanceManager", MEMORYGROUP_PROGRAMMING);
	TCine_Event::Init();
	TInstanceManager::ReassembleScriptDefTree();
	TInstanceManager::UpdateScriptDefProperties(false);
	Mem_PopCategory("InstanceManager");
}
// Shutdown: releases the cinematic events, all class properties and all default instances.
extern "C" void Inst_Term() // FUNCTION: SHH 0x10316390
{
	TCine_Event::ReleaseEventMap();
	TCine_Event::Deinit();
	TInstanceManager::ClearScriptDefProperties();
	TInstanceManager::ClearDefaultInstances(true);
}

// FUNCTION: SHH 0x10317ac0 ?GetTypeInfo@TInstanceProperty_TransformInstance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10317af0 ?IsTypeOf@TInstanceProperty_TransformInstance@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10317b70 ?GetParentTypeInfo@TInstanceProperty_TransformInstance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10317ba0 ?GetTypeName@TInstanceProperty_TransformInstance@@UAEPBDXZ
// FUNCTION: SHH 0x10317bc0 ?NewProperty@TInstanceProperty_TransformInstance@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10317cb0 ?GetPropTypeName@TInstanceProperty_TransformInstance@@UBEPBDXZ
// FUNCTION: SHH 0x10317cd0 ?GetPropType@TInstanceProperty_TransformInstance@@UBEIXZ
// FUNCTION: SHH 0x10317cf0 ??_ETInstanceProperty_TransformInstance@@UAEPAXI@Z
// FUNCTION: SHH 0x10317d40 ??1TInstanceProperty_TransformInstance@@UAE@XZ
// FUNCTION: SHH 0x10317d70 ?GetTypeInfo@TInstanceProperty_Instance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10317da0 ?IsTypeOf@TInstanceProperty_Instance@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10317e20 ?GetParentTypeInfo@TInstanceProperty_Instance@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10317e50 ?GetTypeName@TInstanceProperty_Instance@@UAEPBDXZ
// FUNCTION: SHH 0x10317e70 ??0TInstanceProperty_Instance@@QAE@XZ
// FUNCTION: SHH 0x10317f10 ??1TInstanceProperty_Instance@@UAE@XZ
// FUNCTION: SHH 0x10317f80 ?GetPropTypeName@TInstanceProperty_Instance@@UBEPBDXZ
// FUNCTION: SHH 0x10317fa0 ?GetPropType@TInstanceProperty_Instance@@UBEIXZ
// FUNCTION: SHH 0x10317fc0 ?GetUninitValue@TInstanceProperty_Instance@@UBE?AU?$IInstancePtr@UIInstance@@@@XZ
// FUNCTION: SHH 0x10318030 ??_GTInstanceProperty_Instance@@UAEPAXI@Z
// FUNCTION: SHH 0x103180c0 ??1?$TPropertyTemplateValue@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x103180e0 ??_G?$TPropertyTemplateValue@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10318120 ??_G?$TPropertyValueTemplate@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10318160 ??0TInstanceProperty_Class@@QAE@XZ
// FUNCTION: SHH 0x10318210 ?GetTypeInfo@TInstanceProperty_Class@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10318240 ?IsTypeOf@TInstanceProperty_Class@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x103182c0 ?GetParentTypeInfo@TInstanceProperty_Class@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103182f0 ?GetTypeName@TInstanceProperty_Class@@UAEPBDXZ
// FUNCTION: SHH 0x10318310 ??1TInstanceProperty_Class@@UAE@XZ
// FUNCTION: SHH 0x10318380 ?GetPropTypeName@TInstanceProperty_Class@@UBEPBDXZ
// FUNCTION: SHH 0x103183a0 ?GetPropType@TInstanceProperty_Class@@UBEIXZ
// FUNCTION: SHH 0x103183c0 ?GetUninitValue@TInstanceProperty_Class@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103183e0 ??_ETInstanceProperty_Class@@UAEPAXI@Z
// FUNCTION: SHH 0x10318470 ??1?$TPropertyTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAE@XZ
// FUNCTION: SHH 0x10318490 ??_G?$TPropertyTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x103184d0 ??_E?$TPropertyValueTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10318510 ??_G?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10318550 ??_G?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10318590 ?GetTypeInfo@TInstanceProperty_Mesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103185c0 ?IsTypeOf@TInstanceProperty_Mesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10318640 ?GetParentTypeInfo@TInstanceProperty_Mesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10318670 ?GetTypeName@TInstanceProperty_Mesh@@UAEPBDXZ
// FUNCTION: SHH 0x10318690 ??1TInstanceProperty_Mesh@@UAE@XZ
// FUNCTION: SHH 0x103186c0 ?GetPropTypeName@TInstanceProperty_Mesh@@UBEPBDXZ
// FUNCTION: SHH 0x103186e0 ?GetPropType@TInstanceProperty_Mesh@@UBEIXZ
// FUNCTION: SHH 0x10318700 ??_ETInstanceProperty_Mesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10318750 ??_E?$TPropertyTemplateSerialize@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103187a0 ??0?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@QAE@XZ
// FUNCTION: SHH 0x10318810 ??_G?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10318860 ?GetTypeInfo@TInstanceProperty_MapMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10318890 ?IsTypeOf@TInstanceProperty_MapMesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10318910 ?GetParentTypeInfo@TInstanceProperty_MapMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10318940 ?GetTypeName@TInstanceProperty_MapMesh@@UAEPBDXZ
// FUNCTION: SHH 0x10318960 ?NewProperty@TInstanceProperty_MapMesh@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10318a30 ??0?$TPropertyTemplateSerialize@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@QAE@XZ
// FUNCTION: SHH 0x10318aa0 ?RemapMesh@TInstanceProperty_MapMesh@@UAEXAAUTGMMeshSpec@@@Z
// FUNCTION: SHH 0x10318ab0 ??_ETInstanceProperty_MapMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10318b00 ??1TInstanceProperty_MapMesh@@UAE@XZ
// FUNCTION: SHH 0x10318b30 ??0TInstanceProperty_ResourceString@@QAE@XZ
// FUNCTION: SHH 0x10318b90 ?GetTypeInfo@TInstanceProperty_ResourceString@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10318bc0 ?IsTypeOf@TInstanceProperty_ResourceString@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10318c40 ?GetParentTypeInfo@TInstanceProperty_ResourceString@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10318c70 ?GetTypeName@TInstanceProperty_ResourceString@@UAEPBDXZ
// FUNCTION: SHH 0x10318c90 ?NewProperty@TInstanceProperty_ResourceString@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10318d60 ?GetResourceManagerType@TInstanceProperty_ResourceString@@UAEHXZ
// FUNCTION: SHH 0x10318d80 ??_GTInstanceProperty_ResourceString@@UAEPAXI@Z
// FUNCTION: SHH 0x10318dd0 ?GetTypeInfo@TInstanceProperty_Sound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10318e00 ?IsTypeOf@TInstanceProperty_Sound@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10318e90 ?GetParentTypeInfo@TInstanceProperty_Sound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10318ec0 ?GetTypeName@TInstanceProperty_Sound@@UAEPBDXZ
// FUNCTION: SHH 0x10318ee0 ??1TInstanceProperty_Sound@@UAE@XZ
// FUNCTION: SHH 0x10318f10 ?NewProperty@TInstanceProperty_Sound@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10318fa0 ??0TInstanceProperty_Sound@@QAE@XZ
// FUNCTION: SHH 0x10319020 ?GetPropTypeName@TInstanceProperty_Sound@@UBEPBDXZ
// FUNCTION: SHH 0x10319040 ?GetPropType@TInstanceProperty_Sound@@UBEIXZ
// FUNCTION: SHH 0x10319060 ??_ETInstanceProperty_Sound@@UAEPAXI@Z
// FUNCTION: SHH 0x103190b0 ?GetTypeInfo@TInstanceProperty_Music@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103190e0 ?IsTypeOf@TInstanceProperty_Music@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10319170 ?GetParentTypeInfo@TInstanceProperty_Music@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103191a0 ?GetTypeName@TInstanceProperty_Music@@UAEPBDXZ
// FUNCTION: SHH 0x103191c0 ??1TInstanceProperty_Music@@UAE@XZ
// FUNCTION: SHH 0x103191f0 ?NewProperty@TInstanceProperty_Music@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10319280 ??0TInstanceProperty_Music@@QAE@XZ
// FUNCTION: SHH 0x10319300 ?GetPropTypeName@TInstanceProperty_Music@@UBEPBDXZ
// FUNCTION: SHH 0x10319320 ?GetPropType@TInstanceProperty_Music@@UBEIXZ
// FUNCTION: SHH 0x10319340 ??_ETInstanceProperty_Music@@UAEPAXI@Z
// FUNCTION: SHH 0x10319390 ??1TInstanceProperty_ResourceString@@UAE@XZ
// FUNCTION: SHH 0x103193c0 ?GetTypeInfo@TInstanceProperty_Component@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103193f0 ?IsTypeOf@TInstanceProperty_Component@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10319470 ?GetParentTypeInfo@TInstanceProperty_Component@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103194a0 ?GetTypeName@TInstanceProperty_Component@@UAEPBDXZ
// FUNCTION: SHH 0x103194c0 ??0TInstanceProperty_Component@@QAE@XZ
// FUNCTION: SHH 0x10319530 ??1TInstanceProperty_Component@@UAE@XZ
// FUNCTION: SHH 0x10319560 ?GetPropTypeName@TInstanceProperty_Component@@UBEPBDXZ
// FUNCTION: SHH 0x10319580 ?GetPropType@TInstanceProperty_Component@@UBEIXZ
// FUNCTION: SHH 0x103195a0 ?GetUninitValue@TInstanceProperty_Component@@UBE?AUTString@@XZ
// FUNCTION: SHH 0x103195e0 ??_ETInstanceProperty_Component@@UAEPAXI@Z
// FUNCTION: SHH 0x10319630 ??_G?$TPropertyTemplate@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10319670 ??_E?$TPropertyValueTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103196b0 ??_G?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x103196f0 ??_G?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10319730 ?GetTypeInfo@TInstanceProperty_PathNodeGroups@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10319760 ?IsTypeOf@TInstanceProperty_PathNodeGroups@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x103197e0 ?GetParentTypeInfo@TInstanceProperty_PathNodeGroups@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10319810 ?GetTypeName@TInstanceProperty_PathNodeGroups@@UAEPBDXZ
// FUNCTION: SHH 0x10319830 ??0TInstanceProperty_PathNodeGroups@@QAE@XZ
// FUNCTION: SHH 0x10319890 ??1TInstanceProperty_PathNodeGroups@@UAE@XZ
// FUNCTION: SHH 0x103198c0 ?GetPropTypeName@TInstanceProperty_PathNodeGroups@@UBEPBDXZ
// FUNCTION: SHH 0x103198e0 ?GetPropType@TInstanceProperty_PathNodeGroups@@UBEIXZ
// FUNCTION: SHH 0x10319900 ?Equals@TInstanceProperty_PathNodeGroups@@UBE_NPBUTProperty@@_N@Z
// FUNCTION: SHH 0x10319920 ?GetUninitValue@TInstanceProperty_PathNodeGroups@@UBEHXZ
// FUNCTION: SHH 0x10319940 ??_GTInstanceProperty_PathNodeGroups@@UAEPAXI@Z
// FUNCTION: SHH 0x10319990 ??_E?$TPropertyTemplate@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEPAXI@Z
// FUNCTION: SHH 0x103199d0 ??_G?$TPropertyValueTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10319a10 ??_E?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEPAXI@Z
// FUNCTION: SHH 0x10319a50 ??_E?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10319a90 ?GetValue@?$TPropertyValueTemplate@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UBE?AU?$IInstancePtr@UIInstance@@@@QAXF@Z
// FUNCTION: SHH 0x10319bd0 ?SetValue@?$TPropertyValueTemplate@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@U?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@@@UAEXPAXABU?$IInstancePtr@UIInstance@@@@F@Z
// FUNCTION: SHH 0x1031a1d0 ?GetValue@?$TPropertyValueTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UBE?AUTTypeInfoPrim@@QAXF@Z
// FUNCTION: SHH 0x1031a2a0 ?SetValue@?$TPropertyValueTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@UAEXPAXABUTTypeInfoPrim@@F@Z
// FUNCTION: SHH 0x1031a2f0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTTypeInfoPrim@@@@@Z
// FUNCTION: SHH 0x1031a320 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1031a350 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
// FUNCTION: SHH 0x1031a3a0 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x1031a3f0 ?ConstrainItem@?$TPropertySerializeTemplate@UTInstanceProperty_Class@@UTTypeInfoPrim@@U?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x1031a8f0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXAAUTArchive@@AAU?$TArray@UTGMMeshSpec@@@@@Z
// FUNCTION: SHH 0x1031a920 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXAAUTArchive@@AAUTGMMeshSpec@@@Z
// FUNCTION: SHH 0x1031aac0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXAAUTArchive@@PAX1@Z
// FUNCTION: SHH 0x1031ab10 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x1031ab60 ?ConstrainItem@?$TPropertySerializeTemplate@UTInstanceProperty_Mesh@@UTGMMeshSpec@@U?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x1031b1e0 ?GetValue@?$TPropertyValueTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UBEHQAXF@Z
// FUNCTION: SHH 0x1031b290 ?SetValue@?$TPropertyValueTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateSerialize@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@UAEXPAXABHF@Z
// FUNCTION: SHH 0x1031b2d0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAU?$TArray@H@@@Z
// FUNCTION: SHH 0x1031b300 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXAAUTArchive@@AAH@Z
// FUNCTION: SHH 0x1031b330 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1@Z
// FUNCTION: SHH 0x1031b380 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x1031b3d0 ?ConstrainItem@?$TPropertySerializeTemplate@UTInstanceProperty_PathNodeGroups@@HU?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x1031b920 ?GetValue@?$TPropertyValueTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UBE?AUTString@@QAXF@Z
// FUNCTION: SHH 0x1031ba70 ?SetValue@?$TPropertyValueTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateSerialize@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@UAEXPAXABUTString@@F@Z
// FUNCTION: SHH 0x1031bab0 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAU?$TArray@UTString@@@@@Z
// FUNCTION: SHH 0x1031bae0 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@AAUTString@@@Z
// FUNCTION: SHH 0x1031bb10 ?SerializeList@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1@Z
// FUNCTION: SHH 0x1031bb60 ?SerializeItem@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x1031bbb0 ?ConstrainItem@?$TPropertySerializeTemplate@UTInstanceProperty_Component@@UTString@@U?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x1031cb60 ??_E?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031cba0 ??_G?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031cbe0 ??_G?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031cc30 ??_E?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEPAXI@Z
// FUNCTION: SHH 0x1031cc70 ??_G?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEPAXI@Z

// FUNCTION: SHH 0x1031c3b0 ?Find@?$THashString@PAUTScriptDef@@$0ON@@@QBEPAUTScriptDef@@PBD@Z
// FUNCTION: SHH 0x1031c8e0 ?Find@?$THashString@PAUTProperty@@$0FOJ@@@QBEPAUTProperty@@PBD@Z
// FUNCTION: SHH 0x1031ccb0 ??_E?$THashString@PAUTScriptDef@@$0ON@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031ccf0 ??1?$THashString@PAUTScriptDef@@$0ON@@@UAE@XZ
// FUNCTION: SHH 0x1031cdb0 ??_E?$THashString@PAUTProperty@@$0FOJ@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031cdf0 ??1?$THashString@PAUTProperty@@$0FOJ@@@UAE@XZ
// FUNCTION: SHH 0x1031ceb0 ?HashKey@?$THashString@PAUTScriptDef@@$0ON@@@QBEIPBD@Z
// FUNCTION: SHH 0x1031cf80 ?Clear@?$THashString@PAUTScriptDef@@$0ON@@@QAEXXZ
// FUNCTION: SHH 0x1031d0d0 ?HashKey@?$THashString@PAUTProperty@@$0FOJ@@@QBEIPBD@Z
// FUNCTION: SHH 0x1031d1a0 ?Clear@?$THashString@PAUTProperty@@$0FOJ@@@QAEXXZ
// FUNCTION: SHH 0x1031d2f0 ??1?$THashAllocator@PAUTScriptDef@@@@QAE@XZ
// FUNCTION: SHH 0x1031d410 ??1?$THashAllocator@PAUTProperty@@@@QAE@XZ
// FUNCTION: SHH 0x1031d530 ?Free@?$THashAllocator@PAUTScriptDef@@@@QAEPAU?$THashNode@PAUTScriptDef@@@@PAU2@@Z
// FUNCTION: SHH 0x1031d7b0 ?Free@?$THashAllocator@PAUTProperty@@@@QAEPAU?$THashNode@PAUTProperty@@@@PAU2@@Z
// FUNCTION: SHH 0x1031da30 ?Reset@?$TArray@PAUTProperty@@@@QAEXXZ
// FUNCTION: SHH 0x1031dae0 ??0?$TArray@UTPropertyInstanceInfo@@@@QAE@XZ
// FUNCTION: SHH 0x1031db60 ??1?$TArray@UTPropertyInstanceInfo@@@@UAE@XZ
// FUNCTION: SHH 0x1031dc70 ?Reset@?$TArray@UTPropertyInstanceInfo@@@@QAEXXZ
// FUNCTION: SHH 0x1031dd40 ?OnHeapSwitch@?$TArray@UTPropertyInstanceInfo@@@@UAEXXZ
// FUNCTION: SHH 0x1031dd80 ?OnHeapReset@?$TArray@UTPropertyInstanceInfo@@@@UAEXXZ
// FUNCTION: SHH 0x1031de60 ??0?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAE@XZ
// FUNCTION: SHH 0x1031dee0 ??1?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAE@XZ
// FUNCTION: SHH 0x1031e000 ?OnHeapSwitch@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAEXXZ
// FUNCTION: SHH 0x1031e040 ?OnHeapReset@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAEXXZ
// FUNCTION: SHH 0x1031e130 ?Remove@?$TArray@UTTypeInfoPrim@@@@QAE_NH@Z
// FUNCTION: SHH 0x1031e280 ?Sort@?$TArray@PAUTScriptDef@@@@QAEXP6AHPBQAUTScriptDef@@0@Z@Z
// FUNCTION: SHH 0x1031e670 ?Add@?$TArray@UTGMMeshSpec@@@@QAEHABUTGMMeshSpec@@@Z
// FUNCTION: SHH 0x1031e8a0 ?Remove@?$TArray@UTGMMeshSpec@@@@QAE_NH@Z
// FUNCTION: SHH 0x1031eab0 ?Remove@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAE_NH@Z
// FUNCTION: SHH 0x1031f010 ??_G?$TArray@UTPropertyInstanceInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031f090 ??0iterator@?$THash@PAUTScriptDef@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x1031f0e0 ??Eiterator@?$THash@PAUTScriptDef@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x1031f150 ??Eiterator@?$THash@PAUTScriptDef@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1031f220 ?SetLength@?$TArray@UTTypeInfoPrim@@@@QAEXHABUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1031f360 ?At@?$TArray@UTTypeInfoPrim@@@@QAEAAUTTypeInfoPrim@@H@Z
// FUNCTION: SHH 0x1031f450 ?At@?$TArray@PAUTProperty_FlagBit@@@@QAEAAPAUTProperty_FlagBit@@H@Z
// FUNCTION: SHH 0x1031f540 ?Reset@?$TArray@PAUTScriptDef@@@@QAEXXZ
// FUNCTION: SHH 0x1031f680 ?Sort@?$TArray@PAUTScriptDef@@@@QAEXHHP6AHPBQAUTScriptDef@@0@Z@Z
// FUNCTION: SHH 0x1031f790 ?SetDivisor@?$THash@PAUTScriptDef@@@@QAEXI@Z
// FUNCTION: SHH 0x1031fab0 ?SetLength@?$TArray@UTGMMeshSpec@@@@QAEXHABUTGMMeshSpec@@@Z
// FUNCTION: SHH 0x1031fbf0 ?At@?$TArray@UTGMMeshSpec@@@@QAEAAUTGMMeshSpec@@H@Z
// FUNCTION: SHH 0x1031fdd0 ?Expand@?$TArray@UTGMMeshSpec@@@@AAEXH@Z
// FUNCTION: SHH 0x1031fe70 ?MoveToNewBuffer@?$TArray@UTGMMeshSpec@@@@AAEXXZ
// FUNCTION: SHH 0x1031fef0 ??$Destroy@PAUTGMMeshSpec@@@opt@@YAXPAUTGMMeshSpec@@0@Z
// FUNCTION: SHH 0x1031ff90 ?At@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEAAU?$IInstancePtr@UIInstance@@@@H@Z
// FUNCTION: SHH 0x10320080 ?Erase@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEXPAU?$IInstancePtr@UIInstance@@@@0@Z
// FUNCTION: SHH 0x103201a0 ?Expand@?$TArray@U?$IInstancePtr@UIInstance@@@@@@AAEXH@Z
// FUNCTION: SHH 0x103204a0 ??$Add@PBQAUTScriptDef@@@?$TArray@PAUTScriptDef@@@@QAEXPBQAUTScriptDef@@0@Z
// FUNCTION: SHH 0x103204e0 ?Clear@?$THash@PAUTScriptDef@@@@QAEXXZ
// FUNCTION: SHH 0x10320730 ?Allocate@?$TArray@UTGMMeshSpec@@@@CAPAUTGMMeshSpec@@H@Z
// FUNCTION: SHH 0x10320a10 ?Allocate@?$TArray@U?$IInstancePtr@UIInstance@@@@@@CAPAU?$IInstancePtr@UIInstance@@@@H@Z
// FUNCTION: SHH 0x10320a60 ?FreeNode@?$THash@PAUTScriptDef@@@@IAEXPAUTHashNode@1@@Z


















































// FUNCTION: SHH 0x1031f050 ??_E?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031f5f0 ?Add@?$TArray@PAUTScriptDef@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1031e1a0 ??4?$TArray@PAUTScriptDef@@@@QAEAAU0@ABU0@@Z


// FUNCTION: SHH 0x1031e910 ?Add@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEHABU?$IInstancePtr@UIInstance@@@@@Z

// FUNCTION: SHH 0x1031fce0 ?Erase@?$TArray@UTGMMeshSpec@@@@QAEXPAUTGMMeshSpec@@0@Z

// FUNCTION: SHH 0x10320240 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInstance@@@@@@AAEXXZ

// FUNCTION: SHH 0x10320840 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEXH@Z

// FUNCTION: SHH 0x10320af0 ??$Move@PAU?$IInstancePtr@UIInstance@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInstance@@@@00@Z


// FUNCTION: SHH 0x1031e2b0 ??0?$THash@PAUTScriptDef@@@@QAE@I@Z


// FUNCTION: SHH 0x10319c20 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10319cb0 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x10319d60 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x10319da0 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UBEHQAX@Z

// FUNCTION: SHH 0x10319de0 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x10319e80 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10319f00 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x10319fb0 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAX@Z

// FUNCTION: SHH 0x1031a010 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MBEAAU?$IInstancePtr@UIInstance@@@@QAXF@Z

// FUNCTION: SHH 0x1031a0d0 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_Instance@@U?$IInstancePtr@UIInstance@@@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x1031a440 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x1031a4d0 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x1031a540 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x1031a580 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UBEHQAX@Z

// FUNCTION: SHH 0x1031a5c0 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x1031a620 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x1031a6a0 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x1031a750 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@MBEAAU?$TArray@UTTypeInfoPrim@@@@QAX@Z

// FUNCTION: SHH 0x1031a7b0 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@MBEAAUTTypeInfoPrim@@QAXF@Z

// FUNCTION: SHH 0x1031a870 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_Class@@UTTypeInfoPrim@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x1031abb0 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x1031ac70 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEHQAX0@Z

// FUNCTION: SHH 0x1031ad40 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEXQAXF@Z

// FUNCTION: SHH 0x1031ad80 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UBEHQAX@Z

// FUNCTION: SHH 0x1031adc0 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x1031ae70 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x1031aef0 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@UAEXPAXF@Z

// FUNCTION: SHH 0x1031afa0 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@MBEAAU?$TArray@UTGMMeshSpec@@@@QAX@Z

// FUNCTION: SHH 0x1031b000 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@MBEAAUTGMMeshSpec@@QAXF@Z

// FUNCTION: SHH 0x1031b0c0 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_Mesh@@UTGMMeshSpec@@UTProperty_Resource@@UTString@@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x1031b420 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x1031b500 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEHQAX0@Z

// FUNCTION: SHH 0x1031b570 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEXQAXF@Z

// FUNCTION: SHH 0x1031b5b0 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UBEHQAX@Z

// FUNCTION: SHH 0x1031b5f0 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEXPAX0F@Z

// FUNCTION: SHH 0x1031b650 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x1031b6d0 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@UAEXPAXF@Z

// FUNCTION: SHH 0x1031b780 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@MBEAAU?$TArray@H@@QAX@Z

// FUNCTION: SHH 0x1031b7e0 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@MBEAAHQAXF@Z

// FUNCTION: SHH 0x1031b8a0 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_PathNodeGroups@@HUTProperty@@H@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x1031bc00 ?NewProperty@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x1031bcf0 ?AddItem@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x1031bdb0 ?RemoveItem@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x1031bdf0 ?GetListLength@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UBEHQAX@Z

// FUNCTION: SHH 0x1031be30 ?SetToDefault@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x1031bee0 ?Serialize@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x1031bf60 ?Constrain@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x1031c010 ?GetList@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@MBEAAU?$TArray@UTString@@@@QAX@Z

// FUNCTION: SHH 0x1031c070 ?GetData@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@MBEAAUTString@@QAXF@Z

// FUNCTION: SHH 0x1031c130 ?IsEqualItem@?$TPropertyTemplateBase@UTInstanceProperty_Component@@UTString@@UTProperty@@U2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x1031e330 ?Insert@?$THash@PAUTScriptDef@@@@QAE_NIPAUTScriptDef@@@Z

// FUNCTION: SHH 0x1031eb20 ??$rtti_cast@UTInstanceProperty_Instance@@@@YAPAUTInstanceProperty_Instance@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1031ecb0 ??$rtti_cast@UTInstanceProperty_Class@@@@YAPAUTInstanceProperty_Class@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1031eec0 ??$rtti_cast@UTInstanceProperty_Mesh@@@@YAPAUTInstanceProperty_Mesh@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1031ef30 ??$rtti_cast@UTInstanceProperty_PathNodeGroups@@@@YAPAUTInstanceProperty_PathNodeGroups@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1031efa0 ??$rtti_cast@UTInstanceProperty_Component@@@@YAPAUTInstanceProperty_Component@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10320580 ?SetAllocLength@?$TArray@UTGMMeshSpec@@@@QAEXH@Z

// FUNCTION: SHH 0x103179f0 ??_G?$THash@PAUTScriptDef@@@@QAEPAXI@Z

// FUNCTION: SHH 0x10320320 ??$WriteArrayHeader@UTTypeInfoPrim@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTTypeInfoPrim@@@@@Z
// FUNCTION: SHH 0x103203e0 ??$WriteArrayHeader@UTGMMeshSpec@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTGMMeshSpec@@@@@Z
// FUNCTION: SHH 0x10320780 ??$UninitializedCopy@PAUTGMMeshSpec@@PAU1@@opt@@YAXPAUTGMMeshSpec@@00@Z
// FUNCTION: SHH 0x10320b90 ??$MoveOpt@PAUTGMMeshSpec@@PAU1@@detail@opt@@YAXPAUTGMMeshSpec@@00U?$IsPODTag@$0A@@01@@Z
#include "TPropertyTemplates.h"
// FUNCTION: SHH 0x1031e600 ??$rtti_cast@$$CBUTProperty_Controller@@@@YAPBUTProperty_Controller@@PBUTRTTI@@@Z


// FUNCTION: SHH 0x1031c790 ?OnMapUnload@?$THashString@PAUTProperty@@$0FOJ@@@QAEXXZ

// FUNCTION: SHH 0x10317a60 ??_GTScriptDef@@UAEPAXI@Z

// FUNCTION: SHH 0x1031c250 ??0?$THashString@PAUTScriptDef@@$0ON@@@QAE@_NH@Z

// FUNCTION: SHH 0x1031c630 ??0?$THashString@PAUTProperty@@$0FOJ@@@QAE@_NH@Z

// FUNCTION: SHH 0x1031d350 ?Allocate@?$THashAllocator@PAUTScriptDef@@@@QAEPAU?$THashNode@PAUTScriptDef@@@@XZ

// FUNCTION: SHH 0x1031d470 ?Allocate@?$THashAllocator@PAUTProperty@@@@QAEPAU?$THashNode@PAUTProperty@@@@XZ

// FUNCTION: SHH 0x1031d5b0 ?PreAllocate@?$THashAllocator@PAUTScriptDef@@@@QAEXH@Z

// FUNCTION: SHH 0x1031d830 ?PreAllocate@?$THashAllocator@PAUTProperty@@@@QAEXH@Z

// FUNCTION: SHH 0x1031e3c0 ?Find@?$THash@PAUTScriptDef@@@@QAEPAUTScriptDef@@I@Z

// FUNCTION: SHH 0x1031f970 ?FindItem@?$THash@PAUTScriptDef@@@@QBE?AUiterator@1@I@Z

// FUNCTION: SHH 0x1031fa30 ?AllocNode@?$THash@PAUTScriptDef@@@@IAEPAUTHashNode@1@XZ

// FUNCTION: SHH 0x10317aa0 ??1TXMLPropertyTemplateContainer@InstanceTemplates@@QAE@XZ
// FUNCTION: SHH 0x1031c470 ?Insert@?$THashString@PAUTScriptDef@@$0ON@@@QAEXPBDPAUTScriptDef@@@Z
// FUNCTION: SHH 0x1031c9a0 ?Insert@?$THashString@PAUTProperty@@$0FOJ@@@QAEXPBDPAUTProperty@@@Z
// FUNCTION: SHH 0x1031e450 ?OnMapUnload@?$THash@PAUTScriptDef@@@@QAEXXZ
// FUNCTION: SHH 0x1031eb90 ??$?6UTTypeInfoPrim@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTTypeInfoPrim@@@@@Z
// FUNCTION: SHH 0x1031ed20 ??$?6UTGMMeshSpec@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTGMMeshSpec@@@@@Z
// FUNCTION: SHH 0x10320c70 ??$placement_new@UTGMMeshSpec@@U1@@@YAPAUTGMMeshSpec@@PAXABU0@@Z
