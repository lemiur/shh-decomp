#include <StdDynArray.hpp>
#include <TXMLPropertyFormatter.hpp>
#include <StdMathVector.h>
#include "../../../StdGlobal/EGInterface.h"
#include "StdAudioConfiguration.h"
#include "StdAudioCoder.h"
#include "StdAudioContext.h"
#include "StdAudioCurve.h"
#include "StdAudioEffect.h"
#include "StdAudioEvent.h"
#include "StdAudioFilter.h"
#include "StdAudioGenerator.h"
#include "StdAudioKnob.h"
#include "StdAudioPatch.h"
#include "StdAudioPlayer.h"
#include "StdAudioPlug.h"
#include "StdAudioPositioner.h"
#include "StdAudioConfigItems.h"
#include "StdAudioReaper.h"
#include "StdAudioSpeaker.h"
#include "StdGlobalResource.h"
#include "../../../Standard/StdSimple.h"
namespace StdAudio { int s_nLowHungerChokePoint = 86; int s_nHighHungerChokePoint = 105; int s_nPriorityRange = -127; // GLOBAL: SHH 0x118f3558
int s_nHungerScaleRange = s_nHighHungerChokePoint - s_nLowHungerChokePoint; // GLOBAL: SHH 0x11b7bf68

float s_fCriticalSlope = static_cast<float>(-s_nPriorityRange) / static_cast<float>(s_nHungerScaleRange); // GLOBAL: SHH 0x11b7bf6c
float s_fYIntercept = 127.0 - s_fCriticalSlope * static_cast<float>(s_nHighHungerChokePoint); } // GLOBAL: SHH 0x11b7bf74
using namespace StdAudio;
// include: c:\slayer\pc\slayer\stdaudio




// Returns the type number that a configuration file uses for an item, or -1 if there is none. The class is
// recognized by its XML name. Classes that share a name, such as "StdAudioProcess", all get the first type with
// that name.
int StdAudioConfiguration::GetConfigItemType(const StdAudioItem* pItem) // FUNCTION: SHH 0x10c20900
{
	if (pItem)
	{
#define STDAUDIO_CONFIG_MATCH(Class, XmlName) if (!StrICmp(#XmlName, pItem->XML_GetInstName())) return CONFIG_##Class;
		STDAUDIO_CONFIG_ITEMS(STDAUDIO_CONFIG_MATCH)
#undef STDAUDIO_CONFIG_MATCH
	}
	return -1;
}



// Creates an audio item from the type number in a configuration file. Returns null for an unknown type.
StdAudioItem* StdAudioConfiguration::InstanceConfigItem(int nType) // FUNCTION: SHH 0x10c21010
{
	switch (nType)
	{
#define STDAUDIO_CONFIG_INSTANCE(Class, XmlName) case CONFIG_##Class: return new Class;
		STDAUDIO_CONFIG_ITEMS(STDAUDIO_CONFIG_INSTANCE)
#undef STDAUDIO_CONFIG_INSTANCE
	}
	return 0;
}

// Starts without any configuration data.
StdAudioConfiguration::StdAudioConfiguration() // FUNCTION: SHH 0x10c221b0
	: m_pConfigFileData(0)
{
}

// Takes over the memory block of a loaded configuration file and makes it ready for use.
StdAudioConfiguration::StdAudioConfiguration(StdAudioConfigFile* pConfigFileData) // FUNCTION: SHH 0x10c221e0
{
	InitializeFileData(pConfigFileData);
}

// Frees the file data. The global items are not deleted here; Shutdown() does that.
StdAudioConfiguration::~StdAudioConfiguration() // FUNCTION: SHH 0x10c22240
{
	if (m_pConfigFileData)
		Mem_Free(m_pConfigFileData);
}

// Turns the offsets in the file data into pointers. Must run only once per file. False if there is no data.
bool StdAudioConfiguration::InitializeFileData(StdAudioConfigFile* pConfigFileData) // FUNCTION: SHH 0x10c222a0
{
	m_pConfigFileData = pConfigFileData;
	if (pConfigFileData)
	{
		char* pFile = reinterpret_cast<char*>(pConfigFileData);
		unsigned long stringBase = reinterpret_cast<unsigned long>(pFile) + pConfigFileData->m_nStringOffset;

		if (pConfigFileData->m_pName)
			pConfigFileData->m_pName = reinterpret_cast<const char*>(reinterpret_cast<unsigned long>(pConfigFileData->m_pName) + stringBase);

		if (pConfigFileData->m_pDataFiles)
		{
			pConfigFileData->m_pDataFiles = reinterpret_cast<StdAudioConfigDataFile*>(
				pFile + reinterpret_cast<unsigned long>(pConfigFileData->m_pDataFiles));
			unsigned long dataFileBase = reinterpret_cast<unsigned long>(pConfigFileData->m_pDataFiles);
			StdAudioConfigDataFile* pDataFiles = pConfigFileData->m_pDataFiles;
			for (int i = 0, nDataFiles = pConfigFileData->m_nNumDataFiles; i < nDataFiles; ++i, ++pDataFiles)
				pDataFiles->m_pFileName = reinterpret_cast<const char*>(reinterpret_cast<unsigned long>(pDataFiles->m_pFileName) + dataFileBase);
		}

		if (pConfigFileData->m_pGlobalItems)
		{
			pConfigFileData->m_pGlobalItems = reinterpret_cast<StdAudioConfigGlobalItem*>(
				pFile + reinterpret_cast<unsigned long>(pConfigFileData->m_pGlobalItems));
			char* pGlobalData = reinterpret_cast<char*>(pConfigFileData->m_pGlobalItems);
			for (int i = 0, nNumGlobalItems = pConfigFileData->m_nNumGlobalItems; i < nNumGlobalItems; ++i)
			{
				StdAudioConfigGlobalItem* pGlobalItem = reinterpret_cast<StdAudioConfigGlobalItem*>(pGlobalData);
				pGlobalItem->m_pName = reinterpret_cast<const char*>(reinterpret_cast<unsigned long>(pGlobalItem->m_pName) + stringBase);
				pGlobalData += pGlobalItem->m_nSize;
			}
		}

		if (pConfigFileData->m_pCues)
		{
			pConfigFileData->m_pCues = reinterpret_cast<StdAudioConfigCue*>(
				pFile + reinterpret_cast<unsigned long>(pConfigFileData->m_pCues));
			StdAudioConfigCue* pCue = pConfigFileData->m_pCues;
			for (int i = 0, nCues = pConfigFileData->m_nNumCues; i < nCues; ++i, ++pCue)
			{
				if (pCue->m_pName)
					pCue->m_pName = reinterpret_cast<const char*>(reinterpret_cast<unsigned long>(pCue->m_pName) + stringBase);
				if (pCue->m_pChildItems)
				{
					pCue->m_pChildItems = reinterpret_cast<StdAudioConfigLocalItem*>(
						pFile + reinterpret_cast<unsigned long>(pCue->m_pChildItems));
					char* pChildData = reinterpret_cast<char*>(pCue->m_pChildItems);
					for (int iChild = 0, nNumChildren = pCue->m_nNumChildren; iChild < nNumChildren; ++iChild)
					{
						StdAudioConfigLocalItem* pChild = reinterpret_cast<StdAudioConfigLocalItem*>(pChildData);
						if (pChild->m_pName)
							pChild->m_pName = reinterpret_cast<const char*>(reinterpret_cast<unsigned long>(pChild->m_pName) + stringBase);
						pChildData += pChild->m_nSize;
					}
				}
			}
		}

		if (pConfigFileData->m_pReverbPresets)
		{
			pConfigFileData->m_pReverbPresets = reinterpret_cast<StdAudioConfigReverbPresets*>(
				pFile + reinterpret_cast<unsigned long>(pConfigFileData->m_pReverbPresets));
			int nPresets = pConfigFileData->m_pReverbPresets->m_nNumPresets;
			if (nPresets > 0)
			{
				pConfigFileData->m_pReverbPresets->m_pParams = reinterpret_cast<StdAudioReverbParams*>(
					reinterpret_cast<char*>(pConfigFileData->m_pReverbPresets)
					+ reinterpret_cast<unsigned long>(pConfigFileData->m_pReverbPresets->m_pParams));
				pConfigFileData->m_pReverbPresets->m_ppszPresetNames = reinterpret_cast<const char**>(
					reinterpret_cast<char*>(pConfigFileData->m_pReverbPresets)
					+ reinterpret_cast<unsigned long>(pConfigFileData->m_pReverbPresets->m_ppszPresetNames));
				const char** ppName = pConfigFileData->m_pReverbPresets->m_ppszPresetNames;
				for (int i = 0; i < nPresets; ++i, ++ppName)
					*ppName = reinterpret_cast<const char*>(reinterpret_cast<unsigned long>(*ppName)
						+ reinterpret_cast<unsigned long>(pConfigFileData->m_pReverbPresets));
			}
		}
		return true;
	}
	return false;
}

// Locks the sound files that are kept in memory and creates the global items. Missing files are skipped.
void StdAudioConfiguration::Init() // FUNCTION: SHH 0x10c22540
{
	if (m_pConfigFileData)
	{
		StdAudioConfigDataFile* pDataFile = m_pConfigFileData->m_pDataFiles;

		for (int i = 0, fileCount = m_pConfigFileData->m_nNumDataFiles; i < fileCount; ++i, ++pDataFile)
		{
			if (!pDataFile->m_IsStreamed)
			{

				if (IStandard->base.pIF->pRes && !IStandard->base.pIF->pRes->QueryResourceExists(pDataFile->m_pFileName, RESOURCETYPE_OGG_VORBIS))
				{
					Warning(WARNING_Audio, TErrorString("MISSING resource %s during pack creation. This will cause a crash when running in FINAL!", pDataFile->m_pFileName));
					continue;
				}


				pDataFile->m_pData = IStandard->base.pIF->pRes->GetResource(TIDString(pDataFile->m_pFileName), RESOURCETYPE_OGG_VORBIS);
				if (pDataFile->m_pData)
					IStandard->base.pIF->pRes->Lock(pDataFile->m_pData, 0);
			}
		}


		CreateGlobalItems();
	}
}



// Deletes the global items and unlocks the sound files that Init() has locked.
void StdAudioConfiguration::Shutdown() // FUNCTION: SHH 0x10c22740
{

	if (m_pConfigFileData)
	{

		for (int i = 0, nItems = m_GlobalItemList.Length(); i < nItems; ++i)
			delete m_GlobalItemList.At(i);
		m_GlobalItemList.Clear();


		StdAudioConfigDataFile* pDataFile = m_pConfigFileData->m_pDataFiles;
		for (int i = 0, fileCount = m_pConfigFileData->m_nNumDataFiles; i < fileCount; ++i, ++pDataFile)
		{
			if (pDataFile->m_pData)
				IStandard->base.pIF->pRes->Unlock(pDataFile->m_pData, false, false);
		}
	}
}


// Returns the number of cues in this configuration, or 0 if there is no data.
unsigned long StdAudioConfiguration::GetNumCues() const // FUNCTION: SHH 0x10c22830
{
	if (m_pConfigFileData)
		return m_pConfigFileData->m_nNumCues;
	return 0;
}


// Returns the name of a cue, or null if the index is out of range or there is no data.
const char* StdAudioConfiguration::GetCueName(unsigned long nIndex) const // FUNCTION: SHH 0x10c22850
{
	if (m_pConfigFileData && nIndex < m_pConfigFileData->m_nNumCues)
		return m_pConfigFileData->m_pCues[nIndex].m_pName;
	return 0;
}


// Appends the names of all cues in this configuration, in the order of their indices.
void StdAudioConfiguration::GetCueNames(StdAudioArray<TString>& nameList) const // FUNCTION: SHH 0x10c22890
{
	if (m_pConfigFileData)
	{
		int nCues = m_pConfigFileData->m_nNumCues;
		nameList.Reserve(nameList.Length() + nCues);
		const StdAudioConfigCue* pCueData = m_pConfigFileData->m_pCues;
		for (int i = 0; i < nCues; ++i, ++pCueData)
			nameList.Add(pCueData->m_pName);
	}
}



// Returns the reverb presets of this configuration, or null if it has none.
StdAudioConfigReverbPresets* StdAudioConfiguration::GetReverbPresets() const // FUNCTION: SHH 0x10c22920
{
	if (m_pConfigFileData)
		return m_pConfigFileData->m_pReverbPresets;
	return 0;
}

// Sets the output buffer level below which every cue with a priority of 32 or higher is dropped. lpvData points
// to an int.
void StdAudioConfiguration::SetLowHungerChoke(void* lpvData) // FUNCTION: SHH 0x10c22940
{
	int nHunger = *static_cast<int*>(lpvData);
	s_nLowHungerChokePoint = nHunger;
}
// Sets the output buffer level above which no cue is dropped. lpvData points to an int.
void StdAudioConfiguration::SetHighHungerChoke(void* lpvData) // FUNCTION: SHH 0x10c22960
{
	int nHunger = *static_cast<int*>(lpvData);
	s_nHighHungerChokePoint = nHunger;
}
// Returns true if a cue must not start while the output is short of data. Priorities below 32 always start.
bool StdAudioConfiguration::ShouldDropCueAtPriority(unsigned int nPriority) const // FUNCTION: SHH 0x10c22980
{
	enum { MIN_CHOKED_PRIORITY = 32 };
	if (nPriority < MIN_CHOKED_PRIORITY)
		return false;
	StdAudioContext* pContext = StdAudioContext::GetDefaultContext();
	unsigned int nHunger = pContext->GetDefaultOutput()->GetHunger();
	if (nHunger < static_cast<unsigned int>(s_nLowHungerChokePoint))
		return true;
	if (nHunger > static_cast<unsigned int>(s_nHighHungerChokePoint))
		return false;
	unsigned int nCriticalPriority = static_cast<int>(nHunger * s_fCriticalSlope + s_fYIntercept);
	if (nPriority < nCriticalPriority)
		return true;
	return false;
}


namespace StdAudio {
struct StdAudioConfigPlayerParams { char nLoopCount; char IsStreaming; unsigned short nFileIndex; };
}





// Builds a playable instance of a cue: creates its items, sets their properties, groups and connects them, and
// links the cue to its output process. Returns null if the index is out of range, there is no default context,
// or the cue is dropped because of its priority.
StdAudioCue* StdAudioConfiguration::CreateCueInstance(unsigned long nIndex) const // FUNCTION: SHH 0x10c22a10
{
	StdAudioCue* pCue = 0;
	if (nIndex < m_pConfigFileData->m_nNumCues)
	{
		StdAudioContext* pContext = StdAudioContext::GetDefaultContext();
		if (pContext)
		{
			StdAudioConfigCue* pConfigCue = &m_pConfigFileData->m_pCues[nIndex];
			if (ShouldDropCueAtPriority(pConfigCue->m_Params.nPriority))
				return 0;
			pCue = new StdAudioCue;
			pCue->CreatePossessions();
			SetCueProperties(pConfigCue, pCue);
			StdAudioProcess* pDownstreamProcess = pContext->LockTurn<StdAudioProcess>(pConfigCue->m_LinkToProcess);
			if (!IsError(pDownstreamProcess))
			{
				pDownstreamProcess->Unlock();
				StdAudioPositioner* pPositioner = pContext->LockTurn<StdAudioPositioner>(pCue->GetPositioner());
				if (!IsError(pPositioner))
				{
					pPositioner->Unlock();
					if (pConfigCue->m_pName)
						pPositioner->SetName(pConfigCue->m_pName);
					if (pDownstreamProcess->m_Type == SA_ITEM_SPEAKER)
						pPositioner->AttachTo(pConfigCue->m_LinkToProcess);
					else
					{
						StdAudioPlug* pOutputPlug = pPositioner->GetOutputPlug();
						if (!IsError(pOutputPlug))
						{
							pOutputPlug->Unlock();
							StdAudioPlug* pInputPlug = pDownstreamProcess->LockPlug(pDownstreamProcess->m_InputPlugs, pConfigCue->m_nLinkToPlug);
							if (!IsError(pInputPlug))
							{
								pInputPlug->Unlock();
								pOutputPlug->ConnectTo(pInputPlug);
							}
						}
					}
				}
			}
			StdAudioItem* childItems[256];
			memset(childItems, 0, sizeof(childItems));
			StdAudioTimeline* pTimeline = pContext->LockTurn<StdAudioTimeline>(pCue->GetInternalTimeline());
			if (!IsError(pTimeline))
			{
				childItems[255] = pTimeline;
				pTimeline->Unlock();
			}
			char* pItemData = reinterpret_cast<char*>(pConfigCue->m_pChildItems);
			for (int nItem = 0, nNumItems = pConfigCue->m_nNumChildren; nItem < nNumItems && nItem < 255; ++nItem)
			{
				StdAudioConfigLocalItem* pConfigItem = reinterpret_cast<StdAudioConfigLocalItem*>(pItemData);
				StdAudioItem* pItem = InstanceConfigItem(pConfigItem->m_nType);
				if (pItem)
				{
					const char* pProperties = reinterpret_cast<const char*>(pConfigItem + 1);
					int nPropertySize = pItem->SetProperties(pProperties);
					childItems[nItem] = pItem;
					if (pConfigItem->m_pName)
						pItem->SetName(pConfigItem->m_pName);
					if (pItem->m_Type == SA_ITEM_PLAYER)
					{
						const StdAudioConfigPlayerParams* pPlayerParams = reinterpret_cast<const StdAudioConfigPlayerParams*>(pProperties);
						if (pPlayerParams->nFileIndex != 0xFFFF)
						{
							const char* pszFilename = m_pConfigFileData->m_pDataFiles[pPlayerParams->nFileIndex].m_pFileName;
							if (pszFilename)
							{
								static_cast<StdAudioPlayer*>(pItem)->SetFileName(pszFilename);
								static_cast<StdAudioPlayer*>(pItem)->SetFormatType(static_cast<SA_PATCH_FORMAT_TYPE>(3));
							}
						}
					}
					StdAudioGroup* pGroup = static_cast<StdAudioGroup*>(childItems[pConfigItem->m_nParent]);
					if (pGroup)
						pGroup->Insert(pItem);
					if (pItem->m_bIsProcess)
						pItem->CreatePossessions();
				}
				pItemData += pConfigItem->m_nSize;
			}
			int nNumLinks = pConfigCue->m_nNumLinks;
			if (nNumLinks > 0)
			{
				StdAudioPitchGainStripped* pPitchGain = pContext->LockTurn<StdAudioPitchGainStripped>(pCue->GetPitchGain());
				if (!IsError(pPitchGain))
				{
					pPitchGain->Unlock();
					if (pConfigCue->m_pName)
						pPitchGain->SetName(pConfigCue->m_pName);
				}
				StdAudioConfigLocalLink* pLink = reinterpret_cast<StdAudioConfigLocalLink*>(pItemData);
				for (int nLink = 0; nLink < nNumLinks; ++nLink, ++pLink)
				{
					StdAudioProcess* pOutputProcess = static_cast<StdAudioProcess*>(childItems[pLink->m_nOutputProcess]);
					StdAudioProcess* pInputProcess = pPitchGain;
					if (pLink->m_nInputProcess < 255)
						pInputProcess = static_cast<StdAudioProcess*>(childItems[pLink->m_nInputProcess]);
					StdAudioPlug* pOutputPlug = pOutputProcess->LockPlug(pOutputProcess->m_OutputPlugs, pLink->m_nOutputPlug);
					if (!IsError(pOutputPlug))
					{
						pOutputPlug->Unlock();
						StdAudioPlug* pInputPlug = pInputProcess->LockPlug(pInputProcess->m_InputPlugs, pLink->m_nInputPlug);
						if (!IsError(pInputPlug))
						{
							pInputPlug->Unlock();
							pOutputPlug->ConnectTo(pInputPlug);
						}
					}
				}
			}
		}
	}
	return pCue;
}








































// Copies the priority, pitch, volume and other parameters of a cue. Leaves params unchanged if the index is out
// of range.
void StdAudioConfiguration::GetCueParams(unsigned long nIndex, StdAudioConfigCueParams& params) const // FUNCTION: SHH 0x10c23140
{
	if (nIndex < m_pConfigFileData->m_nNumCues)
		params = m_pConfigFileData->m_pCues[nIndex].m_Params;
}

// Replaces the parameters that new instances of a cue start with. Existing instances don't change.
void StdAudioConfiguration::SetCueParams(unsigned long nIndex, StdAudioConfigCueParams& params) // FUNCTION: SHH 0x10c23180
{
	if (nIndex < m_pConfigFileData->m_nNumCues)
		m_pConfigFileData->m_pCues[nIndex].m_Params = params;
}


// Gives a new cue instance the name and the parameters of its configuration entry.
void StdAudioConfiguration::SetCueProperties(const StdAudioConfigCue* pConfigCue, StdAudioCue* pCue) const // FUNCTION: SHH 0x10c231c0
{
	if (pConfigCue->m_pName)
		pCue->SetName(pConfigCue->m_pName);
	pCue->SetProperties(reinterpret_cast<const char*>(&pConfigCue->m_Params));
}



// Creates the items that all cues share, such as "Dialog Gain" and "Global Reverb", gives them their fixed IDs,
// connects them and starts the processes among them. Does nothing without a default context.
void StdAudioConfiguration::CreateGlobalItems() // FUNCTION: SHH 0x10c23210
{
	StdAudioContext* pContext = StdAudioContext::GetDefaultContext();
	if (pContext)
	{
		if (m_pConfigFileData->m_pGlobalItems)
		{
			m_GlobalItemList.Clear();
			m_GlobalItemList.Reserve(m_pConfigFileData->m_nNumGlobalItems);
			const char* pGlobalData = reinterpret_cast<const char*>(m_pConfigFileData->m_pGlobalItems);

			for (int i = 0, nItems = m_pConfigFileData->m_nNumGlobalItems; i < nItems; ++i)
			{
				const StdAudioConfigGlobalItem* pConfigItem = reinterpret_cast<const StdAudioConfigGlobalItem*>(pGlobalData);
				StdAudioItem* pItem = InstanceConfigItem(pConfigItem->m_nType);
				if (pItem)
				{
					long nPropertySize = pItem->SetProperties(reinterpret_cast<const char*>(pConfigItem + 1));
					pItem->SetID(pConfigItem->m_Id);
					if (pConfigItem->m_pName)
						pItem->SetName(pConfigItem->m_pName);

					if (pItem->m_bIsProcess)
					{
						StdAudioProcess* pProcess = static_cast<StdAudioProcess*>(pItem);
						pProcess->CreatePossessions();
						pProcess->BecomeBusProcess();
					}
					m_GlobalItemList.Add(pItem);
				}
				pGlobalData += pConfigItem->m_nSize;
			}

			int nNumLinks = m_pConfigFileData->m_nNumGlobalLinks;
			if (nNumLinks > 0)
			{
				const StdAudioConfigGlobalLink* pLink = reinterpret_cast<const StdAudioConfigGlobalLink*>(pGlobalData);
				for (int i = 0; i < nNumLinks; ++i, ++pLink)
					CreateGlobalLink(pLink, pContext);
			}
		}

		for (int i = 0, nItems = m_GlobalItemList.Length(); i < nItems; ++i)
		{
			StdAudioItem* pItem = m_GlobalItemList.At(i);
			if (pItem->m_bIsProcess)
				pContext->Play(pItem->m_Id);
		}
	}
}






// Sends the output of "Dialog Gain" into "Global Reverb", if the default context has both.
void StdAudioConfiguration::ConnectDialogToReverb() // FUNCTION: SHH 0x10c23420
{
	StdAudioContext* pContext = StdAudioContext::GetDefaultContext();

	if (!pContext || IsError(pContext))
		return;

	int idDialogGain = 0;
	int idGlobalReverb = 0;
	StdAudioGain* pDialogGain = 0;
	StdAudioReverbFree* pGlobalReverb = 0;




	idDialogGain = pContext->Find("Dialog Gain");

	pDialogGain = pContext->LockTurn<StdAudioGain>(idDialogGain);

	if (!IsError(pDialogGain))
		pDialogGain->Unlock();

	idGlobalReverb = pContext->Find("Global Reverb");

	pGlobalReverb = pContext->LockTurn<StdAudioReverbFree>(idGlobalReverb);

	if (!IsError(pGlobalReverb))
		pGlobalReverb->Unlock();

	if (!IsError(pGlobalReverb) && !IsError(pDialogGain))
		if (IsError(pDialogGain->AttachTo(pGlobalReverb->m_Id)))
			STDAUDIO_DEBUG("Cannot attach dialog gain to global reverb");

}

// Connects an output of one global process to an input of another, or attaches it to a speaker.
void StdAudioConfiguration::CreateGlobalLink(const StdAudioConfigGlobalLink* pLink, StdAudioContext* pContext) const // FUNCTION: SHH 0x10c23610
{
	StdAudioProcess* pOutputProcess = pContext->LockTurn<StdAudioProcess>(pLink->m_OutputProcessId);
	if (!IsError(pOutputProcess))
	{
		pOutputProcess->Unlock();

		StdAudioProcess* pInputProcess = pContext->LockTurn<StdAudioProcess>(pLink->m_InputProcessId);
		if (!IsError(pInputProcess))
		{
			pInputProcess->Unlock();



			if (pInputProcess->m_Type == SA_ITEM_SPEAKER)
				pOutputProcess->AttachTo(pInputProcess->m_Id);
			else
			{
				StdAudioPlug* pOutputPlug = pOutputProcess->LockPlug(pOutputProcess->m_OutputPlugs, pLink->m_nOutputPlug);
				if (!IsError(pOutputPlug))
				{
					pOutputPlug->Unlock();

					StdAudioPlug* pInputPlug = pInputProcess->LockPlug(pInputProcess->m_InputPlugs, pLink->m_nInputPlug);
					if (!IsError(pInputPlug))
					{
						pInputPlug->Unlock();
						pOutputPlug->ConnectTo(pInputPlug);
					}
				}
			}
		}
	}
}


// Does nothing; item types that own other items override it.
inline SA_ERROR StdAudioItem::DeleteDependents() { return SA_ERROR_OK; }
inline void StdAudioItem::SerializeProperties(TXMLPropertyFormatter&) {}
inline long StdAudioItem::SetProperties(const char*) { return 0; }
inline long StdAudioItem::GetProperties(char*, bool) const { return 0; }
// Gives plain processes the XML name "StdAudioProcess"; subclasses without a name of their own share it.
inline const char* StdAudioProcess::XML_GetInstName() const { return "StdAudioProcess"; }
















// Gives plugs their own XML name.
inline const char* StdAudioPlug::XML_GetInstName() const { return "StdAudioPlug"; }
inline void StdAudioPlug::XML_Serialize(TXMLPropertyFormatter& f)
{
	StdAudioItem::XML_Serialize(f);
	f.XML_Attr("Process", reinterpret_cast<unsigned int&>(m_Process));
	f.XML_Attr("Patch", reinterpret_cast<unsigned int&>(m_Patch));
	f.XML_Attr("IsInput", m_bIsInput);
	f.XML_Attr("ControlDataRate", m_bControlDataRate);
	f.XML_EnumAttr("MajorType", reinterpret_cast<unsigned int&>(m_MajorType), g_MajorPatchTypeMap);
	f.XML_EnumAttr("MinorFormatType", reinterpret_cast<unsigned int&>(m_MinorType.m_Format), g_MinorPatchFormatTypeMap);
	f.XML_EnumAttr("IntrinsicType", reinterpret_cast<unsigned int&>(m_MinorType.m_Intrinsic), g_IntrinsicTypeMap);
	f.XML_Attr("BitsPerSample", m_MinorType.m_BitsPerSample);
	f.XML_Attr("NumChannels", m_MinorType.m_NumChannels);
	f.XML_Attr("SampleRate", m_MinorType.m_SampleRate);
}
// Gives integer knobs their own XML name.
inline const char* StdAudioKnobInt::XML_GetInstName() const { return "StdAudioKnobInt"; }
inline void StdAudioKnobInt::XML_Serialize(TXMLPropertyFormatter& f)
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Minimum", m_Min);
	f.XML_Attr("Maximum", m_Max);
	f.XML_Attr("Current", m_Current);
	f.XML_Attr("Step", m_Step);
}
// Gives float patches their own XML name.
inline const char* StdAudioPatchFloat::XML_GetInstName() const { return "StdAudioPatchFloat"; }
inline const char* StdAudioPatchInt16::XML_GetInstName() const { return "StdAudioPatchInt16"; }
inline const char* StdAudioPatchByte::XML_GetInstName() const { return "StdAudioPatchByte"; }
// Starts without a frequency knob; a triangle wave then plays at 440 Hz. The maximum of 0.9 is never used.
inline StdAudioOscillator::StdAudioOscillator()
{
	m_kFrequency = 0;
	m_fCurrent = 0;
	m_fStep = 0.03f;
	m_fMax = 0.9f;
}
inline const char* StdAudioOscillator::XML_GetInstName() const { return "StdAudioOscillator"; }
inline const char* StdAudioNoise::XML_GetInstName() const { return "StdAudioNoise"; }
inline void StdAudioNoise::XML_Serialize(TXMLPropertyFormatter& f) { StdAudioEmitter::XML_Serialize(f); }
inline const char* StdAudioTriangle::XML_GetInstName() const { return "StdAudioTriangle"; }
inline void StdAudioTriangle::XML_Serialize(TXMLPropertyFormatter& f) { StdAudioOscillator::XML_Serialize(f); }
inline const char* StdAudioDecoderXMA::XML_GetInstName() const { return "StdAudioDecoderXMA"; }
inline const char* StdAudioListener::XML_GetInstName() const { return "StdAudioListener"; }
inline SA_ERROR StdAudioListener::Set(TMatrix4*) { return SA_ERROR_OK; }
inline const char* StdAudioPositionerStripped::XML_GetInstName() const { return "StdAudioPositionerStripped"; }
// Returns the position of the sound in the world.
inline TVector StdAudioPositioner::GetPosition() const
{
	return *m_pPosition;
}

// FUNCTION: SHH 0x10c24450 ?DeleteDependents@StdAudioItem@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c24460 ?SerializeProperties@StdAudioItem@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10c24470 ?SetProperties@StdAudioItem@StdAudio@@UAEJPBD@Z
// FUNCTION: SHH 0x10c24490 ?GetProperties@StdAudioItem@StdAudio@@UBEJPAD_N@Z
// FUNCTION: SHH 0x10c244b0 ?XML_GetInstName@StdAudioProcess@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c244d0 ??0StdAudioPlug@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c245e0 ?XML_GetInstName@StdAudioPlug@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c24600 ?XML_Serialize@StdAudioPlug@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z // The existing XML_Attr dispatch expands differently from the retail stream helpers.
// FUNCTION: SHH 0x10c24730 ??_GStdAudioPlug@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c247d0 ?XML_GetInstName@StdAudioKnobInt@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c247f0 ?XML_Serialize@StdAudioKnobInt@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z // The existing XML_Attr dispatch expands differently from the retail stream helpers.
// FUNCTION: SHH 0x10c24880 ??_EStdAudioKnobInt@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c248d0 ??_G?$StdAudioKnobBase@H@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24910 ??0StdAudioPatchFloat@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c249a0 ?XML_GetInstName@StdAudioPatchFloat@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c249c0 ??_EStdAudioPatchFloat@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24a10 ?XML_GetInstName@StdAudioPatchInt16@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c24a30 ??_GStdAudioPatchInt16@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24a80 ?XML_GetInstName@StdAudioPatchByte@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c24aa0 ??_GStdAudioPatchByte@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24af0 ??0StdAudioOscillator@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c24b70 ?XML_GetInstName@StdAudioOscillator@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c24b90 ??_GStdAudioOscillator@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24c30 ??_EStdAudioEmitter@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24cc0 ?XML_GetInstName@StdAudioNoise@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c24ce0 ?XML_Serialize@StdAudioNoise@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10c24d00 ??_GStdAudioNoise@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24da0 ?XML_GetInstName@StdAudioTriangle@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c24dc0 ?XML_Serialize@StdAudioTriangle@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10c24de0 ??_EStdAudioTriangle@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24e80 ?XML_GetInstName@StdAudioDecoderXMA@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c24ea0 ??_EStdAudioDecoderXMA@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24ef0 ?XML_GetInstName@StdAudioListener@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c24f10 ?Set@StdAudioListener@StdAudio@@UAE?AW4SA_ERROR@2@PAUTMatrix4@@@Z
// FUNCTION: SHH 0x10c24f30 ??_GStdAudioListener@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c24f80 ?GetPosition@StdAudioPositioner@StdAudio@@UBE?AUTVector@@XZ
// FUNCTION: SHH 0x10c24fd0 ?XML_GetInstName@StdAudioPositionerStripped@StdAudio@@UBEPBDXZ
// FUNCTION: SHH 0x10c24ff0 ??_GStdAudioCollector@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c25080 ??_EStdAudioPositionerStripped@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c250c0 ??_EStdAudioRateConverter@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c25150 ?Set@?$StdAudioKnobBase@H@StdAudio@@UAE?AW4SA_ERROR@2@ABH@Z
// FUNCTION: SHH 0x10c25240 ?Heartbeat@?$StdAudioKnobBase@H@StdAudio@@UAE?AW4SA_ERROR@2@ABN@Z
// FUNCTION: SHH 0x10c253b0 ??0?$StdAudioPatchBase@M@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c25570 ??1StdAudioPatchMinorType@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c25590 ??1StdAudioSafeBool@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c255b0 ?Set@?$StdAudioSafeBase@_N@StdAudio@@QAEAB_NAB_N@Z
// FUNCTION: SHH 0x10c25610 ??1?$StdAudioPatchBase@M@StdAudio@@UAE@XZ
// FUNCTION: SHH 0x10c25780 ?Get@?$StdAudioSafeBase@_N@StdAudio@@QAE_NXZ
// FUNCTION: SHH 0x10c257e0 ?Reset@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c25980 ?AddReader@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// FUNCTION: SHH 0x10c259c0 ?ChangeImpedance@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@PAW4SA_PATCH_MAJOR_TYPE@2@PAUStdAudioPatchMinorType@2@@Z
// FUNCTION: SHH 0x10c25ca0 ?RemoveReader@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// FUNCTION: SHH 0x10c25cc0 ?GetSize@?$StdAudioPatchBase@M@StdAudio@@UAEIXZ
// FUNCTION: SHH 0x10c25ce0 ?Resize@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@I@Z
// FUNCTION: SHH 0x10c25d90 ?EnableBuffer@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c25ed0 ?DisableBuffer@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c25f70 ?IsBufferEnabled@?$StdAudioPatchBase@M@StdAudio@@UAE_NXZ
// FUNCTION: SHH 0x10c25f90 ?Length@?$StdAudioPatchBase@M@StdAudio@@UAEIXZ
// FUNCTION: SHH 0x10c25fb0 ?Heartbeat@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@ABN@Z
// FUNCTION: SHH 0x10c262d0 ?Purge@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c26300 ?ProcessEvent@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@PAUStdAudioEvent@2@@Z
// FUNCTION: SHH 0x10c263e0 ?Detach@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c26430 ?XML_Serialize@?$StdAudioPatchBase@M@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z // The existing XML_Attr dispatch expands differently from the retail stream helpers.
// FUNCTION: SHH 0x10c26540 ??0?$StdAudioPatchBase@F@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c26700 ??1?$StdAudioPatchBase@F@StdAudio@@UAE@XZ
// FUNCTION: SHH 0x10c26870 ?Reset@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c26a00 ?AddReader@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// FUNCTION: SHH 0x10c26a40 ?ChangeImpedance@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@PAW4SA_PATCH_MAJOR_TYPE@2@PAUStdAudioPatchMinorType@2@@Z
// FUNCTION: SHH 0x10c26d20 ?RemoveReader@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// FUNCTION: SHH 0x10c26d40 ?GetSize@?$StdAudioPatchBase@F@StdAudio@@UAEIXZ
// FUNCTION: SHH 0x10c26d60 ?Resize@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@I@Z
// FUNCTION: SHH 0x10c26e10 ?EnableBuffer@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c26f50 ?DisableBuffer@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c26ff0 ?IsBufferEnabled@?$StdAudioPatchBase@F@StdAudio@@UAE_NXZ
// FUNCTION: SHH 0x10c27010 ?Length@?$StdAudioPatchBase@F@StdAudio@@UAEIXZ
// FUNCTION: SHH 0x10c27030 ?Heartbeat@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@ABN@Z
// FUNCTION: SHH 0x10c27350 ?Purge@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c27380 ?ProcessEvent@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@PAUStdAudioEvent@2@@Z
// FUNCTION: SHH 0x10c27460 ?Detach@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c274b0 ?XML_Serialize@?$StdAudioPatchBase@F@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z // The existing XML_Attr dispatch expands differently from the retail stream helpers.
// FUNCTION: SHH 0x10c275c0 ??0?$StdAudioPatchBase@D@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c27780 ??1?$StdAudioPatchBase@D@StdAudio@@UAE@XZ
// FUNCTION: SHH 0x10c278f0 ?Reset@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c27a80 ?AddReader@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// FUNCTION: SHH 0x10c27ac0 ?ChangeImpedance@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@PAW4SA_PATCH_MAJOR_TYPE@2@PAUStdAudioPatchMinorType@2@@Z
// FUNCTION: SHH 0x10c27da0 ?RemoveReader@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// FUNCTION: SHH 0x10c27dc0 ?GetSize@?$StdAudioPatchBase@D@StdAudio@@UAEIXZ
// FUNCTION: SHH 0x10c27de0 ?Resize@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@I@Z
// FUNCTION: SHH 0x10c27e90 ?EnableBuffer@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c27fd0 ?DisableBuffer@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c28070 ?IsBufferEnabled@?$StdAudioPatchBase@D@StdAudio@@UAE_NXZ
// FUNCTION: SHH 0x10c28090 ?Length@?$StdAudioPatchBase@D@StdAudio@@UAEIXZ
// FUNCTION: SHH 0x10c280b0 ?Heartbeat@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@ABN@Z
// FUNCTION: SHH 0x10c283c0 ?Purge@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c283f0 ?ProcessEvent@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@PAUStdAudioEvent@2@@Z
// FUNCTION: SHH 0x10c284d0 ?Detach@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c28520 ?XML_Serialize@?$StdAudioPatchBase@D@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z // The existing XML_Attr dispatch expands differently from the retail stream helpers.
// FUNCTION: SHH 0x10c28630 ??_E?$StdAudioPatchBase@M@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c28670 ??_E?$StdAudioPatchBase@F@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c286b0 ??_G?$StdAudioPatchBase@D@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c286f0 ??0?$StdAudioBuffer@M@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c287e0 ??1?$StdAudioBuffer@M@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c28850 ?Resize@?$StdAudioBuffer@M@StdAudio@@QAEXI@Z
// FUNCTION: SHH 0x10c28950 ??0?$StdAudioBuffer@F@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c28a40 ??1?$StdAudioBuffer@F@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c28ab0 ?Resize@?$StdAudioBuffer@F@StdAudio@@QAEXI@Z
// FUNCTION: SHH 0x10c28ba0 ??0?$StdAudioBuffer@D@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c28c80 ??1?$StdAudioBuffer@D@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c28cf0 ?Resize@?$StdAudioBuffer@D@StdAudio@@QAEXI@Z
// FUNCTION: SHH 0x10c28de0 ??0?$TArray@PAUStdAudioItem@StdAudio@@@@QAE@XZ
// FUNCTION: SHH 0x10c28e60 ??1?$TArray@PAUStdAudioItem@StdAudio@@@@UAE@XZ
// FUNCTION: SHH 0x10c28f50 ?OnHeapSwitch@?$TArray@PAUStdAudioItem@StdAudio@@@@UAEXXZ
// FUNCTION: SHH 0x10c28f90 ?OnHeapReset@?$TArray@PAUStdAudioItem@StdAudio@@@@UAEXXZ
// FUNCTION: SHH 0x10c29050 ??_G?$TArray@PAUStdAudioItem@StdAudio@@@@UAEPAXI@Z
