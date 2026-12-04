#include <StdDynArray.hpp>
#include <TXMLPropertyFormatter.hpp>
#include <StdMathVector.h>
#include "../../../StdGlobal/EGInterface.h"
#include "../../StdAudioConfiguration.h"
#include "../../StdAudioCoder.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioCurve.h"
#include "../../StdAudioEffect.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioFilter.h"
#include "../../StdAudioGenerator.h"
#include "../../StdAudioKnob.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioPlayer.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioPositioner.h"

#include "StdAudioReaper.h"
#include "StdAudioSpeaker.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "../../../Standard/StdSimple.h"

using namespace StdAudio;

int StdAudio::s_nLowHungerChokePoint = 86; // GLOBAL: SHH 0x118f3558
int StdAudio::s_nHighHungerChokePoint = 105; // GLOBAL: SHH 0x118f355c
float StdAudio::s_fCriticalSlope = (127.0f - 32.0f) / (s_nHighHungerChokePoint - s_nLowHungerChokePoint); // GLOBAL: SHH 0x11b7bf6c
float StdAudio::s_fYIntercept = 32.0f - s_fCriticalSlope * s_nLowHungerChokePoint; // GLOBAL: SHH 0x11b7bf74

namespace
{
// The file format stores the position in this list as the item type.
#define STDAUDIO_CONFIG_ITEMS(item) \
	item(StdAudioCollector, StdAudioProcess) \
	item(StdAudioContext, StdAudioContext) \
	item(StdAudioCue, StdAudioCue) \
	item(StdAudioCurve, StdAudioItem) \
	item(StdAudioDecoderOGG, StdAudioDecoderOGG) \
	item(StdAudioDecoderWAV, StdAudioDecoderWAV) \
	item(StdAudioDecoderXMA, StdAudioDecoderXMA) \
	item(StdAudioEmitter, StdAudioProcess) \
	item(StdAudioEvent, StdAudioEvent) \
	item(StdAudioFunction, StdAudioFunction) \
	item(StdAudioGain, StdAudioGain) \
	item(StdAudioGroup, StdAudioGroup) \
	item(StdAudioItem, StdAudioItem) \
	item(StdAudioKnob, StdAudioKnob) \
	item(StdAudioKnobInt, StdAudioKnobInt) \
	item(StdAudioListener, StdAudioListener) \
	item(StdAudioNoise, StdAudioNoise) \
	item(StdAudioOscillator, StdAudioOscillator) \
	item(StdAudioPatchByte, StdAudioPatchByte) \
	item(StdAudioPatchFloat, StdAudioPatchFloat) \
	item(StdAudioPatchInt16, StdAudioPatchInt16) \
	item(StdAudioPipe, StdAudioProcess) \
	item(StdAudioPitchGain, StdAudioPitchGain) \
	item(StdAudioPitchGainStripped, StdAudioPitchGainStripped) \
	item(StdAudioPitchShifter, StdAudioPitchShifter) \
	item(StdAudioPlayer, StdAudioPlayer) \
	item(StdAudioPlug, StdAudioPlug) \
	item(StdAudioPositioner, StdAudioPositioner) \
	item(StdAudioPositionerManual, StdAudioPositionerManual) \
	item(StdAudioPositionerStripped, StdAudioPositionerStripped) \
	item(StdAudioPossessions, StdAudioPossessions) \
	item(StdAudioProcess, StdAudioProcess) \
	item(StdAudioRateConverter, StdAudioProcess) \
	item(StdAudioReaper, StdAudioProcess) \
	item(StdAudioReverbFree, StdAudioReverbFree) \
	item(StdAudioReverbSimple, StdAudioReverb) \
	item(StdAudioSample, StdAudioSample) \
	item(StdAudioSamplePlayer, StdAudioSamplePlayer) \
	item(StdAudioSelector, StdAudioSelector) \
	item(StdAudioStateVariableFilter, StdAudioStateVariableFilter) \
	item(StdAudioStream, StdAudioStream) \
	item(StdAudioStreamPlayer, StdAudioStreamPlayer) \
	item(StdAudioTimeline, StdAudioTimeline) \
	item(StdAudioTriangle, StdAudioTriangle) \
	item(StdAudioTrimmer, StdAudioTrimmer)

enum SA_CONFIG_ITEM_TYPE
{
#define STDAUDIO_CONFIG_ENUM(Class, XmlName) CONFIG_##Class,
	STDAUDIO_CONFIG_ITEMS(STDAUDIO_CONFIG_ENUM)
#undef STDAUDIO_CONFIG_ENUM
};
}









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




StdAudioItem* StdAudioConfiguration::InstanceConfigItem(int nType) // STUB: SHH 0x10c21010 // Resolve the constructor and allocation path frame in the factory switch.
{
	switch (nType)
	{
#define STDAUDIO_CONFIG_INSTANCE(Class, XmlName) case CONFIG_##Class: return new Class;
		STDAUDIO_CONFIG_ITEMS(STDAUDIO_CONFIG_INSTANCE)
#undef STDAUDIO_CONFIG_INSTANCE
	}
	return 0;
}


StdAudioConfiguration::StdAudioConfiguration() // FUNCTION: SHH 0x10c221b0
	: m_pConfigFileData(0)
{
}

StdAudioConfiguration::StdAudioConfiguration(StdAudioConfigFile* pConfigFileData) // FUNCTION: SHH 0x10c221e0
{
	InitializeFileData(pConfigFileData);
}

StdAudioConfiguration::~StdAudioConfiguration() // FUNCTION: SHH 0x10c22240
{
	if (m_pConfigFileData)
		Mem_Free(m_pConfigFileData);
}




bool StdAudioConfiguration::InitializeFileData(StdAudioConfigFile* pConfigFileData) // STUB: SHH 0x10c222a0 // Resolve relative-pointer fixup operand order and loop local placement.
{
	m_pConfigFileData = pConfigFileData;
	if (pConfigFileData)
	{
		char* pFile = reinterpret_cast<char*>(pConfigFileData);
		const char* pStrings = pFile + pConfigFileData->m_nStringOffset;

		if (pConfigFileData->m_pName)
			pConfigFileData->m_pName = pStrings + reinterpret_cast<unsigned long>(pConfigFileData->m_pName);

		if (pConfigFileData->m_pDataFiles)
		{
			pConfigFileData->m_pDataFiles = reinterpret_cast<StdAudioConfigDataFile*>(
				pFile + reinterpret_cast<unsigned long>(pConfigFileData->m_pDataFiles));
			const char* pDataFileBase = reinterpret_cast<const char*>(pConfigFileData->m_pDataFiles);
			StdAudioConfigDataFile* pDataFiles = pConfigFileData->m_pDataFiles;
			for (int i = 0, nDataFiles = pConfigFileData->m_nNumDataFiles; i < nDataFiles; ++i, ++pDataFiles)
				pDataFiles->m_pFileName = pDataFileBase + reinterpret_cast<unsigned long>(pDataFiles->m_pFileName);
		}

		if (pConfigFileData->m_pGlobalItems)
		{
			pConfigFileData->m_pGlobalItems = reinterpret_cast<StdAudioConfigGlobalItem*>(
				pFile + reinterpret_cast<unsigned long>(pConfigFileData->m_pGlobalItems));
			char* pGlobalData = reinterpret_cast<char*>(pConfigFileData->m_pGlobalItems);
			for (int i = 0, nGlobalItems = pConfigFileData->m_nNumGlobalItems; i < nGlobalItems; ++i)
			{
				StdAudioConfigGlobalItem* pGlobalItem = reinterpret_cast<StdAudioConfigGlobalItem*>(pGlobalData);
				pGlobalItem->m_pName = pStrings + reinterpret_cast<unsigned long>(pGlobalItem->m_pName);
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
					pCue->m_pName = pStrings + reinterpret_cast<unsigned long>(pCue->m_pName);
				if (pCue->m_pChildItems)
				{
					pCue->m_pChildItems = reinterpret_cast<StdAudioConfigLocalItem*>(
						pFile + reinterpret_cast<unsigned long>(pCue->m_pChildItems));
					char* pChildData = reinterpret_cast<char*>(pCue->m_pChildItems);
					for (int j = 0, nChildren = pCue->m_nNumChildren; j < nChildren; ++j)
					{
						StdAudioConfigLocalItem* pChild = reinterpret_cast<StdAudioConfigLocalItem*>(pChildData);
						if (pChild->m_pName)
							pChild->m_pName = pStrings + reinterpret_cast<unsigned long>(pChild->m_pName);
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
					*ppName = reinterpret_cast<const char*>(pConfigFileData->m_pReverbPresets)
						+ reinterpret_cast<unsigned long>(*ppName);
			}
		}
		return true;
	}
	return false;
}














































































void StdAudioConfiguration::Init() // STUB: SHH 0x10c22540 // Resolve the resource query's TFileName temporary and warning scope.
{
	if (m_pConfigFileData)
	{
		StdAudioConfigDataFile* pDataFile = m_pConfigFileData->m_pDataFiles;

		for (int i = 0, fileCount = m_pConfigFileData->m_nNumDataFiles; i < fileCount; ++i, ++pDataFile)
		{
			if (!pDataFile->m_IsStreamed)
			{

				if (IStandard->base.pIF->pRes && !IStandard->base.pIF->pRes->QueryResourceExists(TFileName(pDataFile->m_pFileName, LOWERCASE), RESOURCETYPE_OGG_VORBIS))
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



unsigned long StdAudioConfiguration::GetNumCues() const // FUNCTION: SHH 0x10c22830
{
	if (m_pConfigFileData)
		return m_pConfigFileData->m_nNumCues;
	return 0;
}

const char* StdAudioConfiguration::GetCueName(unsigned long nIndex) const // FUNCTION: SHH 0x10c22850
{
	if (m_pConfigFileData && nIndex < m_pConfigFileData->m_nNumCues)
		return m_pConfigFileData->m_pCues[nIndex].m_pName;
	return 0;
}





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




StdAudioConfigReverbPresets* StdAudioConfiguration::GetReverbPresets() const // FUNCTION: SHH 0x10c22920
{
	if (m_pConfigFileData)
		return m_pConfigFileData->m_pReverbPresets;
	return 0;
}

void StdAudioConfiguration::SetLowHungerChoke(void* lpvData) // FUNCTION: SHH 0x10c22940
{
	int nHunger = *static_cast<int*>(lpvData);
	s_nLowHungerChokePoint = nHunger;
}

void StdAudioConfiguration::SetHighHungerChoke(void* lpvData) // FUNCTION: SHH 0x10c22960
{
	int nHunger = *static_cast<int*>(lpvData);
	s_nHighHungerChokePoint = nHunger;
}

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














StdAudioCue* StdAudioConfiguration::CreateCueInstance(unsigned long nIndex) const // STUB: SHH 0x10c22a10 // Recover cue creation, child item setup and link binding.
{
	// Needs cue-child and plug-link reconstruction.
	return 0;
}


























































































































































void StdAudioConfiguration::GetCueParams(unsigned long nIndex, StdAudioConfigCueParams& params) const // FUNCTION: SHH 0x10c23140
{
	if (nIndex < m_pConfigFileData->m_nNumCues)
		params = m_pConfigFileData->m_pCues[nIndex].m_Params;
}

void StdAudioConfiguration::SetCueParams(unsigned long nIndex, StdAudioConfigCueParams& params) // FUNCTION: SHH 0x10c23180
{
	if (nIndex < m_pConfigFileData->m_nNumCues)
		m_pConfigFileData->m_pCues[nIndex].m_Params = params;
}

void StdAudioConfiguration::SetCueProperties(const StdAudioConfigCue* pConfigCue, StdAudioCue* pCue) const // FUNCTION: SHH 0x10c231c0
{
	if (pConfigCue->m_pName)
		pCue->SetName(pConfigCue->m_pName);
	pCue->SetProperties(reinterpret_cast<const char*>(&pConfigCue->m_Params));
}








void StdAudioConfiguration::CreateGlobalItems() // STUB: SHH 0x10c23210 // Recover global factory construction, insertion and link passes.
{
	// Needs global item initialization and attachment order.
}





















































void StdAudioConfiguration::ConnectDialogToReverb() // STUB: SHH 0x10c23420 // Verify the two inline LockTurn expansions and recover the diagnostic source line.
{
	StdAudioContext* pContext = StdAudioContext::GetDefaultContext();

	if (!pContext || IsError(pContext))
		return;

	int dialogGainId = 0;
	int reverbId = 0;
	StdAudioGain* pDialogGain = 0;
	StdAudioReverbFree* pReverb = 0;

	dialogGainId = pContext->Find(StdAudioString("Dialog Gain"));
	pDialogGain = pContext->LockTurn<StdAudioGain>(dialogGainId);
	if (!IsError(pDialogGain))
		pDialogGain->Unlock();

	reverbId = pContext->Find(StdAudioString("Global Reverb"));
	pReverb = pContext->LockTurn<StdAudioReverbFree>(reverbId);
	if (!IsError(pReverb))
		pReverb->Unlock();

	if (!IsError(pReverb) && !IsError(pDialogGain))
	{
		if (IsError(pDialogGain->AttachTo(pReverb->m_Id)))
			STDAUDIO_DEBUG("Cannot attach dialog gain to global reverb");
	}
}








void StdAudioConfiguration::CreateGlobalLink(const StdAudioConfigGlobalLink* pLink, StdAudioContext* pContext) const // STUB: SHH 0x10c23610 // Recover the source and target patch lookup and error exits.
{
	// Needs input/output process lookup and lock unwinding.
}


































SA_ERROR StdAudioItem::DeleteDependents() { return SA_ERROR_OK; }
void StdAudioItem::SerializeProperties(TXMLPropertyFormatter&) {}
long StdAudioItem::SetProperties(const char*) { return 0; }
long StdAudioItem::GetProperties(char*, bool) const { return 0; }

const char* StdAudioProcess::XML_GetInstName() const { return "StdAudioProcess"; }

StdAudioPlug::StdAudioPlug()
{
	m_Process = 0;
	m_Type = SA_ITEM_PLUG;
	m_Size = sizeof(StdAudioPlug);
	m_Patch = 0;
	m_bIsInput = false;
	m_bControlDataRate = false;
	m_MajorType = SA_PATCH_AUDIO;
	m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
	m_MinorType.m_Format = SA_PATCH_RAW;
	m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
	m_MinorType.m_BitsPerSample = 32;
	m_MinorType.m_NumChannels = 1;
	m_MinorType.m_SampleRate = 44100;
}
const char* StdAudioPlug::XML_GetInstName() const { return "StdAudioPlug"; }
void StdAudioPlug::XML_Serialize(TXMLPropertyFormatter& f)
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

const char* StdAudioKnobInt::XML_GetInstName() const { return "StdAudioKnobInt"; }
void StdAudioKnobInt::XML_Serialize(TXMLPropertyFormatter& f)
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Minimum", m_Min);
	f.XML_Attr("Maximum", m_Max);
	f.XML_Attr("Current", m_Current);
	f.XML_Attr("Step", m_Step);
}

StdAudioPatchFloat::StdAudioPatchFloat()
{
	m_Type = SA_ITEM_PATCH;
	m_Size = sizeof(StdAudioPatchFloat);
	m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
	m_MinorType.m_Format = SA_PATCH_RAW;
	m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
	m_MinorType.m_BitsPerSample = 32;
	m_MinorType.m_NumChannels = 1;
	m_MinorType.m_SampleRate = 44100;
}
const char* StdAudioPatchFloat::XML_GetInstName() const { return "StdAudioPatchFloat"; }
const char* StdAudioPatchInt16::XML_GetInstName() const { return "StdAudioPatchInt16"; }
const char* StdAudioPatchByte::XML_GetInstName() const { return "StdAudioPatchByte"; }

StdAudioOscillator::StdAudioOscillator()
{
	m_kFrequency = 0;
	m_fCurrent = 0;
	m_fStep = 0.03f;
	m_fMax = 0.9f;
}
const char* StdAudioOscillator::XML_GetInstName() const { return "StdAudioOscillator"; }
const char* StdAudioNoise::XML_GetInstName() const { return "StdAudioNoise"; }
void StdAudioNoise::XML_Serialize(TXMLPropertyFormatter& f) { StdAudioEmitter::XML_Serialize(f); }
const char* StdAudioTriangle::XML_GetInstName() const { return "StdAudioTriangle"; }
void StdAudioTriangle::XML_Serialize(TXMLPropertyFormatter& f) { StdAudioOscillator::XML_Serialize(f); }
const char* StdAudioDecoderXMA::XML_GetInstName() const { return "StdAudioDecoderXMA"; }
const char* StdAudioListener::XML_GetInstName() const { return "StdAudioListener"; }
SA_ERROR StdAudioListener::Set(TMatrix4*) { return SA_ERROR_OK; }
const char* StdAudioPositionerStripped::XML_GetInstName() const { return "StdAudioPositionerStripped"; }

TVector StdAudioPositioner::GetPosition() const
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
// STUB: SHH 0x10c24910 ??0StdAudioPatchFloat@StdAudio@@QAE@XZ // Resolve patch construction scratch slots and base constructor expansion.
// FUNCTION: SHH 0x10c249a0 ?XML_GetInstName@StdAudioPatchFloat@StdAudio@@UBEPBDXZ
// STUB: SHH 0x10c249c0 ??_EStdAudioPatchFloat@StdAudio@@UAEPAXI@Z // Resolve the typed patch deleting destructor's call and scratch frame.
// FUNCTION: SHH 0x10c24a10 ?XML_GetInstName@StdAudioPatchInt16@StdAudio@@UBEPBDXZ
// STUB: SHH 0x10c24a30 ??_GStdAudioPatchInt16@StdAudio@@UAEPAXI@Z // Resolve the typed patch deleting destructor's call and scratch frame.
// FUNCTION: SHH 0x10c24a80 ?XML_GetInstName@StdAudioPatchByte@StdAudio@@UBEPBDXZ
// STUB: SHH 0x10c24aa0 ??_GStdAudioPatchByte@StdAudio@@UAEPAXI@Z // Resolve the typed patch deleting destructor's call and scratch frame.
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
// STUB: SHH 0x10c25240 ?Heartbeat@?$StdAudioKnobBase@H@StdAudio@@UAE?AW4SA_ERROR@2@ABN@Z // Recover integer knob interpolation and range handling.
// STUB: SHH 0x10c253b0 ??0?$StdAudioPatchBase@M@StdAudio@@QAE@XZ // Resolve base construction and safe-buffer initialization slots.
// FUNCTION: SHH 0x10c25570 ??1StdAudioPatchMinorType@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c25590 ??1StdAudioSafeBool@StdAudio@@QAE@XZ
// FUNCTION: SHH 0x10c255b0 ?Set@?$StdAudioSafeBase@_N@StdAudio@@QAEAB_NAB_N@Z
// STUB: SHH 0x10c25610 ??1?$StdAudioPatchBase@M@StdAudio@@UAE@XZ // Recover typed buffer teardown and exception frame.
// FUNCTION: SHH 0x10c25780 ?Get@?$StdAudioSafeBase@_N@StdAudio@@QAE_NXZ
// STUB: SHH 0x10c257e0 ?Reset@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ // Resolve buffer reset ordering and inline safe-bool temporaries.
// FUNCTION: SHH 0x10c25980 ?AddReader@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// STUB: SHH 0x10c259c0 ?ChangeImpedance@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@PAW4SA_PATCH_MAJOR_TYPE@2@PAUStdAudioPatchMinorType@2@@Z // Recover the sample format and buffer conversion paths.
// FUNCTION: SHH 0x10c25ca0 ?RemoveReader@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// FUNCTION: SHH 0x10c25cc0 ?GetSize@?$StdAudioPatchBase@M@StdAudio@@UAEIXZ
// FUNCTION: SHH 0x10c25ce0 ?Resize@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@I@Z
// FUNCTION: SHH 0x10c25d90 ?EnableBuffer@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c25ed0 ?DisableBuffer@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// STUB: SHH 0x10c25f70 ?IsBufferEnabled@?$StdAudioPatchBase@M@StdAudio@@UAE_NXZ // Recover the extra VC8 frame slot around the safe-bool getter.
// FUNCTION: SHH 0x10c25f90 ?Length@?$StdAudioPatchBase@M@StdAudio@@UAEIXZ
// STUB: SHH 0x10c25fb0 ?Heartbeat@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@ABN@Z // Recover the typed buffer range, lock and processing loop.
// FUNCTION: SHH 0x10c262d0 ?Purge@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// STUB: SHH 0x10c26300 ?ProcessEvent@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@PAUStdAudioEvent@2@@Z // Resolve the start and stop event checks and virtual receiver temporaries.
// FUNCTION: SHH 0x10c263e0 ?Detach@?$StdAudioPatchBase@M@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c26430 ?XML_Serialize@?$StdAudioPatchBase@M@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z // The existing XML_Attr dispatch expands differently from the retail stream helpers.
// STUB: SHH 0x10c26540 ??0?$StdAudioPatchBase@F@StdAudio@@QAE@XZ // Resolve base construction and safe-buffer initialization slots.
// STUB: SHH 0x10c26700 ??1?$StdAudioPatchBase@F@StdAudio@@UAE@XZ // Recover typed buffer teardown and exception frame.
// STUB: SHH 0x10c26870 ?Reset@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ // Resolve buffer reset ordering and inline safe-bool temporaries.
// FUNCTION: SHH 0x10c26a00 ?AddReader@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// STUB: SHH 0x10c26a40 ?ChangeImpedance@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@PAW4SA_PATCH_MAJOR_TYPE@2@PAUStdAudioPatchMinorType@2@@Z // Recover the sample format and buffer conversion paths.
// FUNCTION: SHH 0x10c26d20 ?RemoveReader@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// FUNCTION: SHH 0x10c26d40 ?GetSize@?$StdAudioPatchBase@F@StdAudio@@UAEIXZ
// FUNCTION: SHH 0x10c26d60 ?Resize@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@I@Z
// FUNCTION: SHH 0x10c26e10 ?EnableBuffer@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c26f50 ?DisableBuffer@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// STUB: SHH 0x10c26ff0 ?IsBufferEnabled@?$StdAudioPatchBase@F@StdAudio@@UAE_NXZ // Recover the extra VC8 frame slot around the safe-bool getter.
// FUNCTION: SHH 0x10c27010 ?Length@?$StdAudioPatchBase@F@StdAudio@@UAEIXZ
// STUB: SHH 0x10c27030 ?Heartbeat@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@ABN@Z // Recover the typed buffer range, lock and processing loop.
// FUNCTION: SHH 0x10c27350 ?Purge@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// STUB: SHH 0x10c27380 ?ProcessEvent@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@PAUStdAudioEvent@2@@Z // Resolve the start and stop event checks and virtual receiver temporaries.
// FUNCTION: SHH 0x10c27460 ?Detach@?$StdAudioPatchBase@F@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c274b0 ?XML_Serialize@?$StdAudioPatchBase@F@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z // The existing XML_Attr dispatch expands differently from the retail stream helpers.
// STUB: SHH 0x10c275c0 ??0?$StdAudioPatchBase@D@StdAudio@@QAE@XZ // Resolve base construction and safe-buffer initialization slots.
// STUB: SHH 0x10c27780 ??1?$StdAudioPatchBase@D@StdAudio@@UAE@XZ // Recover typed buffer teardown and exception frame.
// STUB: SHH 0x10c278f0 ?Reset@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ // Resolve buffer reset ordering and inline safe-bool temporaries.
// FUNCTION: SHH 0x10c27a80 ?AddReader@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// STUB: SHH 0x10c27ac0 ?ChangeImpedance@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@PAW4SA_PATCH_MAJOR_TYPE@2@PAUStdAudioPatchMinorType@2@@Z // Recover the sample format and buffer conversion paths.
// FUNCTION: SHH 0x10c27da0 ?RemoveReader@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@H@Z
// FUNCTION: SHH 0x10c27dc0 ?GetSize@?$StdAudioPatchBase@D@StdAudio@@UAEIXZ
// FUNCTION: SHH 0x10c27de0 ?Resize@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@I@Z
// FUNCTION: SHH 0x10c27e90 ?EnableBuffer@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c27fd0 ?DisableBuffer@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// STUB: SHH 0x10c28070 ?IsBufferEnabled@?$StdAudioPatchBase@D@StdAudio@@UAE_NXZ // Recover the extra VC8 frame slot around the safe-bool getter.
// FUNCTION: SHH 0x10c28090 ?Length@?$StdAudioPatchBase@D@StdAudio@@UAEIXZ
// STUB: SHH 0x10c280b0 ?Heartbeat@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@ABN@Z // Recover the typed buffer range, lock and processing loop.
// FUNCTION: SHH 0x10c283c0 ?Purge@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// STUB: SHH 0x10c283f0 ?ProcessEvent@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@PAUStdAudioEvent@2@@Z // Resolve the start and stop event checks and virtual receiver temporaries.
// FUNCTION: SHH 0x10c284d0 ?Detach@?$StdAudioPatchBase@D@StdAudio@@UAE?AW4SA_ERROR@2@XZ
// FUNCTION: SHH 0x10c28520 ?XML_Serialize@?$StdAudioPatchBase@D@StdAudio@@UAEXAAUTXMLPropertyFormatter@@@Z // The existing XML_Attr dispatch expands differently from the retail stream helpers.
// STUB: SHH 0x10c28630 ??_E?$StdAudioPatchBase@M@StdAudio@@UAEPAXI@Z // Resolve the deleting destructor call and scratch slots.
// STUB: SHH 0x10c28670 ??_E?$StdAudioPatchBase@F@StdAudio@@UAEPAXI@Z // Resolve the deleting destructor call and scratch slots.
// STUB: SHH 0x10c286b0 ??_G?$StdAudioPatchBase@D@StdAudio@@UAEPAXI@Z // Resolve the deleting destructor call and scratch slots.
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
