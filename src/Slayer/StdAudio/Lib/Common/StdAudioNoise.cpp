#include "../../StdAudioGenerator.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioMath.h"















StdAudio::SA_ERROR StdAudio::StdAudioNoise::Heartbeat(const double& timeToWork) // STUB: SHH 0x10c486f0
{ // Byte-exact, but only with the two unused copies below (nActualSamplesOriginal, pfNoiseOriginal), which exist to reproduce two stack stores: the original source for them is open.
	unsigned int nRequestedSamples = DetermineFramesToProcess(timeToWork);
	if (!m_ppOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(m_ppOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;

	float* pfNoise;
	unsigned int nActualSamples;
	m_ppOutput->AcquireInputBuffer(nRequestedSamples, &pfNoise, nActualSamples);
	// The PC build retains both copies after the buffer acquisition.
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
