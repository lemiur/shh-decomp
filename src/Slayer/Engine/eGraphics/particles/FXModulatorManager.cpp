#include "FXModulatorManager.h"
#include "StdDynArray.hpp"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "TModulatorTable.h"
#include "TModulatorCos.h"
#include "TModulatorCubic.h"
#include "TModulatorLinear.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "StdArchive.h"
#include "StdAssert.h"








// GLOBAL: SHH 0x11dfd438
TFXModulatorManagerPersistent* TFXModulatorManager::sm_pData;





void TFXModulatorManager::Init() // STUB: SHH 0x11022350 // The persistent-data initializer leaves an additional 16 bytes in the caller frame.
{
	TPersistentData<TFXModulatorManagerPersistent>::Init();
	sm_pData = &TPersistentData<TFXModulatorManagerPersistent>::Get();
}

void TFXModulatorManager::Deinit() // STUB: SHH 0x11022390 // The persistent-data deinitializer leaves an additional 16 bytes in the caller frame.
{
	TPersistentData<TFXModulatorManagerPersistent>::Deinit();
}

void TFXModulatorManager::Clear() // STUB: SHH 0x110223a0 // The persistent-data Clear caller still has a different frame and epilogue.
{
	TPersistentData<TFXModulatorManagerPersistent>::Get().Clear();
}

const char* TFXModulatorManager::GetLastError() // FUNCTION: SHH 0x110223e0
{
	return *TPersistentData<TFXModulatorManagerPersistent>::Get().m_strLastError;
}

bool TFXModulatorManager::ImportDir(const char* dir) // STUB: SHH 0x11022420 // Directory scanning, duplicate resolution and file archive operations need reconstruction.
{













































































	return false;
}

bool TFXModulatorManager::ExportDir(const char* dir) // STUB: SHH 0x110229a0 // Directory export still needs its file enumeration and error propagation reconstructed.
{

































	return false;
}

bool TFXModulatorManager::SaveCompiledTables(const char* dir, const char* fname) // STUB: SHH 0x11022bf0 // The compiled-table export still needs path construction and archive handling.
{


















































	return false;
}

bool TFXModulatorManager::SaveCompiledTable(const char* pszPath, bool bMulti) // STUB: SHH 0x11022f20 // The single and multi-table archive formats still need reconstruction.
{















































































	return false;
}

void* TFXModulatorManager::LoadCompiledTables(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData) // STUB: SHH 0x11023340 // The archive reader is implemented but its local lifetimes and table constructor unwind data differ.
{
	TArray<TModulatorTableArchive> m_aModTableArray;
	int nTableVersion;
	aArchive << nTableVersion;
	aArchive << m_aModTableArray;
	int nCount = m_aModTableArray.Length();
	for (int i = 0; i < nCount; ++i)
	{
		int index = FindAvailableModulator();
		TModulatorTable* pTable = new TModulatorTable;
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index] = pTable;
		if (pTable)
		{
			static_cast<TModulatorTable*>(TPersistentData<TFXModulatorManagerPersistent>::Get().m_pModulatorList[index])->CopyArchive(&m_aModTableArray[i]);
		}
	}
	return &TPersistentData<TFXModulatorManagerPersistent>::Get();
}







bool TFXModulatorManager::LoadModulator(const char* filename) // STUB: SHH 0x110234c0 // The standalone modulator archive loader and its slot ownership need reconstruction.
{























	return false;
}

bool TFXModulatorManager::SaveModulator(int index, const char* dir) // STUB: SHH 0x110235f0 // The standalone modulator file path construction and archive writer need reconstruction.
{
























	return false;
}

bool TFXModulatorManager::DeleteModulator(int index) // STUB: SHH 0x11023790 // The deletion flow agrees and the frame still differs around the index lookup.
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

int TFXModulatorManager::FindAvailableModulator() // STUB: SHH 0x11023880 // The search stops at the expected slot and the index lookup leaves a larger retail frame.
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




const char* TFXModulatorManager::GetModulatorName(int index) // STUB: SHH 0x110238d0 // The two index lookups produce the expected call sequence and different frame extents.
{
	const char* pszName = 0;
	if (index >= 0 && index < MODULATOR_MAX && GetModulatorByIndex(index))
	{
		pszName = GetModulatorByIndex(index)->GetName();
	}
	return pszName;
}






int TFXModulatorManager::GetModulatorIndex(const char* pszName) // STUB: SHH 0x11023930 // The name search and both failure-reporting branches need reconstruction.
{



































	return -1;
}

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

int TFXModulatorManager::GetFirstCustomModulatorIndex() // FUNCTION: SHH 0x11023ce0
{
	return MF_LAST;
}

void TFXModulatorManager::SetFlags(int nModIndex, unsigned int dwRemove, unsigned int dwAdd) // FUNCTION: SHH 0x11023cf0
{
	if (nModIndex >= GetFirstCustomModulatorIndex() && nModIndex < MODULATOR_MAX)
	{
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nModIndex] &= ~dwRemove;
		TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nModIndex] |= dwAdd;
	}
}

unsigned int TFXModulatorManager::GetFlags(int nModIndex) // FUNCTION: SHH 0x11023d90
{
	unsigned int dwFlags = 0;
	if (nModIndex >= GetFirstCustomModulatorIndex() && nModIndex < MODULATOR_MAX)
	{
		dwFlags = TPersistentData<TFXModulatorManagerPersistent>::Get().m_pFlags[nModIndex];
	}

	return dwFlags;

}

bool TFXModulatorManager::ConvertModulator(int nModIndex, EModType typeConvertTo) // STUB: SHH 0x11023df0 // The modulator conversion and knot transfer still need reconstruction.
{







































































	return false;
}

void TFXModulatorManager::SetProgrammableModulator(int nProgramModIndex, float fValue) // FUNCTION: SHH 0x11024180
{
	TModulator* pMod = TPersistentData<TFXModulatorManagerPersistent>::FastGet().m_pModulatorList[MF_PROGRAM1 + nProgramModIndex];
	ASSERTMSG(pMod, TString("TModulatorManager::SetProgrammableModulator() failed to find a valid modulator"));
	pMod->SetProgramValue(fValue);

}

void TFXModulatorManager::Setup() // FUNCTION: SHH 0x11024270
{
	TResourceManager::RegisterAssetType(RESOURCETYPE_PARTICLE_MODULATORTABLES, false, LoadCompiledTables, 0, 0, 0, 0, 0);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x11025220 ??_E?$TArray@UTModulatorTableArchive@@@@UAEPAXI@Z
// FUNCTION: SHH 0x11025980 ??4TModulatorTableArchive@@QAEAAU0@ABU0@@Z

TFXModulatorManagerPersistent::TFXModulatorManagerPersistent() // FUNCTION: SHH 0x11024be0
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

void TFXModulatorManagerPersistent::Clear() // FUNCTION: SHH 0x11024a60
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

// STUB: SHH 0x11024b00 ?Init@?$TPersistentData@UTFXModulatorManagerPersistent@@@@SA_NXZ // The persistent-data template has differing allocation and unwind metadata.
// STUB: SHH 0x11024d70 ?Deinit@?$TPersistentData@UTFXModulatorManagerPersistent@@@@SA_NXZ // The persistent-data template has differing cleanup and unwind metadata.


// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11024e50 ??0?$TArray@UTModulatorTableArchive@@@@QAE@XZ
// STUB: SHH 0x11024ed0 ??1?$TArray@UTModulatorTableArchive@@@@UAE@XZ // The shared TArray body compiles with different locals or unwind data for this instance.
// FUNCTION: SHH 0x11024fe0 ?OnHeapSwitch@?$TArray@UTModulatorTableArchive@@@@UAEXXZ
// STUB: SHH 0x11025020 ?OnHeapReset@?$TArray@UTModulatorTableArchive@@@@UAEXXZ // The shared TArray body compiles with different locals or unwind data for this instance.
// STUB: SHH 0x11025100 ??$?6UTModulatorTableArchive@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTModulatorTableArchive@@@@@Z // The shared TArray body compiles with different locals or unwind data for this instance.
// FUNCTION: SHH 0x11025260 ?SetLength@?$TArray@UTModulatorTableArchive@@@@QAEXHABUTModulatorTableArchive@@@Z
// FUNCTION: SHH 0x110253b0 ?At@?$TArray@UTModulatorTableArchive@@@@QAEAAUTModulatorTableArchive@@H@Z
// STUB: SHH 0x110254a0 ?Add@?$TArray@UTModulatorTableArchive@@@@QAEHABUTModulatorTableArchive@@@Z // The unrecovered caller path still needs to emit this TArray instance.
// FUNCTION: SHH 0x110256a0 ??$WriteArrayHeader@UTModulatorTableArchive@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTModulatorTableArchive@@@@@Z
// FUNCTION: SHH 0x11025760 ?Erase@?$TArray@UTModulatorTableArchive@@@@QAEXPAUTModulatorTableArchive@@0@Z
// FUNCTION: SHH 0x11025860 ?Expand@?$TArray@UTModulatorTableArchive@@@@AAEXH@Z
// STUB: SHH 0x11025900 ?MoveToNewBuffer@?$TArray@UTModulatorTableArchive@@@@AAEXXZ // The unrecovered caller path still needs to emit this TArray instance.
// STUB: SHH 0x11025a10 ?SetAllocLength@?$TArray@UTModulatorTableArchive@@@@QAEXH@Z // The shared TArray body compiles with different locals or unwind data for this instance.
// STUB: SHH 0x11025b70 ?Allocate@?$TArray@UTModulatorTableArchive@@@@CAPAUTModulatorTableArchive@@H@Z // The shared TArray body compiles with different locals or unwind data for this instance.
// FUNCTION: SHH 0x11025bc0 ??$UninitializedCopy@PAUTModulatorTableArchive@@PAU1@@opt@@YAXPAUTModulatorTableArchive@@00@Z
// FUNCTION: SHH 0x11025c90 ??$Move@PAUTModulatorTableArchive@@PAU1@@opt@@YAXPAUTModulatorTableArchive@@00@Z
