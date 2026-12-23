#include "../../StdAudioEffect.h"
#include "../../StdAudioEvent.h"
#include "StdAudioPatch.h"
#include "StdAudioProperty.h"
#include "StdAudioDebug.h"
#include <TXMLPropertyFormatter.hpp>
namespace
{
// Inferred names for the filter defaults and the XML enumeration table.
const float s_DefaultFrequency = 0.85f;
const float s_DefaultQ = 0.5f;
static const char* s_FilterTypeNames[] = { "LowPass", "BandPass", "HighPass", "Notch", 0 };
}


















// Starts as a band-pass filter with a frequency of 0.85 and a Q of 0.5.
StdAudio::StdAudioStateVariableFilter::StdAudioStateVariableFilter() // FUNCTION: SHH 0x10c5e720
{
	m_fLow = 0.0f;
	m_fBand = 0.0f;
	m_fHigh = 0.0f;
	m_fNotch = 0.0f;
	m_fFrequency = s_DefaultFrequency;
	m_fQ = s_DefaultQ;
	m_fDelay1 = 0.0f;
	m_fDelay2 = 0.0f;
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_ppfFrequency = 0;
	m_ppfQ = 0;
	m_Type = SA_ITEM_STATE_VARIABLE_FILTER;
	m_FilterType = FilterType_Band;
	m_Size = sizeof(StdAudioStateVariableFilter);
}
// Nothing to release beyond the members.
StdAudio::StdAudioStateVariableFilter::~StdAudioStateVariableFilter() // FUNCTION: SHH 0x10c5e830
{
}
// Reads the control plugs, limits the frequency to 0 to 1 and raises a Q below 0.5 to 0.5.
StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::PollControlPatches() // FUNCTION: SHH 0x10c5e8a0
{
	PollControlPatch(m_ppfFrequency, m_fFrequency);
	PollControlPatch(m_ppfQ, m_fQ);

	if (m_fFrequency > 1.0)
		m_fFrequency = 1.0f;

	if (m_fFrequency < 0.0)
		m_fFrequency = 0.0f;

	if (m_fQ < 0.5)
		m_fQ = 0.5f;

	return SA_ERROR_OK;
}
// Caches the input patch and the control patches for frequency and Q. Fails without an input patch.
StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::Attach() // FUNCTION: SHH 0x10c5e980
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfFrequency = CacheInputPatch<StdAudioPatchFloat>("Frequency");
	m_ppfQ = CacheInputPatch<StdAudioPatchFloat>("Q");
	return StdAudioPipe::Attach();
}
// Forgets the input and control patches and detaches the pipe.
StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::Detach() // FUNCTION: SHH 0x10c5ea20
{
	m_ppfFrequency = 0;
	m_ppfQ = 0;
	m_ppfInput = 0;
	return StdAudioPipe::Detach();
}
// Clears the filter's memory at every start, so that the previous sound does not leak into the new one.
StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c5ea60
{
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_START:
			m_fDelay1 = 0.0f;
			m_fDelay2 = 0.0f;
			break;
	}

	return StdAudioEffect::ProcessEvent(pCurrentEvent);

}

// Needs exactly as many input samples as there is room in the output.
unsigned int StdAudio::StdAudioStateVariableFilter::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c5eac0
{
	return nActualOutputSamples;
}

// Filters the input and adds the low-pass, band-pass, high-pass or notch result to the output.
void StdAudio::StdAudioStateVariableFilter::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c5ead0
{
	while (nActualInputSamples)
	{
		m_fLow = m_fDelay2 + m_fFrequency * m_fDelay1;
		m_fHigh = *pfInput - m_fLow - m_fQ * m_fDelay1;
		++pfInput;
		m_fBand = m_fFrequency * m_fHigh + m_fDelay1;
		m_fNotch = m_fHigh + m_fLow;
		m_fDelay1 = m_fBand;
		m_fDelay2 = m_fLow;
		if (IsError(m_fDelay1))
			m_fDelay1 = 0.0f;
		if (IsError(m_fDelay2))
			m_fDelay2 = 0.0f;
		switch (m_FilterType)
		{
			case FilterType_High:
				*pfOutput += m_fHigh;
				++pfOutput;
				break;
			case FilterType_Low:
				*pfOutput += m_fLow;
				++pfOutput;
				break;
			case FilterType_Band:
				*pfOutput += m_fBand;
				++pfOutput;
				break;
			case FilterType_Notch:
				*pfOutput += m_fNotch;
				++pfOutput;
				break;
			default: STDAUDIO_DEBUG("Unknown filter type");
				break;
		}

		--nActualInputSamples;
		--nActualOutputSamples;
	}
}
// Creates the input patch and the control patches for frequency and Q.
StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::CreatePatches() // FUNCTION: SHH 0x10c5edc0
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;

	m_ppfFrequency = ProvideInputPatch("Frequency");
	if (IsError(m_ppfFrequency))
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfQ = ProvideInputPatch("Q");
	if (IsError(m_ppfQ))
		return SA_ERROR_CANNOT_ATTACH;

	return SA_ERROR_OK;



}
// Adds control plugs for frequency and Q to the usual plugs.
StdAudio::SA_ERROR StdAudio::StdAudioStateVariableFilter::CreatePlugs() // FUNCTION: SHH 0x10c5ee90
{
	SA_ERROR error = StdAudioPipe::CreatePlugs();
	if (IsError(error))
		return error;

	if (IsError(ProvideInputPlug("Frequency")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Q")))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;



}
// Returns the frequency or Q behind the named plug, or 0 for an unknown name.
float StdAudio::StdAudioStateVariableFilter::GetPlugControlVariable(StdAudio::StdAudioString plugName) const // FUNCTION: SHH 0x10c5ef40
{
	if (plugName == "Frequency")
		return m_fFrequency;
	else if (plugName == "Q")
		return m_fQ;

	return StdAudioProcess::GetPlugControlVariable(plugName);
}
// Sets the frequency or Q behind the named plug; an unknown name is only reported.
void StdAudio::StdAudioStateVariableFilter::SetPlugControlVariable(StdAudio::StdAudioString plugName, float fValue) // FUNCTION: SHH 0x10c5f020
{
	if (plugName == "Frequency")
		m_fFrequency = fValue;
	else if (plugName == "Q")
		m_fQ = fValue;
	else
		StdAudioProcess::SetPlugControlVariable(plugName, fValue);
}
// Serializes the frequency, the Q and the filter type.
void StdAudio::StdAudioStateVariableFilter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5f0e0 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Frequency", m_fFrequency);
	f.XML_Attr("Q", m_fQ);
	f.XML_EnumAttr("FilterType", reinterpret_cast<unsigned int&>(m_FilterType), s_FilterTypeNames);
}
// Serializes frequency, Q and filter type. Text output leaves out settings that have their default.
void StdAudio::StdAudioStateVariableFilter::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5f150 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_fFrequency != s_DefaultFrequency)
		f.XML_Attr("Frequency", m_fFrequency);
	if (bReadOrBinary || m_fQ != s_DefaultQ)
		f.XML_Attr("Q", m_fQ);
	if (bReadOrBinary || m_FilterType != FilterType_Band)
		f.XML_EnumAttr("FilterType", reinterpret_cast<unsigned int&>(m_FilterType), s_FilterTypeNames);
}


// Loads the frequency, the Q and the filter type from packed data. Returns the number of bytes read.
long StdAudio::StdAudioStateVariableFilter::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c5f270
{

	const float* pValues = reinterpret_cast<const float*>(pProperties);
	m_fFrequency = pValues[0];
	m_fQ = pValues[1];
	m_FilterType = reinterpret_cast<const FilterType*>(pProperties)[2];
	return 2 * sizeof(float) + sizeof(FilterType);
}
// Writes frequency, Q and filter type as packed data, byte-swapped if asked, and returns the byte count.
long StdAudio::StdAudioStateVariableFilter::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c5f2c0
{
	float* pValues = reinterpret_cast<float*>(pProperties);
	pValues[0] = m_fFrequency;
	pValues[1] = m_fQ;
	FilterType* pFilterType = reinterpret_cast<FilterType*>(pValues + 2);
	*pFilterType = m_FilterType;

	if (bSwapEndian)
	{
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pValues));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 1));
		SwapPropertyEndian(reinterpret_cast<char*>(pFilterType));
	}

	return 2 * sizeof(float) + sizeof(FilterType);

}
// Chooses which result the filter outputs: low-pass, band-pass, high-pass or notch.
void StdAudio::StdAudioStateVariableFilter::SetFilterType(StdAudio::StdAudioStateVariableFilter::FilterType FType) // FUNCTION: SHH 0x10c5f3d0
{
	m_FilterType = FType;
}
// Returns which result the filter outputs: low-pass, band-pass, high-pass or notch.
StdAudio::StdAudioStateVariableFilter::FilterType StdAudio::StdAudioStateVariableFilter::GetFilterType() const // FUNCTION: SHH 0x10c5f3f0
{
	return m_FilterType;
}

// Returns the names of the filter types, in the order of the enum and ended by a null pointer.
const char* const* StdAudio::StdAudioStateVariableFilter::GetFilterTypeNames() // FUNCTION: SHH 0x10c5f410
{
	return s_FilterTypeNames;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5f8f0 ??_EStdAudioStateVariableFilter@StdAudio@@UAEPAXI@Z
