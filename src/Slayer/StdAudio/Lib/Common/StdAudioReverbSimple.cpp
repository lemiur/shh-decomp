#include "../../StdAudioEffect.h"
#include "../../StdAudioBuffer.h"

namespace
{
// Inferred name for the default wet mix stored with the reverb implementation.
const float s_DefaultWetness = 0.2f;
}



















StdAudio::StdAudioReverbSimple::StdAudioReverbSimple() // STUB: SHH 0x10c5a110
{ // The delay-line allocation still differs in its exception frame.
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





StdAudio::SA_ERROR StdAudio::StdAudioReverbSimple::SetDelayLineLength(int nDelayLineLength) // STUB: SHH 0x10c5a2e0
{ // The lock and resize sequence still differs in its stack frame.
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

// StdAudio::SA_ERROR StdAudio::StdAudioReverbSimple::Heartbeat(const double& timeToWork) // STUB: SHH 0x10c5a3f0
// The delay-line render needs the original sample loop and buffer release paths.
















































































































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











// void StdAudio::StdAudioReverbSimple::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10c5a920
// The serializer needs the Standard XML formatter and field layout.









// void StdAudio::StdAudioReverbSimple::SerializeProperties(TXMLPropertyFormatter& f) // STUB: SHH 0x10c5a9b0
// The property serializer needs the Standard XML formatter and field layout.












long StdAudio::StdAudioReverbSimple::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c5aad0
{
	const unsigned int* pDelayLineLength = reinterpret_cast<const unsigned int*>(pProperties);
	const float* pWetness = reinterpret_cast<const float*>(pDelayLineLength + 1);
	m_nDelayLineLength = *pDelayLineLength;
	m_fWetness = *pWetness;
	SetDelayLineLength(m_nDelayLineLength);
	return sizeof(m_nDelayLineLength) + sizeof(m_fWetness);
}


#define SA_SWAP_PROPERTY_ENDIAN(pBytes) \
	{ \
		char c = (pBytes)[0]; \
		(pBytes)[0] = (pBytes)[3]; \
		(pBytes)[3] = c; \
		c = (pBytes)[1]; \
		(pBytes)[1] = (pBytes)[2]; \
		(pBytes)[2] = c; \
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

#undef SA_SWAP_PROPERTY_ENDIAN



// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5b020 ??_EStdAudioReverbSimple@StdAudio@@UAEPAXI@Z
