#include "../../StdAudioCoder.h"
#include "../../StdAudioEvent.h"
#include "StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "StdAudioDebug.h"
#include "StdAudioMemory.h"
#include "StdAudioDecoderOGGPool.h"
#include "../../../Standard/StdTrivialMemoryPool.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdMem_Track.h"
#include <stdio.h>
#include <string.h>
#include "StdAudioContext.h"
#include "StdAudioSpeaker.h"
#include "../../StdAudioPlayer.h"
#include "../../StdAudioFilter.h"
namespace StdAudio
{
#include "tremorlowmem/ivorbisfile.h"
// GLOBAL: SHH 0x118f35d4
ov_callbacks StdAudioDecoderOGGCallbacks =
{
	StdAudioDecoderOGGCallbackRead,
	StdAudioDecoderOGGCallbackFseek,
	StdAudioDecoderOGGCallbackFclose,
	StdAudioDecoderOGGCallbackFtell,
};
// GLOBAL: SHH 0x118f35e4
float s_fDelayNewDecodeHunger = 84.0f;
}

namespace
{
// GLOBAL: SHH 0x11b7c128
static volatile unsigned int s_nOggPoolsAllocated; // volatile: the Xbox 360 PDB records this qualifier
// GLOBAL: SHH 0x11b7c12c
static TTrivialMemoryPool* s_pFreePools = 0;
// GLOBAL: SHH 0x11b7c138
const double SA_DECODER_TO_DAC_LATENCY = 0.21f; static double s_fDecoderToDACLatency = SA_DECODER_TO_DAC_LATENCY;

}
unsigned int StdAudio::StdAudioDecoderOGGCallbackRead(void* ptr, unsigned int size, unsigned int count, void* stream) // FUNCTION: SHH 0x10c32970 // MATCH-PENDING: R17, two code-free statements (lines 98-99) at X360 _d lines 90-99 (no code there; owner ruling 2026-12-11)
{
	if (!ptr)
	{
		STDAUDIO_DEBUG("Invalid Ogg Vorbis callback read");
		return 0;
	}

	unsigned int nRequestedInputSamples = size * count;
	StdAudioDecoderOGG* pSelf = static_cast<StdAudioDecoderOGG*>(stream);
	if (pSelf->m_nBytesInSource && pSelf->m_nBytesInSource == pSelf->m_nBytesProcessed)
		return 0;

	if (pSelf->m_pbInput->IsSendingOutput())
		pSelf->m_pbInput->ReleaseOutputBuffer();

	if (pSelf->m_nBytesInSource && nRequestedInputSamples + pSelf->m_nBytesProcessed > pSelf->m_nBytesInSource)
		nRequestedInputSamples = pSelf->m_nBytesInSource - pSelf->m_nBytesProcessed;

	pSelf->KickInputPatch();
	pSelf->m_pbInput->AcquireOutputBuffer(nRequestedInputSamples, &pSelf->m_pbCurrentInput, pSelf->m_nActualInputSamples);
	if (!pSelf->m_nActualInputSamples)
	{



















		STDAUDIO_DEBUG("OGG stream empty");
		pSelf->m_pbInput->ReleaseOutputBuffer();
		return 0;
	}

	pSelf->m_nBytesProcessed += pSelf->m_nActualInputSamples;








	if (0) {}
	if (0) {}
	memcpy(ptr, pSelf->m_pbCurrentInput, pSelf->m_nActualInputSamples);

	return pSelf->m_nActualInputSamples;
}































// Tells the Vorbis library that it can't move to another position in the source: it only gets a stream.
int StdAudio::StdAudioDecoderOGGCallbackFseek(void* stream, __int64 offset, int origin) // FUNCTION: SHH 0x10c32b00
{
	return -1;

}














// Reports success without closing anything; the source belongs to the player.
int StdAudio::StdAudioDecoderOGGCallbackFclose(void* stream) // FUNCTION: SHH 0x10c32b10
{
	return 0;
}














// Always returns -1, because the position in the source is not available to the Vorbis library.
long StdAudio::StdAudioDecoderOGGCallbackFtell(void* stream) // FUNCTION: SHH 0x10c32b20
{
	return -1;

}

// Starts without buffers and memory pool, ready to open a source.
StdAudio::StdAudioDecoderOGG::StdAudioDecoderOGG() // FUNCTION: SHH 0x10c32b30
{
	m_pbInput = 0;
	m_pfOutput = 0;
	m_pMemoryPool = 0;
	m_pVorbisFile = 0;
	m_pVorbisBuffer = 0;
	StdAudioDecoderOGG::Reset();
}
StdAudio::StdAudioDecoderOGG::~StdAudioDecoderOGG() // FUNCTION: SHH 0x10c32bc0
{
	StdAudioDecoderOGG::Reset();
}
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::Reset() // FUNCTION: SHH 0x10c32c20
{
	m_bIsOpening = true;
	m_pbCurrentInput = 0;
	m_tOffset = SA_TIME_UNKNOWN;
	ReleaseMemoryPool();
	m_bZombie.Set(false);
	return StdAudioProcess::Reset();
}
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::CheckType() // FUNCTION: SHH 0x10c32c80
{
	vorbis_info* pvi = ov_info(m_pVorbisFile, -1);
	if (!pvi)
		return SA_ERROR_CANNOT_ATTACH;
	if (pvi->rate != 44100)
	{
		STDAUDIO_DEBUG(*TString("Sample rate of %s is not default of %d Hz; please resample", *m_pParentPlayer->GetFileName(), 44100));
		if (true) // R36: The original tests a constant before returning from the sample-rate diagnostic.
			return SA_ERROR_CANNOT_ATTACH;
	}
	SA_PATCH_MAJOR_TYPE* pMajor;
	StdAudioPatchMinorType* pMinor;
	if (IsError(GetOutputType(&pMajor, &pMinor)))
		return SA_ERROR_CANNOT_ATTACH;

	bool bFormatChanged = pMinor->m_NumChannels != pvi->channels || pMinor->m_SampleRate != pvi->rate;
	pMinor->m_NumChannels = static_cast<unsigned char>(pvi->channels);
	pMinor->m_SampleRate = static_cast<unsigned short>(pvi->rate);

	long lBitrateGuess = pvi->bitrate_nominal;
	if (!lBitrateGuess)
		lBitrateGuess = pvi->bitrate_lower;

	m_tLength = static_cast<double>(m_nBytesInSource * 8) / lBitrateGuess;

	if (bFormatChanged)
	{
		if (m_pfOutput)
			return m_pfOutput->ChangeImpedance(pMajor, pMinor);
		else
		{
























			STDAUDIO_DEBUG("Impedance change without connected patch -- request will not propagate");
			return SA_INFORMATION_IMPEDANCE_CHANGED;
		}
	}

	return SA_ERROR_OK;
}















// Reads or writes only what every audio process has; an Ogg decoder has no settings of its own.
void StdAudio::StdAudioDecoderOGG::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c32ee0
{
	StdAudioProcess::XML_Serialize(f);
}
// Ends one decoding step: deselects the memory pool, releases both buffers and unlocks the output.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ReleasePatches() // FUNCTION: SHH 0x10c32f00
{
	StdAudioPoolSet(0);
	if (m_pbInput->IsSendingOutput())
		m_pbInput->ReleaseOutputBuffer();
	if (m_ppOutput->IsReceivingInput())
		m_pfOutput->ReleaseInputBuffer();
	m_pfOutput->Unlock();
	return SA_ERROR_OK;

}


// Gets a memory pool for the Vorbis library, a used one if possible, and reserves the decoder's buffers in it.
// Does nothing if the decoder has a pool. Fails if 32 pools are in use.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::AcquireMemoryPool() // FUNCTION: SHH 0x10c32f70
{
	if (!m_pMemoryPool)
	{
		++s_nOggPoolsAllocated;
		if (s_nOggPoolsAllocated > 32)
		{
			--s_nOggPoolsAllocated;
			return SA_ERROR_OUT_OF_MEMORY;
		}
		Mem_PushCategory("Ogg Vorbis pool", MEMORYGROUP_AUDIO);
		if (s_pFreePools)
		{
			m_pMemoryPool = s_pFreePools;
			s_pFreePools = reinterpret_cast<TTrivialMemoryPool*>(m_pMemoryPool->m_userData);
			m_pMemoryPool->Reset();
		}
		else
		{
			m_pMemoryPool = new TTrivialMemoryPool(reinterpret_cast<int>(this), 192 * 1024, 96 * 1024, PoolUse_AudioMisc);
			m_pMemoryPool->Init();
		}
		StdAudioPoolSet(m_pMemoryPool);
		m_pVorbisFile = static_cast<OggVorbis_File*>(StdAudioPoolMalloc(sizeof(OggVorbis_File)));
		m_pVorbisBuffer = static_cast<short*>(StdAudioPoolMalloc(32768));
		Mem_PopCategory("Ogg Vorbis pool");
		StdAudioPoolSet(0);
	}
	return SA_ERROR_OK;
}
















// Puts the memory pool on the list of free pools for the next decoder. The state of the Vorbis library goes
// with it, so the source has to be opened again. Does nothing if there is no pool.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ReleaseMemoryPool() // FUNCTION: SHH 0x10c33100
{
	if (m_pMemoryPool)
	{
		m_pMemoryPool->m_userData = reinterpret_cast<int>(s_pFreePools);
		s_pFreePools = m_pMemoryPool;
		m_pMemoryPool = 0;
		m_pVorbisFile = 0;
		m_pVorbisBuffer = 0;
		--s_nOggPoolsAllocated;
	}
	return SA_ERROR_OK;
}
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ReleaseAllMemoryPools() // FUNCTION: SHH 0x10c33170
{
	while (s_pFreePools)
	{
		TTrivialMemoryPool* pNext = reinterpret_cast<TTrivialMemoryPool*>(s_pFreePools->m_userData);
		delete s_pFreePools;
		s_pFreePools = pNext;
	}
	return SA_ERROR_OK;
}
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ValidateOggVorbisOpen(unsigned int eResult) // FUNCTION: SHH 0x10c331e0
{
	switch (eResult)
	{
		case OV_EREAD:
			STDAUDIO_DEBUG("Media returned error");
			break;
		case OV_ENOTVORBIS:
			STDAUDIO_DEBUG("Not a Vorbis bitstream");
			break;
		case OV_EVERSION:
			STDAUDIO_DEBUG("Vorbis version mismatch");
			break;
		case OV_EBADHEADER:
			STDAUDIO_DEBUG("Invalid bitstream header");
			break;
		case OV_EFAULT:
			STDAUDIO_DEBUG("Internal stack corruption");
			break;
		default:
			STDAUDIO_DEBUG("Undocumented Ogg Vorbis error");
			break;
	}
	return SA_ERROR_PATCH_EMPTY;
}
// Turns a Vorbis read result into an error code. Gives up on bad data, and at a gap or the end if not looping.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ValidateOggVorbisRead(unsigned int nBytesDecoded) // FUNCTION: SHH 0x10c333c0
{
	switch (nBytesDecoded)
	{
		case 0:
			if (m_pParentPlayer && !m_pParentPlayer->WillLoop())
				GiveUp();
			return SA_INFORMATION_OGG_END_OF_SOURCE;
		case OV_HOLE:
			ReleasePatches();
			if (m_pParentPlayer && !m_pParentPlayer->WillLoop())
				GiveUp();








			STDAUDIO_DEBUG("OGG: Interruption in the data stream");
			return SA_WARNING_OGG_HOLE;
		case OV_EBADLINK:


			STDAUDIO_DEBUG("OGG: Invalid or corrupt stream section");
			GiveUp();
			return SA_ERROR_PATCH_EMPTY;
	}
	return SA_ERROR_OK;
}












namespace
{
// Inferred name: retail and the X360 build both load this factor from the object's own constant data, not from a pooled literal.
const float s_fInt16ToFloatVoltage = 1.0f / 32768.0f;
}
// Decodes a block of up to 512 frames and adds it to the output. Opens the source first; restarts loops.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c33520 // MATCH-PENDING: R17, one code-free statement (line 523) at X360 _d lines 541-546 (no code there; owner ruling 2026-12-11)
{
	unsigned int nLogicalBitstream;
	SA_PATCH_MAJOR_TYPE* pMajor = 0;
	float* pfOut;
	unsigned int nRequestedOutputSamples;
	unsigned int nBytesDecoded;
	unsigned int eResult;
	unsigned int nSamplesDecoded;
	SA_ERROR eCheck;
	unsigned int nActualOutputSamples;
	StdAudioPatchMinorType* pMinor = 0;
	unsigned int nRequestedInputSamples;
	GetOutputType(&pMajor, &pMinor);
	if (!pMajor || !pMinor)
		return SA_ERROR_CANNOT_ATTACH;
	nRequestedOutputSamples = DetermineFramesToProcess(timeToWork) * pMinor->m_NumChannels;
	if (!m_pbInput || !m_pfOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (m_bZombie.Get())
		return SA_WARNING_ZOMBIE_PROCESS;
	if (IsError(m_pfOutput->Lock()))
	{
		STDAUDIO_DEBUG("Ogg output not lockable");
		return SA_ERROR_CANNOT_LOCK;
	}
	m_pfOutput->AcquireInputBuffer(nRequestedOutputSamples, &pfOut, nActualOutputSamples);
	if (!nActualOutputSamples)
	{
		ReleasePatches();
		return SA_INFORMATION_PATCH_FULL;
	}

	if (IsError(AcquireMemoryPool()))
	{
		ReleasePatches();
		GiveUp();
		return SA_ERROR_OUT_OF_MEMORY;
	}

	nRequestedInputSamples = nActualOutputSamples;
	if (nRequestedInputSamples > 1024)
		nRequestedInputSamples = 1024;

	while (nActualOutputSamples)
	{
		StdAudioPoolSet(m_pMemoryPool);

		if (m_bIsOpening)
		{
			if (m_pParentPlayer && !m_pParentPlayer->WillLoop() &&
				m_pContext->m_pDefaultOutput->GetHunger() < s_fDelayNewDecodeHunger &&
				m_nDelayedHeartbeats++ < 100)
			{
				ReleasePatches();
				return SA_INFORMATION_PROCESSING_DELAYED;
			}
			if (IsError(KickInputPatch()))
			{
				ReleasePatches();
				return SA_ERROR_CANNOT_LOCK;
			}

			m_pbInput->AcquireOutputBuffer(1024, &m_pbCurrentInput, m_nActualInputSamples);
			if (!m_nActualInputSamples)
			{
				ReleasePatches();
				return SA_ERROR_PATCH_EMPTY;
			}

			m_nBytesInSource = GetSourceLength();
			if (IsError(m_nBytesInSource))
				m_nBytesInSource = 0;
			m_nBytesProcessed = m_nActualInputSamples;
			if (0) {}
			if (!*reinterpret_cast<unsigned int*>(m_pbCurrentInput))



































				STDAUDIO_DEBUG(*TString("Ogg decoder %d received an empty opening buffer from upstream", m_Id));

			eResult = ov_open_callbacks(this, m_pVorbisFile, m_pbCurrentInput, m_nActualInputSamples, StdAudioDecoderOGGCallbacks);
			if (eResult)
			{







				STDAUDIO_DEBUG(*TString("Decoder %d cannot parse OGG file", m_Id));
				ValidateOggVorbisOpen(eResult);
				ReleasePatches();
				GiveUp();
				return SA_ERROR_PATCH_EMPTY;
			}

			m_tOffset = 0.0;
			eCheck = CheckType();
			switch (eCheck)
			{
				case SA_INFORMATION_IMPEDANCE_CHANGED:
					ReleasePatches();
					Attach();
					m_bIsOpening = false;
					return eCheck;
					break;
				case SA_ERROR_OK:
					m_bIsOpening = false;
					break;

				default:











					STDAUDIO_DEBUG("Ogg type check failed");
					ReleasePatches();
					GiveUp();
					return eCheck;
			}
		}

		if (nActualOutputSamples % pMinor->m_NumChannels)
		{
			STDAUDIO_DEBUG(*TString("Ogg sample output not alignable; aborting playback on %s", m_pParentPlayer->GetFileName()));
			ReleasePatches();
			GiveUp();
		}

		nBytesDecoded = ov_read(m_pVorbisFile, m_pVorbisBuffer, nActualOutputSamples * sizeof(short), reinterpret_cast<int*>(&nLogicalBitstream));
		StdAudioPoolSet(0);
		eCheck = ValidateOggVorbisRead(nBytesDecoded);
		if (eCheck == SA_INFORMATION_OGG_END_OF_SOURCE && m_pParentPlayer && m_pParentPlayer->WillLoop())
		{
			m_bIsOpening = true;
			m_nBytesProcessed = 0;
			m_tOffset = 0.0;
			if (m_pbInput->IsSendingOutput())
				m_pbInput->ReleaseOutputBuffer();
			ReleaseMemoryPool();
			if (IsError(AcquireMemoryPool()))
			{
































				STDAUDIO_DEBUG("Out of pool memory");
				GiveUp();
			}
			m_pParentPlayer->DecoderLooped();
			continue;
		}

		if (eCheck == SA_INFORMATION_OGG_END_OF_SOURCE)
		{
			if (m_pParentPlayer)
				m_pParentPlayer->Stop();
			break;
		}

		if (IsError(eCheck))
		{









			STDAUDIO_DEBUG("Ogg read check failed");
			ReleasePatches();
			return SA_ERROR_PATCH_EMPTY;
		}

		if (nBytesDecoded > nActualOutputSamples * sizeof(short) * pMinor->m_NumChannels)
		{
			STDAUDIO_DEBUG(*TString("Huge buffer returned from OGG: %d bytes requested, giving up on this source", nBytesDecoded));
			ReleasePatches();
			GiveUp();
			return SA_ERROR_PATCH_EMPTY;
		}

		nSamplesDecoded = nBytesDecoded / sizeof(short);
		float fConvertInt16ToFloatVoltage = s_fInt16ToFloatVoltage;
		if (nSamplesDecoded % 2 == 0)
		{
			unsigned int nDualSamples = nSamplesDecoded / 2;
			long* pCurrent = reinterpret_cast<long*>(m_pVorbisBuffer);
			int nTwoSamples; short nFirstSample, nSecondSample;
			// The PC path adds the high half of each packed pair first.
			for (int t = 0; t < nDualSamples; ++t)
			{
				nTwoSamples = *pCurrent++;
				nFirstSample = static_cast<short>(nTwoSamples >> 16);
				*pfOut += nFirstSample * fConvertInt16ToFloatVoltage;
				++pfOut;
				nSecondSample = static_cast<short>(nTwoSamples & 0xFFFF);
				*pfOut += nSecondSample * fConvertInt16ToFloatVoltage;
				++pfOut;
			}
		}
		else
		{
			short* pCurrent = m_pVorbisBuffer;
			for (int t = 0; t < nSamplesDecoded; ++t)
			{
				*pfOut += *pCurrent * fConvertInt16ToFloatVoltage;
				++pCurrent;
				++pfOut;
			}
		}

		nActualOutputSamples -= nSamplesDecoded;
		m_tOffset += static_cast<double>(nSamplesDecoded) / pMinor->m_NumChannels / 44100.0;
		if (m_tOffset > m_tLength)
			m_tLength = m_tOffset;
	}

	ReleasePatches();
	return StdAudioProcess::Heartbeat(timeToWork);
}


























































































































// Releases the memory pool when the decoder is stopped, then leaves the event to the base class.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c34280
{
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_START:
			break;
		case SA_EVENT_STOP:
			ReleaseMemoryPool();
			break;
	}
	return StdAudioDecoder::ProcessEvent(pCurrentEvent);





}

// Finds the input and output buffers. Fails unless Ogg data comes in and raw float samples go out.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::Attach() // FUNCTION: SHH 0x10c342c0
{
	if (CountInputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;

	SA_PATCH_MAJOR_TYPE* pMajor;
	StdAudioPatchMinorType* pMinor;
	if (IsError(GetInputType(&pMajor, &pMinor)))
		return SA_ERROR_CANNOT_ATTACH;
	if (*pMajor != SA_PATCH_AUDIO)
		return SA_ERROR_CANNOT_ATTACH;
	if (pMinor->m_Format != SA_PATCH_OGG)
		return SA_ERROR_CANNOT_ATTACH;

	m_pbInput = GetInputPatch<StdAudioPatchByte>();
	if (IsError(m_pbInput))
	{
		m_pbInput = 0;
		return SA_ERROR_CANNOT_ATTACH;
	}
	if (m_pbInput->GetSize() < 32768)
		m_pbInput->Resize(32768);
	m_pbInput->SetOutputAlignment(1);
	m_pbInput->Unlock();

	if (IsError(StdAudioDecoder::Attach()))
		return SA_ERROR_CANNOT_ATTACH;
	if (CountOutputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(GetOutputType(&pMajor, &pMinor)))
		return SA_ERROR_CANNOT_ATTACH;
	if (*pMajor != SA_PATCH_AUDIO)
		return SA_ERROR_CANNOT_ATTACH;
	if (pMinor->m_Format != SA_PATCH_RAW)
		return SA_ERROR_CANNOT_ATTACH;
	if (pMinor->m_Intrinsic != SA_INTRINSIC_FLOAT)
		return SA_ERROR_CANNOT_ATTACH;

	m_pfOutput = GetOutputPatch<StdAudioPatchFloat>();
	if (IsError(m_pfOutput))
	{
		m_pfOutput = 0;
		m_pbInput = 0;
		return SA_ERROR_CANNOT_ATTACH;
	}
	m_pfOutput->Unlock();
	return SA_ERROR_OK;
}











// Forgets the buffers and the length, resets the decoder, which also releases its memory pool, and detaches it.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::Detach() // FUNCTION: SHH 0x10c344c0
{
	m_pbInput = 0;
	m_pfOutput = 0;
	m_tLength = SA_TIME_UNKNOWN;
	Reset();
	return StdAudioDecoder::Detach();



}


// Returns the position in seconds that can be heard now, which is 0.21 seconds behind the decoder. It is
// negative at first, and -1.21 instead of SA_TIME_UNKNOWN if nothing has been opened yet.
double StdAudio::StdAudioDecoderOGG::GetOffset() // FUNCTION: SHH 0x10c34510
{
	return m_tOffset - s_fDecoderToDACLatency;
}

// Returns the length in seconds, estimated from the bit rate, or SA_TIME_UNKNOWN if no source was opened.
double StdAudio::StdAudioDecoderOGG::GetLength() // FUNCTION: SHH 0x10c34530
{
	return m_tLength;
}
// Returns true unless the decoder is stopped; a paused decoder counts as playing.
bool StdAudio::StdAudioDecoderOGG::IsPlaying() // FUNCTION: SHH 0x10c34550
{
	return StdAudioProcess::IsPlaying();
}
// Returns true if the decoder has been started, but has not received any data yet.
bool StdAudio::StdAudioDecoderOGG::IsPrerolling() // FUNCTION: SHH 0x10c34570
{
	return IsPlaying() && m_nBytesProcessed == 0;
}
// Always returns false: a pause only takes a decoder to SA_PROCESS_PAUSING, never to SA_PROCESS_PAUSE.
bool StdAudio::StdAudioDecoderOGG::IsPaused() // FUNCTION: SHH 0x10c345b0
{
	return m_State == SA_PROCESS_PAUSE;
}
// Returns true if the decoder is stopped; a paused decoder does not count as stopped.
bool StdAudio::StdAudioDecoderOGG::IsStopped() // FUNCTION: SHH 0x10c345d0
{
	return !IsPlaying();
}
// Creates the input plug and marks it as taking Ogg data.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::CreatePlugs() // FUNCTION: SHH 0x10c34600
{
	if (IsError(StdAudioDecoder::CreatePlugs()))
		return SA_ERROR_CANNOT_ATTACH;
	StdAudioPlug* ppInput = GetInputPlug();
	if (IsError(ppInput))
		return SA_ERROR_CANNOT_ATTACH;
	ppInput->m_MinorType.m_Format = SA_PATCH_OGG;
	ppInput->Unlock();
	return SA_ERROR_OK;

}
// Creates the same input buffer as every other decoder.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderOGG::CreatePatches() // FUNCTION: SHH 0x10c34670
{
	return StdAudioDecoder::CreatePatches();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10c34df0 ??_GStdAudioDecoderOGG@StdAudio@@UAEPAXI@Z

// FUNCTION: SHH 0x10c34e30 ?AcquireInputBuffer@?$StdAudioPatchBase@M@StdAudio@@QAE?AW4SA_ERROR@2@IPAPAMAAI@Z
// Recover the float patch's input-buffer template.
// FUNCTION: SHH 0x10c350d0 ?ReleaseInputBuffer@?$StdAudioPatchBase@M@StdAudio@@QAE?AW4SA_ERROR@2@XZ
// Recover the float patch's release template.
// FUNCTION: SHH 0x10c35150 ?AcquireOutputBuffer@?$StdAudioPatchBase@D@StdAudio@@QAE?AW4SA_ERROR@2@IPAPADAAI@Z
// MATCH-PENDING: R17, one code-free statement (StdAudioPatch.h line 91) at X360 _d lines 506-509 (no code there; owner ruling 2026-12-11)
// FUNCTION: SHH 0x10c35340 ?ReleaseOutputBuffer@?$StdAudioPatchBase@D@StdAudio@@QAE?AW4SA_ERROR@2@XZ
// Recover the byte patch's release template in this unit.
