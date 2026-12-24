// include: c:\slayer\PC
#include "Slayer\Standard\StdHashMulti.h"
#include "../TSoundAPI.h"
#include "TSoundTypes.h"
#include "../../StdAudioConfiguration.h"
#include "StdAudioContext.h"
#include "../../StdAudioHierarchy.h"
#include "../../StdAudioFilter.h"
#include "../../StdAudioPlayer.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioEffect.h"
#include "../../Lib/Common/StdAudioSpeaker.h"
#include "../../Lib/Common/StdAudioMemory.h"
#include "../../Lib/Common/StdAudioLockAuto.h"
#include "../../Lib/Common/StdAudioReverbFree.h"
#include "../../Lib/360/StdAudioHeart.h"
#include "../../../Standard/StdIDString.hpp"
#include "../../../Standard/crc32.h"
#include "StdDynArray.hpp"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdMemory.h"
#include "StdFile.h"
#include "../../../Standard/XMLDataLoader.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "StdGlobalResource.h"
#include "../../../StdOS/StdThreading.h"
using namespace StdAudio;


// Sets up the audio heap, the cue name lookup, the listener and an empty audio hierarchy. The engine itself
// does not run until InitializeEngine().
TSoundAPI::TSoundAPI() // FUNCTION: SHH 0x10c7f3c0 // __DATE__ and __TIME__ compare by shape: config/stamp-masks.tsv.
{
	m_pGlobalConfiguration = NULL;
	m_fSavedMusicTrimmer = -1.0f;
	m_fSavedSFXTrimmer = -1.0f;
	m_fSavedAmbientTrimmer = -1.0f;







	STDAUDIO_DEBUG(*TString("[StdAudio] Release mode, built on %s %s", __DATE__, __TIME__));
	StdAudioMemory::Initialize();

	memory::TScopeMemTracker track("ConfigCue Name Hash", MEMORYGROUP_AUDIO);
	m_ConfigCueNameHash.SetDivisor(1024);
	mpListener = new TSoundListener;
	m_pGlobalHierarchy = new StdAudioHierarchy;
	m_nCurrentReverbPreset = -1;
	m_pContext = NULL;
	m_pSpeaker = NULL;
	m_bIsInDuck = false;
	m_bIsInFermata = false;
	m_nLowLevelAudioDeviceReferenceCount = 0;








}


// Deletes the listener, the hierarchy, the audio context and the audio heap. Does nothing when the game was
// started to create pak files.
TSoundAPI::~TSoundAPI() // FUNCTION: SHH 0x10c7f670
{








	if (IStandard->base.pIF && IStandard->base.pIF->pStaticParams &&
		!IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
		return;

	delete mpListener;
	delete m_pGlobalHierarchy;
	if (m_pContext)
	{
		delete m_pContext;
		m_pContext = NULL;
	}
	StdAudioMemory::Shutdown();
}



















































// Name inferred from the last preset shared by reset and preset selection.
static int s_nLastReverbPreset = -1;
static StdAudioContext* s_pLoadingContext;
static StdAudioTrimmer* s_pTrimmer;


























// Deletes the audio context with all its sounds, clears the audio heap and creates a new default context. Does
// nothing if the engine isn't running. Always returns true. m_pSpeaker is not updated and keeps its old value.
bool TSoundAPI::ResetEngine() // FUNCTION: SHH 0x10c7f8b0
{
	s_nLastReverbPreset = -1;
	if (m_pContext)
	{
		delete m_pContext;
		StdAudioMemory::ResetHeap();
		m_pContext = new StdAudioContext;
		m_pContext->SetName(SA_NAME_DEFAULT_CONTEXT);
	}
	return true;
}



// Returns the only sound API object, which is created on the first call.
TSoundAPI* TSoundAPI::GetSingleton() // FUNCTION: SHH 0x10c7f990
{
	static TSoundAPI gTSoundAPI;
	return &gTSoundAPI;
}
// Returns the audio context, or null while the engine is not running.
StdAudio::StdAudioContext* TSoundAPI::GetContext() // FUNCTION: SHH 0x10c7fa00
{
	return m_pContext;
}

// Describes the audio engine as a build type with its build date and time.
void TSoundAPI::DescribeEngine(TString& tsDesc) // FUNCTION: SHH 0x10c7fa20 // __DATE__ and __TIME__ compare by shape: config/stamp-masks.tsv.
{
	tsDesc = TString("[StdAudio] Release mode, built on %s %s", __DATE__, __TIME__);





}

// Turns precaching mode on or off; while it is on, streams refuse to start. Undefined result without a context.
bool TSoundAPI::SetPreCaching(bool bIsPreCaching) // FUNCTION: SHH 0x10c7faa0
{
	SA_ERROR eResult;
	if (m_pContext)
		eResult = m_pContext->SetPreCaching(bIsPreCaching);

	// The original leaves eResult unset when there is no context.
	return !IsError(eResult);
}
bool TSoundAPI::InitializeEngine() // FUNCTION: SHH 0x10c7fae0
{



	STDAUDIO_DEBUG("InitializeEngine");
	if (!m_pContext)
	{
		m_pContext = new StdAudioContext;
		m_pContext->SetName(SA_NAME_DEFAULT_CONTEXT);
		int id = m_pContext->Find(SA_DEFAULT_OUTPUT_NAME);
		m_pSpeaker = m_pContext->LockTurn<StdAudioSpeaker>(id);
		if (!IsError(m_pSpeaker))
		{
			m_pSpeaker->Unlock();
			mbSoundEnabled = true;
		}
		else
		{
			delete m_pContext;
			m_pContext = NULL;
			m_pSpeaker = NULL;
			mbSoundEnabled = false;
		}
	}
	ResetGlobalConfiguration();
	return m_pContext != NULL;

}


// Loops the level loading music in an audio context of its own and fades it in, then makes the main context the
// default again. Returns false if the music already plays or can't be set up; after a failed setup, further
// calls fail too.
bool TSoundAPI::PlayLoadingMusic() // FUNCTION: SHH 0x10c7fcc0
{
	if (s_pLoadingContext)
		return false;

	s_pLoadingContext = new StdAudioContext;
	s_pLoadingContext->SetName(SA_NAME_LOADING_CONTEXT);

	StdAudioSamplePlayer* pPlayer = new StdAudioSamplePlayer;
	pPlayer->SetFileName("Audio\\Ogg\\Streams\\StreamedSFX\\level_load_lp.ogg");
	pPlayer->SetLoopCount(-1);
	SA_ERROR eResult = pPlayer->Attach();
	if (IsError(eResult))
	{





		STDAUDIO_DEBUG("Cannot attach loading theme");
		return false;
	}
	pPlayer->Detach();

	StdAudioGain* pGain = new StdAudioGain;
	pGain->CreatePossessions();
	int idGainInputPlugs = pGain->m_InputPlugs;
	StdAudioGroup* pGainInputPlugs = s_pLoadingContext->LockTurn<StdAudioGroup>(idGainInputPlugs);
	pGainInputPlugs->Unlock();

	int idGainVolume = pGainInputPlugs->Find("Volume");
	if (IsError(idGainVolume))
	{





		STDAUDIO_DEBUG("Cannot find volume input plug on gain");
		return false;
	}

	StdAudioPlug* ppInputGainVolume = s_pLoadingContext->LockTurn<StdAudioPlug>(idGainVolume);
	if (IsError(ppInputGainVolume))
	{

		STDAUDIO_DEBUG("Cannot lock volume plug");
		return false;
	}
	ppInputGainVolume->Unlock();

	s_pTrimmer = new StdAudioTrimmer;
	s_pTrimmer->CreatePossessions();
	StdAudioPlug* ppOutputTrimmer = s_pTrimmer->GetOutputPlug();
	ppOutputTrimmer->Unlock();
	s_pTrimmer->m_fValue = -20.0f;
	s_pTrimmer->SetVelocity(0.003f);
	s_pTrimmer->Set(0.0f);
	ppOutputTrimmer->ConnectTo(ppInputGainVolume);

	pPlayer->AttachTo(pGain->m_Id);
	pGain->Play();
	s_pTrimmer->Play();
	pPlayer->Play();

	if (m_pContext)
		m_pContext->SetAsDefaultContext();
	return true;












}
// Fades out the loading music, blocking until it is quiet, and deletes its context. False if none is playing.
bool TSoundAPI::StopLoadingMusic() // FUNCTION: SHH 0x10c80170
{
	if (s_pLoadingContext)
	{
		if (s_pTrimmer)
		{
			s_pTrimmer->LockTurn();
			s_pTrimmer->SetVelocity(0.1f);
			s_pTrimmer->Set(-96.0f);
			s_pTrimmer->Unlock();

			while (s_pTrimmer->Get() > -30.0)
				Threading_Sleep(10.0f, false);
			s_pTrimmer = NULL;
		}

		delete s_pLoadingContext;
		s_pLoadingContext = NULL;
		return true;
	}
	return false;


}


// Loads the global audio hierarchy, from binary XML if that is enabled and the file exists, else from plain
// XML. The old hierarchy is cleared first. Warns and returns false if there is no such file.
bool TSoundAPI::LoadGlobalHierarchy(const TString& filename) // FUNCTION: SHH 0x10c80270
{
	m_pGlobalHierarchy->m_Children.Clear();

	TFileName path(filename, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryPath(filename.GetBufPtr(), RESOURCETYPE_BINARY_XML, path))
	{
		IStandard->base.pIF->pRes->PreCache(path, RESOURCETYPE_BINARY_XML, 0);
		memory::TScopeMemTracker track("Debug_Hierarchy", MEMORYGROUP_AUDIO);
		return TXMLDataLoader::XML_Deserialize("StdAudioHierarchy", *m_pGlobalHierarchy, path, true);
	}
	else if (IStandard->base.pIF->pRes->QueryPath(filename.GetBufPtr(), RESOURCETYPE_XML, path))
	{
		IStandard->base.pIF->pRes->PreCache(path, RESOURCETYPE_XML, 0);
		memory::TScopeMemTracker track("Debug_Hierarchy", MEMORYGROUP_AUDIO);
		return TXMLDataLoader::XML_Deserialize("StdAudioHierarchy", *m_pGlobalHierarchy, path, true);
	}

	Warning(WARNING_Audio, TString("Missing global audio hierarchy (%s%s)!", filename.GetBufPtr(),
		IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_XML)));
	return false;
}

// Loads an audio configuration into the resource cache. Unlike LoadConfiguration(), it does not lock it.
bool TSoundAPI::PreCacheConfiguration(const TString& filename) // FUNCTION: SHH 0x10c80530
{
	return IStandard->base.pIF->pRes->PreCache(TFileName(filename, LOWERCASE), RESOURCETYPE_AUDIO_CONFIGURATION, 0) != NULL;
}

// Loads an audio configuration and locks it in memory until UnloadConfigurations(). Returns false if it can't
// be loaded.
bool TSoundAPI::LoadConfiguration(const TString& filename) // FUNCTION: SHH 0x10c805b0
{
	TResource_Base* pResource = IStandard->base.pIF->pRes->PreCache(TIDString(filename), RESOURCETYPE_AUDIO_CONFIGURATION, 0);
	if (pResource)
	{
		IStandard->base.pIF->pRes->Lock(pResource, NULL);
		m_ConfigResources.Add(pResource);
		return true;
	}
	return false;

}


// Unlocks all audio configurations that LoadConfiguration() has loaded, so that the resource manager may free
// them.
void TSoundAPI::UnloadConfigurations() // FUNCTION: SHH 0x10c80660
{
	int nConfigs = m_ConfigResources.Length();
	for (int i = 0; i < nConfigs; ++i)
	{
		TResource_Base* pResource = m_ConfigResources[i];
		IStandard->base.pIF->pRes->Unlock(pResource, false, false);
	}
	m_ConfigResources.Clear();
}

// Registers a configuration's cue names and, if the engine runs, sets up its items. A cue name that is already
// known keeps its old meaning, and only the first set of reverb presets is used.
void TSoundAPI::AddConfiguration(StdAudio::StdAudioConfiguration* pConfig) // FUNCTION: SHH 0x10c806e0 // MATCH-PENDING: R17, six code-free statements (lines 440-441) at X360 _d lines 443-449 (no code there; owner ruling 2026-12-11)
{
	if (Mem_DataIsInGlobalHeap(pConfig))
	{
		if (m_pGlobalConfiguration)
			STDAUDIO_DEBUG("Already registered another audio configuration as global!");
		else
			m_pGlobalConfiguration = pConfig;
	}
	if (0) {} if (0) {} if (0) {}
	if (0) {} if (0) {} if (0) {}
	int nConfig;
	if (m_Configurations.FindItem(NULL, nConfig))
		m_Configurations[nConfig] = pConfig;
	else
		nConfig = m_Configurations.Add(pConfig);

	{
		StdAudioArray<TString> nameList;
		pConfig->GetCueNames(nameList);
		for (int i = 0, nCues = nameList.Length(); i < nCues; ++i)
		{
			TString temp = nameList[i];
			unsigned int crc = stricrc32(temp.GetBufPtr());
			if (!m_ConfigCueNameHash.Contains(crc))
			{
				ConfigCueInfo info;
				info.nCfgIndex = static_cast<unsigned short>(nConfig);
				info.nCueIndex = static_cast<unsigned short>(i);
				m_ConfigCueNameHash.Insert(crc, info);
			}
		}
	}

	if (m_pContext)
	{
		int nNextId = pConfig->GetNextId();
		if (m_pContext->m_NextAvailableId < nNextId)
		{
			StdAudioLockAuto lock(m_pContext->m_IdLock);
			m_pContext->m_NextAvailableId = nNextId;
		}
		pConfig->Init();
	}

	StdAudioConfigReverbPresets* pPresets = pConfig->GetReverbPresets();
	if (!m_pReverbPresets && pPresets && pPresets->m_nNumPresets > 0)
	{
		m_pReverbPresets = pPresets;
		int nPresets = pPresets->m_nNumPresets;
		m_ReverbPresetIDStrings.Clear();
		m_ReverbPresetIDStrings.Reserve(nPresets);
		for (int i = 0; i < nPresets; ++i)
			m_ReverbPresetIDStrings.Add(TIDString(pPresets->m_ppszPresetNames[i]));
	}













}

// Unregisters a configuration with its cue names and reverb presets, and shuts it down if the engine is
// running. Its place in the list is kept free for the next one.
void TSoundAPI::RemoveConfiguration(StdAudio::StdAudioConfiguration* pConfig) // FUNCTION: SHH 0x10c80a50
{
	int nConfigIndex;
	if (m_Configurations.FindItem(pConfig, nConfigIndex))
	{
		StdAudioArray<TString> nameList;
		pConfig->GetCueNames(nameList);
		for (int nCue = 0, nCues = nameList.Length(); nCue < nCues; ++nCue)
		{
			TString temp = nameList[nCue];
			unsigned int crc = stricrc32(temp.GetBufPtr());
			ConfigCueInfo info;
			if (m_ConfigCueNameHash.Find(info, crc) && info.nCfgIndex == nConfigIndex)
				m_ConfigCueNameHash.Remove(crc);
		}

		if (m_pReverbPresets && m_pReverbPresets == pConfig->GetReverbPresets())
		{
			m_pReverbPresets = NULL;
			m_ReverbPresetIDStrings.Clear();
			m_nCurrentReverbPreset = -1;
		}
		m_Configurations[nConfigIndex] = NULL;
	}
	if (m_pContext)
		pConfig->Shutdown();













}

// Creates the audio items of the global configuration in the context. Does nothing if the engine isn't running
// or no global configuration is loaded.
void TSoundAPI::ResetGlobalConfiguration() // FUNCTION: SHH 0x10c80c20
{
	if (m_pContext && m_pGlobalConfiguration)
	{
		int nNextId = m_pGlobalConfiguration->GetNextId();
		if (m_pContext->m_NextAvailableId < nNextId) {
			StdAudioLockAuto lock(m_pContext->m_IdLock);
			m_pContext->m_NextAvailableId = nNextId;
		}
		s_nLastReverbPreset = -1;
		m_pGlobalConfiguration->CreateGlobalItems();
	}
}
void TSoundAPI::DisplayMemoryUsage() // FUNCTION: SHH 0x10c80cd0
{ StdAudioMemory::DisplayMemoryUsage(); }



// Returns true if a loaded configuration contains a cue with this name.
bool TSoundAPI::IsValidCueName(const TString& szCueName) // FUNCTION: SHH 0x10c80ce0
{
	unsigned int crc = stricrc32(szCueName.GetBufPtr());
	ConfigCueInfo info;
	return m_ConfigCueNameHash.Find(info, crc);
}

// Creates an instance of the named cue that destroys itself when it has finished. Returns null if no
// configuration has it. A cue with a priority number of 32 or more may also be refused while the output is
// short of data.
StdAudio::StdAudioCue* TSoundAPI::InstanceCue(const TString& szCueName) // FUNCTION: SHH 0x10c80d20
{
	unsigned int crc = stricrc32(szCueName.GetBufPtr());
	ConfigCueInfo info;
	if (m_ConfigCueNameHash.Find(info, crc))
	{
		int nConfigIndex = info.nCfgIndex;
		unsigned long nCueIndex = info.nCueIndex;
		StdAudioCue* pCue = m_Configurations[nConfigIndex]->CreateCueInstance(nCueIndex);
		if (!pCue)
			return NULL;
		pCue->SetCompletionCallback(reinterpret_cast<SA_ERROR (*)(StdAudioTimeline*)>(CueCompletionCallback));
		return pCue;
	}
	return NULL;





}





// Destroys a cue instance when it has finished playing.
unsigned int TSoundAPI::CueCompletionCallback(StdAudio::StdAudioCue* pCompletedCue) // FUNCTION: SHH 0x10c80dc0
{
	if (!IsError(pCompletedCue))
		pCompletedCue->Destroy();
	return 0;





}


// Deletes a cue instance at once, together with the items that depend on it.
void TSoundAPI::DeleteCue(unsigned int handle) // FUNCTION: SHH 0x10c80df0
{





	ASSERT(m_pContext != NULL);

	if (m_pContext)
	{
		StdAudioCue* pCue = m_pContext->LockTurn<StdAudioCue>(handle);
		if (!IsError(pCue))
		{
			pCue->Detach();
			pCue->DeleteDependents();
			delete pCue;
		}
	}
}


// Appends the names of all loaded audio configurations to the list.
void TSoundAPI::Debug_QueryConfigurations(TArray<TString>& dList) // FUNCTION: SHH 0x10c80ed0
{
	for (int i = 0, nConfigs = m_Configurations.Length(); i < nConfigs; ++i)
	{
		StdAudioConfiguration* pConfig = m_Configurations[i];
		if (pConfig)
		{
			const char* pName = pConfig->GetName();
			if (pName)
				dList.Add(pName);
		}
	}
}


// Changes a pitch or volume setting of a cue, for tuning sounds while the game runs. It affects both the
// instances that exist now and the configuration that new instances are created from.
void TSoundAPI::UpdateCueProperty(const TString& szCueName, const TString& szPropertyName, float fPropertyValue) // FUNCTION: SHH 0x10c80fa0
{
	if (!m_pContext)
		return;

	unsigned int crc = stricrc32(szCueName.GetBufPtr());
	ConfigCueInfo info;
	if (m_ConfigCueNameHash.Find(info, crc))
	{
		StdAudioArray<int> idList;
		if (!IsError(m_pContext->FindAll(szCueName.GetBufPtr(), idList)))
		{
			for (int i = 0, nCount = idList.Length(); i < nCount; ++i)
			{
				StdAudioProcess* pProcess = m_pContext->LockTurn<StdAudioProcess>(idList[i]);
				if (!IsError(pProcess))
				{
					if (pProcess->m_Type == SA_ITEM_CUE)
					{
						int idPitchGain = static_cast<StdAudioCue*>(pProcess)->GetPitchGain();
						StdAudioPitchGainStripped* pPitchGain = m_pContext->LockTurn<StdAudioPitchGainStripped>(idPitchGain);
						if (!IsError(pPitchGain))
						{
							pPitchGain->SetPlugControlVariable(szPropertyName.GetBufPtr(), fPropertyValue);
							pPitchGain->Unlock();
						}
					}
					pProcess->Unlock();
				}
			}
		}

		StdAudioConfiguration* pConfig = m_Configurations[info.nCfgIndex];
		if (pConfig)
		{
			StdAudioConfigCueParams params;
			pConfig->GetCueParams(info.nCueIndex, params);
			if (StrICmp(szPropertyName.GetBufPtr(), "Pitch") == 0)
				params.pitchgainParams.fPitch = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "PitchVarMin") == 0)
				params.pitchgainParams.fPitchMin = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "PitchVarMax") == 0)
				params.pitchgainParams.fPitchMax = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "Volume") == 0)
				params.pitchgainParams.fVolume = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "VolVarMin") == 0)
				params.pitchgainParams.fVolumeMin = fPropertyValue;
			else if (StrICmp(szPropertyName.GetBufPtr(), "VolVarMax") == 0)
				params.pitchgainParams.fVolumeMax = fPropertyValue;
			pConfig->SetCueParams(info.nCueIndex, params);
		}
	}





}


// Sets a property on every audio process with the given name, for tuning sounds while the game runs.
void TSoundAPI::UpdateGlobalProperty(const TString& szName, const TString& szPropertyName, float fPropertyValue) // FUNCTION: SHH 0x10c81390
{
	if (!m_pContext)
		return;

	StdAudioArray<int> ids;
	if (!IsError(m_pContext->FindAll(szName.GetBufPtr(), ids)))
	{
		for (int index = 0, length = ids.Length(); index < length; ++index)
		{
			StdAudioProcess* pProcess = m_pContext->LockTurn<StdAudioProcess>(ids[index]);
			if (!IsError(pProcess))
			{
				if (pProcess->m_bIsProcess)
					pProcess->SetPlugControlVariable(szPropertyName.GetBufPtr(), fPropertyValue);
				pProcess->Unlock();
			}
		}
	}

}




// Reads an audio configuration file, checks its ID and version, and registers it. Returns the new
// StdAudioConfiguration, which keeps the file data in memory, or null with a warning if the file is not valid.
void* TSoundAPI::Resource_LoadConfiguration(TArchive& archive, int archiveLength, const TFileName& filename, void* pvExtendedData) // FUNCTION: SHH 0x10c81530
{
	const char* pFilename = filename.GetFile(REMOVE_EXT);
	TString errorString;
	StdAudioConfigFile* pFile;
	memory::TScopeMemTracker track("StdAudioConfiguration", MEMORYGROUP_AUDIO);





	pFile = static_cast<StdAudioConfigFile*>(__Mem_Allocate(archiveLength, 16, __FILE__, __LINE__));
	if (pFile)
	{
		archive.Serialize(pFile, archiveLength);
		if (pFile->m_nFileID == StdAudioConfigFile::FILEID)
		{
			if (pFile->m_nFileVersion == StdAudioConfigFile::CURRENT_VERSION)
			{
				StdAudioConfiguration* pConfig = new StdAudioConfiguration(pFile);
				GetSingleton()->AddConfiguration(pConfig);
				return pConfig;
			}
			if (pFile->m_nFileVersion < StdAudioConfigFile::CURRENT_VERSION)
				errorString.Set("Trying to load a StdAudioConfiguration file (%s%s) with a version LESS than the current version!", pFilename, IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_AUDIO_CONFIGURATION));
			else
				errorString.Set("Trying to load a StdAudioConfiguration file (%s%s) with a version GREATER than the current version!", pFilename, IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_AUDIO_CONFIGURATION));
		}
		else
			errorString.Set("Invalid StdAudioConfiguration file (%s%s)!", pFilename, IStandard->base.pIF->pRes->QueryResourceTypeExtension(RESOURCETYPE_AUDIO_CONFIGURATION));
	}
	Warning(WARNING_Audio, errorString);
	Mem_Free(pFile);
	return NULL;
}
// Unregisters and deletes an audio configuration when its resource is unloaded.
void TSoundAPI::Resource_UnloadConfiguration(void* pvData) // FUNCTION: SHH 0x10c817a0
{
	if (pvData)
	{
		StdAudioConfiguration* pConfig = static_cast<StdAudioConfiguration*>(pvData);
		GetSingleton()->RemoveConfiguration(pConfig);
		delete pConfig;
	}
}

// Lists the Ogg Vorbis files that a configuration needs in memory. Streamed files are left out, and missing
// files are skipped with a warning.
void TSoundAPI::Resource_GetConfigurationDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x10c81810
{
	StdAudioConfigFile header;
	archive.Serialize(&header, sizeof(header));
	if (header.m_nFileID == StdAudioConfigFile::FILEID &&
		header.m_nFileVersion == StdAudioConfigFile::CURRENT_VERSION && header.m_nNumDataFiles > 0)
	{
		archive.SeekPosition(reinterpret_cast<int>(header.m_pDataFiles));
		char* pData = new char[header.m_nDataFileDataSize];
		archive.Serialize(pData, header.m_nDataFileDataSize);

		StdAudioConfigDataFile* pDataFile = reinterpret_cast<StdAudioConfigDataFile*>(pData);
		for (int i = 0, nDataFiles = header.m_nNumDataFiles; i < nDataFiles; ++i, ++pDataFile)
		{
			if (!pDataFile->m_IsStreamed)
			{
				const char* pName = pData + reinterpret_cast<unsigned long>(pDataFile->m_pFileName);
				if (IStandard->base.pIF->pRes &&
					!IStandard->base.pIF->pRes->QueryResourceExists(pName, RESOURCETYPE_OGG_VORBIS))
				{
					Warning(WARNING_Audio, TErrorString("MISSING resource %s during pack creation. This will cause a crash when running in FINAL!", pName));
					continue;
				}

				TFileDependency& fileDep = fileDependencies.AddAndGet(TFileDependency());
				fileDep.m_strFileName = TIDString(pName);
				fileDep.m_iFileType = RESOURCETYPE_OGG_VORBIS;
				fileDep.m_iStreamGroup = IStandard->base.pIF->pRes->QueryStreamingGroup();
			}
		}
		delete[] pData;
	}









}



// Always returns true, even if the audio engine could not be started.
bool TSoundAPI::IsSoundEnabled() const // FUNCTION: SHH 0x10c81b10
{
	return true;
}


// Lists the names of the cues that are playing now. Does nothing if the engine isn't running.
void TSoundAPI::Debug_QueryActiveSounds(TArray<TString>& dList) // FUNCTION: SHH 0x10c81b20
{
	if (!m_pContext)
		return;
	StdAudioArray<StdAudioCue*> cueArray;
	m_pContext->GetPlayingCues(cueArray);
	TArray<StdAudioCue*> cueList;
	cueArray.ToTArray(cueList);
	int nNumCues = cueList.Length();
	if (nNumCues > 0)
	{
		dList.Reserve(nNumCues);
		for (int i = 0; i < nNumCues; ++i)
		{
			StdAudioCue* pCue = cueList.At(i);
			dList.Add(TString(*pCue->GetName()));
		}
	}


}


// Does nothing; the audio engine is updated by its own thread.
void TSoundAPI::UpdateStatus(const TMatrix4* const pCamera, const float elapsed) // FUNCTION: SHH 0x10c81c70
{  }


// Does nothing. PauseCategory() is the call that really pauses sounds.
void TSoundAPI::PauseAllSounds(const bool On) // FUNCTION: SHH 0x10c81c80
{

}


// Always returns false, as PauseAllSounds() has no effect.
bool TSoundAPI::AllSoundsPaused() const // FUNCTION: SHH 0x10c81c90
{
	return false;
}


// Does nothing; sounds have to be stopped one by one with StopSound().
void TSoundAPI::StopAllSounds() // FUNCTION: SHH 0x10c81ca0
{

}


// Deletes the audio context with all its sounds and clears the audio heap. Always returns true.
bool TSoundAPI::ShutdownEngine() // FUNCTION: SHH 0x10c81cb0
{





	STDAUDIO_DEBUG(*TString("Shutting down audio engine"));
	if (m_pContext) {
		delete m_pContext;
		m_pContext = NULL;
		StdAudioMemory::ResetHeap();
	}
	return true;
}
void TSoundAPI::SetListenerMatrix(const TMatrix4& camera) // FUNCTION: SHH 0x10c81da0
{
	if (mpListener && m_pSpeaker)
		m_pSpeaker->SetListenerMatrix(camera);
}




// Does nothing; the velocity of the listener is not used.
void TSoundAPI::SetListenerVelocity(const TVector& velocity) // FUNCTION: SHH 0x10c81de0
{



}


// Does nothing and always returns 1, a value that IsSoundPlaying() treats as "no sound".
unsigned int TSoundAPI::PrepareSound(const TString& szSoundBankName, const TString& szCueName, bool bIs3D) // FUNCTION: SHH 0x10c81df0
{
	return 1;



}

// Does nothing; bIs3D is ignored.
void TSoundAPI::Set3D(const unsigned int handle, bool bIs3D) // FUNCTION: SHH 0x10c81e10
{
}

// Sets the output buffer level (an int, up to 127) below which all cues of priority 32 or higher are dropped.
void TSoundAPI::SetLowHungerChoke(void* lpvData) // FUNCTION: SHH 0x10c81e20
{ StdAudioConfiguration::SetLowHungerChoke(lpvData); }

// Sets the output buffer level (an int, up to 127) above which cues of any priority may start.
void TSoundAPI::SetHighHungerChoke(void* lpvData) // FUNCTION: SHH 0x10c81e40
{ StdAudioConfiguration::SetHighHungerChoke(lpvData); }

// Lowers the music, SFX and ambient volume to the fraction given by "Duck Ratio" (0.35 if that is 0). Returns
// false if a duck or fermata is already active.
bool TSoundAPI::StartDuck() // FUNCTION: SHH 0x10c81e60
{
	if (m_bIsInDuck || m_bIsInFermata)
		return false;

	TString sMusicVolume("Music Volume");
	TString sSFXVolume("SFX Volume");
	TString sAmbientVolume("Ambient Volume");
	TString sDuckRatio("Duck Ratio");

	m_fSavedMusicTrimmer = GetGlobalRPC(sMusicVolume);
	m_fSavedSFXTrimmer = GetGlobalRPC(sSFXVolume);
	m_fSavedAmbientTrimmer = GetGlobalRPC(sAmbientVolume);
	float fDuckRatio = GetGlobalRPC(sDuckRatio);
	if (fDuckRatio == 0.0)
		fDuckRatio = 0.35f;

	SetGlobalRPC(sMusicVolume, m_fSavedMusicTrimmer * fDuckRatio);
	SetGlobalRPC(sSFXVolume, m_fSavedSFXTrimmer * fDuckRatio);
	SetGlobalRPC(sAmbientVolume, m_fSavedAmbientTrimmer * fDuckRatio);

	m_bIsInDuck = true;
	return true;
}
// Ends the duck. By mistake the ambient volume is set to the saved SFX volume. False if no duck is active.
bool TSoundAPI::StopDuck() // FUNCTION: SHH 0x10c82010
{
	if (!m_bIsInDuck || m_bIsInFermata)
		return false;

	TString sMusicVolume("Music Volume");
	TString sSFXVolume("SFX Volume");
	TString sAmbientVolume("Ambient Volume");

	SetGlobalRPC(sMusicVolume, m_fSavedMusicTrimmer);
	SetGlobalRPC(sSFXVolume, m_fSavedSFXTrimmer);
	// Retail restores the ambient volume from the saved SFX value.
	SetGlobalRPC(sAmbientVolume, m_fSavedSFXTrimmer);
	m_fSavedSFXTrimmer = -1.0f;
	m_fSavedMusicTrimmer = -1.0f;
	m_fSavedAmbientTrimmer = -1.0f;

	m_bIsInDuck = false;
	return true;
}
// Fades music, SFX and ambient sounds to silence at the given speed. False during a duck or another fermata.
bool TSoundAPI::StartFermata(float fVelocity) // FUNCTION: SHH 0x10c82140
{
	if (m_bIsInDuck || m_bIsInFermata)
		return false;

	TString sMusicVolume("Music Volume");
	TString sSFXVolume("SFX Volume");
	TString sAmbientVolume("Ambient Volume");

	m_fSavedMusicTrimmer = GetGlobalRPC(sMusicVolume);
	m_fSavedSFXTrimmer = GetGlobalRPC(sSFXVolume);
	m_fSavedAmbientTrimmer = GetGlobalRPC(sAmbientVolume);

	m_fSavedMusicTrimmerVelocity = GetTrimmerVelocity(sMusicVolume);
	m_fSavedSFXTrimmerVelocity = GetTrimmerVelocity(sSFXVolume);
	m_fSavedAmbientTrimmerVelocity = GetTrimmerVelocity(sAmbientVolume);

	SetTrimmerVelocity(sMusicVolume, fVelocity);
	SetTrimmerVelocity(sSFXVolume, fVelocity);
	SetTrimmerVelocity(sAmbientVolume, fVelocity);

	SetGlobalRPC(sMusicVolume, 0.0f);
	SetGlobalRPC(sSFXVolume, 0.0f);
	SetGlobalRPC(sAmbientVolume, 0.0f);

	m_bIsInFermata = true;
	return true;
}

// Restores the volumes and fade speeds saved by StartFermata(). Returns false if no fermata is active.
bool TSoundAPI::StopFermata() // FUNCTION: SHH 0x10c822e0
{
	if (m_bIsInDuck || !m_bIsInFermata)
		return false;

	TString sMusicVolume("Music Volume");
	TString sSFXVolume("SFX Volume");
	TString sAmbientVolume("Ambient Volume");

	SetTrimmerVelocity(sMusicVolume, m_fSavedMusicTrimmerVelocity);
	SetTrimmerVelocity(sSFXVolume, m_fSavedSFXTrimmerVelocity);
	SetTrimmerVelocity(sAmbientVolume, m_fSavedAmbientTrimmerVelocity);

	SetGlobalRPC(sMusicVolume, m_fSavedMusicTrimmer);
	SetGlobalRPC(sSFXVolume, m_fSavedSFXTrimmer);
	SetGlobalRPC(sAmbientVolume, m_fSavedAmbientTrimmer);
	m_fSavedSFXTrimmer = -1.0f;
	m_fSavedMusicTrimmer = -1.0f;
	m_fSavedAmbientTrimmer = -1.0f;

	m_bIsInFermata = false;
	return true;
}

// Plays the cue instance behind an existing handle. The time offset and bFireAndForget are ignored.
bool TSoundAPI::DeprecatedPlay(const unsigned int handle, int lTimeOffsetMS, bool bFireAndForget) // FUNCTION: SHH 0x10c82450
{
	if (!m_pContext)
		return false;
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;


}

// Starts a new instance of the cue and returns its handle. The bank name, the time offset and bIs3D are
// ignored. Returns false, with handle 0, if the cue can't be created.
bool TSoundAPI::Play(unsigned int& handle, const TString& szSoundBankName, const TString& szCueName, int lTimeOffsetMS, bool bIs3D) // FUNCTION: SHH 0x10c824a0
{
	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;


}

// Starts a new instance of the cue at the given volume, clamped to 0-1. Returns false, with handle 0, if the
// cue can't be created.
bool TSoundAPI::Play(unsigned int& handle, const TString& szCueName, float fVolume) // FUNCTION: SHH 0x10c82520
{
	if (fVolume > 1.0)
		fVolume = 1.0f;
	if (fVolume < 0.0)
		fVolume = 0.0f;

	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	SetSoundVolume(handle, fVolume);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;




}

// Plays the handle's cue again if it is still playing, or else starts a new instance; either way at fVolume.
bool TSoundAPI::Restart(unsigned int& handle, const TString& szCueName, float fVolume) // FUNCTION: SHH 0x10c825f0
{
	if (!m_pContext)
		return false;

	bool bPlaying = false;
	StdAudioCue* pCue = m_pContext->LockTurn<StdAudioCue>(handle);
	if (!IsError(pCue))
	{
		bPlaying = pCue->IsPlaying();
		if (bPlaying)
		{
			int idPitchGain = pCue->GetPitchGain();
			StdAudioPitchGain* pPitchGain = m_pContext->LockTurn<StdAudioPitchGain>(idPitchGain);
			if (!IsError(pPitchGain))
			{
				if (fVolume < 0.0)
					fVolume = 0.0f;
				if (fVolume > 1.0)
					fVolume = 1.0f;
				pPitchGain->SetVolumeScalar(fVolume);
				pPitchGain->Unlock();
			}
			pCue->Play();
			pCue->Unlock();
			return true;
		}
		pCue->Unlock();
	}

	pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	SetSoundVolume(handle, fVolume);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;











}


// Starts a new instance of the cue, placed at pPositionMatrix if that is given. The bank name is ignored.
// Returns false, with handle 0, if the cue can't be created.
bool TSoundAPI::Play(unsigned int& handle, const TString& szSoundBankName, const TString& szCueName, const TMatrix4* pPositionMatrix) // FUNCTION: SHH 0x10c827d0
{
	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	if (pPositionMatrix)
		SetSoundEmitterPosition(handle, *pPositionMatrix);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;




}



// Starts a new instance of the cue at the given volume, clamped to 0-1, and placed at pPositionMatrix if that
// is given. Returns false, with handle 0, if the cue can't be created.
bool TSoundAPI::Play(unsigned int& handle, const TString& szCueName, const TMatrix4* pPositionMatrix, float fVolume) // FUNCTION: SHH 0x10c82870
{
	if (fVolume > 1.0)
		fVolume = 1.0f;
	if (fVolume < 0.0)
		fVolume = 0.0f;

	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	SetSoundVolume(handle, fVolume);
	if (pPositionMatrix)
		SetSoundEmitterPosition(handle, *pPositionMatrix);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;






}


// Starts a new instance of the cue at a position and keeps no handle to it. pPositionMatrix must not be null.
// The bank name, time offset and emitter parameters are ignored.
bool TSoundAPI::PlayAndForget(const TString& szBankName, const TString& szCueName, int lTimeOffsetMS, const TMatrix4* pPositionMatrix, const TSoundEmitterParams* pEmitterParams) // FUNCTION: SHH 0x10c82960
{
	if (!m_pContext)
		return false;

	StdAudioCue* pCue = InstanceCue(szCueName);
	unsigned int handle;
	if (!pCue)
	{
		handle = 0;
		return false;
	}

	handle = pCue->m_Id;
	SetSoundEmitterPosition(handle, *pPositionMatrix);
	if (!IsError(m_pContext->Play(handle)))
		return true;
	else
		return false;





}

// Returns how many seconds of the sound have been heard, or 0 if the handle is not a sound. The delay of the
// output is subtracted, so the value can be negative at the start.
float TSoundAPI::GetPlayOffset(unsigned int handle) // FUNCTION: SHH 0x10c829f0
{
	if (!m_pContext)
		return 0.0f;

	StdAudioTimeline* pTimeline = m_pContext->LockTurn<StdAudioTimeline>(handle);
	if (IsError(pTimeline))
		return 0.0f;

	if (!pTimeline->DoesProduceSound())
	{
		pTimeline->Unlock();
		return 0.0f;
	}

	double fOffset = pTimeline->GetOffset();
	if (fOffset == SA_TIME_UNKNOWN)
		fOffset = 0.0;
	pTimeline->Unlock();
	return static_cast<float>(fOffset);



}

// Limits the audio thread to one update per pass; it no longer works ahead to fill the output buffers.
void TSoundAPI::FreezeAudio() // FUNCTION: SHH 0x10c82ac0
{ StdAudioHeart::FreezeHeartbeat(); }


// Ends the effect of FreezeAudio(): the audio thread fills the output buffers again.
void TSoundAPI::ThawAudio() // FUNCTION: SHH 0x10c82ad0
{ StdAudioHeart::ThawHeartbeat(); }



// Stops the sound; flag is ignored. Returns false if the handle is unknown or the engine isn't running.
bool TSoundAPI::StopSound(const unsigned int handle, const unsigned int flag) // FUNCTION: SHH 0x10c82ae0
{
	if (!m_pContext)
		return false;
	if (!IsError(m_pContext->Stop(handle)))
		return true;
	else
		return false;


}


// Always returns false, because a single sound can't be paused.
bool TSoundAPI::IsSoundPaused(const unsigned int handle) const // FUNCTION: SHH 0x10c82b30
{
	return false;
}


// Does nothing and returns false; pausing a single sound is not supported.
bool TSoundAPI::PauseSound(const unsigned int handle, const bool bPause) // FUNCTION: SHH 0x10c82b40
{
	return false;
}

// Moves a cue to the position in the matrix; the rotation is ignored. Always returns false, even when the cue
// was moved.
bool TSoundAPI::SetSoundEmitterPosition(const unsigned int handle, const TMatrix4& position) // FUNCTION: SHH 0x10c82b50
{
	if (!m_pContext)
		return false;

	enum { MAX_LOCK_RETRIES = 0x4000 };
	StdAudioCue* pCue = m_pContext->LockTurn<StdAudioCue>(handle, MAX_LOCK_RETRIES);
	if (IsError(pCue))
		return false;
	if (pCue->m_Type != SA_ITEM_CUE)
	{
		pCue->Unlock();








		STDAUDIO_DEBUG(*TString("SetSoundEmitterPosition() item %d not a cue", handle));
		return false;
	}
	pCue->SetPosition(position.GetTranslation());
	pCue->Unlock();
	return false; // The compatibility API returns false even after repositioning the cue.
}
bool TSoundAPI::SetSoundEmitterParams(const unsigned int handle, const TSoundEmitterParams& params) // FUNCTION: SHH 0x10c82cb0
{
	return false;
}

// Does nothing and returns false; the velocity of a sound is not used.
bool TSoundAPI::SetSoundEmitterVelocity(const unsigned int handle, TVector& velocity) // FUNCTION: SHH 0x10c82cc0
{
	return false;
}

// Loads a compressed Ogg Vorbis file into memory, with its length stored in front of the data.
void* TSoundAPI::Resource_LoadOggVorbis(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x10c82cd0
{

















	Mem_PushCategory("Ogg Vorbis in-memory", MEMORYGROUP_AUDIO);
	int* pData = static_cast<int*>(__Mem_Allocate(archiveLength + sizeof(*pData), 16, __FILE__, __LINE__));
	Mem_PopCategory("Ogg Vorbis in-memory");
	if (pData)
	{
		*pData = archiveLength; // The resource stores a length before the compressed bytes.
		archive.Serialize(pData + 1, archiveLength);
		return pData;
	}

	Warning(WARNING_Audio, TString("Unable to create Ogg Vorbis in memory sample (%s)!", filename.GetFile(REMOVE_EXT)));
	return NULL;
}
void TSoundAPI::Resource_UnloadOggVorbis(void* pvData) // FUNCTION: SHH 0x10c82e10
{
	if (pvData)
		Mem_Free(pvData);
}

// Returns true if the sound is playing, or if it is locked just now and can't be checked.
bool TSoundAPI::IsSoundPlaying(unsigned int handle) // FUNCTION: SHH 0x10c82e30
{
	if (!m_pContext)
		return false;
	if (handle == static_cast<unsigned int>(-1) || handle == 1 || handle == 0)
		return false;

	StdAudioTimeline* pTimeline = m_pContext->Lock<StdAudioTimeline>(handle);
	if (pTimeline == reinterpret_cast<StdAudioTimeline*>(SA_ERROR_CANNOT_LOCK))
		return true;
	if (IsError(pTimeline))
		return false;

	bool bResult = pTimeline->IsPlaying();
	pTimeline->Unlock();
	return bResult;



}

// Returns true if the sound has started but decoded no data yet; false if it is locked just now.
bool TSoundAPI::IsSoundPreparing(unsigned int handle) // FUNCTION: SHH 0x10c82ec0
{
	if (!m_pContext)
		return false;
	if (handle == static_cast<unsigned int>(-1) || handle == 1 || handle == 0)
		return false;

	StdAudioTimeline* pTimeline = m_pContext->Lock<StdAudioTimeline>(handle);
	if (pTimeline == reinterpret_cast<StdAudioTimeline*>(SA_ERROR_CANNOT_LOCK))
		return false;
	if (IsError(pTimeline))
		return false;

	bool bResult = pTimeline->IsPrerolling();
	pTimeline->Unlock();
	return bResult;






}

// Returns true if the sound exists and is stopped. Returns false for an invalid handle, a destroyed cue, or a
// sound that is locked just now.
bool TSoundAPI::IsSoundStopped(unsigned int handle) // FUNCTION: SHH 0x10c82f50
{
	if (!m_pContext)
		return false;
	if (handle == static_cast<unsigned int>(-1) || handle == 1 || handle == 0)
		return false;

	StdAudioTimeline* pTimeline = m_pContext->Lock<StdAudioTimeline>(handle);
	if (pTimeline == reinterpret_cast<StdAudioTimeline*>(SA_ERROR_CANNOT_LOCK))
		return false;
	if (IsError(pTimeline))
		return false;

	bool bResult = pTimeline->IsStopped();
	pTimeline->Unlock();
	return bResult;



}


// Sets the overall volume. The volume moves there at the speed of the "Master Volume" trimmer.
void TSoundAPI::SetMasterVolume(const float volume) // FUNCTION: SHH 0x10c82fe0
{
	SetGlobalRPC(TString("Master Volume"), volume);
}

// Sets the volume of the music.
void TSoundAPI::SetMusicVolume(const float volume) // FUNCTION: SHH 0x10c83050
{
	SetGlobalRPC(TString("Music Volume"), volume);


}


// Sets the volume of the sound effects, and with it that of ambient and HUD sounds.
void TSoundAPI::SetSFXVolume(const float volume) // FUNCTION: SHH 0x10c830c0
{
	SetGlobalRPC(TString("SFX Volume"), volume);
	SetGlobalRPC(TString("Ambient Volume"), volume);
	SetGlobalRPC(TString("HUD Volume"), volume);
}

// Sets the volume of the spoken dialogue.
void TSoundAPI::SetDialogueVolume(const float volume) // FUNCTION: SHH 0x10c831b0
{
	SetGlobalRPC(TString("Dialog Volume"), volume);
}

// Does nothing; a sound category can only be paused, with PauseCategory().
void TSoundAPI::StopCategory(const char* szCatName) // FUNCTION: SHH 0x10c83220
{

}

// Pauses or resumes the audio process with this name, such as "SFX Gain" or "Dialog Gain". Does nothing if
// there is no such process.
void TSoundAPI::PauseCategory(const char* szCatName, const bool On) // FUNCTION: SHH 0x10c83230
{
	if (!m_pContext)
		return;

	int nId = m_pContext->Find(szCatName);
	if (IsError(nId))
		return;

	StdAudioProcess* pProcess = m_pContext->LockTurn<StdAudioProcess>(nId);
	if (pProcess)
	{
		if (On)
			pProcess->Pause();
		else
			pProcess->Resume();
		pProcess->Unlock();
	}
}

// Does nothing; the volumes are set with SetMusicVolume(), SetSFXVolume() and SetDialogueVolume().
void TSoundAPI::SetCategoryVolume(const char* szCatName, const float fVolume) // FUNCTION: SHH 0x10c83330
{
}

// Returns the inverse of the matrix last given to SetListenerMatrix(), which turns world into listener
// coordinates, or the identity matrix if there is no speaker.
const TMatrix4& TSoundAPI::GetListenerMatrix() const // FUNCTION: SHH 0x10c83340
{
	if (!m_pSpeaker)
		return TMatrix4::IDENTITY;
	return m_pSpeaker->GetListenerMatrix();
}



// Always returns true, because sound banks are not used. IsValidCueName() tells whether a cue exists.
bool TSoundAPI::BankContainsCue(const TString& szBankName, const TString& szCueName) // FUNCTION: SHH 0x10c83370
{
	return true;


}









// Sets the volume of one cue instance, clamped to 0-1. Does nothing if the handle is not a cue.
void TSoundAPI::SetSoundVolume(unsigned int handle, float fVolume) // FUNCTION: SHH 0x10c83380
{
	StdAudioCue* pCue = NULL;
	if (fVolume > 1.0)
		fVolume = 1.0f;
	if (fVolume < 0.0)
		fVolume = 0.0f;


	if (m_pContext)
		pCue = m_pContext->LockTurn<StdAudioCue>(handle);

	if (IsError(pCue))
		return;
	if (pCue->m_Type != SA_ITEM_CUE)
	{
		pCue->Unlock();
		return;
	}

	StdAudioPitchGain* pPitchGain = m_pContext->LockTurn<StdAudioPitchGain>(pCue->GetPitchGain());
	pCue->Unlock();
	if (IsError(pPitchGain))
		return;

	pPitchGain->SetVolumeScalar(fVolume);
	pPitchGain->Unlock();






}


// Same as SetGlobalRPC(): the handle is ignored, so the value applies to every sound that uses this trimmer.
void TSoundAPI::SetSoundRPC(unsigned int handle, const TString& rpcName, float fValue) // FUNCTION: SHH 0x10c834c0
{
	if (!m_pContext)
		return;

	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			pTrimmer->Set(fValue);
		pTrimmer->Unlock();
	}

}

// Gives the named trimmer a new target value, which it moves to at its own speed.
void TSoundAPI::SetGlobalRPC(const TString& rpcName, float fValue) // FUNCTION: SHH 0x10c835b0
{
	if (!m_pContext)
		return;

	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			pTrimmer->Set(fValue);
		pTrimmer->Unlock();
	}

}

// Returns the current value of the named trimmer, which may still be on its way to the target. Returns 0 if
// there is no such trimmer.
float TSoundAPI::GetGlobalRPC(const TString& rpcName) // FUNCTION: SHH 0x10c836a0
{
	if (!m_pContext)
		return 0.0f;

	float fValue = 0.0f;
	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			fValue = pTrimmer->Get();
		pTrimmer->Unlock();
	}
	return fValue;


}

// Returns the step per sample with which the named trimmer moves to its target, or 0 if there is none.
float TSoundAPI::GetTrimmerVelocity(const TString& rpcName) // FUNCTION: SHH 0x10c837a0
{
	if (!m_pContext)
		return 0.0f;

	float fValue = 0.0f;
	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			fValue = pTrimmer->GetVelocity();
		pTrimmer->Unlock();
	}
	return fValue;


}

// Sets the step per sample with which the named trimmer moves to its target.
void TSoundAPI::SetTrimmerVelocity(const TString& rpcName, float fValue) // FUNCTION: SHH 0x10c838a0
{
	if (!m_pContext)
		return;

	StdAudioTrimmer* pTrimmer = m_pContext->LockTurn<StdAudioTrimmer>(m_pContext->Find(rpcName.GetBufPtr()));
	if (!IsError(pTrimmer))
	{
		if (pTrimmer->m_Type == SA_ITEM_TRIMMER)
			pTrimmer->SetVelocity(fValue);
		pTrimmer->Unlock();
	}

}


// Does nothing, because a cue destroys itself when it has finished.
void TSoundAPI::ReleaseHandle(unsigned int handle) // FUNCTION: SHH 0x10c83990
{

}

// Does nothing; every cue is already destroyed when it has finished playing.
void TSoundAPI::ReleaseHandleWhenDone(unsigned int handle) // FUNCTION: SHH 0x10c839a0
{


}


// Always returns the "not found" error code; no handle is reserved.
unsigned int TSoundAPI::Acquire() // FUNCTION: SHH 0x10c839b0
{
	return SA_ERROR_NOT_FOUND;
}

// Does nothing; there are no handles from Acquire() to give back.
void TSoundAPI::Release(unsigned int handle) // FUNCTION: SHH 0x10c839c0
{

}
// Returns true if the handle is neither 0 nor an error code. The sound itself may be gone already.
bool TSoundAPI::IsValidSoundHandle(const unsigned int handle) const // FUNCTION: SHH 0x10c839d0
{
	return handle > 0 && handle < static_cast<unsigned int>(SA_INFORMATION_PATCH_FULL);
}

// Returns the preset last chosen for the global reverb, or -1 if there is none.
int TSoundAPI::GetReverbPreset() const // FUNCTION: SHH 0x10c83a10
{
	return m_nCurrentReverbPreset;
}
// Applies a preset to the global reverb and remembers its index, even if the index is out of range.
void TSoundAPI::SetReverbPreset(int nPreset) // FUNCTION: SHH 0x10c83a30
{
	SetReverbPreset(nPreset, "Global Reverb");
	m_nCurrentReverbPreset = nPreset;
}
// Applies the named preset to the global reverb. An unknown name leaves the sound as it is.
void TSoundAPI::SetReverbPreset(const TIDString& presetNameId) // FUNCTION: SHH 0x10c83a60
{
	int nPreset = FindReverbPreset(presetNameId);
	SetReverbPreset(nPreset, "Global Reverb");
	m_nCurrentReverbPreset = nPreset;
}
// Applies the named preset to the reverb with the given name.
void TSoundAPI::SetReverbPreset(const TIDString& presetNameId, const char* lpszReverbName) // FUNCTION: SHH 0x10c83aa0
{
	int nPreset = FindReverbPreset(presetNameId);
	SetReverbPreset(nPreset, lpszReverbName);
}

// Applies a preset to the reverb with the given name. Does nothing if the index is out of range or this preset
// was the last one applied, even to another reverb.
void TSoundAPI::SetReverbPreset(int nPreset, const char* lpszReverbName) // FUNCTION: SHH 0x10c83ad0
{
	if (m_pReverbPresets && nPreset >= 0 && nPreset < m_pReverbPresets->m_nNumPresets && nPreset != s_nLastReverbPreset)
	{
		SetReverbPreset(m_pReverbPresets->m_pParams[nPreset], lpszReverbName);
		s_nLastReverbPreset = nPreset;
	}


}

// Applies the settings to the reverb with the given name, if the context has one.
void TSoundAPI::SetReverbPreset(const StdAudio::StdAudioReverbParams& params, const char* lpszReverbName) // FUNCTION: SHH 0x10c83b40
{
	if (!m_pContext)
		return;

	StdAudioReverbFree* pReverb = m_pContext->LockTurn<StdAudioReverbFree>(m_pContext->Find(lpszReverbName));
	if (!IsError(pReverb))
	{
		if (pReverb->m_Type == SA_ITEM_REVERB_FREE)
			pReverb->SetProperties(reinterpret_cast<const char*>(&params));
		pReverb->Unlock();
	}
}
const char* TSoundAPI::GetReverbPresetName(int nPreset) const // FUNCTION: SHH 0x10c83c20
{
	if (m_pReverbPresets && nPreset >= 0 && nPreset < m_pReverbPresets->m_nNumPresets)
		return m_pReverbPresets->m_ppszPresetNames[nPreset];
	return NULL;
}

// Returns the index of the reverb preset with this name, or -1 if there is none.
int TSoundAPI::FindReverbPreset(const TIDString& presetNameId) const // FUNCTION: SHH 0x10c83c70
{
	int nPreset;
	if (m_ReverbPresetIDStrings.FindItem(presetNameId, nPreset))
		return nPreset;
	return -1;
}

// Returns the names of the reverb presets as an array of C strings, or null if no presets are loaded.
const char** TSoundAPI::GetReverbPresetNameStrings() const // FUNCTION: SHH 0x10c83cb0
{
	if (m_pReverbPresets)
		return m_pReverbPresets->m_ppszPresetNames;
	return NULL;
}

// Returns the names of the loaded reverb presets as id strings; empty if there are none.
const TArray<TIDString>& TSoundAPI::GetReverbPresetNameStringIds() const // FUNCTION: SHH 0x10c83ce0
{
	return m_ReverbPresetIDStrings;
}
// Overwrites a preset's settings. A reverb that already uses the preset keeps the old ones.
void TSoundAPI::ChangeReverbPreset(int nPreset, const StdAudio::StdAudioReverbParams& params) // FUNCTION: SHH 0x10c83d00
{
	if (m_pReverbPresets && nPreset >= 0 && nPreset < m_pReverbPresets->m_nNumPresets)
		m_pReverbPresets->m_pParams[nPreset] = params;
}



// Template instances and compiler-generated functions owned by this object.
// FUNCTION: SHH 0x10c85150 ??1TFileDependency@@QAE@XZ
// FUNCTION: SHH 0x10c85170 ??1?$StdAudioArray@H@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c85190 ??1?$StdAudioArray@UTString@@@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c851b0 ??1?$StdAudioArray@PAUStdAudioCue@StdAudio@@@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c851d0 ??0?$TArray@UStdAudioHierarchy@StdAudio@@@@QAE@XZ
// FUNCTION: SHH 0x10c85250 ??1?$TArray@UStdAudioHierarchy@StdAudio@@@@UAE@XZ
// FUNCTION: SHH 0x10c85350 ?Clear@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXXZ
// FUNCTION: SHH 0x10c853e0 ?OnHeapSwitch@?$TArray@UStdAudioHierarchy@StdAudio@@@@UAEXXZ
// FUNCTION: SHH 0x10c85420 ?OnHeapReset@?$TArray@UStdAudioHierarchy@StdAudio@@@@UAEXXZ
// FUNCTION: SHH 0x10c854f0 ??0?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAE@XZ
// FUNCTION: SHH 0x10c85570 ??1?$TArray@PAUStdAudioConfiguration@StdAudio@@@@UAE@XZ
// FUNCTION: SHH 0x10c85660 ?OnHeapSwitch@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@UAEXXZ
// FUNCTION: SHH 0x10c856a0 ?OnHeapReset@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@UAEXXZ
// FUNCTION: SHH 0x10c85760 ?Add@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAEHABQAUStdAudioConfiguration@StdAudio@@@Z
// FUNCTION: SHH 0x10c858c0 ?FindItem@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QBE_NABQAUStdAudioConfiguration@StdAudio@@AAH@Z
// FUNCTION: SHH 0x10c85930 ?Add@?$TArray@PAUTResource_Base@@@@QAEHABQAUTResource_Base@@@Z
// FUNCTION: SHH 0x10c85a90 ??1?$THash@UConfigCueInfo@TSoundAPI@@@@QAE@XZ
// FUNCTION: SHH 0x10c85ae0 ?SetDivisor@?$THash@UConfigCueInfo@TSoundAPI@@@@QAEXI@Z
// FUNCTION: SHH 0x10c85cc0 ?Insert@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE_NIUConfigCueInfo@TSoundAPI@@@Z
// FUNCTION: SHH 0x10c85d50 ?Contains@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE_NI@Z
// FUNCTION: SHH 0x10c85dd0 ?Find@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE_NAAUConfigCueInfo@TSoundAPI@@I@Z
// FUNCTION: SHH 0x10c85e60 ?Remove@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE_NI@Z
// FUNCTION: SHH 0x10c85f20 ??$XML_Deserialize@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SA_NPBDAAUStdAudioHierarchy@StdAudio@@ABUTFileName@@_N@Z // Hierarchy XML resource selection and archive dispatch are unresolved.
// FUNCTION: SHH 0x10c86ce0 ??0?$TArray@PAUStdAudioCue@StdAudio@@@@QAE@XZ
// FUNCTION: SHH 0x10c86d60 ??1?$TArray@PAUStdAudioCue@StdAudio@@@@UAE@XZ
// FUNCTION: SHH 0x10c86e50 ?OnHeapSwitch@?$TArray@PAUStdAudioCue@StdAudio@@@@UAEXXZ
// FUNCTION: SHH 0x10c86e90 ?OnHeapReset@?$TArray@PAUStdAudioCue@StdAudio@@@@UAEXXZ
// FUNCTION: SHH 0x10c86f50 ??_G?$TArray@UStdAudioHierarchy@StdAudio@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c86f90 ??_G?$TArray@PAUStdAudioConfiguration@StdAudio@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c86fd0 ??_G?$TArray@PAUStdAudioCue@StdAudio@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c87010 ??0iterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x10c87060 ??Eiterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10c870d0 ??Eiterator@?$THash@UConfigCueInfo@TSoundAPI@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10c871a0 ??$Destroy@PAUStdAudioHierarchy@StdAudio@@@opt@@YAXPAUStdAudioHierarchy@StdAudio@@0@Z
// FUNCTION: SHH 0x10c87250 ?At@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAEAAPAUStdAudioConfiguration@StdAudio@@H@Z
// FUNCTION: SHH 0x10c87340 ?Expand@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@AAEXH@Z
// FUNCTION: SHH 0x10c873e0 ?MoveToNewBuffer@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@AAEXXZ
// FUNCTION: SHH 0x10c87490 ?Expand@?$TArray@PAUTResource_Base@@@@AAEXH@Z
// FUNCTION: SHH 0x10c87530 ?MoveToNewBuffer@?$TArray@PAUTResource_Base@@@@AAEXXZ
// FUNCTION: SHH 0x10c875e0 ?FindItem@?$THash@UConfigCueInfo@TSoundAPI@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x10c876a0 ?AllocNode@?$THash@UConfigCueInfo@TSoundAPI@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x10c87720 ?FreeNode@?$THash@UConfigCueInfo@TSoundAPI@@@@IAEXPAUTHashNode@1@@Z
// FUNCTION: SHH 0x10c877b0 ??$Res_DeserializeBinary@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x10c87950 ??$XML_DeserializeDelegate@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SA_NPBDAAUStdAudioHierarchy@StdAudio@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // Hierarchy resource lookup and binary fallback are unresolved.
// FUNCTION: SHH 0x10c87cc0 ??$Res_DeserializeText@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // The hierarchy text resource callback needs the archive reader.

// FUNCTION: SHH 0x10c87e80 ??$XML_SerializeBinaryOnlyIfNeeded@UStdAudioHierarchy@StdAudio@@@TXMLDataLoader@@SAXAAUStdAudioHierarchy@StdAudio@@ABUTFileName@@I@Z // Hierarchy binary cache validation and writing are unresolved.
// FUNCTION: SHH 0x10c881f0 ?Add@?$TArray@UTFileDependency@@@@QAEHABUTFileDependency@@@Z
// FUNCTION: SHH 0x10c883b0 ??4StdAudioHierarchy@StdAudio@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10c88410 ??4?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10c884f0 ?SetAllocLength@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAEXH@Z
// FUNCTION: SHH 0x10c886a0 ?Allocate@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@CAPAPAUStdAudioConfiguration@StdAudio@@H@Z
// FUNCTION: SHH 0x10c886f0 ?SetAllocLength@?$TArray@PAUTResource_Base@@@@QAEXH@Z
// FUNCTION: SHH 0x10c888a0 ?Allocate@?$TArray@PAUTResource_Base@@@@CAPAPAUTResource_Base@@H@Z
// FUNCTION: SHH 0x10c888f0 ?Clear@?$THash@UConfigCueInfo@TSoundAPI@@@@QAEXXZ
// FUNCTION: SHH 0x10c88990 ??$XML_DeserializeBinary@UStdAudioHierarchy@StdAudio@@@TXMLPropertyArchiveHandler@@QAE_NAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10c88be0 ??$XML_DeserializeText@UStdAudioHierarchy@StdAudio@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // The text-archive overload needs SAX parser and stream setup.

// FUNCTION: SHH 0x10c88d10 ??$XML_SerializeBinary@UStdAudioHierarchy@StdAudio@@@TXMLPropertyArchiveHandler@@QAE_NAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10c88e10 ?Expand@?$TArray@UTFileDependency@@@@AAEXH@Z
// FUNCTION: SHH 0x10c88eb0 ?MoveToNewBuffer@?$TArray@UTFileDependency@@@@AAEXXZ
// FUNCTION: SHH 0x10c88fa0 ?Reset@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXXZ

// FUNCTION: SHH 0x10c89060 ?Add@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10c890f0 ?Add@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEHABUStdAudioHierarchy@StdAudio@@@Z

// FUNCTION: SHH 0x10c892d0 ??1StdAudioHierarchy@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c89330 ??0StdAudioHierarchy@StdAudio@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10c893c0 ??0?$TArray@UStdAudioHierarchy@StdAudio@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10c89490 ?Erase@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXPAUStdAudioHierarchy@StdAudio@@0@Z

// FUNCTION: SHH 0x10c89580 ?SetAllocLength@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXH@Z

// FUNCTION: SHH 0x10c896f0 ?Expand@?$TArray@UStdAudioHierarchy@StdAudio@@@@AAEXH@Z

// FUNCTION: SHH 0x10c89790 ?Erase@?$TArray@PAUStdAudioConfiguration@StdAudio@@@@QAEXPAPAUStdAudioConfiguration@StdAudio@@0@Z
// FUNCTION: SHH 0x10c89870 ?Erase@?$TArray@PAUTResource_Base@@@@QAEXPAPAUTResource_Base@@0@Z
// FUNCTION: SHH 0x10c89950 ??$Serialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyFormatter@@AAEXPBDAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z


// FUNCTION: SHH 0x10c89af0 ??$XML_ElementList@UStdAudioHierarchy@StdAudio@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UStdAudioHierarchy@StdAudio@@@@H@Z

// FUNCTION: SHH 0x10c89cf0 ??$XML_ElementList@UStdAudioHierarchy@StdAudio@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioHierarchy@StdAudio@@@@H@Z

// FUNCTION: SHH 0x10c89ec0 ??$XML_ElementList@UStdAudioHierarchy@StdAudio@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioHierarchy@StdAudio@@@@H@Z

// FUNCTION: SHH 0x10c8a010 ??$XML_ElementList@UStdAudioHierarchy@StdAudio@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UStdAudioHierarchy@StdAudio@@@@H@Z // Text writing of recursive hierarchy children still needs exact list helpers.

// FUNCTION: SHH 0x10c8a1e0 ?SetLength@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXHABUStdAudioHierarchy@StdAudio@@@Z

// FUNCTION: SHH 0x10c8a320 ?At@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEAAUStdAudioHierarchy@StdAudio@@H@Z

// FUNCTION: SHH 0x10c8a410 ??$XML_DeserializeText@UStdAudioHierarchy@StdAudio@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUStdAudioHierarchy@StdAudio@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // The text reader overload needs SAX parser node and archive setup.

// FUNCTION: SHH 0x10c8a500 ?SetAllocLength@?$TArray@UTFileDependency@@@@QAEXH@Z
// FUNCTION: SHH 0x10c8a6e0 ?Allocate@?$TArray@UTFileDependency@@@@CAPAUTFileDependency@@H@Z
// FUNCTION: SHH 0x10c8a730 ?Allocate@?$TArray@UStdAudioHierarchy@StdAudio@@@@CAPAUStdAudioHierarchy@StdAudio@@H@Z

// FUNCTION: SHH 0x10c8a780 ?MoveToNewBuffer@?$TArray@UStdAudioHierarchy@StdAudio@@@@AAEXXZ

// FUNCTION: SHH 0x10c8a800 ??$Add@PBUStdAudioHierarchy@StdAudio@@@?$TArray@UStdAudioHierarchy@StdAudio@@@@QAEXPBUStdAudioHierarchy@StdAudio@@0@Z

// FUNCTION: SHH 0x10c8a840 ??$UninitializedCopy@PAUStdAudioHierarchy@StdAudio@@PAU12@@opt@@YAXPAUStdAudioHierarchy@StdAudio@@00@Z

// FUNCTION: SHH 0x10c8a900 ??$Serialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUStdAudioHierarchy@StdAudio@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10c8aa80 ??$Deserialize@UStdAudioHierarchy@StdAudio@@@TXMLPropertyFormatter@@AAEXPBDAAUStdAudioHierarchy@StdAudio@@PBUTXMLPropNodeLink@@@Z // The formatter still needs hierarchy node-link deserialization.

// FUNCTION: SHH 0x10c8ac60 ?Erase@?$TArray@UTFileDependency@@@@QAEXPAUTFileDependency@@0@Z
// FUNCTION: SHH 0x10c8ad60 ??$Move@PAUTFileDependency@@PAU1@@opt@@YAXPAUTFileDependency@@00@Z
// FUNCTION: SHH 0x10c8ae20 ??$MoveOpt@PAUStdAudioHierarchy@StdAudio@@PAU12@@detail@opt@@YAXPAUStdAudioHierarchy@StdAudio@@00U?$IsPODTag@$0A@@01@@Z
