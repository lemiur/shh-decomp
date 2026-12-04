#include <xaudio2.h>

namespace StdAudio
{

struct StdAudioSpeakerPCWin32VoiceCallback : public IXAudio2VoiceCallback
{
	~StdAudioSpeakerPCWin32VoiceCallback();
	virtual void STDMETHODCALLTYPE OnVoiceProcessingPassStart(UINT32 bytesRequired);
	virtual void STDMETHODCALLTYPE OnVoiceProcessingPassEnd();
	virtual void STDMETHODCALLTYPE OnStreamEnd();
	virtual void STDMETHODCALLTYPE OnBufferStart(void* pBufferContext);
	virtual void STDMETHODCALLTYPE OnBufferEnd(void* pBufferContext);
	virtual void STDMETHODCALLTYPE OnLoopEnd(void* pBufferContext);
	virtual void STDMETHODCALLTYPE OnVoiceError(void* pBufferContext, HRESULT error);
};

StdAudioSpeakerPCWin32VoiceCallback::~StdAudioSpeakerPCWin32VoiceCallback() // FUNCTION: SHH 0x10c7f140
{
}

void STDMETHODCALLTYPE StdAudioSpeakerPCWin32VoiceCallback::OnStreamEnd() // FUNCTION: SHH 0x10c7f160
{
}

void STDMETHODCALLTYPE StdAudioSpeakerPCWin32VoiceCallback::OnVoiceProcessingPassEnd() // FUNCTION: SHH 0x10c7f170
{
}

void STDMETHODCALLTYPE StdAudioSpeakerPCWin32VoiceCallback::OnVoiceProcessingPassStart(UINT32 bytesRequired) // FUNCTION: SHH 0x10c7f180
{
}

void STDMETHODCALLTYPE StdAudioSpeakerPCWin32VoiceCallback::OnBufferStart(void* pBufferContext) // FUNCTION: SHH 0x10c7f190
{
}

// STUB: SHH 0x10c7f1a0 ?OnBufferEnd@StdAudioSpeakerPCWin32VoiceCallback@StdAudio@@UAGXPAX@Z // Needs the original buffer-context type and the per-buffer completion counter.

void STDMETHODCALLTYPE StdAudioSpeakerPCWin32VoiceCallback::OnLoopEnd(void* pBufferContext) // FUNCTION: SHH 0x10c7f1f0
{
}

void STDMETHODCALLTYPE StdAudioSpeakerPCWin32VoiceCallback::OnVoiceError(void* pBufferContext, HRESULT error) // FUNCTION: SHH 0x10c7f200
{
}

} // namespace StdAudio
// STUB: SHH 0x10c7e080 ??0StdAudioSpeakerPCWin32@StdAudio@@QAE@XZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7e160 ??1StdAudioSpeakerPCWin32@StdAudio@@UAE@XZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7e1f0 ?GetPreferredChannels@StdAudioSpeakerPCWin32@StdAudio@@UBEIXZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7e200 ?SetupXAudio@StdAudioSpeakerPCWin32@StdAudio@@IAE?AW4SA_ERROR@2@XZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7e710 ?GetHunger@StdAudioSpeakerPCWin32@StdAudio@@UAEIXZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7e760 ?HandleXAudioSkip@StdAudioSpeakerPCWin32@StdAudio@@IAE_NXZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7e920 ?TeardownXAudio@StdAudioSpeakerPCWin32@StdAudio@@IAE?AW4SA_ERROR@2@XZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7e9c0 ?Heartbeat@StdAudioSpeakerPCWin32@StdAudio@@UAE?AW4SA_ERROR@2@ABN@Z // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7ea40 ?HeartbeatPatch@StdAudioSpeakerPCWin32@StdAudio@@MAE?AW4SA_ERROR@2@ABNPAUStdAudioPatchFloat@2@I@Z // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7f000 ??0StdAudioXAudioBuffer@StdAudio@@QAE@XZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7f0e0 ??1StdAudioXAudioBuffer@StdAudio@@QAE@XZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7f110 ??1StdAudioXAudioBufferManager@StdAudio@@QAE@XZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7f210 ?XML_GetInstName@StdAudioSpeakerPCWin32@StdAudio@@UBEPBDXZ // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7f230 ??_GStdAudioSpeakerPCWin32@StdAudio@@UAEPAXI@Z // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7f270 ?XAudio2Create@@YAJPAPAUIXAudio2@@IW4XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER@@@Z // Needs the PC speaker class layout and audio output buffer ownership.
// STUB: SHH 0x10c7f320 ?GetBuffer@StdAudioXAudioBufferManager@StdAudio@@QAEPAUStdAudioXAudioBuffer@2@I@Z // Needs the PC speaker class layout and audio output buffer ownership.
