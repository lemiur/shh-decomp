#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include <stdio.h>
#include "SHV_IPersistentData.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdArchive.h"
#include "../../Slayer/Standard/StdMem_Helper.h"
#include "../../Slayer/Standard/StdString.h"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "InstanceManager.h"
#include "StdFile.h"
#include "../../Slayer/Standard/StdFileHandle.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "SHV_IAlex.h"
#include "SHV_ObjectiveSystem.h"
#include "SHV_JournalSystem.h"
#include "SHV_MapSystem.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "SHV_IRadio.h"
#include "SHV_ControllerRemap.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
// include: c:\slayer\PC\Slayer\StdOS
INSTANCE_IMPLEMENT(ISilentHillPersistentData, IEntity) // FUNCTION: SHH 0x10e2f110 // FUNCTION: SHH 0x10e2f120 // FUNCTION: SHH 0x10e2f130 // FUNCTION: SHH 0x10e2f140 // FUNCTION: SHH 0x10e2f150

TSilentHillPersistentDataManager* TSilentHillPersistentDataManager::s_pInstance;
unsigned char* TSilentHillPersistentDataManager::s_staticPersistentData = 0;
// Starts with an empty list of persistent objects.
ISilentHillPersistentData::ISilentHillPersistentData() // FUNCTION: SHH 0x10e2f190
{
}
// Exposes the list of objects in the level whose state is to be kept.
void ISilentHillPersistentData::Prop_Serialize() // FUNCTION: SHH 0x10e2f1f0
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtrList<IObject>("Persistent Object List", m_dPersistentDataList, 0x200, 0)->SetHelpText("The list of objects which have data that needs to be persistent.");
}
// Draws a green link to every listed object in the editor.
void ISilentHillPersistentData::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e2f240
{
	IEntity::SlayEd_QueryDrawInfo(dList);

	for (int i = 0; i < m_dPersistentDataList.Length(); i++)
		dList.Add(new TInstRenderDataLink(this, m_dPersistentDataList.At(i), TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
}
// Reads or writes the persistent state of the listed objects, skipping empty entries.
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
// Creates the manager and, if it does not exist yet, the buffer that keeps the data between maps.
void TSilentHillPersistentDataManager::CreateInstance() // FUNCTION: SHH 0x10e2f460
{
	s_pInstance = new TSilentHillPersistentDataManager();
	if (s_staticPersistentData == 0)
	{
		s_staticPersistentData = new unsigned char[0xA5000];
	}
}
// Deletes the manager. The buffer that keeps the data between maps stays.
void TSilentHillPersistentDataManager::DestroyInstance() // FUNCTION: SHH 0x10e2f510
{
	delete s_pInstance;
	s_pInstance = 0;
}
// Returns the manager, or null if it has not been created.
TSilentHillPersistentDataManager* TSilentHillPersistentDataManager::GetInstance() // FUNCTION: SHH 0x10e2f570
{
	return s_pInstance;
}
// Allocates and clears the persistent data of 675,840 bytes. Nothing counts as loaded yet.
TSilentHillPersistentDataManager::TSilentHillPersistentDataManager() // FUNCTION: SHH 0x10e2f580
{
	m_bDataLoaded = false;
	unk175 = false;
	m_dataSize = 0xA5000;
	m_persistentData = new unsigned char[m_dataSize];
	MemSet(m_persistentData, 0, m_dataSize);
}
// Frees the manager's copy of the persistent data.
TSilentHillPersistentDataManager::~TSilentHillPersistentDataManager() // FUNCTION: SHH 0x10e2f610
{
	delete[] m_persistentData;
	m_persistentData = 0;
}
// Records the player's health and items, then collects the whole state of the game.
void TSilentHillPersistentDataManager::SaveCheckpoint() // FUNCTION: SHH 0x10e2f650
{
	UpdatePlayerInventoryString();
	GatherPersistentData();
}
// Forgets the progress: resets the variables, items, health, costume and flashlight.
void TSilentHillPersistentDataManager::ClearCheckpoint() // FUNCTION: SHH 0x10e2f670
{
	TVariableSystem::GetInstance()->ReloadVariableDefinitions(0);
	IStandard->base.pIF->pStaticParams->savedPickups = "";
	IStandard->base.pIF->pStaticParams->equippedPickup = "";
	IStandard->base.pIF->pStaticParams->playerHealth = 0.0f;
	IAlex::m_sCostumeIndex = 0;
	TFlashlight::m_bOn = false;
}
// Takes over the data of a save game. DistributePersistentData then applies it to the game.
void TSilentHillPersistentDataManager::CopySaveGameDataIntoPersistentData(const unsigned char* pData) // FUNCTION: SHH 0x10e2f6f0
{
	MemCpy(m_persistentData, pData, 0xA5000);
	m_bDataLoaded = true;
}
// Takes over the data kept from the previous map, if the startup parameters ask for it.
void TSilentHillPersistentDataManager::ReadInData() // FUNCTION: SHH 0x10e2f730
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
// Keeps the data for the next map and sets the startup parameter that makes that map load it.
void TSilentHillPersistentDataManager::WriteOutData() // FUNCTION: SHH 0x10e2f780
{
	IStandard->base.pIF->pStaticParams->loadPersistentData = true;
	Temp_WriteDataFile();
}
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "../../SrcCore/GCore/ICinematicLoader.h"
#include "../../SrcCore/GCore/GObjects/WpnComAmmo.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#undef GetObject
#include "../../SrcCore/GCore/GObjects/GO.h"
enum { PERSISTENT_DATA_LEVEL_SIZE = 0x7800, PERSISTENT_DATA_SIZE = 0xA5000 };














// Collects the settings, player state, objectives, journal, variables and the state of the current level into
// the persistent data, which has a fixed size.
void TSilentHillPersistentDataManager::GatherPersistentData() // FUNCTION: SHH 0x10e2f7b0
{


	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);





	TArchiveWriteFile archive(fileHandle, false);
	SerializeAllData(archive);

	unsigned int archiveLength = fileHandle->m_dMemoryFile.Length();





	ASSERTMSG(archiveLength <= m_dataSize, TString("Serialization data does not fit in Persistent Data, need to increase size."));
	MemCpy(m_persistentData, StdFile::MemoryFileQueryData(fileHandle), archiveLength);
	StdFile::MemoryFileClose(fileHandle);
}
// Updates only the settings at the front of the persistent data. The recorded progress stays as it was.
void TSilentHillPersistentDataManager::GatherSettings() // FUNCTION: SHH 0x10e2f950
{
	const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);


	TArchiveWriteFile archive(fileHandle, false);
	SerializeSettings(archive);

	unsigned int archiveLength = fileHandle->m_dMemoryFile.Length();


	ASSERTMSG(archiveLength <= m_dataSize, TString("Serialization data does not fit in Persistent Data, need to increase size."));
	MemCpy(m_persistentData, StdFile::MemoryFileQueryData(fileHandle), archiveLength);
	StdFile::MemoryFileClose(fileHandle);
}
// Applies the loaded data to the game. If nothing was loaded, collects the current state instead.
void TSilentHillPersistentDataManager::DistributePersistentData() // FUNCTION: SHH 0x10e2faf0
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
// Reads or writes everything that is saved, in the fixed order of the save data.
void TSilentHillPersistentDataManager::SerializeAllData(TArchive& archive) // FUNCTION: SHH 0x10e2fbb0
{
	SerializeSettings(archive);
	SerializeRelevantParams(archive);
	SerializePlayerInventory(archive);
	SerializePersistentSingletons(archive);
	SerializeVariableSystem(archive);
	SerializeLevelData(archive);
}
// Reads or writes the radio volume, the controller settings and the loading screen tip.
void TSilentHillPersistentDataManager::SerializeSettings(TArchive& archive) // FUNCTION: SHH 0x10e2fc10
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
// Reads or writes the player's equipment, costume and health. Aborts if the save has another game version.
void TSilentHillPersistentDataManager::SerializeRelevantParams(TArchive& archive) // FUNCTION: SHH 0x10e2fd50
{

















	archive << ISilentHillRadio::s_bToggledOn;
	archive << TFlashlight::m_bOn;
	archive << IAlex::m_sCostumeIndex;

	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	ASSERT(pAlex);

	TString mapName;
	TGO::Map_QueryName(mapName);
	if (StrICmp(*mapName, "M01_Nightmare") == 0 || StrICmp(*mapName, "shell") == 0)
		pAlex->unk2379 = true;
	else
		pAlex->unk2379 = false;

	if (pAlex->unk2379 || !pAlex->unk2378)
	{
		pAlex->unk237A = false;
		pAlex->unk237B = false;
	}
	else if (!archive.IsReading())
	{
		if (static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->IsPartOn(pAlex, TIDStringLiteral("FlashLight:FlashLight")))
			pAlex->unk237B = true;
		if (static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->IsPartOn(pAlex, TIDStringLiteral("WalkieTalkie_01:polySurface8")))
			pAlex->unk237A = true;
	}

	archive << pAlex->unk237A;
	archive << pAlex->unk237B;

	if (StrIStr(*mapName, "M15"))
	{
		pAlex->unk237B = false;
		TFlashlight::m_bOn = false;
	}

	Sessions::TSilentHillLoadSaveInterface::Serialize(archive);

	archive << IStandard->base.pIF->pStaticParams->playerHealth;

	char szFixedVarSpace[32];
	MemSet(szFixedVarSpace, 0, sizeof(szFixedVarSpace));
	if (archive.IsReading())
	{
		archive.Serialize(szFixedVarSpace, sizeof(szFixedVarSpace));
		IStandard->base.pIF->pStaticParams->equippedPickup = TString(szFixedVarSpace);
	}
	else
	{
		StrCpy(szFixedVarSpace, *IStandard->base.pIF->pStaticParams->equippedPickup);
		archive.Serialize(szFixedVarSpace, sizeof(szFixedVarSpace));
	}

	int versionMajor = IStandard->base.pIF->pStaticParams->version_major;
	int versionMinor = IStandard->base.pIF->pStaticParams->version_minor;
	archive << versionMinor;
	archive << versionMajor;

	if (versionMajor != IStandard->base.pIF->pStaticParams->version_major)
		Abort(TErrorString("Save game build version (%d.%d) doesn't match current build version (%d.%d).  Delete your old save game file.", versionMajor, versionMinor, IStandard->base.pIF->pStaticParams->version_major, IStandard->base.pIF->pStaticParams->version_minor));
	if (versionMinor != IStandard->base.pIF->pStaticParams->version_minor)
		Abort(TErrorString("Save game build version (%d.%d) doesn't match current build version (%d.%d).  Delete your old save game file.", versionMajor, versionMinor, IStandard->base.pIF->pStaticParams->version_major, IStandard->base.pIF->pStaticParams->version_minor));
}










enum { MAX_INVENTORY_STRING_LENGTH = 2048 };
enum { MAX_VARIABLESYSTEM_STRING_LENGTH = 4096 };
// Reads or writes the text list of the player's items, always as 2048 characters.
void TSilentHillPersistentDataManager::SerializePlayerInventory(TArchive& archive) // FUNCTION: SHH 0x10e30270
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
// Reads or writes the state of the objectives, the journal and the maps. The user interface saves nothing.
void TSilentHillPersistentDataManager::SerializePersistentSingletons(TArchive& archive) // FUNCTION: SHH 0x10e30420
{
	static_cast<ISilentHillObjectiveManager*>(ISilentHillObjectiveManager::GetSingleton())->SerializePersistentData(archive);
	static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->SerializePersistentData(archive);
	static_cast<ISilentHillMapManager*>(ISilentHillMapManager::GetSingleton())->SerializePersistentData(archive);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->SerializePersistentData(archive);
}
// Reads or writes the global game variables as one text of 4096 characters. Object pointers are left out.
void TSilentHillPersistentDataManager::SerializeVariableSystem(TArchive& archive) // FUNCTION: SHH 0x10e304b0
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
// Reads or writes the state of the current level in that level's own slot. A few maps are not saved.
void TSilentHillPersistentDataManager::SerializeLevelData(TArchive& archive) // FUNCTION: SHH 0x10e30660
{
	TString fullLevelName;
	if (!TGO::Map_QueryName(fullLevelName) || fullLevelName.IsEmpty())
		return;
	if (StrICmp(*fullLevelName, "shell") == 0)
		return;
	if (StrICmp(*fullLevelName, "m09_050b_lake") == 0)
		return;
	if (StrICmp(*fullLevelName, "m15_010_010") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_020") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_030_010") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_040") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_045_010") == 0)
		return;
	else if (StrICmp(*fullLevelName, "m15_060") == 0)
		return;

	int levelIndex = m_levelList.GetIndex(fullLevelName);
	if (!archive.IsReading() && levelIndex == -1)
		m_levelList.AddLevel(fullLevelName);

	m_levelList.Serialize(archive);
	levelIndex = m_levelList.GetIndex(fullLevelName);
	if (levelIndex == -1)
		return;

	int levelArchivePosition = archive.Pos() + levelIndex * PERSISTENT_DATA_LEVEL_SIZE;
	if (!archive.IsReading())
	{

































		ASSERTMSG(levelArchivePosition + PERSISTENT_DATA_LEVEL_SIZE < PERSISTENT_DATA_SIZE, "Level will write beyond persistent data buffer! Increase PERSISTENT_DATA_SIZE! levelArchivePosition %d");

		const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, m_persistentData, m_dataSize);
		TArchiveReadFile readArchive(fileHandle, false);
		readArchive.SeekPosition(archive.Pos());
		while (archive.Pos() < levelArchivePosition)
		{
			unsigned char temp;
			readArchive << temp;
			archive << temp;
		}
		StdFile::MemoryFileClose(fileHandle);
	}

	archive.SeekPosition(levelArchivePosition);




	ASSERTMSG(archive.Pos() == levelArchivePosition, "archive.Pos() %d levelArchivePosition %d");

	TArray<IObject*> dPersistentDataList;
	TGO::List_GetNearObject(dPersistentDataList, TProximity(), ISilentHillPersistentData::GetClassScriptDef(), true, -1, false);
	for (int i = 0; i < dPersistentDataList.Length(); i++)
	{
		ISilentHillPersistentData* pData = rtti_cast<ISilentHillPersistentData>(dPersistentDataList[i]);
		if (!pData)
			continue;
		pData->SerializePersistentDataList(archive);
	}

	static_cast<ICinematicLoader*>(ICinematicLoader::GetSingleton())->SerializePersistentData(archive);

	Log(TString("Using %d bytes for persistent level data.", archive.Pos() - levelArchivePosition));






	ASSERTMSG(archive.Pos() < levelArchivePosition + PERSISTENT_DATA_LEVEL_SIZE, "archive.Pos() %d levelArchivePosition %d");
}
// Records the player's health, items with their ammo, and equipped item. Does nothing in the shell.
void TSilentHillPersistentDataManager::UpdatePlayerInventoryString() // FUNCTION: SHH 0x10e30e50
{
	TString fullLevelName;
	TGO::Map_QueryName(fullLevelName);
	if (StrICmp(*fullLevelName, "shell") == 0)
		return;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		IStandard->base.pIF->pStaticParams->playerHealth = TGO::GetPlayer()->m_health.current;

		TCharacterInventory* pInventory = pPlayer->Inventory();
		if (pInventory)
		{
			TString PickupsString;
			const TArray<IPickup*>& dItems = pInventory->Items();
			for (int i = 0, nItems = dItems.Length(); i < nItems; i++)
			{
				int ammoInClip = 0;
				int unloadedAmmo = 0;
				int maxClipAmmo = 0;
				IWeapon* pWeapon = rtti_cast<IWeapon>(dItems[i]);
				if (pWeapon && pWeapon->Weapon_HasRangedComponent())
				{
					TArray<TWeaponComponentBase*> dComponentList;
					pWeapon->GetComponents("Ammo", dComponentList);
					if (dComponentList.Length() > 0)
					{
						TWeaponComponentAmmo* pAmmo = (TWeaponComponentAmmo*)dComponentList[0];
						ammoInClip = pAmmo->GetCurrentAmmoInClip();
						unloadedAmmo = pAmmo->GetUnloadedAmmo();
						maxClipAmmo = pAmmo->GetAmmoPerClip();
					}
				}
				PickupsString.Append(TString("%s:%d:%d:%d,", dItems[i]->GetName(), ammoInClip, unloadedAmmo, maxClipAmmo));
			}

			IStandard->base.pIF->pStaticParams->savedPickups = PickupsString;

			if (pInventory->HeldItem())
			{
				IStandard->base.pIF->pStaticParams->equippedPickup = pInventory->HeldItem()->GetName();
			}
			else if (pInventory->GetLastHeld())
			{
				IPickup* pLastHeld = rtti_cast<IPickup>(TGO::GetObject(pInventory->GetLastHeld(), false));
				if (pLastHeld)
					IStandard->base.pIF->pStaticParams->equippedPickup = pLastHeld->GetName();
			}
		}
	}
}
// Does nothing: it returns before the call that would delete the data file.
void TSilentHillPersistentDataManager::Temp_ClearDataFile() // FUNCTION: SHH 0x10e311a0
{
	// The PC build keeps the persistent data in memory, so the file is never deleted.
	if (true)
		return;

	StdFile::Delete("persistentData.per");
}
// Copies the data kept in memory from the last map. The file is never read. Always returns true.
bool TSilentHillPersistentDataManager::Temp_ReadDataFile() // FUNCTION: SHH 0x10e311d0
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
// Copies the data to the buffer that outlives the map. The file is never written.
void TSilentHillPersistentDataManager::Temp_WriteDataFile() // FUNCTION: SHH 0x10e31320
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
// Leaves the level name unset.
TLevelData::TLevelData() // FUNCTION: SHH 0x10e313b0
{
}
// Stores the level name, cut to 19 characters.
TLevelData::TLevelData(const TString& levelName) // FUNCTION: SHH 0x10e313c0
{
	TString modifiedLevelName(levelName);

	if (modifiedLevelName.Length() >= 20)
	{
		modifiedLevelName = modifiedLevelName.Mid(0, 19);
	}
	StrCpy(m_levelName, *modifiedLevelName);
}
// Compares the names without regard to case. A name of 20 or more characters never matches.
bool TLevelData::IsLevel(const TString& levelName) // FUNCTION: SHH 0x10e31470
{
	return StrNICmp(m_levelName, *levelName, sizeof(m_levelName)) == 0;
}
// Reads or writes the level name, and prints it after reading.
void TLevelData::Serialize(TArchive& archive) // FUNCTION: SHH 0x10e314a0
{
	unsigned int offset = archive.Pos();

	archive.Serialize(m_levelName, sizeof(m_levelName));
	if (archive.IsReading())
	{
		printf("Read level name at offset 0x%x as '%s'\n", offset, m_levelName);
	}
}
// Starts an empty list.
TLevelList::TLevelList() // FUNCTION: SHH 0x10e31500
{
	nextLevelData = 0;
}
// Returns the level's index, which is also the number of its slot in the save data, or -1 if not listed.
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




























































// Appends a level to the list. There is room for 18 names, but the assert already fails when the 18th is added.
void TLevelList::AddLevel(const TString& levelName) // FUNCTION: SHH 0x10e315a0
{
	dLevelData[nextLevelData] = TLevelData(levelName);
	nextLevelData++;
	ASSERT(nextLevelData < MAX_SILENT_HILL_LEVELS);
}
// Reads or writes the number of listed levels and all 18 name fields.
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

// FUNCTION: SHH 0x10e32380 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillPersistentData@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e323b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillPersistentData@@@@MAEPAUIInstance@@XZ


#include "StdRtti.h"

// FUNCTION: SHH 0x10e32190 ??$rtti_cast@UISilentHillPersistentData@@@@YAPAUISilentHillPersistentData@@PAUTRTTI@@@Z

