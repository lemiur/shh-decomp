
#include "../../StdAudioEffect.h"
#include "StdAudioPatch.h"
#include "../../StdAudioMath.h"
#include <math.h>
















// Starts as a pitch and gain effect whose settings cannot be driven through control plugs.
StdAudio::StdAudioPitchGainStripped::StdAudioPitchGainStripped() // FUNCTION: SHH 0x10c4c510
{
	m_Type = SA_ITEM_PITCH_GAIN;
	m_Size = sizeof(StdAudioPitchGainStripped);
}
// Nothing to release beyond the members.
StdAudio::StdAudioPitchGainStripped::~StdAudioPitchGainStripped() // FUNCTION: SHH 0x10c4c550
{
}
// Works out pitch and volume for the next block. Nothing is polled, so they stay constant within a block.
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



















// Caches only the input patch, registers as its reader and gives it room for 2048 samples. Fails without an
// input patch.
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















// Creates the input patch only; the control patches of the full effect are left out.
StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::CreatePatches() // FUNCTION: SHH 0x10c4c7d0
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;
	return SA_ERROR_OK;



}
// Creates the input and output plugs only, without the control plugs of the full effect.
StdAudio::SA_ERROR StdAudio::StdAudioPitchGainStripped::CreatePlugs() // FUNCTION: SHH 0x10c4c810
{
	return StdAudioPipe::CreatePlugs();
}
// Serializes the same pitch and volume settings as the full effect.
void StdAudio::StdAudioPitchGainStripped::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4c830
{
	StdAudioPitchGain::XML_Serialize(f);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10c4c940 ??_GStdAudioPitchGainStripped@StdAudio@@UAEPAXI@Z
