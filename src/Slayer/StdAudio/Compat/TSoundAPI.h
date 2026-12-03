#ifndef TSOUNDAPI_H
#define TSOUNDAPI_H

#include "../../Standard/StdDynArray.h"
#include "../../Standard/StdHash.h"

struct TArchive;
struct TArchiveReadFile;
struct TFileDependency;
struct TFileName;
struct TIDString;
struct TMatrix4;
struct TResource_Base;
struct TSoundCue;
struct TSoundEmitterParams;
struct TSoundListener;
struct TString;
struct TVector;

namespace StdAudio
{
struct StdAudioConfiguration;
struct StdAudioConfigReverbPresets;
struct StdAudioContext;
struct StdAudioCue;
struct StdAudioHierarchy;
struct StdAudioReverbParams;
struct StdAudioSpeaker;
}

struct TSoundAPI
{
	static TSoundAPI* GetSingleton();
	void SetMasterVolume(const float volume);
	~TSoundAPI();
	bool InitializeEngine(); // tsoundapi.cpp:226
	void DescribeEngine(TString& tsDesc); // tsoundapi.cpp:206
	bool ResetEngine(); // tsoundapi.cpp:178
	bool ShutdownEngine(); // tsoundapi.cpp:895
	StdAudio::StdAudioContext* GetContext(); // tsoundapi.cpp:200
	bool LoadGlobalHierarchy(const TString& filename); // tsoundapi.cpp:370
	bool SetPreCaching(bool bIsPreCaching); // tsoundapi.cpp:217
	bool PreCacheConfiguration(const TString& filename); // tsoundapi.cpp:395
	bool LoadConfiguration(const TString& filename); // tsoundapi.cpp:402
	void UnloadConfigurations(); // tsoundapi.cpp:418
	void AddConfiguration(StdAudio::StdAudioConfiguration* pConfig); // tsoundapi.cpp:431
	void RemoveConfiguration(StdAudio::StdAudioConfiguration* pConfig); // tsoundapi.cpp:503
	void ResetGlobalConfiguration(); // tsoundapi.cpp:546
	bool IsValidCueName(const TString& szCueName); // tsoundapi.cpp:565
	void Debug_QueryConfigurations(TArray<TString>& dList); // tsoundapi.cpp:639
	void UpdateCueProperty(const TString& szCueName, const TString& szPropertyName, float fPropertyValue); // tsoundapi.cpp:656
	void UpdateGlobalProperty(const TString& szName, const TString& szPropertyName, float fPropertyValue); // tsoundapi.cpp:717
	static void* Resource_LoadConfiguration(TArchive& archive, int archiveLength, const TFileName& filename, void* pvExtendedData); // tsoundapi.cpp:744
	static void Resource_UnloadConfiguration(void* pvData); // tsoundapi.cpp:780
	static void Resource_GetConfigurationDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies); // tsoundapi.cpp:792
	static void* Resource_LoadOggVorbis(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData); // tsoundapi.cpp:1376
	static void Resource_UnloadOggVorbis(void* pvData); // tsoundapi.cpp:1408
	static void SetLowHungerChoke(void* lpvData); // tsoundapi.cpp:943
	static void SetHighHungerChoke(void* lpvData); // tsoundapi.cpp:947
	static void DisplayMemoryUsage(); // tsoundapi.cpp:559
	bool IsSoundEnabled() const; // tsoundapi.cpp:838
	void Debug_QueryActiveSounds(TArray<TString>& dList); // tsoundapi.cpp:845
	void UpdateStatus(const TMatrix4* const pCamera, const float elapsed); // tsoundapi.cpp:869
	void PauseAllSounds(const bool On); // tsoundapi.cpp:874
	bool AllSoundsPaused() const; // tsoundapi.cpp:881
	void StopAllSounds(); // tsoundapi.cpp:888
	void SetMusicVolume(const float volume); // tsoundapi.cpp:1492
	void SetSFXVolume(const float volume); // tsoundapi.cpp:1501
	void SetDialogueVolume(const float volume); // tsoundapi.cpp:1509
	void SetCategoryVolume(const char* szCatName, const float fVolume); // tsoundapi.cpp:1543
	void StopCategory(const char* szCatName); // tsoundapi.cpp:1515
	void PauseCategory(const char* szCatName, const bool On); // tsoundapi.cpp:1522
	void SetListenerMatrix(const TMatrix4& camera); // tsoundapi.cpp:910
	void SetListenerVelocity(const TVector& velocity); // tsoundapi.cpp:920
	unsigned int PrepareSound(const TString& szSoundBankName, const TString& szCueName, bool bIs3D); // tsoundapi.cpp:929
	bool DeprecatedPlay(const unsigned int handle, int lTimeOffsetMS, bool bFireAndForget); // tsoundapi.cpp:1053
	bool Play(unsigned int& handle, const TString& szSoundBankName, const TString& szCueName, int lTimeOffsetMS, bool bIs3D); // tsoundapi.cpp:1067
	bool Play(unsigned int& handle, const TString& szSoundBankName, const TString& szCueName, const TMatrix4* pPositionMatrix); // tsoundapi.cpp:1179
	bool Play(unsigned int& handle, const TString& szCueName, const TMatrix4* pPositionMatrix, float fVolume); // tsoundapi.cpp:1208
	bool Play(unsigned int& handle, const TString& szCueName, float fVolume); // tsoundapi.cpp:1090
	bool Restart(unsigned int& handle, const TString& szCueName, float fVolume); // tsoundapi.cpp:1120
	bool PlayAndForget(const TString& szBankName, const TString& szCueName, int lTimeOffsetMS, const TMatrix4* pPositionMatrix, const TSoundEmitterParams* pEmitterParams); // tsoundapi.cpp:1244
	bool IsValidSoundHandle(const unsigned int handle) const; // tsoundapi.cpp:1725
	bool StopSound(const unsigned int handle, const unsigned int flag); // tsoundapi.cpp:1309
	bool IsSoundPaused(const unsigned int handle) const; // tsoundapi.cpp:1323
	bool PauseSound(const unsigned int handle, const bool bPause); // tsoundapi.cpp:1330
	bool SetSoundEmitterPosition(const unsigned int handle, const TMatrix4& position); // tsoundapi.cpp:1337
	bool SetSoundEmitterParams(const unsigned int handle, const TSoundEmitterParams& params); // tsoundapi.cpp:1364
	bool SetSoundEmitterVelocity(const unsigned int handle, TVector& velocity); // tsoundapi.cpp:1370
	bool IsSoundPlaying(unsigned int handle); // tsoundapi.cpp:1415
	bool IsSoundPreparing(unsigned int handle); // tsoundapi.cpp:1437
	bool IsSoundStopped(unsigned int handle); // tsoundapi.cpp:1463
	const TMatrix4& GetListenerMatrix() const; // tsoundapi.cpp:1549
	bool BankContainsCue(const TString& szBankName, const TString& szCueName); // tsoundapi.cpp:1559
	void SetSoundVolume(unsigned int handle, float fVolume); // tsoundapi.cpp:1575
	void SetSoundRPC(unsigned int handle, const TString& rpcName, float fValue); // tsoundapi.cpp:1612
	void SetGlobalRPC(const TString& rpcName, float fValue); // tsoundapi.cpp:1628
	float GetGlobalRPC(const TString& rpcName); // tsoundapi.cpp:1645
	float GetTrimmerVelocity(const TString& rpcName); // tsoundapi.cpp:1664
	void SetTrimmerVelocity(const TString& rpcName, float fValue); // tsoundapi.cpp:1683
	void ReleaseHandle(unsigned int handle); // tsoundapi.cpp:1700
	void ReleaseHandleWhenDone(unsigned int handle); // tsoundapi.cpp:1706
	TSoundListener* GetListener();
	int GetReverbPreset() const; // tsoundapi.cpp:1731
	void SetReverbPreset(int nPreset); // tsoundapi.cpp:1736
	void SetReverbPreset(const TIDString& presetNameId); // tsoundapi.cpp:1742
	void SetReverbPreset(const TIDString& presetNameId, const char* lpszReverbName); // tsoundapi.cpp:1749
	void SetReverbPreset(int nPreset, const char* lpszReverbName); // tsoundapi.cpp:1757
	void SetReverbPreset(const StdAudio::StdAudioReverbParams& params, const char* lpszReverbName); // tsoundapi.cpp:1769
	const char* GetReverbPresetName(int nPreset) const; // tsoundapi.cpp:1782
	int FindReverbPreset(const TIDString& presetNameId) const; // tsoundapi.cpp:1790
	const char** GetReverbPresetNameStrings() const; // tsoundapi.cpp:1799
	const TArray<TIDString>& GetReverbPresetNameStringIds() const; // tsoundapi.cpp:1807
	void ChangeReverbPreset(int nPreset, const StdAudio::StdAudioReverbParams& params); // tsoundapi.cpp:1812
	void Set3D(const unsigned int handle, bool bIs3D); // tsoundapi.cpp:938
	bool PlayLoadingMusic(); // tsoundapi.cpp:260
	bool StopLoadingMusic(); // tsoundapi.cpp:342
	bool StartDuck(); // tsoundapi.cpp:952
	bool StopDuck(); // tsoundapi.cpp:977
	bool StartFermata(float fVelocity); // tsoundapi.cpp:998
	bool StopFermata(); // tsoundapi.cpp:1028
	float GetPlayOffset(unsigned int handle); // tsoundapi.cpp:1272
	void FreezeAudio(); // tsoundapi.cpp:1298
	void ThawAudio(); // tsoundapi.cpp:1303
	const StdAudio::StdAudioHierarchy& GetGlobalHierarchy() const { return *m_pGlobalHierarchy; } // tsoundapi.h:294
	bool InitializeLowLevelAudio(); // tsoundapi.cpp:96
	bool ShutdownLowLevelAudio(); // tsoundapi.cpp:119
protected:
	int m_nLowLevelAudioDeviceReferenceCount; /* +0x000 */
	StdAudio::StdAudioContext* m_pContext; /* +0x004 */
	StdAudio::StdAudioSpeaker* m_pSpeaker; /* +0x008 */
	float m_fSavedMusicTrimmer; /* +0x00C */
	float m_fSavedMusicTrimmerVelocity; /* +0x010 */
	float m_fSavedSFXTrimmer; /* +0x014 */
	float m_fSavedSFXTrimmerVelocity; /* +0x018 */
	float m_fSavedAmbientTrimmer; /* +0x01C */
	float m_fSavedAmbientTrimmerVelocity; /* +0x020 */
	bool m_bIsInDuck; /* +0x024 */
	bool m_bIsInFermata; /* +0x025 */
	StdAudio::StdAudioCue* InstanceCue(const TString& szCueName); // tsoundapi.cpp:575
	void DeleteCue(unsigned int handle); // tsoundapi.cpp:616
	static unsigned int CueCompletionCallback(StdAudio::StdAudioCue* pCompletedCue); // tsoundapi.cpp:602
private:
	TSoundAPI(); // tsoundapi.cpp:33
	// [compiler-generated] TSoundAPI(const TSoundAPI&);
	unsigned int Acquire(); // tsoundapi.cpp:1714
	void Release(unsigned int handle); // tsoundapi.cpp:1720
	StdAudio::StdAudioHierarchy* m_pGlobalHierarchy; /* +0x028 */
	TArray<unsigned int> mFireAndForgetHandles; /* +0x02C */
	TSoundListener* mpListener; /* +0x04C */
	TSoundCue* maSounds[768]; /* +0x050 */
	unsigned int mNumActiveSounds; /* +0xC50 */
	bool mbSoundEnabled; /* +0xC54 */
	bool mbAllPaused; /* +0xC55 */
	int m_nCurrentReverbPreset; /* +0xC58 */
	StdAudio::StdAudioConfigReverbPresets* m_pReverbPresets; /* +0xC5C */
	TArray<TIDString> m_ReverbPresetIDStrings; /* +0xC60 */
	TArray<StdAudio::StdAudioConfiguration *> m_Configurations; /* +0xC80 */
	TArray<TResource_Base *> m_ConfigResources; /* +0xCA0 */
	struct ConfigCueInfo {
		unsigned short nCfgIndex; /* +0x000 */
		unsigned short nCueIndex; /* +0x002 */
	}; // sizeof 0x4
	THash<TSoundAPI::ConfigCueInfo> m_ConfigCueNameHash; /* +0xCC0 */
	StdAudio::StdAudioConfiguration* m_pGlobalConfiguration; /* +0xCDC */
	// [compiler-generated] TSoundAPI& operator=(const TSoundAPI&);
	// [compiler-generated] void* __vecDelDtor(unsigned int);
}; // sizeof 0xCE0

#endif
