#include <stdio.h>
#include "SHV_IPersistentData.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdArchive.h"
#include "../../Slayer/Standard/StdMem_Helper.h"
#include "../../Slayer/Standard/StdString.h"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/IInstancePtrGOInterface.h"
#include "../../Slayer/Standard/StdFile.h"
#include "../../Slayer/Standard/StdFileHandle.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "SHV_IAlex.h"
#include "SHV_TFlashlight.h"
#include "SHV_ObjectiveSystem.h"
#include "SHV_JournalSystem.h"
#include "SHV_MapSystem.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "SHV_IRadio.h"
#include "SHV_ControllerRemap.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"

INSTANCE_IMPLEMENT(ISilentHillPersistentData, IEntity) // FUNCTION: SHH 0x10e2f110 // FUNCTION: SHH 0x10e2f120 // FUNCTION: SHH 0x10e2f130 // FUNCTION: SHH 0x10e2f140 // FUNCTION: SHH 0x10e2f150

TSilentHillPersistentDataManager* TSilentHillPersistentDataManager::s_pInstance;
unsigned char* TSilentHillPersistentDataManager::s_staticPersistentData;

ISilentHillPersistentData::ISilentHillPersistentData() // FUNCTION: SHH 0x10e2f190
{
}

void ISilentHillPersistentData::Prop_Serialize() // FUNCTION: SHH 0x10e2f1f0
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtrList<IObject>("Persistent Object List", m_dPersistentDataList, 0x200, 0)->SetHelpText("The list of objects which have data to persist");
}

void ISilentHillPersistentData::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10e2f240 // Lock-free SAME; awaiting a match run.
{
	IEntity::SlayEd_QueryDrawInfo(dList);

	for (int i = 0; i < m_dPersistentDataList.Length(); i++)
		dList.Add(new TInstRenderDataLink(this, m_dPersistentDataList.At(i), TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
}

void ISilentHillPersistentData::SerializePersistentDataList(TArchive& aArchive) // FUNCTION: SHH 0x10e2f3e0
{
	for (int i = 0; i < m_dPersistentDataList.Length(); i++)
	{
		IObject* pObject = m_dPersistentDataList.At(i);
		if (pObject)
		{
			pObject->SerializePersistentData(aArchive);
		}
	}
}

void TSilentHillPersistentDataManager::CreateInstance() // FUNCTION: SHH 0x10e2f460
{
	s_pInstance = new TSilentHillPersistentDataManager();
	if (s_staticPersistentData == 0)
	{
		s_staticPersistentData = new unsigned char[0xA5000];
	}
}

void TSilentHillPersistentDataManager::DestroyInstance() // FUNCTION: SHH 0x10e2f510
{
	delete s_pInstance;
	s_pInstance = 0;
}

TSilentHillPersistentDataManager* TSilentHillPersistentDataManager::GetInstance() // FUNCTION: SHH 0x10e2f570
{
	return s_pInstance;
}

TSilentHillPersistentDataManager::TSilentHillPersistentDataManager() // FUNCTION: SHH 0x10e2f580
{
	m_bDataLoaded = false;
	unk175 = false;
	m_dataSize = 0xA5000;
	m_persistentData = new unsigned char[m_dataSize];
	MemSet(m_persistentData, 0, m_dataSize);
}

TSilentHillPersistentDataManager::~TSilentHillPersistentDataManager() // FUNCTION: SHH 0x10e2f610
{
	delete[] m_persistentData;
	m_persistentData = 0;
}

void TSilentHillPersistentDataManager::SaveCheckpoint() // FUNCTION: SHH 0x10e2f650
{
	UpdatePlayerInventoryString();
	GatherPersistentData();
}

void TSilentHillPersistentDataManager::ClearCheckpoint() // STUB: SHH 0x10e2f670 // Lock-free SAME; awaiting a match run.
{
	TVariableSystem::GetInstance()->ReloadVariableDefinitions(0);
	IStandard->base.pIF->pStaticParams->savedPickups = "";
	IStandard->base.pIF->pStaticParams->equippedPickup = "";
	IStandard->base.pIF->pStaticParams->playerHealth = 0.0f;
	IAlex::m_sCostumeIndex = 0;
	TFlashlight::m_bOn = false;
}

void TSilentHillPersistentDataManager::CopySaveGameDataIntoPersistentData(const unsigned char* pData) // FUNCTION: SHH 0x10e2f6f0
{
	MemCpy(m_persistentData, pData, 0xA5000);
	m_bDataLoaded = true;
}

void TSilentHillPersistentDataManager::ReadInData() // STUB: SHH 0x10e2f730 // Lock-free SAME; awaiting a match run.
{
	if (IStandard->base.pIF->pStaticParams->loadPersistentData)
	{
		if (Temp_ReadDataFile())
			m_bDataLoaded = true;
	}
	else
	{
		Temp_ClearDataFile();
	}
}

void TSilentHillPersistentDataManager::WriteOutData() // STUB: SHH 0x10e2f780 // Lock-free SAME; awaiting a match run.
{
	IStandard->base.pIF->pStaticParams->loadPersistentData = true;
	Temp_WriteDataFile();
}
























void TSilentHillPersistentDataManager::GatherPersistentData() // STUB: SHH 0x10e2f7b0 // Lock-free SAME; awaiting a match run.
{


	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);





	TArchiveWriteFile archive(fileHandle, false);
	SerializeAllData(archive);

	unsigned int archiveLength = fileHandle->m_dMemoryFile.Length();





	ASSERTMSG(archiveLength <= m_dataSize, TString("Serialization data does not fit in Persistent Data, need to increase size."));
	MemCpy(m_persistentData, StdFile::MemoryFileQueryData(fileHandle), archiveLength);
	StdFile::MemoryFileClose(fileHandle);
}

void TSilentHillPersistentDataManager::GatherSettings() // STUB: SHH 0x10e2f950 // Lock-free SAME; awaiting a match run.
{
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);


	TArchiveWriteFile archive(fileHandle, false);
	SerializeSettings(archive);

	unsigned int archiveLength = fileHandle->m_dMemoryFile.Length();


	ASSERTMSG(archiveLength <= m_dataSize, TString("Serialization data does not fit in Persistent Data, need to increase size."));
	MemCpy(m_persistentData, StdFile::MemoryFileQueryData(fileHandle), archiveLength);
	StdFile::MemoryFileClose(fileHandle);
}

void TSilentHillPersistentDataManager::DistributePersistentData() // STUB: SHH 0x10e2faf0 // Lock-free SAME; awaiting a match run.
{
	if (!m_bDataLoaded)
	{
		GatherPersistentData();
		return;
	}

	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, m_persistentData, m_dataSize);
	TArchiveReadFile archive(fileHandle, false);
	SerializeAllData(archive);
	StdFile::MemoryFileClose(fileHandle);
}

void TSilentHillPersistentDataManager::SerializeAllData(TArchive& archive) // FUNCTION: SHH 0x10e2fbb0
{
	SerializeSettings(archive);
	SerializeRelevantParams(archive);
	SerializePlayerInventory(archive);
	SerializePersistentSingletons(archive);
	SerializeVariableSystem(archive);
	SerializeLevelData(archive);
}

void TSilentHillPersistentDataManager::SerializeSettings(TArchive& archive) // STUB: SHH 0x10e2fc10 // Lock-free SAME; awaiting a match run.
{
	archive << ISilentHillRadio::s_globalRadioVolume;
	static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->SerializePersistentData(archive);

	char loadingScreenTipString[20];
	if (archive.IsReading())
	{
		for (int i = 0; i < 20; i++)
			archive << loadingScreenTipString[i];

		IStandard->base.pIF->pStaticParams->strLoadingScreenTip = TString(loadingScreenTipString);
	}
	else
	{
		StrCpy(loadingScreenTipString, IStandard->base.pIF->pStaticParams->strLoadingScreenTip.GetBufPtr());

		for (int i = 0; i < 20; i++)
			archive << loadingScreenTipString[i];
	}
}

void TSilentHillPersistentDataManager::SerializeRelevantParams(TArchive& archive) // STUB: SHH 0x10e2fd50
{
}

























































































enum { MAX_INVENTORY_STRING_LENGTH = 2048 };
enum { MAX_VARIABLESYSTEM_STRING_LENGTH = 4096 };

void TSilentHillPersistentDataManager::SerializePlayerInventory(TArchive& archive) // STUB: SHH 0x10e30270 // Lock-free SAME; awaiting a match run.
{
	char inventoryString[MAX_INVENTORY_STRING_LENGTH];

	if (archive.IsReading())
	{
		for (int i = 0; i < MAX_INVENTORY_STRING_LENGTH; i++)
			archive << inventoryString[i];

		IStandard->base.pIF->pStaticParams->savedPickups = TString(inventoryString);
	}
	else
	{

		ASSERT(IStandard->base.pIF->pStaticParams->savedPickups.Length() <= MAX_INVENTORY_STRING_LENGTH);

		StrCpy(inventoryString, IStandard->base.pIF->pStaticParams->savedPickups.GetBufPtr());

		for (int i = 0; i < MAX_INVENTORY_STRING_LENGTH; i++)
			archive << inventoryString[i];
	}
}

void TSilentHillPersistentDataManager::SerializePersistentSingletons(TArchive& archive) // STUB: SHH 0x10e30420 // Lock-free SAME; awaiting a match run.
{
	static_cast<ISilentHillObjectiveManager*>(ISilentHillObjectiveManager::GetSingleton())->SerializePersistentData(archive);
	static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->SerializePersistentData(archive);
	static_cast<ISilentHillMapManager*>(ISilentHillMapManager::GetSingleton())->SerializePersistentData(archive);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->SerializePersistentData(archive);
}

void TSilentHillPersistentDataManager::SerializeVariableSystem(TArchive& archive) // STUB: SHH 0x10e304b0 // Lock-free differs only by the stack probe name (__chkstk vs retail __alloca_probe); awaiting a match run.
{
	TString variableString;
	char szFixedVarSpace[MAX_VARIABLESYSTEM_STRING_LENGTH];



	MemSet(szFixedVarSpace, 0, MAX_VARIABLESYSTEM_STRING_LENGTH);

	if (archive.IsReading())
	{
		archive.Serialize(szFixedVarSpace, MAX_VARIABLESYSTEM_STRING_LENGTH);
		TVariableSystem::GetInstance()->LoadVariablesFromRelaunch(TString(szFixedVarSpace));
	}
	else
	{
		TVariableSystem::GetInstance()->SaveVariablesForRelaunch(variableString);
		ASSERTMSG(variableString.Length() < MAX_VARIABLESYSTEM_STRING_LENGTH, TErrorString("VariableSystem save data is too big!"));
		StrCpy(szFixedVarSpace, variableString.GetBufPtr());
		archive.Serialize(szFixedVarSpace, MAX_VARIABLESYSTEM_STRING_LENGTH);
	}
}

void TSilentHillPersistentDataManager::SerializeLevelData(TArchive& archive) // STUB: SHH 0x10e30660
{
}

void TSilentHillPersistentDataManager::UpdatePlayerInventoryString() // STUB: SHH 0x10e30e50
{
}

void TSilentHillPersistentDataManager::Temp_ClearDataFile() // STUB: SHH 0x10e311a0 // Lock-free SAME; awaiting a match run.
{
	// The PC build keeps the persistent data in memory, so the file is never deleted.
	if (true)
		return;

	StdFile::Delete("persistentData.per");
}

bool TSilentHillPersistentDataManager::Temp_ReadDataFile() // STUB: SHH 0x10e311d0 // Lock-free SAME; awaiting a match run.
{
	bool bLoaded = false;

	// The PC build keeps the persistent data in a static buffer rather than a file.
	MemCpy(m_persistentData, s_staticPersistentData, m_dataSize);
	bLoaded = true;

	if (!bLoaded)
	{
		const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, "persistentData.per", true);
		if (fileHandle)
		{
			if (StdFile::Serialize(fileHandle, m_dataSize, m_persistentData) == 0)
				bLoaded = true;
			StdFile::Close(fileHandle);
		}
	}

	if (!bLoaded)
		Warning(WARNING_Programming, TString("SAVE DATA was not loaded!"));

	return bLoaded;
}

void TSilentHillPersistentDataManager::Temp_WriteDataFile() // STUB: SHH 0x10e31320 // Lock-free SAME; awaiting a match run.
{
	bool bSaved = false;

	// The PC build keeps the persistent data in a static buffer rather than a file.
	MemCpy(s_staticPersistentData, m_persistentData, m_dataSize);
	bSaved = true;

	if (!bSaved)
	{
		const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, "persistentData.per", true);
		if (fileHandle)
		{
			StdFile::Serialize(fileHandle, m_dataSize, m_persistentData);
			StdFile::Close(fileHandle);
		}
	}
}

TLevelData::TLevelData() // FUNCTION: SHH 0x10e313b0
{
}

TLevelData::TLevelData(const TString& levelName) // FUNCTION: SHH 0x10e313c0
{
	TString modifiedLevelName(levelName);

	if (modifiedLevelName.Length() >= 20)
	{
		modifiedLevelName = modifiedLevelName.Mid(0, 19);
	}
	StrCpy(m_levelName, *modifiedLevelName);
}

bool TLevelData::IsLevel(const TString& levelName) // FUNCTION: SHH 0x10e31470
{
	return StrNICmp(m_levelName, *levelName, sizeof(m_levelName)) == 0;
}

void TLevelData::Serialize(TArchive& archive) // FUNCTION: SHH 0x10e314a0
{
	unsigned int offset = archive.Pos();

	archive.Serialize(m_levelName, sizeof(m_levelName));
	if (archive.IsReading())
	{
		printf("Read level name at offset 0x%x as '%s'", offset, m_levelName);
	}
}

TLevelList::TLevelList() // FUNCTION: SHH 0x10e31500
{
	nextLevelData = 0;
}

int TLevelList::GetIndex(const TString& levelName) // FUNCTION: SHH 0x10e31550
{
	for (int i = 0; i < MAX_SILENT_HILL_LEVELS; i++)
	{
		if (dLevelData[i].IsLevel(levelName))
		{
			return i;
		}
	}
	return -1;
}

























































































































































































































void TLevelList::AddLevel(const TString& levelName) // FUNCTION: SHH 0x10e315a0
{
	dLevelData[nextLevelData] = TLevelData(levelName);
	nextLevelData++;
	ASSERT(nextLevelData < MAX_SILENT_HILL_LEVELS);
}

void TLevelList::Serialize(TArchive& archive) // FUNCTION: SHH 0x10e31630
{
	archive << nextLevelData;
	for (int i = 0; i < MAX_SILENT_HILL_LEVELS; i++)
	{
		dLevelData[i].Serialize(archive);
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10e32100 ??_EISilentHillPersistentData@@UAEPAXI@Z
// FUNCTION: SHH 0x10e32550 ??_E?$TScriptDefTemplate@UISilentHillPersistentData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10e32200 ?CreateInstance@?$TScriptDefTemplate@UISilentHillPersistentData@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillPersistentData>::CreateInstance();
// FUNCTION: SHH 0x10e32380 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillPersistentData@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillPersistentData>::GetTypeInfo();
// FUNCTION: SHH 0x10e323b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillPersistentData@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillPersistentData>::CreateDefaultInstance();

#include "StdRTTI.h"

// FUNCTION: SHH 0x10e32190 ??$rtti_cast@UISilentHillPersistentData@@@@YAPAUISilentHillPersistentData@@PAUTRTTI@@@Z
template ISilentHillPersistentData* rtti_cast<ISilentHillPersistentData>(TRTTI*);
