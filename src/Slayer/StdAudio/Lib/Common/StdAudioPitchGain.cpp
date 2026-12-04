
#include "../../StdAudioEffect.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioMath.h"
#include "StdAudioProperty.h"
#include <TXMLPropertyFormatter.hpp>
namespace
{
// Inferred names for the default pitch and volume controls.
const float s_DefaultPitch = 0.0f;
const float s_DefaultPitchMin = 0.0f;
const float s_DefaultPitchMax = 0.0f;
const float s_DefaultVolume = 0.0f;
const float s_DefaultVolumeMin = 0.0f;
const float s_DefaultVolumeMax = 0.0f;
}




StdAudio::StdAudioPitchGain::StdAudioPitchGain() // FUNCTION: SHH 0x10c49e00
{
	m_fPitch = s_DefaultPitch;
	m_fPitchMin = s_DefaultPitchMin;
	m_fPitchMax = s_DefaultPitchMax;
	m_fRandomPitchMod = 0.0f;
	m_fPitchStart = 0.0f;
	m_fPitchEnd = 0.0f;
	m_fPitchAccel = 0.0f;
	m_ppfPitch = 0;
	m_ppfPitchMax = 0;
	m_ppfPitchMin = 0;
	m_fVolume = s_DefaultVolume;
	m_fVolumeScalar = 1.0f;
	m_fVolumeMin = s_DefaultVolumeMin;
	m_fVolumeMax = s_DefaultVolumeMax;
	m_fRandomVolMod = 0.0f;
	m_fVolumeStart = 1.0f;
	m_fVolumeEnd = 1.0f;
	m_fVolumeAccel = 0.0f;
	m_ppfVolume = 0;
	m_ppfVolumeMax = 0;
	m_ppfVolumeMin = 0;
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_Type = SA_ITEM_PITCH_GAIN;
	m_Size = sizeof(StdAudioPitchGain);
	StdAudioPitchGain::Reset();



}

StdAudio::StdAudioPitchGain::~StdAudioPitchGain() // FUNCTION: SHH 0x10c49fe0
{
}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGain::PollControlPatches() // FUNCTION: SHH 0x10c4a050
{
	float fOriginalPitch = m_fPitch;
	float fOriginalVolume = m_fVolume;

	m_fPitchStart = StdAudioMath::SemitonesToRatio(m_fPitch + m_fRandomPitchMod);
	PollControlPatch(m_ppfPitch, m_fPitch);
	PollControlPatch(m_ppfPitchMax, m_fPitchMax);
	PollControlPatch(m_ppfPitchMin, m_fPitchMin);
	m_fPitchEnd = m_fPitch == fOriginalPitch
		? m_fPitchStart
		: StdAudioMath::SemitonesToRatio(m_fPitch + m_fRandomPitchMod);

	m_fVolumeStart = m_fVolumeScalar * StdAudioMath::DecibelsToVoltage(m_fVolume + m_fRandomVolMod);
	PollControlPatch(m_ppfVolume, m_fVolume);
	PollControlPatch(m_ppfVolumeMax, m_fVolumeMax);
	PollControlPatch(m_ppfVolumeMin, m_fVolumeMin);
	m_fVolumeEnd = m_fVolume == fOriginalVolume
		? m_fVolumeStart
		: m_fVolumeScalar * StdAudioMath::DecibelsToVoltage((m_fVolume + m_fRandomVolMod) * m_fVolumeScalar);
	return SA_ERROR_OK;






}






float StdAudio::StdAudioPitchGain::GetVolumeScalar() // FUNCTION: SHH 0x10c4a2f0
{
	return m_fVolumeScalar;
}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGain::SetVolumeScalar(float fScalar) // FUNCTION: SHH 0x10c4a310
{
	m_fVolumeScalar = fScalar;
	return SA_ERROR_OK;



}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGain::Reset() // FUNCTION: SHH 0x10c4a330
{
	m_fRandomPitchMod = StdAudioMath::RandomFloat(m_fPitchMin, m_fPitchMax);
	m_fRandomVolMod = StdAudioMath::RandomFloat(m_fVolumeMax, m_fVolumeMin);
	for (unsigned int i = 0; i < sizeof(m_fLastSignal) / sizeof(m_fLastSignal[0]); ++i)
		m_fLastSignal[i] = 0.0f;
	return SA_ERROR_OK;




}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGain::Attach() // FUNCTION: SHH 0x10c4a3c0
{
	m_ppfPitch = CacheInputPatch<StdAudioPatchFloat>("Pitch");
	m_ppfPitchMax = CacheInputPatch<StdAudioPatchFloat>("PitchVarMax");
	m_ppfPitchMin = CacheInputPatch<StdAudioPatchFloat>("PitchVarMin");
	m_ppfVolume = CacheInputPatch<StdAudioPatchFloat>("Volume");
	m_ppfVolumeMax = CacheInputPatch<StdAudioPatchFloat>("VolVarMax");
	m_ppfVolumeMin = CacheInputPatch<StdAudioPatchFloat>("VolVarMin");
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfInput->AddReader(m_Id);
	m_ppfInput->SetOutputAlignment(1);
	m_ppfInput->Resize(2048);
	return StdAudioPipe::Attach();







}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGain::Detach() // FUNCTION: SHH 0x10c4a550
{
	if (m_ppfInput)
		m_ppfInput->RemoveReader(m_Id);
	m_ppfPitch = 0;
	m_ppfPitchMax = 0;
	m_ppfPitchMin = 0;
	m_ppfVolume = 0;
	m_ppfVolumeMax = 0;
	m_ppfVolumeMin = 0;
	m_ppfInput = 0;
	return StdAudioPipe::Detach();

}

unsigned int StdAudio::StdAudioPitchGain::CalculateRequestedOutputSamples(const double& timeToWork) // FUNCTION: SHH 0x10c4a5e0
{
	unsigned int nOutputSamples = DetermineFramesToProcess(timeToWork) * m_MinorType.m_NumChannels * 7 / 8;
	return nOutputSamples;







}

unsigned int StdAudio::StdAudioPitchGain::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c4a620
{
	if (m_fVolumeStart != m_fVolumeEnd)
		m_fVolumeAccel = (m_fVolumeEnd - m_fVolumeStart) / nActualOutputSamples;
	else
		m_fVolumeAccel = 0.0f;

	if (m_MinorType.m_NumChannels != 1)
		return nActualOutputSamples;

	float pitchAverage = (m_fPitchStart + m_fPitchEnd) / 2.0;
	float inputSamples = pitchAverage * nActualOutputSamples;
	int countInputSamples = static_cast<int>(inputSamples);
	if (static_cast<int>(inputSamples) != inputSamples)
		++countInputSamples;

	if (m_fPitchStart != m_fPitchEnd)
		m_fPitchAccel = (m_fPitchEnd - m_fPitchStart) / nActualOutputSamples;
	else
		m_fPitchAccel = 0.0f;
	return countInputSamples;






















}


void StdAudio::StdAudioPitchGain::RenderMonoToMonoVariableVolumePitch(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c4a770
{
	float fInputPatchOffset;
	float fFirstSampleAmount;
	float fVol;
	float fSecondSampleAmount;
	int nInputPatchOffset;
	float fPitch;
	float fbIndexInsideBounds;

	fInputPatchOffset = 0.0f;
	fVol = m_fVolumeStart;
	fPitch = m_fPitchStart;

	while (nActualOutputSamples && fInputPatchOffset < nActualInputSamples)
	{
		fVol += m_fVolumeAccel;
		fPitch += m_fPitchAccel;
		fSecondSampleAmount = fInputPatchOffset - fabsf(fInputPatchOffset);
		fFirstSampleAmount = 1.0 - fSecondSampleAmount;
		nInputPatchOffset = static_cast<int>(fInputPatchOffset);
		fbIndexInsideBounds = nInputPatchOffset + 1 >= nActualInputSamples;

		*pfOutput++ += (fFirstSampleAmount * pfInput[nInputPatchOffset]
			+ fSecondSampleAmount * pfInput[nInputPatchOffset + 1] * fbIndexInsideBounds) * fVol;
		fInputPatchOffset += fPitch;
		--nActualOutputSamples;
	}
}






















void StdAudio::StdAudioPitchGain::RenderMonoToMono(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // STUB: SHH 0x10c4a910
{ // The nested dispatch still produces a different branch target.
	if (m_fVolumeAccel != 0.0 || m_fPitchAccel != 0.0)
		RenderMonoToMonoVariableVolumePitch(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
	else if (m_fVolumeStart == 0.0)
		RenderMonoToMonoSilence(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
	else if (m_fPitchStart == 1.0)
	{
		if (m_fVolumeStart == 1.0)
		{
			RenderMonoToMonoNoPitchNoVolume(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			return;
		}
		else
			RenderMonoToMonoNoPitch(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
	}
	else
		RenderMonoToMonoFixedVolumePitch(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
}







void StdAudio::StdAudioPitchGain::RenderMonoToMonoNoPitch(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c4aa50
{
	nActualOutputSamples -= nActualInputSamples;
	while (nActualInputSamples--)
	{
		*pfOutput++ = *pfInput * m_fVolumeStart;
		++pfInput;
	}
}


void StdAudio::StdAudioPitchGain::RenderMonoToMonoSilence(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c4aad0
{
	nActualOutputSamples -= nActualInputSamples;
	// The original wraps the remaining input count after clearing it.
	nActualInputSamples = 0;
	--nActualInputSamples;
}

void StdAudio::StdAudioPitchGain::RenderMonoToMonoNoPitchNoVolume(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c4ab10
{
	nActualOutputSamples -= nActualInputSamples;
	while (nActualInputSamples--)
	{
		*pfOutput++ = *pfInput;
		++pfInput;
	}
}


void StdAudio::StdAudioPitchGain::RenderMonoToMonoFixedVolumePitch(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // STUB: SHH 0x10c4ab70
{ // The pitch-error expression and interpolation temporary layout still differ.
	float fActualOutputSamples;
	float fInputPatchOffset;
	unsigned int nInterpolations;
	float fSecondSampleAmount;
	float fPitch;
	float fActualInputSamples;
	unsigned int nInputPatchOffset;
	float fPitchError;
	float fFirstSampleAmount;

	fActualInputSamples = nActualInputSamples - 1;
	fActualOutputSamples = nActualOutputSamples;
	fPitchError = fActualOutputSamples * m_fPitchStart - fActualInputSamples;
	if (fabsf(fPitchError) > 4.0)
		fActualOutputSamples = fActualInputSamples / m_fPitchStart;

	fActualInputSamples = floorf(fActualInputSamples);
	fActualOutputSamples = floorf(fActualOutputSamples + 0.5f);
	nActualInputSamples -= static_cast<unsigned int>(fActualInputSamples) + 1;
	nActualOutputSamples -= static_cast<unsigned int>(fActualOutputSamples);
	fPitch = fActualInputSamples / fActualOutputSamples;
	nInterpolations = static_cast<unsigned int>(fActualOutputSamples);
	fInputPatchOffset = 0.0f;
	while (nInterpolations--)
	{
		fSecondSampleAmount = fInputPatchOffset - fabsf(fInputPatchOffset);
		fFirstSampleAmount = 1.0 - fSecondSampleAmount;
		nInputPatchOffset = static_cast<unsigned int>(fInputPatchOffset);
		*pfOutput++ = (fFirstSampleAmount * pfInput[nInputPatchOffset]
			+ fSecondSampleAmount * pfInput[nInputPatchOffset + 1]) * m_fVolumeStart;
		fInputPatchOffset += fPitch;
	}
	pfInput += static_cast<unsigned int>(fActualInputSamples);
}




























void StdAudio::StdAudioPitchGain::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c4ae20
{
	if (m_MinorType.m_NumChannels == 1)
		RenderMonoToMono(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
	else
	{
		unsigned int nIncomingMultiSamples = nActualInputSamples / m_MinorType.m_NumChannels;
		unsigned int nOutgoingMultiSamples = nActualOutputSamples / m_MinorType.m_NumChannels;
		float fSignal[8];
		unsigned int t;
		for (t = 0; t < sizeof(fSignal) / sizeof(fSignal[0]); ++t)
			fSignal[t] = 0.0f;

		float fVol = m_fVolumeStart;
		while (nIncomingMultiSamples--)
		{
			fVol += m_fVolumeAccel;
			for (t = 0; t < m_MinorType.m_NumChannels; ++t)
			{
				*pfOutput++ = *pfInput * fVol;
				++pfInput;
			}
			nActualInputSamples -= m_MinorType.m_NumChannels;
			nActualOutputSamples -= m_MinorType.m_NumChannels;
		}
	}
}



















StdAudio::SA_ERROR StdAudio::StdAudioPitchGain::CreatePatches() // FUNCTION: SHH 0x10c4af80
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;

	m_ppfPitch = ProvideInputPatch("Pitch");
	if (IsError(m_ppfPitch))
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfPitchMax = ProvideInputPatch("PitchVarMax");
	if (IsError(m_ppfPitchMax))
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfPitchMin = ProvideInputPatch("PitchVarMin");
	if (IsError(m_ppfPitchMin))
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfVolume = ProvideInputPatch("Volume");
	if (IsError(m_ppfVolume))
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfVolumeMax = ProvideInputPatch("VolVarMax");
	if (IsError(m_ppfVolumeMax))
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfVolumeMin = ProvideInputPatch("VolVarMin");
	if (IsError(m_ppfVolumeMin))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;

}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGain::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c4b170
{
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_START:
			Reset();
			break;
	}
	return StdAudioEffect::ProcessEvent(pCurrentEvent);



}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGain::CreatePlugs() // FUNCTION: SHH 0x10c4b1b0
{
	SA_ERROR error = StdAudioPipe::CreatePlugs();
	if (IsError(error))
		return error;

	if (IsError(ProvideInputPlug("Pitch")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("PitchVarMax")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("PitchVarMin")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Volume")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("VolVarMax")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("VolVarMin")))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;







}

float StdAudio::StdAudioPitchGain::GetPlugControlVariable(StdAudio::StdAudioString plugName) const // FUNCTION: SHH 0x10c4b340
{
	if (plugName == "Pitch")
		return m_fPitch;
	else if (plugName == "PitchVarMax")
		return m_fPitchMax;
	else if (plugName == "PitchVarMin")
		return m_fPitchMin;
	else if (plugName == "Volume")
		return m_fVolume;
	else if (plugName == "VolVarMax")
		return m_fVolumeMax;
	else if (plugName == "VolVarMin")
		return m_fVolumeMin;
	return StdAudioProcess::GetPlugControlVariable(plugName);

}

void StdAudio::StdAudioPitchGain::SetPlugControlVariable(StdAudio::StdAudioString plugName, float fValue) // FUNCTION: SHH 0x10c4b520
{
	if (plugName == "Pitch")
		m_fPitch = fValue;
	else if (plugName == "PitchVarMax")
		m_fPitchMax = fValue;
	else if (plugName == "PitchVarMin")
		m_fPitchMin = fValue;
	else if (plugName == "Volume")
		m_fVolume = fValue;
	else if (plugName == "VolVarMax")
		m_fVolumeMax = fValue;
	else if (plugName == "VolVarMin")
		m_fVolumeMin = fValue;
	else
		StdAudioProcess::SetPlugControlVariable(plugName, fValue);
}

void StdAudio::StdAudioPitchGain::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4b670 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Pitch", m_fPitch);
	f.XML_Attr("PitchVarMax", m_fPitchMax);
	f.XML_Attr("PitchVarMin", m_fPitchMin);
	f.XML_Attr("Volume", m_fVolume);
	f.XML_Attr("VolVarMax", m_fVolumeMax);
	f.XML_Attr("VolVarMin", m_fVolumeMin);
	m_fVolumeScalar = m_fVolume;
}



void StdAudio::StdAudioPitchGain::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4b720 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_fPitch != s_DefaultPitch)
		f.XML_Attr("Pitch", m_fPitch);
	if (bReadOrBinary || m_fPitchMin != s_DefaultPitchMin)
		f.XML_Attr("PitchVarMin", m_fPitchMin);
	if (bReadOrBinary || m_fPitchMax != s_DefaultPitchMax)
		f.XML_Attr("PitchVarMax", m_fPitchMax);
	if (bReadOrBinary || m_fVolume != s_DefaultVolume)
		f.XML_Attr("Volume", m_fVolume);
	if (bReadOrBinary || m_fVolumeMin != s_DefaultVolumeMin)
		f.XML_Attr("VolVarMin", m_fVolumeMin);
	if (bReadOrBinary || m_fVolumeMax != s_DefaultVolumeMax)
		f.XML_Attr("VolVarMax", m_fVolumeMax);
}





long StdAudio::StdAudioPitchGain::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c4b8f0
{
	const float* pValues = reinterpret_cast<const float*>(pProperties);
	m_fPitch = pValues[0];
	m_fPitchMin = pValues[1];
	m_fPitchMax = pValues[2];
	m_fVolume = pValues[3];
	m_fVolumeMin = pValues[4];
	m_fVolumeMax = pValues[5];
	return 6 * sizeof(float);

}

long StdAudio::StdAudioPitchGain::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c4b960
{
	float* pValues = reinterpret_cast<float*>(pProperties);
	pValues[0] = m_fPitch;
	pValues[1] = m_fPitchMin;
	pValues[2] = m_fPitchMax;
	pValues[3] = m_fVolume;
	pValues[4] = m_fVolumeMin;
	pValues[5] = m_fVolumeMax;
	if (bSwapEndian)
	{
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pValues));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 1));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 2));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 3));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 4));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 5));
	}
	return 6 * sizeof(float);


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c4c4d0 ??_GStdAudioPitchGain@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c4c430 ??1StdAudioEffect@StdAudio@@UAE@XZ
