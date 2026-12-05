#include "../../StdAudioEffect.h"
#include "../../StdAudioPatch.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdMem_Track.h"
#include "StdAudioMemory.h"
#include "StdAudioProperty.h"
#include "freeverb/components/revmodel.h"
#include <string.h>
#include <TXMLPropertyFormatter.hpp>
namespace
{
// Inferred names for the reverb parameter defaults.
// GLOBAL: SHH 0x11b7cc30
float s_DefaultWet;
const float s_DefaultDry = 0.0f;
const float s_DefaultWidth = 1.0f;
const float s_DefaultMode = 0.0f;
const float s_DefaultRoomSize = 0.5f;
const float s_DefaultDamp = 0.5f;
}
StdAudio::StdAudioReverbFree::StdAudioReverbFree() // FUNCTION: SHH 0x10c57940
{
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_Type = SA_ITEM_REVERB_FREE;
	m_Size = sizeof(StdAudioReverbFree);

	m_nStereoSize = 4096 * sizeof(float);
	m_pfStereoIn = static_cast<float*>(StdAudioMemory::Malloc(m_nStereoSize));
	m_pfStereoOut = static_cast<float*>(StdAudioMemory::Malloc(m_nStereoSize));
	if (m_pfStereoIn)
		memset(m_pfStereoIn, 0, m_nStereoSize);
	if (m_pfStereoOut)
		memset(m_pfStereoOut, 0, m_nStereoSize);

	Mem_PushCategory("StdAudioReverbFree engine", MEMORYGROUP_AUDIO);
	pReverbEngine = new revmodel;
	Mem_PopCategory("StdAudioReverbFree engine");



}

StdAudio::StdAudioReverbFree::~StdAudioReverbFree() // FUNCTION: SHH 0x10c57ac0
{
	if (pReverbEngine)
		delete pReverbEngine;
	if (m_pfStereoIn)
		StdAudioMemory::Free(m_pfStereoIn);
	if (m_pfStereoOut)
		StdAudioMemory::Free(m_pfStereoOut);



}

StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::Attach() // FUNCTION: SHH 0x10c57ba0
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfDry = CacheInputPatch<StdAudioPatchFloat>("Dry");
	m_ppfWet = CacheInputPatch<StdAudioPatchFloat>("Wet");
	m_ppfWidth = CacheInputPatch<StdAudioPatchFloat>("Width");
	m_ppfMode = CacheInputPatch<StdAudioPatchFloat>("Mode");
	m_ppfRoomSize = CacheInputPatch<StdAudioPatchFloat>("RoomSize");
	m_ppfDamp = CacheInputPatch<StdAudioPatchFloat>("Damp");
	return StdAudioPipe::Attach();


}

StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::Detach() // FUNCTION: SHH 0x10c57cf0
{
	m_ppfInput = 0;
	m_ppfDamp = 0;
	m_ppfRoomSize = 0;
	m_ppfMode = 0;
	m_ppfWidth = 0;
	m_ppfWet = 0;
	m_ppfDry = 0;
	return StdAudioPipe::Detach();
}
StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::PollControlPatches() // FUNCTION: SHH 0x10c57d60
{ // The room-size and damping calls still use different registers.
	if (PollControlPatch(m_ppfDry, m_Params.m_fDry))
		pReverbEngine->setdry(m_Params.m_fDry);

	if (PollControlPatch(m_ppfWet, m_Params.m_fWet))
		pReverbEngine->setwet(m_Params.m_fWet);

	if (PollControlPatch(m_ppfWidth, m_Params.m_fWidth))
		pReverbEngine->setwidth(m_Params.m_fWidth);

	if (PollControlPatch(m_ppfMode, m_Params.m_fMode))
		; // setmode not called in retail

	if (PollControlPatch(m_ppfRoomSize, m_Params.m_fRoomSize))
		pReverbEngine->setroomsize(m_Params.m_fRoomSize);

	if (PollControlPatch(m_ppfDamp, m_Params.m_fDamp))
		pReverbEngine->setdamp(m_Params.m_fDamp);
	return SA_ERROR_OK;














}

unsigned int StdAudio::StdAudioReverbFree::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c57ed0
{
	return nActualOutputSamples;
}

unsigned int StdAudio::StdAudioReverbFree::CalculateRequestedOutputSamples(const double& timeToWork) // FUNCTION: SHH 0x10c57ee0
{
	if (!m_bIsBusProcess)
		return DetermineFramesToProcess(timeToWork) * m_MinorType.m_NumChannels;
	return DetermineFramesToProcess(timeToWork) * m_MinorType.m_NumChannels * 5 / 8;

}


void StdAudio::StdAudioReverbFree::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c58770
{
	switch (m_MinorType.m_NumChannels)
	{
		case 1:
			RenderMono(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
		case 2:
			RenderStereo(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
		case 6:
			Render6Channel(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
		case 8:
			Render8Channel(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
		default:
			StdAudioEffect::Render(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			break;
	}












































































































}

StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::CreatePatches() // FUNCTION: SHH 0x10c58850
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;

	m_ppfDry = ProvideInputPatch("Dry");
	if (IsError(m_ppfDry))
		return error;

	m_ppfWet = ProvideInputPatch("Wet");
	if (IsError(m_ppfWet))
		return error;

	m_ppfWidth = ProvideInputPatch("Width");
	if (IsError(m_ppfWidth))
		return error;

	m_ppfMode = ProvideInputPatch("Mode");
	if (IsError(m_ppfMode))
		return error;

	m_ppfRoomSize = ProvideInputPatch("RoomSize");
	if (IsError(m_ppfRoomSize))
		return error;

	m_ppfDamp = ProvideInputPatch("Damp");
	if (IsError(m_ppfDamp))
		return error;

	return SA_ERROR_OK;
}
StdAudio::SA_ERROR StdAudio::StdAudioReverbFree::CreatePlugs() // FUNCTION: SHH 0x10c58a30
{
	SA_ERROR error = StdAudioPipe::CreatePlugs();
	if (IsError(error))
		return error;

	if (IsError(ProvideInputPlug("Dry")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Wet")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Width")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Mode")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("RoomSize")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Damp")))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;







}

float StdAudio::StdAudioReverbFree::GetPlugControlVariable(StdAudio::StdAudioString plugName) const // FUNCTION: SHH 0x10c58bc0
{
	if (plugName == "Dry")
		return m_Params.m_fDry;
	if (plugName == "Wet")
		return m_Params.m_fWet;
	if (plugName == "Width")
		return m_Params.m_fWidth;
	if (plugName == "Mode")
		return m_Params.m_fMode;
	if (plugName == "RoomSize")
		return m_Params.m_fRoomSize;
	if (plugName == "Damp")
		return m_Params.m_fDamp;
	return StdAudioProcess::GetPlugControlVariable(plugName);

}

void StdAudio::StdAudioReverbFree::SetPlugControlVariable(StdAudio::StdAudioString plugName, float fValue) // FUNCTION: SHH 0x10c58d80
{
	if (plugName == "Dry")
	{
		m_Params.m_fDry = fValue;
		pReverbEngine->setdry(m_Params.m_fDry);
	}
	else if (plugName == "Wet")
	{
		m_Params.m_fWet = fValue;
		pReverbEngine->setwet(m_Params.m_fWet);
	}
	else if (plugName == "Width")
	{
		m_Params.m_fWidth = fValue;
		pReverbEngine->setwidth(m_Params.m_fWidth);
	}
	else if (plugName == "Mode")
	{
		m_Params.m_fMode = fValue;
	}
	else if (plugName == "RoomSize")
	{
		m_Params.m_fRoomSize = fValue;
		pReverbEngine->setroomsize(m_Params.m_fRoomSize);
	}
	else if (plugName == "Damp")
	{
		m_Params.m_fDamp = fValue;
		pReverbEngine->setdamp(m_Params.m_fDamp);
	}
	else
		StdAudioProcess::SetPlugControlVariable(plugName, fValue);
}

void StdAudio::StdAudioReverbFree::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c58f40
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Dry", m_Params.m_fDry);
	f.XML_Attr("Wet", m_Params.m_fWet);
	f.XML_Attr("Width", m_Params.m_fWidth);
	f.XML_Attr("Mode", m_Params.m_fMode);
	f.XML_Attr("RoomSize", m_Params.m_fRoomSize);
	f.XML_Attr("Damp", m_Params.m_fDamp);

	if (f.XML_IsReading())
	{
		pReverbEngine->setdry(m_Params.m_fDry);
		pReverbEngine->setwet(m_Params.m_fWet);
		pReverbEngine->setwidth(m_Params.m_fWidth);
		pReverbEngine->setroomsize(m_Params.m_fRoomSize);
		pReverbEngine->setdamp(m_Params.m_fDamp);
	}
}
void StdAudio::StdAudioReverbFree::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c59080
{
	bool bSerializeDefaults = f.XML_IsReading() || f.XML_IsBinary();

	if (bSerializeDefaults || m_Params.m_fDry != s_DefaultDry)
		f.XML_Attr("Dry", m_Params.m_fDry);
	if (bSerializeDefaults || m_Params.m_fWet != s_DefaultWet)
		f.XML_Attr("Wet", m_Params.m_fWet);
	if (bSerializeDefaults || m_Params.m_fWidth != s_DefaultWidth)
		f.XML_Attr("Width", m_Params.m_fWidth);
	if (bSerializeDefaults || m_Params.m_fMode != s_DefaultMode)
		f.XML_Attr("Mode", m_Params.m_fMode);
	if (bSerializeDefaults || m_Params.m_fRoomSize != s_DefaultRoomSize)
		f.XML_Attr("RoomSize", m_Params.m_fRoomSize);
	if (bSerializeDefaults || m_Params.m_fDamp != s_DefaultDamp)
		f.XML_Attr("Damp", m_Params.m_fDamp);

	if (f.XML_IsReading())
	{
		pReverbEngine->setdry(m_Params.m_fDry);
		pReverbEngine->setwet(m_Params.m_fWet);
		pReverbEngine->setwidth(m_Params.m_fWidth);
		pReverbEngine->setroomsize(m_Params.m_fRoomSize);
		pReverbEngine->setdamp(m_Params.m_fDamp);
	}
}

long StdAudio::StdAudioReverbFree::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c592e0
{
	const StdAudioReverbParams* pParams = reinterpret_cast<const StdAudioReverbParams*>(pProperties);
	m_Params = *pParams;
	pReverbEngine->mute();
	pReverbEngine->setdry(m_Params.m_fDry);
	pReverbEngine->setwet(m_Params.m_fWet);
	pReverbEngine->setwidth(m_Params.m_fWidth);
	pReverbEngine->setroomsize(m_Params.m_fRoomSize);
	pReverbEngine->setdamp(m_Params.m_fDamp);
	return sizeof(StdAudioReverbParams);



}

long StdAudio::StdAudioReverbFree::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c593b0
{
	StdAudioReverbParams* pParams = reinterpret_cast<StdAudioReverbParams*>(pProperties);
	*pParams = m_Params;
	if (bSwapEndian)
		pParams->SwapEndian();
	return sizeof(StdAudioReverbParams);


}


StdAudio::StdAudioReverbParams::StdAudioReverbParams() // FUNCTION: SHH 0x10c59410
{
	m_fWet = s_DefaultWet;
	m_fDry = s_DefaultDry;
	m_fWidth = s_DefaultWidth;
	m_fMode = s_DefaultMode;
	m_fRoomSize = s_DefaultRoomSize;
	m_fDamp = s_DefaultDamp;
}

bool StdAudio::StdAudioReverbParams::operator==(const StdAudio::StdAudioReverbParams& ref) const // FUNCTION: SHH 0x10c59480
{
	return m_fDry == ref.m_fDry &&
		m_fWet == ref.m_fWet &&
		m_fWidth == ref.m_fWidth &&
		m_fMode == ref.m_fMode &&
		m_fRoomSize == ref.m_fRoomSize &&
		m_fDamp == ref.m_fDamp;
}
bool StdAudio::StdAudioReverbParams::operator!=(const StdAudio::StdAudioReverbParams& ref) const // FUNCTION: SHH 0x10c59540
{
	return !(*this == ref);
}

void StdAudio::StdAudioReverbParams::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10c59570 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	formatter.XML_Attr("Dry", m_fDry);
	formatter.XML_Attr("Wet", m_fWet);
	formatter.XML_Attr("Width", m_fWidth);
	formatter.XML_Attr("Mode", m_fMode);
	formatter.XML_Attr("RoomSize", m_fRoomSize);
	formatter.XML_Attr("Damp", m_fDamp);
}

void StdAudio::StdAudioReverbParams::SwapEndian() // FUNCTION: SHH 0x10c59600
{
	SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(&m_fDry));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fWet));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fWidth));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fMode));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fRoomSize));
	SwapPropertyEndian(reinterpret_cast<char*>(&m_fDamp));
}

void StdAudio::StdAudioReverbFree::RenderMono(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c57f40
{
	pReverbEngine->processmixmono(pfInput, pfOutput, nActualInputSamples, 1);
	pfInput += nActualInputSamples;
	pfOutput += nActualInputSamples;
	nActualOutputSamples -= nActualInputSamples;
	nActualInputSamples = 0;
}

void StdAudio::StdAudioReverbFree::RenderStereo(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c57fb0
{
	unsigned int nInputSamples = nActualInputSamples;
	float* pfTempInput = pfInput;
	float* pfTempOutput = pfOutput;
	while (nInputSamples--)
	{
		*pfTempOutput += *pfTempInput;
		++pfTempInput;
		++pfTempOutput;
	}
	pReverbEngine->processmix(pfInput, pfInput + 1, pfOutput, pfOutput + 1, nActualInputSamples / 2, 2);
	pfInput += nActualInputSamples;
	pfOutput += nActualInputSamples;
	nActualOutputSamples -= nActualInputSamples;
	nActualInputSamples = 0;
}

void StdAudio::StdAudioReverbFree::Render6Channel(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c58090
{
	unsigned int nOriginalIncomingMultiSamples = nActualInputSamples / 6;
	unsigned int nIncomingMultiSamples = nOriginalIncomingMultiSamples;
	float* pfStereoSignal = m_pfStereoIn;
	float* pfInputTemp = pfInput;
	while (nIncomingMultiSamples--)
	{
		*pfStereoSignal++ = pfInputTemp[0] * 0.7f + pfInputTemp[6] * -0.7f + pfInputTemp[1] * 0.9;
		*pfStereoSignal++ = pfInputTemp[2] * 0.7f + pfInputTemp[7] * -0.7f + pfInputTemp[1] * 0.9;
		pfInputTemp += 6;
	}

	pReverbEngine->processreplace(m_pfStereoIn, m_pfStereoIn + 1, m_pfStereoOut, m_pfStereoOut + 1, nOriginalIncomingMultiSamples, 2);
	if (IsError(*m_pfStereoOut))
	{
		pReverbEngine->mute();
		return;
	}

	nIncomingMultiSamples = nOriginalIncomingMultiSamples;
	pfStereoSignal = m_pfStereoOut;
	float fFrontMix = m_Params.m_fMode * 1.0;
	float fBackMix = (1.0 - m_Params.m_fMode) * -1.0;
	while (nIncomingMultiSamples--)
	{
		pfOutput[1] += pfInput[1];
		pfOutput[5] += pfInput[5];
		pfOutput[0] += pfInput[0] + fFrontMix * *pfStereoSignal;
		pfOutput[3] += pfInput[3] + fBackMix * *pfStereoSignal;
		++pfStereoSignal;
		pfOutput[2] += pfInput[2] + fFrontMix * *pfStereoSignal;
		pfOutput[4] += pfInput[4] + fBackMix * *pfStereoSignal;
		++pfStereoSignal;
		pfInput += 6;
		pfOutput += 6;
		nActualInputSamples -= 6;
		nActualOutputSamples -= 6;
	}
}

void StdAudio::StdAudioReverbFree::Render8Channel(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c583e0
{
	unsigned int nOriginalIncomingMultiSamples = nActualInputSamples / m_MinorType.m_NumChannels;
	unsigned int nIncomingMultiSamples = nOriginalIncomingMultiSamples;
	float* pfStereoSignal = m_pfStereoIn;
	float* pfInputTemp = pfInput;
	while (nIncomingMultiSamples--)
	{
		*pfStereoSignal++ = pfInputTemp[0] * 0.7f + pfInputTemp[1] * 0.9;
		*pfStereoSignal++ = pfInputTemp[2] * 0.7f + pfInputTemp[1] * 0.9;
		pfInputTemp += 8;
	}

	pReverbEngine->processreplace(m_pfStereoIn, m_pfStereoIn + 1, m_pfStereoOut, m_pfStereoOut + 1, nOriginalIncomingMultiSamples, 2);
	if (IsError(*m_pfStereoOut))
	{
		pReverbEngine->mute();
		return;
	}

	nIncomingMultiSamples = nOriginalIncomingMultiSamples;
	pfStereoSignal = m_pfStereoOut;
	float fFrontMix = m_Params.m_fMode * 1.0;
	float fBackMix = (1.0 - m_Params.m_fMode) * -1.0;
	while (nIncomingMultiSamples--)
	{
		pfOutput[1] += pfInput[1];
		pfOutput[5] += pfInput[5];
		pfOutput[0] += pfInput[0] + fFrontMix * *pfStereoSignal;
		pfOutput[3] += pfInput[3] + fBackMix * *pfStereoSignal;
		pfOutput[6] += pfInput[6] + fBackMix * *pfStereoSignal;
		++pfStereoSignal;
		pfOutput[2] += pfInput[2] + fFrontMix * *pfStereoSignal;
		pfOutput[4] += pfInput[4] + fBackMix * *pfStereoSignal;
		pfOutput[7] += pfInput[7] + fBackMix * *pfStereoSignal;
		++pfStereoSignal;
		pfInput += 8;
		pfOutput += 8;
		nActualInputSamples -= 8;
		nActualOutputSamples -= 8;
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5a0d0 ??_GStdAudioReverbFree@StdAudio@@UAEPAXI@Z
