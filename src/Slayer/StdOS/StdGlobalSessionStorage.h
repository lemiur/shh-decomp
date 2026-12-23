#ifndef STDGLOBALSESSIONSTORAGE_H
#define STDGLOBALSESSIONSTORAGE_H

#include "../Standard/StdAssert.h"
#include "../Standard/StdArchive.h"
#include "../Standard/StdMemory.h"
#include "../Standard/StdMem_Track.h"
#include "../Standard/StdSimple.h"
template<class T> struct TArray;

namespace Sessions
{
struct TSessionPreview;
struct TSessionStorageManager;

enum TSessionReturnCode
{
	SRC_Success,
	SRC_Ready,
	SRC_Pending,
	SRC_Failed,
	SRC_UserNotSignedIn,
	SRC_DeviceNotAttached,
	SRC_ContentNotFound,
	SRC_DataSizeMismatch,
	SRC_ThumbnailFileNotFound,
	SRC_InvalidDataSize,
	SRC_CreateFileFailed,
	SRC_CreateEventFailed,
	SRC_HashDoesNotMatch,
	SRC_CorruptData,
	SRC_Count
};

enum TUserSetting
{
	Setting_Gamer_Achievements,
	Setting_Gamer_Region,
	Setting_Gamer_Reputation,
	Setting_Gamer_Titles_Played,
	Setting_Gamer_Zone,
	Setting_Option_Voice_Muted,
	Setting_Option_Voice_Speakers,
	Setting_Option_Voice_Volume,
	Setting_Game_Difficulty,
	Setting_Auto_Aim,
	Setting_Auto_Center,
	Setting_Thumbstick_Control,
	Setting_YAxis_Inversion,
	Setting_Title_Achievements,
	Setting_Title_Creds,
	Setting_Controller_Vibration,
	Setting_Gamer_Picture,
	NUM_SETTINGS
};

enum
{
	MAX_FILE_NAME_LENGTH = 128,
	MAX_DISPLAY_NAME_LENGTH = 128
};


// Date and time of a save. All fields are zero until they are filled in.
struct TSessionDateTime
{
	TSessionDateTime() : year(0), month(0), day(0), hour(0), minute(0), second(0) {}
	bool Serialize(TArchive& archive) // FUNCTION: SHH 0x10ee6140
	{
		archive << year;
		archive << month;
		archive << day;
		archive << hour;
		archive << minute;
		archive << second;
		return archive.errorMessage == 0;
	}

	unsigned short year;
	unsigned char month;
	unsigned char day;
	unsigned char hour;
	unsigned char minute;
	unsigned char second;
};
// What the load menu needs to know about one save file: its names, date and header bytes.
struct TSessionPreview
{
	TSessionPreview();
	TSessionPreview(const char* fileName, const unsigned short* displayName, int displayNameLength, int deviceId, TSessionDateTime& dateTime, const unsigned char* headerData);
	TSessionPreview(const char* fileName, const char* displayName, int deviceId, TSessionDateTime& dateTime, const unsigned char* headerData);
	const unsigned short* GetDisplayName() const { return m_displayName; }
	const char* GetFileName() const { return m_fileName; }
	const unsigned char* GetHeaderData() const { return m_headerData; }
	void GetDateTime(TSessionDateTime& dateTime) const { dateTime = m_dateTime; }

private:
	unsigned short m_displayName[128];
	char m_fileName[128];
	unsigned char m_headerData[1024];
	TSessionDateTime m_dateTime;
	int m_deviceId;
};










// Base for the short summary at the start of a save file, which can be read without loading the whole game.
struct TSaveGameHeader
{
	virtual bool Serialize(TArchive&) = 0;
	void ReadFromDataBuffer(const unsigned char* headerData, int headerSize);
};








// Builds the preview of one save file from its first 1024 bytes and its date. The displayName argument is
// ignored: the display name is the file name converted to wide characters.
inline TSessionPreview::TSessionPreview(const char* fileName, const char* displayName, int deviceId, TSessionDateTime& dateTime, const unsigned char* headerData) // FUNCTION: SHH 0x10c143b0
{
	m_deviceId = deviceId;
	m_dateTime = dateTime;


	ASSERTMSG(StrLen(fileName) <= MAX_FILE_NAME_LENGTH, TString("Attempting to create a file name too long in lenght"));
	StrCpy(m_fileName, fileName);
	unsigned short buffer[MAX_DISPLAY_NAME_LENGTH];
	int pos = 0;
	for (const char* p = fileName; *p; ++p)
	{
		buffer[pos] = *p;
		++pos;

		ASSERTMSG(pos < MAX_DISPLAY_NAME_LENGTH, TString("Attempting to create a display name too long in length."));
	}
	buffer[pos] = 0;
	MemCpy(m_displayName, buffer, sizeof(m_displayName));
	MemCpy(m_headerData, headerData, sizeof(m_headerData));
}



















// Base for a complete saved game: owns the buffer that goes to disk and the checksum that detects a corrupt
// save. The derived class serializes the actual game state.
struct TSaveGameData
{
	TSaveGameData(const char* fileName, const unsigned short* displayName, int displayNameLength, unsigned int dataSize) // FUNCTION: SHH 0x10ee6200
		: m_dataSize(dataSize)
	{


		ASSERTMSG(StrLen(fileName) <= MAX_FILE_NAME_LENGTH, TString("Attempting to create a file name too long in lenght"));
		StrCpy(m_fileName, fileName);

		ASSERTMSG(displayNameLength <= MAX_DISPLAY_NAME_LENGTH, TString("Attempting to create a display name too long in length."));
		MemCpy(m_displayName, displayName, displayNameLength * sizeof(unsigned short));

		m_gameData = new unsigned char[dataSize];
		MemSet(m_gameData, 0, dataSize);

		m_crcHash = GetHash(m_gameData, m_dataSize);
	}
	~TSaveGameData() // FUNCTION: SHH 0x10ee64c0
	{
		delete[] m_gameData;
	}
	const char* GetFileName() const { return m_fileName; }
	const unsigned short* GetDisplayName() const { return m_displayName; }
	const unsigned char* GetData() const { return m_gameData; }
	unsigned int GetDataSize() const { return m_dataSize; }
	void WriteToDataBuffer();
	void ReadFromDataBuffer();
	bool VerifyHash() const;

protected:
	virtual bool Serialize(TArchive&) = 0;
	virtual bool SerializeHash(TArchive& arch);

private:
	unsigned int GetHash(const unsigned char* gameData, unsigned int dataSize) const;
	char m_fileName[128];
	unsigned short m_displayName[128];
	unsigned char* m_gameData;
	unsigned int m_dataSize;
	unsigned int m_crcHash;
};

















// The game's side of saving and loading. The derived class overrides the callbacks to react to finished jobs
// and to sign-in and storage device changes.
struct TLoadSaveInterface
{
	TLoadSaveInterface();
	~TLoadSaveInterface();

	virtual void Init();
	virtual void Tick();
	virtual void OnUserSignedIn(int userId) {} // FUNCTION: SHH 0x10c18140
	virtual void OnUserSignedOut(int userId);
	bool IsUserSignedIn(int userId);
	bool IsDeviceConnected(int deviceId);

	// Returns -1, meaning no user, unless a derived class overrides it.
	virtual int GetActiveUser() const { return -1; } // FUNCTION: SHH 0x10c18150
	void ForceUserSignIn();
	void ForceSelectDevice(int userId, int bytesRequested);
	void GetCurrentDateAndTime(TSessionDateTime& dateTime);

	// Called when the console's guide menu opens over the game; ignored by default.
	virtual void OnGuideActivated() {} // FUNCTION: SHH 0x10c18170
	virtual void OnGuideDeactivated() {} // FUNCTION: SHH 0x10c18180
	// Called when the player starts his own background music on the console; ignored by default.
	virtual void OnCustomMusicStarted() {} // FUNCTION: SHH 0x10c18190
	virtual void OnCustomMusicStopped() {} // FUNCTION: SHH 0x10c181a0
	// Called when the player has picked a storage device for the saves; ignored by default.
	virtual void OnStorageDeviceSelected(int deviceId) {} // FUNCTION: SHH 0x10c181b0
	virtual void OnStorageDeviceChanged() {} // FUNCTION: SHH 0x10c181c0
	// Called when a save has been written completely; ignored by default.
	virtual void OnSaveGameSuccess() {} // FUNCTION: SHH 0x10c181d0
	virtual void OnDeleteGameSuccess() {} // FUNCTION: SHH 0x10c181e0
	virtual void OnLoadGameSuccess() {} // FUNCTION: SHH 0x10c181f0
	virtual void OnGetPreviewsSuccess(TArray<TSessionPreview>& dPreviewList) {} // FUNCTION: SHH 0x10c18200
	// Called when a save could not be written, with the reason and the system error code; ignored by default.
	virtual void OnSaveGameFailed(TSessionReturnCode returnCode, int lastError) {} // FUNCTION: SHH 0x10c18210
	virtual void OnLoadGameFailed(TSessionReturnCode returnCode, int lastError) {} // FUNCTION: SHH 0x10c18220
	virtual void OnDeleteGameFailed(TSessionReturnCode returnCode, int lastError) {} // FUNCTION: SHH 0x10c18230
	virtual void OnGetPreviewsFailed(TSessionReturnCode returnCode, int lastError) {} // FUNCTION: SHH 0x10c18240

	virtual const char* PC_GetApplicationFolderName() const = 0;
	virtual const char* Xbox_GetThumbnailFileName() const = 0;
	virtual int GetNumberPlayers() const = 0;

	TSessionStorageManager* GetStorageManager() { return m_pSessionStorageManager; }

protected:
	TSessionStorageManager* m_pSessionStorageManager;
};
// Interface of the platform code that stores saves and reports the results to a TLoadSaveInterface.
struct TSessionStorageManager
{
	TSessionStorageManager(TLoadSaveInterface* pInterface) : m_pInterface(pInterface) {}
	virtual void Init() = 0;
	virtual void Tick() = 0;
	virtual void GetPreviews(int, int) = 0;
	virtual void SaveGame(TSaveGameData*, int, int) = 0;
	virtual void LoadGame(TSaveGameData*, int, int) = 0;
	virtual void DeleteGame(const char*, int, int) = 0;
	virtual bool IsDeviceConnected(int) = 0;
	virtual bool IsUserSignedIn(int) = 0;
	virtual void OnUserSignedOut(int userId) {} // FUNCTION: SHH 0x10c14310
	virtual void SetActiveUser(int) = 0;
	virtual void RegisterAchievement(unsigned int) = 0;
	virtual void RichPresence(unsigned int, unsigned int, bool) = 0;
	virtual TSessionReturnCode GetDeviceFreeSpace(int, int&) = 0;
	virtual TSessionReturnCode GetDeviceName(int, unsigned short* const, int) = 0;
	virtual TSessionReturnCode SelectDevice(int, unsigned int, bool) = 0;
	virtual TSessionReturnCode SignInCurrentUser() = 0;
	virtual void GetCurrentDateAndTime(TSessionDateTime&) = 0;
	virtual int GetUserSetting(int userId, TUserSetting settingIndex) { return 0; } // FUNCTION: SHH 0x10c14320
	TLoadSaveInterface* GetInterface() const;

protected:
	TLoadSaveInterface* m_pInterface;
};

TSessionStorageManager* CreateSessionStorageManager(TLoadSaveInterface* pInterface);
}

#endif
