#ifndef SHV_TSILENTHILLLOADSAVEINTERFACE_H
#define SHV_TSILENTHILLLOADSAVEINTERFACE_H

#include <StdGlobalSessionStorage.h>
#include "../../SrcCore/GCore/GObjects/IEntity.h"

namespace Sessions
{

struct TSilentHillSaveSlotData
{
	TSilentHillSaveSlotData();
	~TSilentHillSaveSlotData();
	bool Serialize(TArchive& arch);
	bool IsEmpty() const;
	void GetLevelName(TString& levelName) const { levelName = m_currentLevelName; }
	void GetLastSaveTime(Sessions::TSessionDateTime& dateTime) const { dateTime = m_lastSaveTime; }
	const unsigned char* GetSlotData() const { return m_slotData; }
	void CopyPersistentDataIntoSlotData(const unsigned char* pData);
private:
	unsigned char* m_slotData; /* +0x000 */
	Sessions::TSessionDateTime m_lastSaveTime; /* +0x004 */
	char m_currentLevelName[20]; /* +0x00C */
}; // sizeof 0x20

struct TSilentHillSaveGameData : public Sessions::TSaveGameData
{
	TSilentHillSaveGameData(const char* fileName, const unsigned short* displayName, int displayNameLength, unsigned int dataSize);
	void GetSlotLevelNameList(TArray<TString>& dSlotNameList) const;
	const unsigned char* GetSlotData(int slotIndex) const;
	void GetSlotSaveTime(int slotIndex, Sessions::TSessionDateTime& dateTime) const;
	int GetCurrentSlotIndex() const { return m_currentSlotIndex; }
	bool IsSlotEmpty(int slotIndex) const;
	void CopyPersistentDataIntoSlotData(int slotIndex, const unsigned char* pData);
	void SetCostume(unsigned int costumeIndex, bool unlock);
	bool IsCostumeUnlocked(unsigned int costumeIndex) const;
	void SetGameBeaten() { m_bGameHasBeenBeaten = true; }
	bool HasGameBeenBeaten() const { return m_bGameHasBeenBeaten; }
	void SetHaveSeenUFOEnding() { m_bHaveSeenUFOEnding = true; }
	bool HasSeenUFOEnding() const { return m_bHaveSeenUFOEnding; }
protected:
	virtual bool Serialize(TArchive& arch);
private:
	Sessions::TSilentHillSaveSlotData m_dSlotList[5]; /* +0x190 */
	bool m_dUnlockedCostumes[6]; /* +0x230 */
	bool m_bGameHasBeenBeaten; /* +0x236 */
	bool m_bHaveSeenUFOEnding; /* +0x237 */
	int m_currentSlotIndex; /* +0x238 */
	int m_saveGameVersion; /* +0x23C */
}; // sizeof 0x240

struct TSilentHillLoadSaveInterface : public Sessions::TLoadSaveInterface
{
	static Sessions::TSilentHillLoadSaveInterface* Instance() { return m_spInstance; }
	static void Create();
	static void Destroy();
	static void Reset();
	static bool Serialize(TArchive& archive);
	static void OnMapUnload();
	TSilentHillLoadSaveInterface();
	~TSilentHillLoadSaveInterface();
	virtual void Init();
	void InitInLevel();
	void CreateCurrentGame(const char* fileName, const unsigned short* displayName);
	void DestroyCurrentGame();
	Sessions::TSessionReturnCode SaveCurrentGame();
	Sessions::TSessionReturnCode LoadCurrentGame(bool bLoading);
	virtual void OnUserSignedIn(int userIndex);
	virtual void OnUserSignedOut(int userIndex);
	virtual void SetUserAsCurrent(int userIndex);
	virtual int GetActiveUser() const { return m_scurrentUserId; } // FUNCTION: SHH 0x10ee6590
	virtual void OnGuideActivated();
	virtual void OnGuideDeactivated();
	virtual void OnCustomMusicStarted();
	virtual void OnCustomMusicStopped();
	virtual void OnStorageDeviceSelected(int deviceId);
	virtual void OnStorageDeviceChanged();
	virtual void OnSaveGameSuccess();
	virtual void OnLoadGameSuccess();
	virtual void OnSaveGameFailed(Sessions::TSessionReturnCode returnCode, int lastError);
	virtual void OnLoadGameFailed(Sessions::TSessionReturnCode returnCode, int lastError);
	virtual const char* PC_GetApplicationFolderName() const;
	virtual const char* Xbox_GetThumbnailFileName() const;
	virtual int GetNumberPlayers() const { return 1; } // FUNCTION: SHH 0x10ee65b0
	int GetCurrentDeviceId() const { return m_scurrentDeviceId; }
	int GetCurrentUserId() const { return m_scurrentUserId; }
	void ResetCurrentDeviceId() { m_scurrentDeviceId = -1; }
	void StartScreenSignIn() { m_bStartScreenSignIn = true; }
	Sessions::TSilentHillSaveGameData* GetGameData() const { return m_pGameData; }
	void SetGameBeaten() { m_bGameHasBeenBeaten = true; }
	bool HasGameBeenBeaten() const { return m_bGameHasBeenBeaten; }
	void SetHaveSeenUFOEnding() { m_bHaveSeenUFOEnding = true; }
	bool HasSeenUFOEnding() const { return m_bHaveSeenUFOEnding; }
	void UnlockCostume(unsigned int costumeIndex);
	void CopyCostumeDataToGameData();
	void CopyGameDataToCostumeData();
private:
	static Sessions::TSilentHillLoadSaveInterface* m_spInstance;
	static int m_scurrentUserId;
	static int m_scurrentDeviceId;
	Sessions::TSilentHillSaveGameData* m_pGameData; /* +0x008 */
	bool m_dUnlockedCostumes[6]; /* +0x00C */
	bool m_bGameHasBeenBeaten; /* +0x012 */
	bool m_bHaveSeenUFOEnding; /* +0x013 */
	bool m_bStartScreenSignIn; /* +0x014 */
	bool m_bInitialized; /* +0x015 */
	bool m_bGuidePausedGame; /* +0x016 */
}; // sizeof 0x18

} // namespace Sessions

struct ISilentHillLoadSaveManager : public IEntity
{
	// FUNCTION: SHH 0x10ee65d0 ?GetTypeInfo@ISilentHillLoadSaveManager@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x10ee6600 ?IsTypeOf@ISilentHillLoadSaveManager@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x10ee6690 ?GetParentTypeInfo@ISilentHillLoadSaveManager@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x10ee66c0 ?GetTypeName@ISilentHillLoadSaveManager@@UAEPBDXZ
	// FUNCTION: SHH 0x10ee66e0 ?IsEditorType@ISilentHillLoadSaveManager@@UBE_NXZ
	INSTANCE_DECLARE(ISilentHillLoadSaveManager, IEntity, false)

	ISilentHillLoadSaveManager();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void Object_Remove();
}; // sizeof 0x220 (X360: 0x210)

extern const char* UNLOCKABLE_COSTUMES[]; // costume names, indexed like m_dUnlockedCostumes

#endif
