#ifndef STDAUDIOSPEAKERPCWIN32_H
#define STDAUDIOSPEAKERPCWIN32_H

#define _WIN32_DCOM
#include <xaudio2.h>
#include "../Common/StdAudioSpeaker.h"
#include "../Common/StdAudioMemory.h"
#include "../../../Standard/StdMalloc.h"

namespace StdAudio
{
// GLOBAL: SHH 0x11b7d5a0
extern unsigned int s_nXAudioAcquisitions[9];
// GLOBAL: SHH 0x11b7d5c4
extern unsigned int s_nXAudioReleases[9];

struct StdAudioXAudioBuffer
{
	StdAudioXAudioBuffer() // FUNCTION: SHH 0x10c7f000
	{
		StdAudioMemory::Memset(&m_Buffer, 0, sizeof(XAUDIO2_BUFFER));
		m_pfData = static_cast<float*>(StdMalloc(0x10000));
		StdAudioMemory::Memset(m_pfData, 0, 0x10000);
		m_Buffer.pAudioData = reinterpret_cast<const BYTE*>(m_pfData);
		m_Buffer.AudioBytes = 0x10000;
		m_Buffer.pContext = this;
		m_bInUse.Set(false);
	}
	~StdAudioXAudioBuffer() // FUNCTION: SHH 0x10c7f0e0
	{
		StdFree(m_pfData);
	}
	StdAudioSafeBool m_bInUse;
	unsigned int m_nChannels;
	XAUDIO2_BUFFER m_Buffer;
	float* m_pfData;
};

struct StdAudioXAudioBufferManager
{
	~StdAudioXAudioBufferManager() {} // FUNCTION: SHH 0x10c7f110
	StdAudioXAudioBuffer* GetBuffer(unsigned int nChannels) // FUNCTION: SHH 0x10c7f320
	{
		for (unsigned int i = 0; i < 128; ++i)
		{
			if (!m_Buffers[i].m_bInUse.Get())
			{
				m_Buffers[i].m_bInUse.Set(true);
				s_nXAudioAcquisitions[nChannels]++;
				return &m_Buffers[i];
			}
		}
		return 0;
	}
	StdAudioXAudioBuffer m_Buffers[128];
};

struct StdAudioSpeakerPCWin32VoiceCallback : public IXAudio2VoiceCallback
{
	~StdAudioSpeakerPCWin32VoiceCallback() {} // FUNCTION: SHH 0x10c7f140
	virtual void STDMETHODCALLTYPE OnVoiceProcessingPassStart(UINT32 bytesRequired) {} // FUNCTION: SHH 0x10c7f180
	virtual void STDMETHODCALLTYPE OnVoiceProcessingPassEnd() {} // FUNCTION: SHH 0x10c7f170
	virtual void STDMETHODCALLTYPE OnStreamEnd() {} // FUNCTION: SHH 0x10c7f160
	virtual void STDMETHODCALLTYPE OnBufferStart(void* pBufferContext) {} // FUNCTION: SHH 0x10c7f190
	virtual void STDMETHODCALLTYPE OnBufferEnd(void* pBufferContext) // FUNCTION: SHH 0x10c7f1a0
	{
		StdAudioXAudioBuffer* pBuffer = static_cast<StdAudioXAudioBuffer*>(pBufferContext);
		pBuffer->m_bInUse.Set(false);
		s_nXAudioReleases[pBuffer->m_nChannels]++;
	}
	virtual void STDMETHODCALLTYPE OnLoopEnd(void* pBufferContext) {} // FUNCTION: SHH 0x10c7f1f0
	virtual void STDMETHODCALLTYPE OnVoiceError(void* pBufferContext, HRESULT error) {} // FUNCTION: SHH 0x10c7f200
};

struct StdAudioSpeakerPCWin32 : public StdAudioSpeaker
{
	StdAudioSpeakerPCWin32();
	virtual ~StdAudioSpeakerPCWin32();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c7f210
	static const char* XML_GetName() { return "StdAudioSpeakerPCWin32"; }
	virtual unsigned int GetPreferredChannels() const;
	virtual unsigned int GetHunger();
	virtual SA_ERROR Heartbeat(const double& timeToWork);
protected:
	SA_ERROR SetupXAudio();
	bool HandleXAudioSkip();
	SA_ERROR TeardownXAudio();
	virtual SA_ERROR HeartbeatPatch(const double& timeToWork, StdAudioPatchFloat* pPatch, unsigned int nChannels);
	IXAudio2* m_pXAudio2;
	IXAudio2MasteringVoice* m_pMasteringVoice;
	IXAudio2SourceVoice* m_pSourceVoices[8];
	StdAudioXAudioBufferManager m_BufferManager;
	StdAudioSpeakerPCWin32VoiceCallback m_VoiceCallback;
	XAUDIO2_DEVICE_DETAILS m_DeviceDetails;
	// June 2008 XAudio2 XAUDIO2_PERFORMANCE_DATA (0x3c bytes; newer SDK header is 0x40).
	unsigned int unk1EFC[8];
	unsigned int m_nGlitchesSinceEngineStarted;
	unsigned int unk1F20[6];
	unsigned int m_nActualChannels;
	unsigned int m_nOutstandingBuffers;
	unsigned int m_nLastGlitchCount;
	unsigned int m_nSkipCount;
	bool m_bInitialized;
};
}

#endif
