#ifndef STDAUDIOXAUDIO21_H
#define STDAUDIOXAUDIO21_H

#include <comdecl.h>
#include <objbase.h>
#include <audiodefs.h>

// Win32 COM ABI from the June 2008 DirectX SDK. The retail CLSIDs identify
// 2.1, whose voice interface precedes the addition of per-send filters.
DEFINE_CLSID(XAudio2, e21a7345, eb21, 468e, be, 50, 80, 4d, b9, 7c, f7, 08);
DEFINE_CLSID(XAudio2_Debug, f7a76c21, 53d4, 46bb, ac, 53, 8b, 45, 9c, ae, 46, bd);
DEFINE_IID(IXAudio2, 8bcf1f58, 9fe7, 4583, 8a, c6, e2, ad, c4, 65, c8, bb);

enum XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER
{
	XAUDIO2_ANY_PROCESSOR = 0xffffffff,
	XAUDIO2_DEFAULT_PROCESSOR = XAUDIO2_ANY_PROCESSOR
};
typedef XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER XAUDIO2_PROCESSOR;

enum
{
	XAUDIO2_DEBUG_ENGINE = 1,
	XAUDIO2_DEFAULT_CHANNELS = 0,
	XAUDIO2_DEFAULT_SAMPLERATE = 0
};

enum XAUDIO2_DEVICE_ROLE
{
	NotDefaultDevice = 0,
	DefaultConsoleDevice = 1,
	DefaultMultimediaDevice = 2,
	DefaultCommunicationsDevice = 4,
	DefaultGameDevice = 8,
	GlobalDefaultDevice = 15,
	InvalidDeviceRole = ~GlobalDefaultDevice
};

#pragma pack(push, 1)
struct XAUDIO2_DEVICE_DETAILS
{
	WCHAR DeviceID[256];
	WCHAR DisplayName[256];
	XAUDIO2_DEVICE_ROLE Role;
	WAVEFORMATEXTENSIBLE OutputFormat;
};
// Describes one block of sound that is queued on a source voice.
struct XAUDIO2_BUFFER
{
	UINT32 Flags;
	UINT32 AudioBytes;
	const BYTE* pAudioData;
	UINT32 PlayBegin;
	UINT32 PlayLength;
	UINT32 LoopBegin;
	UINT32 LoopLength;
	UINT32 LoopCount;
	void* pContext;
};
// Load, latency and glitch counters that the audio engine reports.
struct XAUDIO2_PERFORMANCE_DATA
{
	UINT64 AudioCyclesSinceLastQuery;
	UINT64 TotalCyclesSinceLastQuery;
	UINT32 MinimumCyclesPerQuantum;
	UINT32 MaximumCyclesPerQuantum;
	UINT32 MemoryUsageInBytes;
	UINT32 CurrentLatencyInSamples;
	UINT32 GlitchesSinceEngineStarted;
	UINT32 ActiveSourceVoiceCount;
	UINT32 TotalSourceVoiceCount;
	UINT32 ActiveSubmixVoiceCount;
	UINT32 TotalSubmixVoiceCount;
	UINT32 ActiveXmaSourceVoices;
	UINT32 ActiveXmaStreams;
};
#pragma pack(pop)

struct XAUDIO2_VOICE_DETAILS;
struct XAUDIO2_VOICE_SENDS;
struct XAUDIO2_EFFECT_CHAIN;
struct XAUDIO2_FILTER_PARAMETERS;
struct XAUDIO2_BUFFER_WMA;
struct XAUDIO2_VOICE_STATE;
struct XAUDIO2_DEBUG_CONFIGURATION;

struct IXAudio2EngineCallback;
struct IXAudio2SubmixVoice;
struct IXAudio2MasteringVoice;
// What all XAudio2 voices have in common: volume, output routing, effects and filter.
struct __declspec(novtable) IXAudio2Voice
{
	virtual void STDMETHODCALLTYPE GetVoiceDetails(XAUDIO2_VOICE_DETAILS* details) = 0;
	virtual HRESULT STDMETHODCALLTYPE SetOutputVoices(const XAUDIO2_VOICE_SENDS* sends) = 0;
	virtual HRESULT STDMETHODCALLTYPE SetEffectChain(const XAUDIO2_EFFECT_CHAIN* chain) = 0;
	virtual HRESULT STDMETHODCALLTYPE EnableEffect(UINT32 index, UINT32 operationSet) = 0;
	virtual HRESULT STDMETHODCALLTYPE DisableEffect(UINT32 index, UINT32 operationSet) = 0;
	virtual void STDMETHODCALLTYPE GetEffectState(UINT32 index, BOOL* enabled) = 0;
	virtual HRESULT STDMETHODCALLTYPE SetEffectParameters(UINT32 index, const void* parameters, UINT32 size, UINT32 operationSet) = 0;
	virtual HRESULT STDMETHODCALLTYPE GetEffectParameters(UINT32 index, void* parameters, UINT32 size) = 0;
	virtual HRESULT STDMETHODCALLTYPE SetFilterParameters(const XAUDIO2_FILTER_PARAMETERS* parameters, UINT32 operationSet) = 0;
	virtual void STDMETHODCALLTYPE GetFilterParameters(XAUDIO2_FILTER_PARAMETERS* parameters) = 0;
	virtual HRESULT STDMETHODCALLTYPE SetVolume(float volume, UINT32 operationSet) = 0;
	virtual void STDMETHODCALLTYPE GetVolume(float* volume) = 0;
	virtual HRESULT STDMETHODCALLTYPE SetChannelVolumes(UINT32 channels, const float* volumes, UINT32 operationSet) = 0;
	virtual void STDMETHODCALLTYPE GetChannelVolumes(UINT32 channels, float* volumes) = 0;
	virtual HRESULT STDMETHODCALLTYPE SetOutputMatrix(IXAudio2Voice* destination, UINT32 sourceChannels, UINT32 destinationChannels, const float* matrix, UINT32 operationSet) = 0;
	virtual void STDMETHODCALLTYPE GetOutputMatrix(IXAudio2Voice* destination, UINT32 sourceChannels, UINT32 destinationChannels, float* matrix) = 0;
	virtual void STDMETHODCALLTYPE DestroyVoice() = 0;
};
// A voice that plays the buffers of sound that the program submits to it.
struct __declspec(novtable) IXAudio2SourceVoice : public IXAudio2Voice
{
	virtual HRESULT STDMETHODCALLTYPE Start(UINT32 flags, UINT32 operationSet) = 0;
	virtual HRESULT STDMETHODCALLTYPE Stop(UINT32 flags, UINT32 operationSet) = 0;
	virtual HRESULT STDMETHODCALLTYPE SubmitSourceBuffer(const XAUDIO2_BUFFER* buffer, const XAUDIO2_BUFFER_WMA* wmaBuffer) = 0;
	virtual HRESULT STDMETHODCALLTYPE FlushSourceBuffers() = 0;
	virtual HRESULT STDMETHODCALLTYPE Discontinuity() = 0;
	virtual HRESULT STDMETHODCALLTYPE ExitLoop(UINT32 operationSet) = 0;
	virtual void STDMETHODCALLTYPE GetState(XAUDIO2_VOICE_STATE* state) = 0;
	virtual HRESULT STDMETHODCALLTYPE SetFrequencyRatio(float ratio, UINT32 operationSet) = 0;
	virtual void STDMETHODCALLTYPE GetFrequencyRatio(float* ratio) = 0;
};
// Notifications from a voice, such as the end of a buffer; the program implements this interface.
struct __declspec(novtable) IXAudio2VoiceCallback
{
	virtual void STDMETHODCALLTYPE OnVoiceProcessingPassStart(UINT32 bytesRequired) = 0;
	virtual void STDMETHODCALLTYPE OnVoiceProcessingPassEnd() = 0;
	virtual void STDMETHODCALLTYPE OnStreamEnd() = 0;
	virtual void STDMETHODCALLTYPE OnBufferStart(void* context) = 0;
	virtual void STDMETHODCALLTYPE OnBufferEnd(void* context) = 0;
	virtual void STDMETHODCALLTYPE OnLoopEnd(void* context) = 0;
	virtual void STDMETHODCALLTYPE OnVoiceError(void* context, HRESULT error) = 0;
};
// The XAudio2 engine: lists the audio devices and creates voices.
struct __declspec(novtable) IXAudio2 : public IUnknown
{
	virtual HRESULT STDMETHODCALLTYPE GetDeviceCount(UINT32* count) = 0;
	virtual HRESULT STDMETHODCALLTYPE GetDeviceDetails(UINT32 index, XAUDIO2_DEVICE_DETAILS* details) = 0;
	virtual HRESULT STDMETHODCALLTYPE Initialize(UINT32 flags, XAUDIO2_PROCESSOR processor) = 0;
	virtual HRESULT STDMETHODCALLTYPE RegisterForCallbacks(IXAudio2EngineCallback* callback) = 0;
	virtual void STDMETHODCALLTYPE UnregisterForCallbacks(IXAudio2EngineCallback* callback) = 0;
	virtual HRESULT STDMETHODCALLTYPE CreateSourceVoice(IXAudio2SourceVoice** voice, const WAVEFORMATEX* format, UINT32 flags, float maxFrequencyRatio, IXAudio2VoiceCallback* callback, const XAUDIO2_VOICE_SENDS* sends, const XAUDIO2_EFFECT_CHAIN* effects) = 0;
	virtual HRESULT STDMETHODCALLTYPE CreateSubmixVoice(IXAudio2SubmixVoice** voice, UINT32 channels, UINT32 sampleRate, UINT32 flags, UINT32 stage, const XAUDIO2_VOICE_SENDS* sends, const XAUDIO2_EFFECT_CHAIN* effects) = 0;
	virtual HRESULT STDMETHODCALLTYPE CreateMasteringVoice(IXAudio2MasteringVoice** voice, UINT32 channels, UINT32 sampleRate, UINT32 flags, UINT32 device, const XAUDIO2_EFFECT_CHAIN* effects) = 0;
	virtual HRESULT STDMETHODCALLTYPE StartEngine() = 0;
	virtual void STDMETHODCALLTYPE StopEngine() = 0;
	virtual HRESULT STDMETHODCALLTYPE CommitChanges(UINT32 operationSet) = 0;
	virtual void STDMETHODCALLTYPE GetPerformanceData(XAUDIO2_PERFORMANCE_DATA* data) = 0;
	virtual void STDMETHODCALLTYPE SetDebugConfiguration(const XAUDIO2_DEBUG_CONFIGURATION* config, void* reserved) = 0;
};
// Creates and initializes the XAudio2 engine through COM; the debug flag selects the debug version.
inline HRESULT XAudio2Create(IXAudio2** ppXAudio2, UINT32 flags, XAUDIO2_PROCESSOR processor) // FUNCTION: SHH 0x10c7f270
{
	IXAudio2* audio;
	HRESULT hr = CoCreateInstance((flags & XAUDIO2_DEBUG_ENGINE) ? __uuidof(XAudio2_Debug) : __uuidof(XAudio2),
		NULL, CLSCTX_INPROC_SERVER, __uuidof(IXAudio2), reinterpret_cast<void**>(&audio));
	if (SUCCEEDED(hr))
	{
		hr = audio->Initialize(flags, processor);
		if (SUCCEEDED(hr))
			*ppXAudio2 = audio;
		else
			audio->Release();
	}
	return hr;
}

#endif
