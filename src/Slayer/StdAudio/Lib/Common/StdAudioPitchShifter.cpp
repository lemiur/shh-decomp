
#include "../../StdAudioEffect.h"
#include "StdAudioPatch.h"
#include "StdAudioProperty.h"
#include "../../StdAudioMath.h"
#include "../../StdAudioEvent.h"
#include <TXMLPropertyFormatter.hpp>
namespace
{
const float DefaultPitch = 0.0f;
const float DefaultPitchMin = 0.0f;
const float DefaultPitchMax = 0.0f;
}






// Starts with the pitch unchanged, without random variation and not connected to any patch.
StdAudio::StdAudioPitchShifter::StdAudioPitchShifter() // FUNCTION: SHH 0x10c4c980
{

	m_fPitch = DefaultPitch;
	m_fPitchMin = DefaultPitchMin;
	m_fPitchMax = DefaultPitchMax;
	m_fRandomPitchMod = 0.0f;
	m_fPitchEnd = 0.0f;
	m_fPitchStart = 0.0f;
	m_fPitchAccel = 0.0f;
	m_ppfPitch = 0;
	m_ppfPitchMax = 0;
	m_ppfPitchMin = 0;
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_Type = SA_ITEM_PITCH;
	m_Size = sizeof(StdAudioPitchShifter);
	Reset();
}
// Nothing to release beyond the members.
StdAudio::StdAudioPitchShifter::~StdAudioPitchShifter() // FUNCTION: SHH 0x10c4ca90
{
}
// Reads the control plugs. Note that m_fPitchEnd keeps the old pitch and m_fPitchStart gets the new one.
StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::PollControlPatches() // FUNCTION: SHH 0x10c4cb00
{

	m_fPitchStart = m_fPitch + m_fRandomPitchMod;
	m_fPitchEnd = m_fPitchStart;
	PollControlPatch(m_ppfPitch, m_fPitch);
	PollControlPatch(m_ppfPitchMax, m_fPitchMax);
	PollControlPatch(m_ppfPitchMin, m_fPitchMin);
	m_fPitchStart = m_fPitch + m_fRandomPitchMod;
	return SA_ERROR_OK;
}
// Picks a new random pitch offset from the variation range and clears the last signal.
StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::Reset() // FUNCTION: SHH 0x10c4cbc0
{


	m_fRandomPitchMod = StdAudioMath::RandomFloat(m_fPitchMin, m_fPitchMax);
	for (unsigned int i = 0; i < sizeof(m_fLastSignal) / sizeof(m_fLastSignal[0]); i++)
		m_fLastSignal[i] = 0.0f;
	return SA_ERROR_OK;


}
// Caches the input patch and the pitch control patches. Fails without an input patch.
StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::Attach() // FUNCTION: SHH 0x10c4cc30
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfInput->SetOutputAlignment(1);
	m_ppfInput->Resize(2048);
	m_ppfPitch = CacheInputPatch<StdAudioPatchFloat>("Pitch");
	m_ppfPitchMax = CacheInputPatch<StdAudioPatchFloat>("PitchVarMax");
	m_ppfPitchMin = CacheInputPatch<StdAudioPatchFloat>("PitchVarMin");
	return StdAudioPipe::Attach();
}










// Forgets the input and control patches and detaches the pipe.
StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::Detach() // FUNCTION: SHH 0x10c4cd30
{
	m_ppfPitch = 0;
	m_ppfPitchMax = 0;
	m_ppfPitchMin = 0;
	m_ppfInput = 0;
	return StdAudioPipe::Detach();
}

// Returns the input needed at the average pitch, and converts the pitches from semitones to speed ratios.
unsigned int StdAudio::StdAudioPitchShifter::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c4cd70
{
	float fPitchAverage = StdAudioMath::SemitonesToRatio((m_fPitchEnd + m_fPitchStart) / 2.0);
	float fRequestedInputSamples = nActualOutputSamples * fPitchAverage;
	int nRequestedInputSamples = static_cast<int>(fRequestedInputSamples);
	if (static_cast<int>(fRequestedInputSamples) != fRequestedInputSamples)
		nRequestedInputSamples++;
	if (m_fPitchEnd != m_fPitchStart)
	{
		m_fPitchEnd = StdAudioMath::SemitonesToRatio(m_fPitchEnd);
		m_fPitchStart = StdAudioMath::SemitonesToRatio(m_fPitchStart);
		m_fPitchAccel = (m_fPitchStart - m_fPitchEnd) / nActualOutputSamples;
	}
	else
	{
		m_fPitchStart = StdAudioMath::SemitonesToRatio(m_fPitchEnd);
		m_fPitchEnd = m_fPitchStart;
		m_fPitchAccel = 0.0f;
	}
	return nRequestedInputSamples;
}














// Adds the input to the output at the changed pitch, interpolating between neighbouring samples. Stops when the
// output is full or the input is used up.
void StdAudio::StdAudioPitchShifter::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c4cee0
{
	float fInputPatchOffset = 0.0f;
	float fFirstSampleAmount;
	float fSecondSampleAmount;
	float fPitch = m_fPitchEnd;
	while (nActualOutputSamples)
	{
		fPitch += m_fPitchAccel;
		fSecondSampleAmount = fInputPatchOffset - static_cast<unsigned int>(fInputPatchOffset);
		fFirstSampleAmount = 1.0 - fSecondSampleAmount;
		if (static_cast<unsigned int>(fInputPatchOffset) + 1.0 >= nActualInputSamples)
			*pfOutput++ += pfInput[static_cast<unsigned int>(fInputPatchOffset)];
		else
			*pfOutput++ += fFirstSampleAmount * pfInput[static_cast<unsigned int>(fInputPatchOffset)] +
				fSecondSampleAmount * pfInput[static_cast<unsigned int>(fInputPatchOffset + 1.0)];

		fInputPatchOffset += fPitch;
		nActualOutputSamples--;
		if (static_cast<unsigned int>(fInputPatchOffset) >= nActualInputSamples)
			break;
	}
}






















// Creates the input patch and the control patches for the pitch and the limits of its random variation.
StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::CreatePatches() // FUNCTION: SHH 0x10c4d110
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
	return SA_ERROR_OK;
}






// Picks a new random pitch offset whenever the sound starts.
StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c4d220
{
	switch (pCurrentEvent->m_EventType)
	{
	case SA_EVENT_START:
		Reset();
		break;
	}
	return StdAudioEffect::ProcessEvent(pCurrentEvent);



}
// Adds control plugs for the pitch and the limits of its random variation to the usual plugs.
StdAudio::SA_ERROR StdAudio::StdAudioPitchShifter::CreatePlugs() // FUNCTION: SHH 0x10c4d260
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
	return SA_ERROR_OK;
}







// Returns the pitch or variation limit behind the named plug, or 0 for an unknown name.
float StdAudio::StdAudioPitchShifter::GetPlugControlVariable(StdAudio::StdAudioString sPlugName) const // FUNCTION: SHH 0x10c4d340
{
	if (sPlugName == "Pitch")
		return m_fPitch;
	else if (sPlugName == "PitchVarMax")
		return m_fPitchMax;
	else if (sPlugName == "PitchVarMin")
		return m_fPitchMin;
	return StdAudioProcess::GetPlugControlVariable(sPlugName);
}


// Sets the pitch or variation limit behind the named plug. An unknown name changes nothing and is only
// reported.
void StdAudio::StdAudioPitchShifter::SetPlugControlVariable(StdAudio::StdAudioString sPlugName, float fValue) // FUNCTION: SHH 0x10c4d460
{
	if (sPlugName == "Pitch")
		m_fPitch = fValue;
	else if (sPlugName == "PitchVarMax")
		m_fPitchMax = fValue;
	else if (sPlugName == "PitchVarMin")
		m_fPitchMin = fValue;
	else
		StdAudioProcess::SetPlugControlVariable(sPlugName, fValue);
}


// Serializes the pitch and the limits of its random variation, whether or not they have their default values.
void StdAudio::StdAudioPitchShifter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4d530 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Pitch", m_fPitch);
	f.XML_Attr("PitchVarMax", m_fPitchMax);
	f.XML_Attr("PitchVarMin", m_fPitchMin);
}

// Serializes the pitch and its variation limits. Text output leaves out settings that are still 0.
void StdAudio::StdAudioPitchShifter::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4d590 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_fPitch != DefaultPitch)
		f.XML_Attr("Pitch", m_fPitch);
	if (bReadOrBinary || m_fPitchMin != DefaultPitchMin)
		f.XML_Attr("PitchVarMin", m_fPitchMin);
	if (bReadOrBinary || m_fPitchMax != DefaultPitchMax)
		f.XML_Attr("PitchVarMax", m_fPitchMax);
}



// Loads the pitch and its variation limits from three packed floats. Returns the number of bytes read.
long StdAudio::StdAudioPitchShifter::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c4d6b0
{

	const float* pValues = reinterpret_cast<const float*>(pProperties);
	m_fPitch = pValues[0];
	m_fPitchMin = pValues[1];
	m_fPitchMax = pValues[2];
	return 3 * sizeof(float);
}
// Writes the three pitch settings as packed floats, byte-swapped if asked, and returns the bytes written.
long StdAudio::StdAudioPitchShifter::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c4d6f0
{
	float* pValues = reinterpret_cast<float*>(pProperties);
	pValues[0] = m_fPitch;
	pValues[1] = m_fPitchMin;
	pValues[2] = m_fPitchMax;
	if (bSwapEndian)
	{
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pValues));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 1));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 2));
	}
	return 3 * sizeof(float);
}






// Compiler-generated in this object:
// FUNCTION: SHH 0x10c4dd30 ??_GStdAudioPitchShifter@StdAudio@@UAEPAXI@Z
