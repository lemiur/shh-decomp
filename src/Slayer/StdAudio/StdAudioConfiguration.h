#ifndef STDAUDIOCONFIGURATION_H
#define STDAUDIOCONFIGURATION_H

#include "../Standard/StdDynArray.h"
#include "StdAudioCue.h"

struct TString;
struct TResource_Base;

namespace StdAudio
{
struct StdAudioContext;
struct StdAudioReverbParams;

struct StdAudioConfigGlobalItem
{
	const char* m_pName;
	unsigned short m_nType;
	unsigned char m_nSize;
	unsigned char __unused;
	int m_Id;
};

struct StdAudioConfigGlobalLink
{
	int m_OutputProcessId;
	int m_InputProcessId;
	unsigned char m_nOutputPlug;
	unsigned char m_nInputPlug;
	unsigned short __unused;
};

struct StdAudioConfigLocalItem
{
	const char* m_pName;
	unsigned short m_nType;
	unsigned char m_nSize;
	unsigned char m_nParent;
};

struct StdAudioConfigLocalLink
{
	unsigned char m_nOutputProcess;
	unsigned char m_nInputProcess;
	unsigned char m_nOutputPlug;
	unsigned char m_nInputPlug;
};

struct StdAudioConfigCue
{
	const char* m_pName;
	StdAudioConfigLocalItem* m_pChildItems;
	int m_LinkToProcess;
	StdAudioConfigCueParams m_Params;
	unsigned char m_nNumChildren;
	unsigned char m_nNumLinks;
	unsigned char m_nLinkToPlug;
	unsigned char __unused;
};

struct StdAudioConfigDataFile
{
	const char* m_pFileName;
	TResource_Base* m_pData;
	unsigned char m_IsStreamed;
	unsigned char __unused[3];
};

struct StdAudioConfigReverbPresets
{
	unsigned int m_nNumPresets;
	StdAudioReverbParams* m_pParams;
	const char** m_ppszPresetNames;
};

struct StdAudioConfigFile
{
	static const unsigned long FILEID = 0x47464341; // "ACFG" in little-endian files.
	static const unsigned short CURRENT_VERSION = 7;

	unsigned long m_nFileID;
	const char* m_pName;
	unsigned short m_nFileVersion;
	unsigned short m_nNumGlobalItems;
	unsigned short m_nNumGlobalLinks;
	unsigned short m_nNumCues;
	unsigned long m_nNumDataFiles;
	unsigned long m_nDataFileDataSize;
	unsigned long m_nStringOffset;
	int m_NextId;
	StdAudioConfigGlobalItem* m_pGlobalItems;
	StdAudioConfigCue* m_pCues;
	StdAudioConfigDataFile* m_pDataFiles;
	StdAudioConfigReverbPresets* m_pReverbPresets;
};

struct StdAudioConfiguration
{
	StdAudioConfiguration();
	StdAudioConfiguration(StdAudioConfigFile* pConfigFileData);
	~StdAudioConfiguration();
	bool InitializeFileData(StdAudioConfigFile* pConfigFileData);
	void Init();
	void Shutdown();
	const char* GetName() const;
	unsigned long GetNumCues() const;
	const char* GetCueName(unsigned long nIndex) const;
	void GetCueNames(StdAudioArray<TString>& nameList) const;
	StdAudioConfigReverbPresets* GetReverbPresets() const;
	static void SetLowHungerChoke(void* lpvData);
	static void SetHighHungerChoke(void* lpvData);
	bool ShouldDropCueAtPriority(unsigned int nPriority) const;
	int GetNextId() const;
	StdAudioCue* CreateCueInstance(unsigned long nIndex) const;
	void GetCueParams(unsigned long nIndex, StdAudioConfigCueParams& params) const;
	void SetCueParams(unsigned long nIndex, StdAudioConfigCueParams& params);
	void CreateGlobalItems();
	static int GetConfigItemType(const StdAudioItem* pItem);

protected:
	static StdAudioItem* InstanceConfigItem(int nType);
	void SetCueProperties(const StdAudioConfigCue* pConfigCue, StdAudioCue* pCue) const;
	void CreateGlobalLink(const StdAudioConfigGlobalLink* pLink, StdAudioContext* pContext) const;
	void ConnectDialogToReverb();
	StdAudioConfigFile* m_pConfigFileData;
	TArray<StdAudioItem*> m_GlobalItemList;
};

inline const char* StdAudioConfiguration::GetName() const
{
	return m_pConfigFileData == 0 ? 0 : m_pConfigFileData->m_pName;
}

inline int StdAudioConfiguration::GetNextId() const
{
	return m_pConfigFileData == 0 ? 0 : m_pConfigFileData->m_NextId;
}

extern int s_nLowHungerChokePoint;
extern int s_nHighHungerChokePoint;
extern float s_fCriticalSlope;
extern float s_fYIntercept;
}

#endif
