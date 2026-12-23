#include "StdAudioSpeakerPCWin32.h"
#include "../Common/StdAudioDebug.h"
#include "../Common/StdAudioLockAuto.h"
#include "StdAudioPatch.h"
#include "../../StdAudioFilter.h"
using namespace StdAudio;
#include <iostream>
#include "XMLHeader.h"
namespace StdAudio
{
// GLOBAL: SHH 0x11b7d5a0
unsigned int s_nXAudioAcquisitions[9];
// GLOBAL: SHH 0x11b7d5c4
unsigned int s_nXAudioReleases[9];
}
StdAudioSpeakerPCWin32::StdAudioSpeakerPCWin32() // FUNCTION: SHH 0x10c7e080
{
	for (unsigned int i = 0; i < 9; ++i)
	{
		s_nXAudioReleases[i] = 0;
		s_nXAudioAcquisitions[i] = 0;
	}
	SetupPatches();
	SetupXAudio();
}
// Shuts down the XAudio2 engine.
StdAudioSpeakerPCWin32::~StdAudioSpeakerPCWin32() // FUNCTION: SHH 0x10c7e160
{
	TeardownXAudio();
}
// Always returns 6, for 5.1 sound, whatever the audio device can play.
unsigned int StdAudioSpeakerPCWin32::GetPreferredChannels() const // FUNCTION: SHH 0x10c7e1f0
{
	return 6;
}
// Opens the default game audio device and starts one voice each for mono, stereo and 5.1 sound.
SA_ERROR StdAudioSpeakerPCWin32::SetupXAudio() // FUNCTION: SHH 0x10c7e200
{
	m_pXAudio2 = 0;
	m_pMasteringVoice = 0;
	m_nActualChannels = 0;
	m_nOutstandingBuffers = 4;
	m_bInitialized = false;

	for (unsigned int i = 0; i < 8; ++i)
		m_pSourceVoices[i] = 0;

	const unsigned int* pnChannel = saiLegalChannels;
	WAVEFORMATEXTENSIBLE wfx;
	UINT32 nFlags = 0;
	CoInitializeEx(0, COINIT_MULTITHREADED);

	HRESULT hr = XAudio2Create(&m_pXAudio2, nFlags, XAUDIO2_DEFAULT_PROCESSOR);
	if (FAILED(hr))
	{



























































































		STDAUDIO_DEBUG("Cannot create XAudio2 interface");
		return SA_ERROR_DAC_REFUSED_START;
	}

	UINT32 nDeviceCount;
	if (FAILED(m_pXAudio2->GetDeviceCount(&nDeviceCount)))
	{

		STDAUDIO_DEBUG("Cannot obtain XAudio device count");
		return SA_ERROR_DAC_REFUSED_START;
	}

	UINT32 nPreferredDevice = 0;
	for (UINT32 i = 0; i < nDeviceCount; ++i)
	{
		m_pXAudio2->GetDeviceDetails(i, &m_DeviceDetails);
		if (m_DeviceDetails.Role & DefaultGameDevice)
			nPreferredDevice = i;
	}

	hr = m_pXAudio2->CreateMasteringVoice(&m_pMasteringVoice, XAUDIO2_DEFAULT_CHANNELS, XAUDIO2_DEFAULT_SAMPLERATE, 0, nPreferredDevice, 0);
	if (FAILED(hr))
	{






		STDAUDIO_DEBUG("Cannot create mastering voice");
		return SA_ERROR_DAC_REFUSED_START;
	}

	if (FAILED(m_pXAudio2->GetDeviceDetails(nPreferredDevice, &m_DeviceDetails)))
	{

		STDAUDIO_DEBUG("Cannot query chosen XAudio device details");
		return SA_ERROR_DAC_REFUSED_START;
	}

	m_nActualChannels = m_DeviceDetails.OutputFormat.Format.nChannels;

	while (*pnChannel)
	{
		ZeroMemory(&wfx, sizeof(wfx));
		wfx.Format.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
		wfx.Format.nChannels = static_cast<WORD>(*pnChannel);
		wfx.Format.nSamplesPerSec = 44100;
		wfx.Format.nBlockAlign = static_cast<WORD>(*pnChannel * sizeof(float));
		wfx.Format.wBitsPerSample = 32;
		wfx.Format.nAvgBytesPerSec = wfx.Format.nBlockAlign * wfx.Format.nSamplesPerSec;
		wfx.Format.cbSize = 0;

		if (*pnChannel == 6)
		{
			wfx.Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
			wfx.Format.cbSize = sizeof(WAVEFORMATEXTENSIBLE);
			wfx.Samples.wValidBitsPerSample = wfx.Format.wBitsPerSample;
			wfx.SubFormat = KSDATAFORMAT_SUBTYPE_IEEE_FLOAT;
			wfx.dwChannelMask = SPEAKER_5POINT1;
		}

		hr = m_pXAudio2->CreateSourceVoice(&m_pSourceVoices[*pnChannel], reinterpret_cast<WAVEFORMATEX*>(&wfx), 0, 4.0f, &m_VoiceCallback, 0, 0);
		if (FAILED(hr))
		{

















			STDAUDIO_DEBUG("Cannot create source voice");
			return SA_ERROR_DAC_REFUSED_START;
		}
		hr = m_pSourceVoices[*pnChannel]->Start(0, 0);
		if (FAILED(hr))
		{	STDAUDIO_DEBUG("Cannot start source voice");
			return SA_ERROR_DAC_REFUSED_START;
		}

		pnChannel++;
	}

	return SA_ERROR_OK;
}
// Returns how full the queue of 5.1 buffers is: 0 is empty and 127 is full, despite the function's name.
unsigned int StdAudioSpeakerPCWin32::GetHunger() // FUNCTION: SHH 0x10c7e710
{
	unsigned int nChannels = GetPreferredChannels();
	unsigned int nPending = s_nXAudioAcquisitions[nChannels] - s_nXAudioReleases[nChannels];
	unsigned int nHunger = (nPending * 127) / m_nOutstandingBuffers;
	return nHunger;
}
// Returns true if the 5.1 queue is nearly empty. If that keeps happening, allows more buffers, up to 64.
bool StdAudioSpeakerPCWin32::HandleXAudioSkip() // FUNCTION: SHH 0x10c7e760
{
	if (!m_pXAudio2)
		return false;

	unsigned int nHunger = GetHunger();
	if (nHunger > 15 && !m_bInitialized)
		return false;

	m_bInitialized = true;
	if (nHunger > 15)
		return false;

	if (m_nSkipCount++ > 30)
	{
		m_nOutstandingBuffers++;












		STDAUDIO_DEBUG(*TString("Skip detected; increasing outstanding buffer count to %d", m_nOutstandingBuffers));
		m_nSkipCount = 0;
		if (m_nOutstandingBuffers > 64)
		{
			m_nOutstandingBuffers = 64;


			STDAUDIO_DEBUG("Can't increase outstanding packets anymore -- at max!");
		}
	}

	m_nLastGlitchCount = m_PerformanceData.GlitchesSinceEngineStarted;
	return true;
}
// Forgets all voices and releases the XAudio2 engine.
SA_ERROR StdAudioSpeakerPCWin32::TeardownXAudio() // FUNCTION: SHH 0x10c7e920
{
	const unsigned int* pChannels = saiLegalChannels;
	m_pMasteringVoice = 0;
	m_nActualChannels = 0;

	for (unsigned int i = 0; i < 8; ++i)
		m_pSourceVoices[i] = 0;

	if (m_pXAudio2)
	{
		if (FAILED(m_pXAudio2->Release()))
			return SA_WARNING_DAC_REFUSED_SHUTDOWN;
	}
	m_pXAudio2 = 0;
	return SA_ERROR_OK;
}
// Sends waiting mono, stereo and 5.1 sound to the device. Returns the last error of the three, if any.
SA_ERROR StdAudioSpeakerPCWin32::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c7e9c0
{
	const unsigned int* pnChannel = saiLegalChannels;
	SA_ERROR eLastError = SA_ERROR_OK;

	while (*pnChannel)
	{
		SA_ERROR eResult = HeartbeatPatch(timeToWork, m_pPatch[*pnChannel], *pnChannel);
		if (IsError(eResult))
			eLastError = eResult;
		pnChannel++;
	}

	return eLastError;
}
// Copies the next block of one input to its voice, unless enough buffers are already queued there.
SA_ERROR StdAudioSpeakerPCWin32::HeartbeatPatch(const double& timeToWork, StdAudioPatchFloat* pPatch, unsigned int nChannels) // FUNCTION: SHH 0x10c7ea40
{
	if (!pPatch)
		return SA_ERROR_CANNOT_ATTACH;

	StdAudioLockAuto lockPatch(pPatch->m_Lock);
	pPatch->Heartbeat(0.0);

	IXAudio2SourceVoice* pVoice = m_pSourceVoices[nChannels];
	if (!pVoice)
		return SA_ERROR_DAC_REFUSED_PACKET;

	if (s_nXAudioAcquisitions[nChannels] - s_nXAudioReleases[nChannels] >= m_nOutstandingBuffers)
		return SA_INFORMATION_PATCH_FULL;

	unsigned int nRequestedSamples = (nChannels * 1024) / 2;
	float* pfSource;
	unsigned int nNumSamples;
	pPatch->AcquireOutputBuffer(nRequestedSamples, &pfSource, nNumSamples);

	if (nNumSamples)
	{
		if (GetPreferredChannels() == nChannels)
			HandleXAudioSkip();

		StdAudioXAudioBuffer* pBuf = m_BufferManager.GetBuffer(nChannels);
		if (!pBuf)
			return SA_INFORMATION_PATCH_FULL;

		float* pfTarget = pBuf->m_pfData;
		if (!pfTarget)
		{




















































			STDAUDIO_DEBUG("Target buffer vanished");
			return SA_ERROR_DAC_REFUSED_PACKET;
		}

		if (nChannels == 6)
			CopyAndConvertToWAVOrder(pfTarget, pfSource, nNumSamples / nChannels);
		else
			memcpy(pfTarget, pfSource, nNumSamples * sizeof(float));

		pBuf->m_Buffer.AudioBytes = nNumSamples * sizeof(float);
		pBuf->m_nChannels = nChannels;
		pVoice->SubmitSourceBuffer(&pBuf->m_Buffer, 0);
	}

	if (GetPreferredChannels() == nChannels)
		m_nLastGlitchCount = m_PerformanceData.GlitchesSinceEngineStarted;

	pPatch->ReleaseOutputBuffer();
	return SA_ERROR_OK;
}

// FUNCTION: SHH 0x10c7f230 ??_GStdAudioSpeakerPCWin32@StdAudio@@UAEPAXI@Z

#include "StdAudioClockPCWin32.h"

namespace StdAudio
{
const float SA_DEGREES_TO_RADIANS = 3.14159265358979323846f / 180.0f;
// GLOBAL: SHH 0x116f8ecc
const unsigned int csaunAngles = 7;
// GLOBAL: SHH 0x116f8ed0
const unsigned int csafEarChannelMapping[7] = { 0, 3, 4, 2, 1, 0, 3 };
// GLOBAL: SHH 0x11b7d678
const float csafEarAngles[7] =
{
	-244.0 * SA_DEGREES_TO_RADIANS,
	-175.0 * SA_DEGREES_TO_RADIANS,
	-5.0 * SA_DEGREES_TO_RADIANS,
	64.0 * SA_DEGREES_TO_RADIANS,
	90.0 * SA_DEGREES_TO_RADIANS,
	116.0 * SA_DEGREES_TO_RADIANS,
	185.0 * SA_DEGREES_TO_RADIANS,
};
// GLOBAL: SHH 0x11b7d620
StdAudioClock s_Clock;
// GLOBAL: SHH 0x11b7d638
StdAudioClock s_tTime;
// GLOBAL: SHH 0x118f4048
unsigned int s_nPlayBits = 0xFF;
// GLOBAL: SHH 0x11b7d5e8
double s_tCurrent = 0;
// GLOBAL: SHH 0x11b7d5f0
double s_tPrevious = 0;
// GLOBAL: SHH 0x11b7d5f8
unsigned int s_nReturn = 0;
// GLOBAL: SHH 0x11b7d5fc
unsigned int s_nLastSecond = 0;
// GLOBAL: SHH 0x11b7d600
unsigned int s_nTotalSeconds = 0;
// GLOBAL: SHH 0x11b7d604
bool s_bSentNoise = false;
// GLOBAL: SHH 0x11b7d608
void* pvDSBuffer = 0;
// GLOBAL: SHH 0x11b7d60c
unsigned int s_nTotalBytesSent = 0;
}
