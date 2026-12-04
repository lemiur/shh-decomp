#include <stdio.h>
#include "SHV_IPersistentData.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdArchive.h"
#include "../../Slayer/Standard/StdMem_Helper.h"
#include "../../Slayer/Standard/StdString.h"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/IInstancePtrGOInterface.h"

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

void ISilentHillPersistentData::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10e2f240
{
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

void TSilentHillPersistentDataManager::ClearCheckpoint() // STUB: SHH 0x10e2f670
{
}

void TSilentHillPersistentDataManager::CopySaveGameDataIntoPersistentData(const unsigned char* pData) // FUNCTION: SHH 0x10e2f6f0
{
	MemCpy(m_persistentData, pData, 0xA5000);
	m_bDataLoaded = true;
}

void TSilentHillPersistentDataManager::ReadInData() // STUB: SHH 0x10e2f730
{
}

void TSilentHillPersistentDataManager::WriteOutData() // STUB: SHH 0x10e2f780
{
}

void TSilentHillPersistentDataManager::GatherPersistentData() // STUB: SHH 0x10e2f7b0
{
}

void TSilentHillPersistentDataManager::GatherSettings() // STUB: SHH 0x10e2f950
{
}

void TSilentHillPersistentDataManager::DistributePersistentData() // STUB: SHH 0x10e2faf0
{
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

void TSilentHillPersistentDataManager::SerializeSettings(TArchive& archive) // STUB: SHH 0x10e2fc10
{
}

void TSilentHillPersistentDataManager::SerializeRelevantParams(TArchive& archive) // STUB: SHH 0x10e2fd50
{
}

void TSilentHillPersistentDataManager::SerializePlayerInventory(TArchive& archive) // STUB: SHH 0x10e30270
{
}

void TSilentHillPersistentDataManager::SerializePersistentSingletons(TArchive& archive) // STUB: SHH 0x10e30420
{
}

void TSilentHillPersistentDataManager::SerializeVariableSystem(TArchive& archive) // STUB: SHH 0x10e304b0
{
}

void TSilentHillPersistentDataManager::SerializeLevelData(TArchive& archive) // STUB: SHH 0x10e30660
{
}

void TSilentHillPersistentDataManager::UpdatePlayerInventoryString() // STUB: SHH 0x10e30e50
{
}

void TSilentHillPersistentDataManager::Temp_ClearDataFile() // STUB: SHH 0x10e311a0
{
}

bool TSilentHillPersistentDataManager::Temp_ReadDataFile() // STUB: SHH 0x10e311d0
{
	return false; // STUB: the copy-then-read control flow is not yet decoded.
}

void TSilentHillPersistentDataManager::Temp_WriteDataFile() // STUB: SHH 0x10e31320
{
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
