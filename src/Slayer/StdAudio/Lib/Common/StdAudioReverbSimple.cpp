#include "../../StdAudioEffect.h"
#include "../../StdAudioBuffer.h"
#include "StdAudioProperty.h"
namespace
{
// Inferred name for the default wet mix stored with the reverb implementation.
const float s_DefaultWetness = 0.2f;
}
#include <TXMLPropertyFormatter.hpp>
#include "../../StdAudioPatch.h"


















StdAudio::StdAudioReverbSimple::StdAudioReverbSimple() // FUNCTION: SHH 0x10c5a110
{
	m_fWetness = s_DefaultWetness;
	m_ppfWetness = 0;
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_Type = SA_ITEM_REVERB_SIMPLE;
	m_Size = sizeof(StdAudioReverbSimple);
	m_nDelayLineLength = 593;
	m_pbfDelayLine = new StdAudioBuffer<float>;
	StdAudioReverbSimple::SetDelayLineLength(m_nDelayLineLength);
}












StdAudio::StdAudioReverbSimple::~StdAudioReverbSimple() // FUNCTION: SHH 0x10c5a200
{
	if (m_pbfDelayLine)
		delete m_pbfDelayLine;
}





StdAudio::SA_ERROR StdAudio::StdAudioReverbSimple::SetDelayLineLength(int nDelayLineLength) // FUNCTION: SHH 0x10c5a2e0
{
	// BUG: the original leaves the item locked after resizing its delay line.
	Lock();
	if (m_pbfDelayLine)
		m_pbfDelayLine->Resize(nDelayLineLength);
	m_nDelayLineLength = nDelayLineLength;
	return SA_ERROR_OK;


}

int StdAudio::StdAudioReverbSimple::GetDelayLineLength() // FUNCTION: SHH 0x10c5a320
{
	return m_nDelayLineLength;
}

StdAudio::SA_ERROR StdAudio::StdAudioReverbSimple::Attach() // FUNCTION: SHH 0x10c5a340
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfWetness = CacheInputPatch<StdAudioPatchFloat>("Wetness");
	return StdAudioPipe::Attach();
}








StdAudio::SA_ERROR StdAudio::StdAudioReverbSimple::Detach() // FUNCTION: SHH 0x10c5a3c0
{
	m_ppfWetness = 0;
	m_ppfInput = 0;
	return StdAudioPipe::Detach();
}

StdAudio::SA_ERROR StdAudio::StdAudioReverbSimple::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c5a3f0
{
	unsigned int nRequestedSamples = DetermineFramesToProcess(timeToWork);
	if (!m_ppOutput || !m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;

	if (IsError(m_ppOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;

	float* pfInput;
	float* pfOutput;
	unsigned int nActualSamples;
	m_ppOutput->AcquireInputBuffer(nRequestedSamples, &pfOutput, nActualSamples);
	if (!nActualSamples)
	{
		m_ppOutput->ReleaseInputBuffer();
		m_ppOutput->Unlock();
		return SA_INFORMATION_PATCH_FULL;
	}

	if (IsError(m_ppfInput->Lock()))
	{
		m_ppOutput->ReleaseInputBuffer();
		m_ppOutput->Unlock();
		return SA_ERROR_CANNOT_LOCK;
	}

	unsigned int nActualInputSamples;
	m_ppfInput->AcquireOutputBuffer(nActualSamples, &pfInput, nActualInputSamples);
	if (!nActualInputSamples)
	{
		m_ppfInput->ReleaseOutputBuffer();
		m_ppfInput->Unlock();
		m_ppOutput->ReleaseInputBuffer();
		m_ppOutput->Unlock();
		return SA_ERROR_PATCH_EMPTY;
	}

	float fWetEnd = m_fWetness;
	float fWetStart = fWetEnd;
	if (m_ppfWetness)
	{
		m_ppfWetness->Lock();
		float* pfWetnessPatch;
		unsigned int nActualWetnessSamples;
		m_ppfWetness->AcquireOutputBuffer(0x30000, &pfWetnessPatch, nActualWetnessSamples);
		if (nActualWetnessSamples)
		{
			fWetStart = pfWetnessPatch[0];
			fWetEnd = pfWetnessPatch[nActualWetnessSamples - 1];
			m_fWetness = fWetEnd;
		}
		m_ppfWetness->ReleaseOutputBuffer();
		m_ppfWetness->Unlock();
	}

	float* pfOutputOriginal;
	float fWetAccel;
	if (fWetStart != fWetEnd)
		fWetAccel = (fWetEnd - fWetStart) / nActualSamples;
	else
		fWetAccel = 0.0f;

	float fWetness = fWetStart;
	unsigned int nActualSamplesOriginal = nActualInputSamples;
	pfOutputOriginal = pfOutput;
	while (nActualInputSamples--)
	{
		++m_nCurrentDelaySource;
		if (m_nCurrentDelaySource >= m_pbfDelayLine->Length())
			m_nCurrentDelaySource = 0;

		*pfOutput++ += m_pbfDelayLine->Begin()[m_nCurrentDelaySource] + *pfInput;
		m_pbfDelayLine->Begin()[m_nCurrentDelaySource] = *pfInput++ + m_pbfDelayLine->Begin()[m_nCurrentDelaySource] * fWetness;
		fWetness += fWetAccel;
		if (fWetness > 1.0)
			fWetness = 1.0f;
		if (fWetness < 0.0)
			fWetness = 0.0f;
	}

	m_ppOutput->ReleaseInputBuffer();
	m_ppOutput->Unlock();
	m_ppfInput->ReleaseOutputBuffer();
	m_ppfInput->Unlock();

	return StdAudioProcess::Heartbeat(timeToWork);
}
















































































































StdAudio::SA_ERROR StdAudio::StdAudioReverbSimple::CreatePatches() // FUNCTION: SHH 0x10c5a830
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;
	m_ppfWetness = ProvideInputPatch("Wetness");
	if (IsError(m_ppfWetness))
		return error;
	return SA_ERROR_OK;
}













StdAudio::SA_ERROR StdAudio::StdAudioReverbSimple::CreatePlugs() // FUNCTION: SHH 0x10c5a8b0
{
	SA_ERROR error = StdAudioPipe::CreatePlugs();
	if (IsError(error))
		return error;
	if (IsError(ProvideInputPlug("Wetness")))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;
}











void StdAudio::StdAudioReverbSimple::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5a920 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("DelayLineLength", m_nDelayLineLength);
	f.XML_Attr("Wetness", m_fWetness);
	if (f.XML_IsReading())
		SetDelayLineLength(m_nDelayLineLength);
}



void StdAudio::StdAudioReverbSimple::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5a9b0 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_nDelayLineLength != 593)
		f.XML_Attr("DelayLineLength", m_nDelayLineLength);
	if (bReadOrBinary || m_fWetness != s_DefaultWetness)
		f.XML_Attr("Wetness", m_fWetness);
	if (f.XML_IsReading())
		SetDelayLineLength(m_nDelayLineLength);
}




long StdAudio::StdAudioReverbSimple::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c5aad0
{
	const unsigned int* pDelayLineLength = reinterpret_cast<const unsigned int*>(pProperties);
	const float* pWetness = reinterpret_cast<const float*>(pDelayLineLength + 1);
	m_nDelayLineLength = *pDelayLineLength;
	m_fWetness = *pWetness;
	SetDelayLineLength(m_nDelayLineLength);
	return sizeof(m_nDelayLineLength) + sizeof(m_fWetness);
}












long StdAudio::StdAudioReverbSimple::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c5ab20
{
	unsigned long* pDelayLength = reinterpret_cast<unsigned long*>(pProperties);
	float* pWetness = reinterpret_cast<float*>(pDelayLength + 1);

	*pDelayLength = m_nDelayLineLength;
	*pWetness = m_fWetness;

	if (bSwapEndian)
	{
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pDelayLength));
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pWetness));
	}

	return sizeof(*pDelayLength) + sizeof(*pWetness);
}





// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5b020 ??_EStdAudioReverbSimple@StdAudio@@UAEPAXI@Z
