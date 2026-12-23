#include "../../StdAudioGenerator.h"
#include "StdAudioPatch.h"
#include "../../StdAudioMath.h"
#include "../../StdAudioFilter.h"













// Adds white noise to the output patch. The random samples lie between -2 and 0, not around zero.
StdAudio::SA_ERROR StdAudio::StdAudioNoise::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c486f0
{
	unsigned int nRequestedSamples = DetermineFramesToProcess(timeToWork);
	if (!m_ppOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(m_ppOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;

	float* pfNoise;
	unsigned int nActualSamples;
	m_ppOutput->AcquireInputBuffer(nRequestedSamples, &pfNoise, nActualSamples);
	// Unused: retail keeps both stores.
	unsigned int nActualSamplesOriginal = nActualSamples;
	float* pfNoiseOriginal = pfNoise;
	while (nActualSamples--)
	{
		*pfNoise += StdAudioMath::RandomFloat();
		pfNoise++;
	}
	m_ppOutput->ReleaseInputBuffer();
	m_ppOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);
















}
