#ifndef STDAUDIODECODER_H
#define STDAUDIODECODER_H

#include "StdAudioPipe.h"

namespace StdAudio { struct StdAudioPatchByte; }
namespace StdAudio { struct StdAudioPlayer; }

namespace StdAudio
{
struct StdAudioDecoder : public StdAudioPipe
{
	StdAudioDecoder();

	virtual ~StdAudioDecoder();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	StdAudioPatchByte* m_pbInput;
	StdAudioPatchFloat* m_pfOutput;
	StdAudioPlayer* m_pParentPlayer;
	virtual SA_ERROR GiveUp();
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR KickInputPatch();
	virtual unsigned int GetSourceLength();
	virtual double GetOffset();
	virtual double GetLength();
	virtual bool IsPlaying();
	virtual bool IsPrerolling();
	virtual bool IsPaused();
	virtual bool IsStopped();
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual bool DoesProduceSound();
	StdAudioSafeBool m_bZombie;
	unsigned int m_nBytesProcessed;
	unsigned int m_nBytesInSource;
	double m_tLength;
	double m_tOffset;



};
}

#endif
