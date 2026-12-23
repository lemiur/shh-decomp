#include "RenderAPI.h"
#include "FXModulatorManager.h"
#include "StdDynArray.hpp"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "TModulatorTable.h"
#include "TModulatorCos.h"
#include "TModulatorCubic.h"
#include "TModulatorLinear.h"
#include "StdGlobalResource.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include "StdSimple.h"
#include "StdFile.h"
#include "StdFileName.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdOS/PC/pcStdFile.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }

// GLOBAL: SHH 0x11dfd438
TFXModulatorManagerPersistent* TFXModulatorManager::sm_pData;



// Creates the shared modulator list, with its built-in functions, on the first call and caches a pointer to it
// for fast lookups.
void TFXModulatorManager::Init() // FUNCTION: SHH 0x11022350
{
	TPersistentData<TFXModulatorManagerPersistent>::Init();
	sm_pData = &TPersistentData<TFXModulatorManagerPersistent>::Get();
}
// Drops one user of the shared modulator list and deletes it when none are left.
void TFXModulatorManager::Deinit() // FUNCTION: SHH 0x11022390
{
	TPersistentData<TFXModulatorManagerPersistent>::Deinit();
}
// Deletes every modulator, including the built-in functions, and empties their slots.
void TFXModulatorManager::Clear() // FUNCTION: SHH 0x110223a0
{
	TPersistentData<TFXModulatorManagerPersistent>::Get().Clear();
}
// Returns the message left by the last ImportDir call.
const char* TFXModulatorManager::GetLastError() // FUNCTION: SHH 0x110223e0
{
	return *TPersistentData<TFXModulatorManagerPersistent>::Get().m_strLastError;
}
// Loads the .mod files of a folder into the custom slots, as many as fit. Returns true if any file loaded.
bool TFXModulatorManager::ImportDir(const char* dir) // FUNCTION: SHH 0x11022420
{
	TArray<TRefFile*> FileList;
	TString fPath("%s\\*.mod", dir);
	TPersistentData<TFXModulatorManagerPersistent>::Get().m_strLastError.Set("No Error.");
	TFileName filePath(*fPath);
	TString StrippedFileName;
	Dir_Find(FileList, filePath, true, false, false);
	int fileListCount = FileList.Length();
	int nIndex;
	for (int i = 0; i < fileListCount; ++i)
	{
		FileList[i]->name = TString("%s\\%s", dir, *FileList[i]->name);
	}
	if (fileListCount + MF_LAST > MODULATOR_MAX)
	{
		fileListCount = MODULATOR_MAX - MF_LAST;
	}
	bool bSuccess = false;
	int nModulators = 0;
	if (fileListCount <= 0)
	{
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_strLastError.Set("No files in the directory '%s'!", *fPath);
	}
	for (int i = 0; i < fileListCount; ++i)
	{
		nIndex = nModulators + MF_LAST;
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, TFileName(FileList[i]->name, DONT_MODIFYCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveReadFile archive(fileHandle, false);
			TModulator* pModulator = 0;
			archive << pModulator;
			TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nIndex] = pModulator;
			if (TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nIndex])
			{
				StrippedFileName = FileList[i]->name;
				StrippedFileName.Path_GetName();
				TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nIndex]->SetName(StrippedFileName);
				if (FileList[i]->attr & TRefFile::ReadOnly)
				{
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nIndex] = 1;
				}
				else
				{
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nIndex] = 0;
				}
				bSuccess = true;
				++nModulators;
			}
			StdFile::Close(fileHandle);
		}
		if (!bSuccess)
		{
			TPersistentData<TFXModulatorManagerPersistent>::Get().m_strLastError.Set("Failed to load '%s'!", *FileList[i]->name);
		}
	}
	ClearAndDelete(FileList);





















	return bSuccess;
}
// Writes each custom modulator not marked read-only to its own .mod file; stops at the first failure.
bool TFXModulatorManager::ExportDir(const char* dir) // FUNCTION: SHH 0x110229a0
{
	bool bSuccess = true;
	TString fName;
	for (int i = MF_LAST; i < MODULATOR_MAX; ++i)
	{
		if (TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i] && !(TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[i] & 1))
		{
			fName = TString("%s%s.mod", dir, TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i]->GetName());
			const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
			if (StdFile::GetError(fileHandle) == 0)
			{
				TArchiveWriteFile archive(fileHandle, false);
				archive << TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i];
				StdFile::Close(fileHandle);
			}
			else
			{
				bSuccess = false;
			}
		}
		if (!bSuccess)
		{
			break;
		}
	}









	return bSuccess;
}
// Writes all custom curve modulators as lookup tables to one .cmf file and creates the folder if needed.
bool TFXModulatorManager::SaveCompiledTables(const char* dir, const char* fname) // FUNCTION: SHH 0x11022bf0
{
	bool bSuccess = false;
	TArray<TModulatorTableArchive> m_aModTableArray;
	TModulatorTableArchive m_aTmpModTable;
	TModulator* pMod;
	for (int i = MF_LAST; i < MODULATOR_MAX; ++i)
	{
		pMod = TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i];
		if (pMod && (pMod->GetType() == emtCosine || pMod->GetType() == emtCubic || pMod->GetType() == emtLinear || pMod->GetType() == emtTable))
		{
			m_aTmpModTable.Copy(static_cast<TModulatorTable*>(pMod));
			m_aModTableArray.Add(m_aTmpModTable);
		}
	}
	int nTableVersion = 1;
	TString strOriginalPath;
	bool bChanged = Dir_GetCurrent(strOriginalPath);
	if (!Dir_Change(TFileName(dir, LOWERCASE)))
	{
		Dir_Create(TFileName(dir, LOWERCASE));
	}
	else if (bChanged)
	{
		Dir_Change(TFileName(*strOriginalPath, LOWERCASE));
	}
	TString fName("%s%s.cmf", dir, fname);
	const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(fileHandle) == 0)
	{
		TArchiveWriteFile archive(fileHandle, false);
		archive << nTableVersion;
		archive << m_aModTableArray;
		StdFile::Close(fileHandle);
		bSuccess = true;
	}
















	return bSuccess;
}
// Writes the custom modulator tables, either one .cmf file each (bMulti) or all in tablemods.cmf.
bool TFXModulatorManager::SaveCompiledTable(const char* pszPath, bool bMulti) // FUNCTION: SHH 0x11022f20
{
	bool bSuccess = false;
	int nTableVersion = 2;
	int nTableSize = 64;
	TModulator* pMod;
	TString strOutputPath(pszPath);
	char cLast = (*strOutputPath)[strOutputPath.Length() - 1];
	if (cLast != '\\' && cLast != '/')
	{
		strOutputPath.Append('\\');
	}
	TArray<TModulatorTableArchive> m_aModTableArray;
	TModulatorTableArchive m_aTmpModTable;
	for (int i = MF_LAST; i < MODULATOR_MAX; ++i)
	{
		pMod = TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[i];
		if (pMod && (pMod->GetType() == emtCosine || pMod->GetType() == emtCubic || pMod->GetType() == emtLinear || pMod->GetType() == emtTable))
		{
			m_aTmpModTable.Copy(static_cast<TModulatorTable*>(pMod));
			if (bMulti)
			{
				TString fName("%s%s.cmf", *strOutputPath, pMod->GetName());
				const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
				if (StdFile::GetError(fileHandle) == 0)
				{
					TArchiveWriteFile aArchive(fileHandle, false);
					aArchive << nTableVersion;
					aArchive << nTableSize;
					for (int j = 0; j < nTableSize; ++j)
					{
						aArchive << m_aTmpModTable.m_LookupTable[j];
					}
					StdFile::Close(fileHandle);
					bSuccess = true;
				}
			}
			else
			{
				m_aModTableArray.Add(m_aTmpModTable);
			}
		}
	}
	if (!bMulti)
	{
		int nTableVersion = 1;
		TString fName("%stablemods.cmf", *strOutputPath);
		const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveWriteFile archive(fileHandle, false);
			archive << nTableVersion;
			archive << m_aModTableArray;
			StdFile::Close(fileHandle);
			bSuccess = true;
		}
	}























	return bSuccess;
}
// Adds the lookup tables of a .cmf file to the free modulator slots. Does not check for running out of slots.
void* TFXModulatorManager::LoadCompiledTables(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData) // FUNCTION: SHH 0x11023340
{
	TArray<TModulatorTableArchive> m_aModTableArray;
	int nTableVersion;
	aArchive << nTableVersion;
	aArchive << m_aModTableArray;
	int nCount = m_aModTableArray.Length();
	int index;
	for (int i = 0; i < nCount; ++i)
	{
		index = FindAvailableModulator();
		if (TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = new TModulatorTable)
		{
			static_cast<TModulatorTable*>(TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index])->CopyArchive(&m_aModTableArray[i]);
		}
	}

	return &TPersistentData<TFXModulatorManagerPersistent>::Get();
}





// Loads one .mod file into the first free slot. Returns false if there is no free slot or the file cannot be
// read.
bool TFXModulatorManager::LoadModulator(const char* filename) // FUNCTION: SHH 0x110234c0
{
	bool bResult = false;
	int index = FindAvailableModulator();
	if (index != -1)
	{
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, TFileName(filename, DONT_MODIFYCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveReadFile archive(fileHandle, false);
			archive << TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index];
			if (GetModulatorByIndex(index))
			{
				bResult = true;
			}
			StdFile::Close(fileHandle);
		}
	}







	return bResult;
}
// Saves a custom modulator as a .mod file. The path is appended to a buffer that is never initialised.
bool TFXModulatorManager::SaveModulator(int index, const char* dir) // FUNCTION: SHH 0x110235f0
{
	bool bResult = false;
	if (index >= MF_LAST && index < MODULATOR_MAX && GetModulatorByIndex(index))
	{
		char fName[256];
		StrCat(fName, dir);
		StrCat(fName, GetModulatorByIndex(index)->GetName());
		StrCat(fName, ".mod");
		const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(fName, LOWERCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			TArchiveWriteFile archive(fileHandle, false);
			archive << TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index];
			StdFile::Close(fileHandle);
			bResult = true;
		}
	}








	return bResult;
}
// Deletes a custom modulator and frees its slot. Returns false for built-in or empty slots.
bool TFXModulatorManager::DeleteModulator(int index) // FUNCTION: SHH 0x11023790
{
	bool bResult = false;
	if (index >= MF_LAST && index < MODULATOR_MAX && GetModulatorByIndex(index))
	{
		delete TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index];
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = 0;
		bResult = true;
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[index] = 0;
	}

	return bResult;





}
// Returns the first empty modulator slot, or -1 when all 256 are taken.
int TFXModulatorManager::FindAvailableModulator() // FUNCTION: SHH 0x11023880
{
	int index;
	for (index = 0; index < MODULATOR_MAX; ++index)
	{
		if (!GetModulatorByIndex(index))
		{
			break;
		}
	}
	if (index == MODULATOR_MAX)
	{
		index = -1;
	}
	return index;
}



// Returns the name of the modulator in a slot, or null if the slot is empty or the index is out of range.
const char* TFXModulatorManager::GetModulatorName(int index) // FUNCTION: SHH 0x110238d0
{
	const char* pszName = 0;
	if (index >= 0 && index < MODULATOR_MAX && GetModulatorByIndex(index))
	{
		pszName = GetModulatorByIndex(index)->GetName();
	}
	return pszName;
}




// Finds a modulator by name. If the name is unknown, the game aborts when it has startup parameters; otherwise
// the pass-through function (0) is returned. A null name returns -1.
int TFXModulatorManager::GetModulatorIndex(const char* pszName) // FUNCTION: SHH 0x11023930
{
	int result = -1;
	if (pszName)
	{
		int index = -1;
		TModulator* pFirst = TPersistentData<TFXModulatorManagerPersistent>::FastGet().m_pModulatorList[0];
		for (int i = 0; i < MODULATOR_MAX; ++i)
		{
			TModulator* pMod = GetModulatorByIndex(i);
			if (pMod && pMod->IsName(pszName))
			{
				index = i;
				break;
			}
		}
		if (index == -1)
		{
			if (IEngine()->pStaticParams)
			{
				Abort(TErrorString("Could not find the correct modulator!  Ensure that '%s' exists and that you have the latest Modulators\\tablemods.cmf\nNOTE: Can be caused by multiple files sharing the same name in the path!", pszName));
			}
			else
			{
				index = 0;
			}
		}
		result = index;
	}
	else
	{





		ASSERTMSG(0, TErrorString("TModulatorManager::GetModulatorIndex() did not get passed a valid name. -DAM"));
	}
	return result;
}
// Creates an empty cosine, cubic or linear modulator and returns its slot, or -1 for other types or no space.
int TFXModulatorManager::AddModulator(EModType modType) // FUNCTION: SHH 0x11023ac0
{
	int result = -1;
	if (modType != emtFunction)
	{
		int index = FindAvailableModulator();
		if (index != -1)
		{
			switch (modType)
			{
				case emtCosine:
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = new TModulatorCos;
					result = index;
					break;
				case emtCubic:
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = new TModulatorCubic;
					result = index;
					break;
				case emtLinear:
					TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = new TModulatorLinear;
					result = index;
					break;
			}
			if (result != -1)
			{
				TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[index] = 0;
			}
		}
	}
	return result;
}
// Returns the first slot after the built-in functions.
int TFXModulatorManager::GetFirstCustomModulatorIndex() // FUNCTION: SHH 0x11023ce0
{
	return MF_LAST;
}
// Clears and then sets flag bits of a custom modulator; bit 0 marks it as read-only.
void TFXModulatorManager::SetFlags(int nModIndex, unsigned int dwRemove, unsigned int dwAdd) // FUNCTION: SHH 0x11023cf0
{
	if (nModIndex >= GetFirstCustomModulatorIndex() && nModIndex < MODULATOR_MAX)
	{
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nModIndex] &= ~dwRemove;
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nModIndex] |= dwAdd;
	}
}
// Returns the flags of a custom modulator, or 0 for built-in functions and invalid indices.
unsigned int TFXModulatorManager::GetFlags(int nModIndex) // FUNCTION: SHH 0x11023d90
{
	unsigned int dwFlags = 0;
	if (nModIndex >= GetFirstCustomModulatorIndex() && nModIndex < MODULATOR_MAX)
	{
		dwFlags = TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nModIndex];
	}

	return dwFlags;

}
// Rebuilds a custom cosine, cubic or linear modulator as another of these types, keeping its knots and name.
bool TFXModulatorManager::ConvertModulator(int nModIndex, EModType typeConvertTo) // FUNCTION: SHH 0x11023df0
{
	bool bResult = false;
	if (nModIndex >= GetFirstCustomModulatorIndex() && nModIndex < MODULATOR_MAX && TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nModIndex])
	{
		TModulator* pMod = TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nModIndex];
		bool bCanConvert = false;
		switch (pMod->GetType())
		{
			case emtCosine:
				bCanConvert = true;
				break;
			case emtCubic:
				bCanConvert = true;
				break;
			case emtLinear:
				bCanConvert = true;
				break;
		}
		if (bCanConvert)
		{
			TModulatorTable* pOldMod = static_cast<TModulatorTable*>(pMod);
			TModulator* pNewMod;
			switch (typeConvertTo)
			{
				case emtCosine:
					pNewMod = new TModulatorCos;
					break;
				case emtCubic:
					pNewMod = new TModulatorCubic;
					break;
				case emtLinear:
					pNewMod = new TModulatorLinear;
					break;
			}
			if (pNewMod && pOldMod)
			{
				int nKnots = pOldMod->GetKnotCount();
				pNewMod->ClearKnots();
				for (int i = 0; i < nKnots; ++i)
				{
					TVector knotPos;
					if (pOldMod->GetKnotPos(i, knotPos))
					{
						pNewMod->AppendKnot(0, knotPos.x, knotPos.y);
					}
				}
				pNewMod->GenerateTable();
				pNewMod->SetName(pOldMod->GetName());
				delete TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nModIndex];
				TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[nModIndex] = pNewMod;
				bResult = true;
			}
		}
	}


















	return bResult;
}
// Sets the output of one of the built-in programmable modulators, counted from 0.
void TFXModulatorManager::SetProgrammableModulator(int nProgramModIndex, float fValue) // FUNCTION: SHH 0x11024180
{
	TModulator* pMod = TPersistentData<TFXModulatorManagerPersistent>::FastGet().m_pModulatorList[MF_PROGRAM1 + nProgramModIndex];
	ASSERTMSG(pMod, TString("TModulatorManager::SetProgrammableModulator() failed to find a valid modulator"));
	pMod->SetProgramValue(fValue);

}
// Registers the loader for compiled modulator tables with the resource manager.
void TFXModulatorManager::Setup() // FUNCTION: SHH 0x11024270
{
	TResourceManager::RegisterAssetType(RESOURCETYPE_PARTICLE_MODULATORTABLES, false, LoadCompiledTables, 0, 0, 0, 0, 0);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x11025220 ??_E?$TArray@UTModulatorTableArchive@@@@UAEPAXI@Z
// FUNCTION: SHH 0x11025980 ??4TModulatorTableArchive@@QAEAAU0@ABU0@@Z
// Fills the first slots with the built-in functions and leaves the custom slots empty.
inline TFXModulatorManagerPersistent::TFXModulatorManagerPersistent() // FUNCTION: SHH 0x11024be0
{
	m_nFuncCount = MF_LAST;
	for (int i = 0; i < m_nFuncCount; ++i)
	{
		m_pModulatorList[i] = new TModulatorFunction;
		m_pModulatorList[i]->SetFunction(static_cast<ModFunction>(i));
	}
	for (int i = m_nFuncCount; i < MODULATOR_MAX; ++i)
	{
		m_pModulatorList[i] = 0;
		m_pFlags[i] = 0;
	}
	m_nFuncCount = 0;
	m_nModCount = 0;
}
// Deletes all modulators. The start index is 0 by then, so the built-in functions are deleted as well.
inline void TFXModulatorManagerPersistent::Clear() // FUNCTION: SHH 0x11024a60
{
	for (int i = m_nFuncCount; i < MODULATOR_MAX; ++i)
	{
		if (m_pModulatorList[i])
		{
			delete m_pModulatorList[i];
		}
		m_pModulatorList[i] = 0;
	}
}

// FUNCTION: SHH 0x11024b00 ?Init@?$TPersistentData@UTFXModulatorManagerPersistent@@@@SA_NXZ
// FUNCTION: SHH 0x11024d70 ?Deinit@?$TPersistentData@UTFXModulatorManagerPersistent@@@@SA_NXZ


// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11024e50 ??0?$TArray@UTModulatorTableArchive@@@@QAE@XZ
// FUNCTION: SHH 0x11024ed0 ??1?$TArray@UTModulatorTableArchive@@@@UAE@XZ
// FUNCTION: SHH 0x11024fe0 ?OnHeapSwitch@?$TArray@UTModulatorTableArchive@@@@UAEXXZ
// FUNCTION: SHH 0x11025020 ?OnHeapReset@?$TArray@UTModulatorTableArchive@@@@UAEXXZ
// FUNCTION: SHH 0x11025100 ??$?6UTModulatorTableArchive@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTModulatorTableArchive@@@@@Z
// FUNCTION: SHH 0x11025260 ?SetLength@?$TArray@UTModulatorTableArchive@@@@QAEXHABUTModulatorTableArchive@@@Z
// FUNCTION: SHH 0x110253b0 ?At@?$TArray@UTModulatorTableArchive@@@@QAEAAUTModulatorTableArchive@@H@Z
// FUNCTION: SHH 0x110254a0 ?Add@?$TArray@UTModulatorTableArchive@@@@QAEHABUTModulatorTableArchive@@@Z

// FUNCTION: SHH 0x110256a0 ??$WriteArrayHeader@UTModulatorTableArchive@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTModulatorTableArchive@@@@@Z
// FUNCTION: SHH 0x11025760 ?Erase@?$TArray@UTModulatorTableArchive@@@@QAEXPAUTModulatorTableArchive@@0@Z
// FUNCTION: SHH 0x11025860 ?Expand@?$TArray@UTModulatorTableArchive@@@@AAEXH@Z
// FUNCTION: SHH 0x11025900 ?MoveToNewBuffer@?$TArray@UTModulatorTableArchive@@@@AAEXXZ

// FUNCTION: SHH 0x11025a10 ?SetAllocLength@?$TArray@UTModulatorTableArchive@@@@QAEXH@Z
// FUNCTION: SHH 0x11025b70 ?Allocate@?$TArray@UTModulatorTableArchive@@@@CAPAUTModulatorTableArchive@@H@Z
// FUNCTION: SHH 0x11025bc0 ??$UninitializedCopy@PAUTModulatorTableArchive@@PAU1@@opt@@YAXPAUTModulatorTableArchive@@00@Z
// FUNCTION: SHH 0x11025c90 ??$Move@PAUTModulatorTableArchive@@PAU1@@opt@@YAXPAUTModulatorTableArchive@@00@Z
