// include: c:\slayer\PC\Slayer\StdOs
#include <StdGlobalSessionStorage.h>
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../Slayer/Standard/StdDynArray.hpp"

namespace Sessions
{

static const unsigned int SAVE_SLOT_DATA_SIZE = 0xA5000;
static const unsigned int SAVE_GAME_DATA_SIZE = 0x33A800;
static const int CURRENT_SAVE_GAME_VERSION = 14;

static const char* s_pcApplicationFolderName = "Silent Hill Homecoming";
static const char* s_xboxThumbnailFileName = "interface\\XContentThumbnail.png";

TSilentHillLoadSaveInterface* TSilentHillLoadSaveInterface::m_spInstance = 0;
int TSilentHillLoadSaveInterface::m_scurrentUserId = -1;
int TSilentHillLoadSaveInterface::m_scurrentDeviceId = -1;

TSilentHillSaveSlotData::TSilentHillSaveSlotData() // FUNCTION: SHH 0x10ee4180
{
	m_slotData = new unsigned char[SAVE_SLOT_DATA_SIZE];
	MemSet(m_slotData, 0, SAVE_SLOT_DATA_SIZE);
	StrCpy(m_currentLevelName, "");
}

TSilentHillSaveSlotData::~TSilentHillSaveSlotData() // FUNCTION: SHH 0x10ee4210
{
	delete[] m_slotData;
}





















































void TSilentHillSaveSlotData::CopyPersistentDataIntoSlotData(const unsigned char* pData) // FUNCTION: SHH 0x10ee4240 // Save-slot level naming and date capture await byte verification.
{
	TString currentLevelName;
	TGO::Map_QueryName(currentLevelName);

	if (StrICmp(*currentLevelName, "m15_010_010") == 0)
	{
		currentLevelName = "M14_Lair";
	}
	else if (StrICmp(*currentLevelName, "m15_020") == 0)
	{
		currentLevelName = "M14_Lair";
	}
	else if (StrICmp(*currentLevelName, "m15_030_010") == 0)
	{
		currentLevelName = "M14_Lair";
	}
	else if (StrICmp(*currentLevelName, "m15_040") == 0)
	{
		currentLevelName = "M14_Lair";
	}
	else if (StrICmp(*currentLevelName, "m15_045_010") == 0)
	{
		currentLevelName = "M14_Lair";
	}
	else if (StrICmp(*currentLevelName, "m15_060") == 0)
	{
		currentLevelName = "M14_Lair";
	}

	StrCpy(m_currentLevelName, *currentLevelName);

	TSilentHillLoadSaveInterface::Instance()->GetCurrentDateAndTime(m_lastSaveTime);
	MemCpy(m_slotData, pData, SAVE_SLOT_DATA_SIZE);
}

bool TSilentHillSaveSlotData::Serialize(TArchive& arch) // FUNCTION: SHH 0x10ee43e0
{
	m_lastSaveTime.Serialize(arch);
	arch.Serialize(m_currentLevelName, sizeof(m_currentLevelName));
	arch.Serialize(m_slotData, SAVE_SLOT_DATA_SIZE);
	return arch.errorMessage == 0;
}

bool TSilentHillSaveSlotData::IsEmpty() const // FUNCTION: SHH 0x10ee4440
{
	TString currentLevelName(m_currentLevelName);
	return currentLevelName.IsEmpty();
}

TSilentHillSaveGameData::TSilentHillSaveGameData(const char* fileName, const unsigned short* displayName, int displayNameLength, unsigned int dataSize) // FUNCTION: SHH 0x10ee44c0
	: TSaveGameData(fileName, displayName, displayNameLength, dataSize),
	  m_bGameHasBeenBeaten(false),
	  m_bHaveSeenUFOEnding(false),
	  m_currentSlotIndex(0),
	  m_saveGameVersion(CURRENT_SAVE_GAME_VERSION)
{
	MemSet(m_dUnlockedCostumes, 0, sizeof(m_dUnlockedCostumes));
}






















bool TSilentHillSaveGameData::Serialize(TArchive& arch) // FUNCTION: SHH 0x10ee4590 // Version assertion and archive order await byte verification.
{
	if (!SerializeHash(arch))
	{
		return false;
	}

	arch << m_saveGameVersion;


	ASSERTMSG(m_saveGameVersion == CURRENT_SAVE_GAME_VERSION, TString("Save Game with incorrect version attempting to be serialized. Please delete all old saved games."));
	arch << m_currentSlotIndex;
	arch << m_bGameHasBeenBeaten;
	arch << m_bHaveSeenUFOEnding;

	for (int i = 0; i < 5; ++i)
	{
		if (!m_dSlotList[i].Serialize(arch))
		{
			return false;
		}
	}

	for (int costumeIndex = 0; costumeIndex < 6; ++costumeIndex)
	{
		arch << m_dUnlockedCostumes[costumeIndex];
	}

	return arch.errorMessage == 0;
}

void TSilentHillSaveGameData::GetSlotLevelNameList(TArray<TString>& dSlotNameList) const // FUNCTION: SHH 0x10ee4760
{
	for (int i = 0; i < 5; ++i)
	{
		TString slotLevelName;
		m_dSlotList[i].GetLevelName(slotLevelName);
		dSlotNameList.Add(slotLevelName);
	}
}

bool TSilentHillSaveGameData::IsSlotEmpty(int slotIndex) const // FUNCTION: SHH 0x10ee47f0
{
	return m_dSlotList[slotIndex].IsEmpty();
}

void TSilentHillSaveGameData::CopyPersistentDataIntoSlotData(int slotIndex, const unsigned char* pData) // FUNCTION: SHH 0x10ee4820
{
	m_currentSlotIndex = slotIndex;
	m_dSlotList[slotIndex].CopyPersistentDataIntoSlotData(pData);
}

const unsigned char* TSilentHillSaveGameData::GetSlotData(int slotIndex) const // FUNCTION: SHH 0x10ee4860
{
	return m_dSlotList[slotIndex].GetSlotData();
}

void TSilentHillSaveGameData::GetSlotSaveTime(int slotIndex, Sessions::TSessionDateTime& dateTime) const // FUNCTION: SHH 0x10ee4890
{
	m_dSlotList[slotIndex].GetLastSaveTime(dateTime);
}

void TSilentHillSaveGameData::SetCostume(unsigned int costumeIndex, bool unlock) // FUNCTION: SHH 0x10ee48c0
{
	m_dUnlockedCostumes[costumeIndex] = unlock;
}

bool TSilentHillSaveGameData::IsCostumeUnlocked(unsigned int costumeIndex) const // FUNCTION: SHH 0x10ee48e0
{
	return m_dUnlockedCostumes[costumeIndex];
}

void TSilentHillLoadSaveInterface::Create() // FUNCTION: SHH 0x10ee4900
{
	m_spInstance = new TSilentHillLoadSaveInterface;
}

void TSilentHillLoadSaveInterface::Destroy() // FUNCTION: SHH 0x10ee4980
{
	delete m_spInstance;
	m_spInstance = 0;
}

void TSilentHillLoadSaveInterface::Reset() // FUNCTION: SHH 0x10ee49e0
{
}

void TSilentHillLoadSaveInterface::OnMapUnload() // FUNCTION: SHH 0x10ee49f0
{
	TSilentHillLoadSaveInterface* pInst = m_spInstance;
	if (!pInst)
		return;

	if (pInst->m_pGameData && !Mem_DataIsInGlobalHeap(pInst->m_pGameData))
	{
		delete pInst->m_pGameData;
		pInst->m_pGameData = 0;
	}
}

bool TSilentHillLoadSaveInterface::Serialize(TArchive& archive) // FUNCTION: SHH 0x10ee4a80
{
	return archive.errorMessage == 0;
}

TSilentHillLoadSaveInterface::TSilentHillLoadSaveInterface() // FUNCTION: SHH 0x10ee4aa0
	: m_pGameData(0),
	  m_bGameHasBeenBeaten(false),
	  m_bHaveSeenUFOEnding(false),
	  m_bStartScreenSignIn(false),
	  m_bInitialized(false),
	  m_bGuidePausedGame(false)
{
	m_pSessionStorageManager = CreateSessionStorageManager(this);
	MemSet(m_dUnlockedCostumes, 0, sizeof(m_dUnlockedCostumes));
	CreateCurrentGame("Dummy", reinterpret_cast<const unsigned short*>(L"Dummy"));
}

TSilentHillLoadSaveInterface::~TSilentHillLoadSaveInterface() // FUNCTION: SHH 0x10ee4b50
{
	delete m_pGameData;
	m_pGameData = 0;
	Destroy();
}

void TSilentHillLoadSaveInterface::Init() // FUNCTION: SHH 0x10ee4bf0
{
	if (!m_bInitialized)
	{
		TLoadSaveInterface::Init();
	}
	m_bInitialized = true;
}

void TSilentHillLoadSaveInterface::InitInLevel() // STUB: SHH 0x10ee4c20 // Needs the canonical TManager_SilentHill and input user accessor declarations.
{
	// TODO: reconstruct body (needs TManager_SilentHill::m_gameMode + IStandard debug field)
}

void TSilentHillLoadSaveInterface::UnlockCostume(unsigned int costumeIndex) // FUNCTION: SHH 0x10ee4c60
{
	m_dUnlockedCostumes[costumeIndex] = true;
}

void TSilentHillLoadSaveInterface::CopyCostumeDataToGameData() // FUNCTION: SHH 0x10ee4c80
{
	for (unsigned int i = 0; i < 6; ++i)
	{
		if (m_dUnlockedCostumes[i] == true && GetGameData())
		{
			GetGameData()->SetCostume(i, true);
		}
	}

	if (m_bHaveSeenUFOEnding && GetGameData())
	{
		GetGameData()->SetHaveSeenUFOEnding();
	}

	if (m_bGameHasBeenBeaten && GetGameData())
	{
		GetGameData()->SetGameBeaten();
	}
}

void TSilentHillLoadSaveInterface::CopyGameDataToCostumeData() // FUNCTION: SHH 0x10ee4d40
{
	if (GetGameData())
	{
		for (unsigned int i = 0; i < 6; ++i)
		{
			if (GetGameData()->IsCostumeUnlocked(i))
			{
				m_dUnlockedCostumes[i] = true;
			}
		}

		if (GetGameData()->HasSeenUFOEnding())
		{
			m_bHaveSeenUFOEnding = true;
		}

		if (GetGameData()->HasGameBeenBeaten())
		{
			m_bGameHasBeenBeaten = true;
		}
	}
}

void TSilentHillLoadSaveInterface::CreateCurrentGame(const char* fileName, const unsigned short* displayName) // FUNCTION: SHH 0x10ee4df0
{
	if (m_pGameData)
	{
		delete m_pGameData;
	}
	m_pGameData = new TSilentHillSaveGameData(fileName, displayName, MAX_DISPLAY_NAME_LENGTH, SAVE_GAME_DATA_SIZE);
}

void TSilentHillLoadSaveInterface::DestroyCurrentGame() // FUNCTION: SHH 0x10ee4ed0
{
	if (m_pGameData)
	{
		delete m_pGameData;
		m_pGameData = 0;
	}
	CreateCurrentGame("shv_save", reinterpret_cast<const unsigned short*>(L"Silent Hill: Homecoming"));
}

TSessionReturnCode TSilentHillLoadSaveInterface::SaveCurrentGame() // FUNCTION: SHH 0x10ee4f50
{
	m_pSessionStorageManager->SaveGame(m_pGameData, m_scurrentUserId, m_scurrentDeviceId);
	return SRC_Pending;
}

TSessionReturnCode TSilentHillLoadSaveInterface::LoadCurrentGame(bool bLoading) // FUNCTION: SHH 0x10ee4f90
{
	if (!IsUserSignedIn(m_scurrentUserId))
	{
		m_spInstance->ForceUserSignIn();
		return SRC_UserNotSignedIn;
	}

	if (!IsDeviceConnected(m_scurrentDeviceId))
	{
		if (bLoading)
		{
			ForceSelectDevice(m_scurrentUserId, 0);
		}
		else
		{
			ForceSelectDevice(m_scurrentUserId, SAVE_GAME_DATA_SIZE);
		}
		return SRC_DeviceNotAttached;
	}

	CreateCurrentGame("shv_save", reinterpret_cast<const unsigned short*>(L"Silent Hill: Homecoming"));
	m_pSessionStorageManager->LoadGame(m_pGameData, m_scurrentUserId, m_scurrentDeviceId);
	return SRC_Pending;
}

void TSilentHillLoadSaveInterface::OnUserSignedIn(int userIndex) // STUB: SHH 0x10ee5060 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

void TSilentHillLoadSaveInterface::SetUserAsCurrent(int userIndex) // FUNCTION: SHH 0x10ee50d0
{
	m_scurrentUserId = userIndex;
}

void TSilentHillLoadSaveInterface::OnUserSignedOut(int userIndex) // STUB: SHH 0x10ee50f0 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

void TSilentHillLoadSaveInterface::OnGuideActivated() // STUB: SHH 0x10ee5360 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

void TSilentHillLoadSaveInterface::OnGuideDeactivated() // STUB: SHH 0x10ee5420 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

void TSilentHillLoadSaveInterface::OnCustomMusicStarted() // FUNCTION: SHH 0x10ee56d0
{
}

void TSilentHillLoadSaveInterface::OnCustomMusicStopped() // FUNCTION: SHH 0x10ee56e0
{
}

void TSilentHillLoadSaveInterface::OnStorageDeviceSelected(int deviceId) // STUB: SHH 0x10ee56f0 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

void TSilentHillLoadSaveInterface::OnStorageDeviceChanged() // STUB: SHH 0x10ee5750 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

void TSilentHillLoadSaveInterface::OnSaveGameSuccess() // STUB: SHH 0x10ee57a0 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

void TSilentHillLoadSaveInterface::OnLoadGameSuccess() // STUB: SHH 0x10ee57f0 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

void TSilentHillLoadSaveInterface::OnSaveGameFailed(Sessions::TSessionReturnCode returnCode, int lastError) // STUB: SHH 0x10ee5840 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

void TSilentHillLoadSaveInterface::OnLoadGameFailed(Sessions::TSessionReturnCode returnCode, int lastError) // STUB: SHH 0x10ee58a0 // Needs the Silent Hill UI manager, shell manager and script interface headers.
{
	// TODO: reconstruct body
}

const char* TSilentHillLoadSaveInterface::PC_GetApplicationFolderName() const // FUNCTION: SHH 0x10ee5900
{
	return s_pcApplicationFolderName;
}

const char* TSilentHillLoadSaveInterface::Xbox_GetThumbnailFileName() const // FUNCTION: SHH 0x10ee5910
{
	return s_xboxThumbnailFileName;
}

} // namespace Sessions

INSTANCE_IMPLEMENT(ISilentHillLoadSaveManager, IEntity) // FUNCTION: SHH 0x10ee5920 // FUNCTION: SHH 0x10ee5930 // FUNCTION: SHH 0x10ee5940 // FUNCTION: SHH 0x10ee5950 // FUNCTION: SHH 0x10ee5960

ISilentHillLoadSaveManager::ISilentHillLoadSaveManager() // FUNCTION: SHH 0x10ee59a0
{
	managerFlags |= 0x8408;
	m_timerGroup = 20;
	Sessions::TSilentHillLoadSaveInterface::Create();
	Sessions::TSilentHillLoadSaveInterface::Instance()->Init();
}

bool ISilentHillLoadSaveManager::Init() // FUNCTION: SHH 0x10ee5a30
{
	if (!IObject::Init())
	{
		return false;
	}

	if (!Sessions::TSilentHillLoadSaveInterface::Instance())
	{
		Sessions::TSilentHillLoadSaveInterface::Create();
	}

	Sessions::TSilentHillLoadSaveInterface::Instance()->Init();
	return true;
}

void ISilentHillLoadSaveManager::InitInLevel() // FUNCTION: SHH 0x10ee5a80
{
	Sessions::TSilentHillLoadSaveInterface::Instance()->InitInLevel();
}

void ISilentHillLoadSaveManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ee5aa0
{
	Sessions::TSilentHillLoadSaveInterface::Instance()->Tick();
}

void ISilentHillLoadSaveManager::Object_Remove() // FUNCTION: SHH 0x10ee5ad0
{
	Sessions::TSilentHillLoadSaveInterface::Reset();
}

// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x10ee6500 ??1TSilentHillSaveGameData@Sessions@@QAE@XZ
// FUNCTION: SHH 0x10ee66f0 ??_GISilentHillLoadSaveManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee6730 ?CreateInstance@?$TScriptDefTemplate@UISilentHillLoadSaveManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10ee68b0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillLoadSaveManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10ee68e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillLoadSaveManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10ee6a80 ??_G?$TScriptDefTemplate@UISilentHillLoadSaveManager@@@@UAEPAXI@Z
