#include "../../StdAudioPositioner.h"
#include <stdio.h>
#include <TXMLPropertyFormatter.hpp>















// Starts without control patches; each output channel gets a volume that is set by hand, not by position.
StdAudio::StdAudioPositionerManual::StdAudioPositionerManual() // FUNCTION: SHH 0x10c52910
{
	for (unsigned int i = 0; i < sizeof(m_ppfScale) / sizeof(m_ppfScale[0]); i++)
		m_ppfScale[i] = 0;
}
// Caches the control patch for the volume of each output channel, named "Scale0" and up.
StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::Attach() // FUNCTION: SHH 0x10c52960
{
	StdAudioString sPatchName;
	for (unsigned int t = 0; t < m_nChannels; t++)
	{
		sPatchName.Set(SA_STRINGS_SCALE[t]);
		m_ppfScale[t] = CacheInputPatch<StdAudioPatchFloat>(sPatchName);
		if (IsError(m_ppfScale[t]))
			return SA_ERROR_CANNOT_ATTACH;
	}
	return StdAudioPositionerBase::Attach();
}










// Forgets the volume control patches and detaches the positioner.
StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::Detach() // FUNCTION: SHH 0x10c52a60
{
	for (unsigned int i = 0; i < m_nChannels; i++)
		m_ppfScale[i] = 0;
	return StdAudioPositionerBase::Detach();
}

// Takes over the latest volume of each output channel from its control patch.
StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::PollControlPatches() // FUNCTION: SHH 0x10c52ab0
{
	for (unsigned int i = 0; i < m_nChannels; i++)
		PollControlPatch(m_ppfScale[i], m_fScale[i]);
	return SA_ERROR_OK;

}
// Creates the input patch and one volume control patch for each output channel.
StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::CreatePatches() // FUNCTION: SHH 0x10c52b10
{
	SA_ERROR eResult = StdAudioPositionerBase::CreatePatches();
	if (IsError(eResult))
		return eResult;
	for (int t = 0; t < m_nChannels; t++)
	{
		if (IsError(ProvideInputPatch(SA_STRINGS_SCALE[t])))
			return SA_ERROR_CANNOT_ATTACH;
	}
	return SA_ERROR_OK;
}















// Creates the usual plugs and one volume control plug for each output channel.
StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::CreatePlugs() // FUNCTION: SHH 0x10c52bb0
{
	SA_ERROR eResult = StdAudioPositionerBase::CreatePlugs();
	if (IsError(eResult))
		return eResult;
	for (int t = 0; t < m_nChannels; t++)
	{
		if (IsError(ProvideInputPlug(SA_STRINGS_SCALE[t])))
			return SA_ERROR_CANNOT_ATTACH;
	}
	return SA_ERROR_OK;
}
















// Sets the volume of one output channel. Fails if there is no such channel.
StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::Set(unsigned int nTrimmerIndex, float fNewValue) // FUNCTION: SHH 0x10c52c50
{
	if (nTrimmerIndex < 0 || nTrimmerIndex >= m_nChannels)
		return SA_ERROR_OUT_OF_RANGE;
	m_fScale[nTrimmerIndex] = fNewValue;
	return SA_ERROR_OK;

}

// Returns the volume of an output channel; for a bad index, SA_ERROR_OUT_OF_RANGE converted to a float.
float StdAudio::StdAudioPositionerManual::Get(unsigned int nTrimmerIndex) const // FUNCTION: SHH 0x10c52c90
{
	if (nTrimmerIndex < 0 || nTrimmerIndex >= m_nChannels)
		return static_cast<float>(SA_ERROR_OUT_OF_RANGE);
	return m_fScale[nTrimmerIndex];

}
// Serializes the volume of every output channel.
void StdAudio::StdAudioPositionerManual::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c52cd0 // Manual positioner XML name scopes still differ in their emitted frame.
{
	StdAudioProcess::XML_Serialize(f);
	for (unsigned int i = 0; i < m_nChannels; ++i)
		f.XML_Attr(SA_STRINGS_SCALE[i], m_fScale[i]);
}



// Writes the volume of every output channel; text output leaves out volumes of 1. When reading, the values are
// fetched but never stored in the positioner.
void StdAudio::StdAudioPositionerManual::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c52d40
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	TString sScaleName;
	for (unsigned int i = 0; i < m_nChannels; ++i)
	{
		float fScale = m_fScale[i];
		if (bReadOrBinary || fScale != 1.0)
		{
			sScaleName.Set("Scale%d", i);
			f.XML_Attr(sScaleName.GetBufPtr(), fScale);
		}
	}
}




// Returns the volume of the output channel behind a plug named "Scale0", "Scale1" and so on. Other names give
// 0.
float StdAudio::StdAudioPositionerManual::GetPlugControlVariable(StdAudioString plugName) const // FUNCTION: SHH 0x10c52e70
{
	unsigned int nChannel;
	if (sscanf(*plugName, "Scale%d", &nChannel) == 1)
		return Get(nChannel);
	return StdAudioProcess::GetPlugControlVariable(plugName);
}






// Sets the volume of the output channel behind a plug named "Scale0", "Scale1" and so on. Other names are only
// reported.
void StdAudio::StdAudioPositionerManual::SetPlugControlVariable(StdAudio::StdAudioString plugName, float fValue) // FUNCTION: SHH 0x10c52f30
{
	unsigned int nChannel;
	if (sscanf(*plugName, "Scale%d", &nChannel) == 1)
		Set(nChannel, fValue);
	else
		StdAudioProcess::SetPlugControlVariable(plugName, fValue);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10c53320 ??_GStdAudioPositionerManual@StdAudio@@UAEPAXI@Z
