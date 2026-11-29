// flags: /Oi
#include "../../StdAudioEffect.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioMath.h"
#include <math.h>

















StdAudio::StdAudioPitchGainStripped::StdAudioPitchGainStripped() // FUNCTION: SHH 0x10c4c510
{
	m_Type = SA_ITEM_PITCH_GAIN;
	m_Size = sizeof(StdAudioPitchGainStripped);
}

StdAudio::StdAudioPitchGainStripped::~StdAudioPitchGainStripped() // FUNCTION: SHH 0x10c4c550
{
}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::PollControlPatches() // FUNCTION: SHH 0x10c4c570
{
	float fOriginalPitch = m_fPitch;
	float fOriginalVolume = m_fVolume;

	m_fPitchStart = StdAudioMath::SemitonesToRatio(m_fPitch + m_fRandomPitchMod);
	m_fPitchEnd = m_fPitch == fOriginalPitch
		? m_fPitchStart
		: StdAudioMath::SemitonesToRatio(m_fPitch + m_fRandomPitchMod);

	m_fVolumeStart = m_fVolumeScalar * StdAudioMath::DecibelsToVoltage(m_fVolume + m_fRandomVolMod);
	m_fVolumeEnd = m_fVolume == fOriginalVolume
		? m_fVolumeStart
		: m_fVolumeScalar * StdAudioMath::DecibelsToVoltage(m_fVolume + m_fRandomVolMod);
	return SA_ERROR_OK;
}





















StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::Attach() // FUNCTION: SHH 0x10c4c730
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfInput->AddReader(m_Id);
	m_ppfInput->SetOutputAlignment(1);
	m_ppfInput->Resize(2048);
	return StdAudioPipe::Attach();
}
















StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::CreatePatches() // FUNCTION: SHH 0x10c4c7d0
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;
	return SA_ERROR_OK;



}

StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::CreatePlugs() // FUNCTION: SHH 0x10c4c810
{
	return StdAudioPipe::CreatePlugs();
}

void StdAudio::StdAudioPitchGainStripped::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4c830
{
	StdAudioPitchGain::XML_Serialize(f);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10c4c940 ??_GStdAudioPitchGainStripped@StdAudio@@UAEPAXI@Z
