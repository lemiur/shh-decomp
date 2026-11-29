#ifndef STDAUDIOPOSITIONERBASE_H
#define STDAUDIOPOSITIONERBASE_H

#include "../../StdAudioEffect.h"
#include "../../StdAudioError.h"

namespace StdAudio { struct StdAudioSpeaker; }

namespace StdAudio
{
struct StdAudioPositionerBase : public StdAudioEffect
{
	StdAudioPositionerBase();
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CheckImpedance();
	virtual SA_ERROR CreatePatches();
	virtual SA_ERROR CreatePlugs();
	virtual unsigned int CalculateRequestedOutputSamples(const double& timeToWork);
	virtual unsigned int CalculateRequestedInputSamples(unsigned int nActualOutputSamples);
	virtual SA_ERROR GetEffectRatio(unsigned int& nDividend, unsigned int& nDivisor);
	virtual SA_ERROR DetermineOutputChannels();
	virtual bool GetLowFrequencyEffectChannel();
	virtual SA_ERROR SetLowFrequencyEffectChannel(bool bIsLowFrequencyEffectChannel);
protected:
	virtual void Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual void RenderMono(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual void RenderLowFrequencyEffect(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual void RenderStereo(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual void RenderGeneric(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	float m_fScale[8];
	unsigned int unk7C;
	unsigned int m_nChannels;
	bool m_bLowFrequencyEffectChannel;
	StdAudioSpeaker* m_pSpeaker;
};
}

#endif
