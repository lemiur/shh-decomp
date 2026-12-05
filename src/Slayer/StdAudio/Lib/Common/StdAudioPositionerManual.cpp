#include "../../StdAudioPositioner.h"
#include <stdio.h>
#include <TXMLPropertyFormatter.hpp>
















StdAudio::StdAudioPositionerManual::StdAudioPositionerManual() // FUNCTION: SHH 0x10c52910
{
	for (unsigned int i = 0; i < sizeof(m_ppfScale) / sizeof(m_ppfScale[0]); i++)
		m_ppfScale[i] = 0;
}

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











StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::Detach() // FUNCTION: SHH 0x10c52a60
{
	for (unsigned int i = 0; i < m_nChannels; i++)
		m_ppfScale[i] = 0;
	return StdAudioPositionerBase::Detach();
}


StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::PollControlPatches() // FUNCTION: SHH 0x10c52ab0
{
	for (unsigned int i = 0; i < m_nChannels; i++)
		PollControlPatch(m_ppfScale[i], m_fScale[i]);
	return SA_ERROR_OK;

}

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

















StdAudio::SA_ERROR StdAudio::StdAudioPositionerManual::Set(unsigned int nTrimmerIndex, float fNewValue) // FUNCTION: SHH 0x10c52c50
{
	if (nTrimmerIndex < 0 || nTrimmerIndex >= m_nChannels)
		return SA_ERROR_OUT_OF_RANGE;
	m_fScale[nTrimmerIndex] = fNewValue;
	return SA_ERROR_OK;

}


float StdAudio::StdAudioPositionerManual::Get(unsigned int nTrimmerIndex) const // FUNCTION: SHH 0x10c52c90
{
	if (nTrimmerIndex < 0 || nTrimmerIndex >= m_nChannels)
		return static_cast<float>(SA_ERROR_OUT_OF_RANGE);
	return m_fScale[nTrimmerIndex];

}

void StdAudio::StdAudioPositionerManual::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c52cd0 // Manual positioner XML name scopes still differ in their emitted frame.
{
	StdAudioProcess::XML_Serialize(f);
	for (unsigned int i = 0; i < m_nChannels; ++i)
		f.XML_Attr(SA_STRINGS_SCALE[i], m_fScale[i]);
}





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






float StdAudio::StdAudioPositionerManual::GetPlugControlVariable(StdAudioString plugName) const // FUNCTION: SHH 0x10c52e70
{
	unsigned int nChannel;
	if (sscanf(*plugName, "Scale%d", &nChannel) == 1)
		return Get(nChannel);
	return StdAudioProcess::GetPlugControlVariable(plugName);
}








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
