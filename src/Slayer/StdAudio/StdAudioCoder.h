#ifndef STDAUDIOCODER_H
#define STDAUDIOCODER_H

#include "Lib/Common/StdAudioDecoder.h"
#include "Lib/Common/StdAudioObject.h"

struct TTrivialMemoryPool;

namespace StdAudio
{
struct OggVorbis_File;

struct StdAudioChunkHeader
{
	unsigned long id;
	unsigned long size;
};

struct StdAudioChunk : public StdAudioObject
{
	StdAudioChunkHeader chunk;
	union
	{
		StdAudioChunk* pchParent;
		char data;
	};
	unsigned int nOffset;
};

struct StdAudioChunkFmt
{
	short wFormatTag;
	unsigned short wChannels;
	unsigned long dwSamplesPerSec;
	unsigned long dwAvgBytesPerSec;
	unsigned short wBlockAlign;
	unsigned short wBitsPerSample;
};

template <class T>
void LittleEndianToLocal(T& thingToConvert)
{
	// The PC stores these values in little-endian order.
}

unsigned int StdAudioDecoderOGGCallbackRead(void* ptr, unsigned int size, unsigned int count, void* stream);
int StdAudioDecoderOGGCallbackFseek(void* stream, __int64 offset, int origin);
int StdAudioDecoderOGGCallbackFclose(void* stream);
long StdAudioDecoderOGGCallbackFtell(void* stream);


struct StdAudioDecoderWAV : public StdAudioDecoder
{
	StdAudioDecoderWAV();
	virtual ~StdAudioDecoderWAV();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c36a50
	static const char* XML_GetName() { return "StdAudioDecoderWAV"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	StdAudioChunkFmt m_Fmt;
	StdAudioChunk* m_pchCurrent;
	unsigned int m_nChunkDepth;
	unsigned int m_nBytesProcessed;
	bool m_bExpectHeader;
	bool m_bHeartbeatDone;
protected:
	virtual SA_ERROR GetChunkHeader();
	virtual SA_ERROR GetRIFFPayload();
	virtual SA_ERROR GetFmtPayload();
	virtual SA_ERROR GetDataPayload(const double& timeToWork);
	virtual SA_ERROR GetJunkPayload();
	virtual SA_ERROR ForceGetInput(void** ppThingToLoad, unsigned int sizeInBytes);
	virtual SA_ERROR Reset();
	void ReleaseChunks();
};

struct StdAudioDecoderOGG : public StdAudioDecoder
{
	StdAudioDecoderOGG();
	virtual ~StdAudioDecoderOGG();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c34dd0
	static const char* XML_GetName() { return "StdAudioDecoderOGG"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual SA_ERROR ReleasePatches();
	virtual double GetOffset();
	virtual double GetLength();
	virtual bool IsPlaying();
	virtual bool IsPrerolling();
	virtual bool IsPaused();
	virtual bool IsStopped();
	char* m_pbCurrentInput;
	unsigned int m_nActualInputSamples;
	static SA_ERROR ReleaseAllMemoryPools();
protected:
	virtual SA_ERROR Reset();
	SA_ERROR CheckType();
	SA_ERROR AcquireMemoryPool();
	SA_ERROR ReleaseMemoryPool();
	SA_ERROR ValidateOggVorbisOpen(unsigned int eResult);
	SA_ERROR ValidateOggVorbisRead(unsigned int nBytesDecoded);
	OggVorbis_File* m_pVorbisFile;
	bool m_bIsOpening;
	short* m_pVorbisBuffer;
	TTrivialMemoryPool* m_pMemoryPool;
	unsigned int m_nDelayedHeartbeats;
};

struct StdAudioDecoderXMA : public StdAudioDecoder
{
	StdAudioDecoderXMA() {}
	virtual ~StdAudioDecoderXMA() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioDecoderXMA"; }
};
}

#endif
