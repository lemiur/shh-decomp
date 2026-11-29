#ifndef STDGLOBALSESSIONSTORAGE_H
#define STDGLOBALSESSIONSTORAGE_H

struct TArchive;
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













struct TSessionDateTime
{
	TSessionDateTime();
	bool Serialize(TArchive& archive);

	unsigned short year;
	unsigned char month;
	unsigned char day;
	unsigned char hour;
	unsigned char minute;
	unsigned char second;
};






































struct TSaveGameHeader
{
	virtual bool Serialize(TArchive&) = 0;
	void ReadFromDataBuffer(const unsigned char* headerData, int headerSize);
};




















































struct TSaveGameData
{
	TSaveGameData(const char* fileName, const unsigned short* displayName, int displayNameLength, unsigned int dataSize);
	~TSaveGameData();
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


	virtual int GetActiveUser() const { return -1; } // FUNCTION: SHH 0x10c18150
	void ForceUserSignIn();
	void ForceSelectDevice(int userId, int bytesRequested);
	void GetCurrentDateAndTime(TSessionDateTime& dateTime);


	virtual void OnGuideActivated() {} // FUNCTION: SHH 0x10c18170
	virtual void OnGuideDeactivated() {} // FUNCTION: SHH 0x10c18180

	virtual void OnCustomMusicStarted() {} // FUNCTION: SHH 0x10c18190
	virtual void OnCustomMusicStopped() {} // FUNCTION: SHH 0x10c181a0

	virtual void OnStorageDeviceSelected(int deviceId) {} // FUNCTION: SHH 0x10c181b0
	virtual void OnStorageDeviceChanged() {} // FUNCTION: SHH 0x10c181c0

	virtual void OnSaveGameSuccess() {} // FUNCTION: SHH 0x10c181d0
	virtual void OnDeleteGameSuccess() {} // FUNCTION: SHH 0x10c181e0
	virtual void OnLoadGameSuccess() {} // FUNCTION: SHH 0x10c181f0
	virtual void OnGetPreviewsSuccess(TArray<TSessionPreview>& dPreviewList) {} // FUNCTION: SHH 0x10c18200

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

struct TSessionStorageManager
{
	TSessionStorageManager(TLoadSaveInterface* pInterface);
	virtual void Init() = 0;
	virtual void Tick() = 0;
	virtual void GetPreviews(int, int) = 0;
	virtual void SaveGame(TSaveGameData*, int, int) = 0;
	virtual void LoadGame(TSaveGameData*, int, int) = 0;
	virtual void DeleteGame(const char*, int, int) = 0;
	virtual bool IsDeviceConnected(int) = 0;
	virtual bool IsUserSignedIn(int) = 0;
	virtual void OnUserSignedOut(int userId);
	virtual void SetActiveUser(int) = 0;
	virtual void RegisterAchievement(unsigned int) = 0;
	virtual void RichPresence(unsigned int, unsigned int, bool) = 0;
	virtual TSessionReturnCode GetDeviceFreeSpace(int, int&) = 0;
	virtual TSessionReturnCode GetDeviceName(int, unsigned short*, int) = 0;
	virtual TSessionReturnCode SelectDevice(int, unsigned int, bool) = 0;
	virtual TSessionReturnCode SignInCurrentUser() = 0;
	virtual void GetCurrentDateAndTime(TSessionDateTime&) = 0;
	virtual int GetUserSetting(int userId, TUserSetting settingIndex);
	TLoadSaveInterface* GetInterface() const;

protected:
	TLoadSaveInterface* m_pInterface;
};
}

#endif
