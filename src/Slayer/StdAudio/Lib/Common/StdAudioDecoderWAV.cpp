
#include "../../StdAudioCoder.h"
#include "../../StdAudioEvent.h"
#include "StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "StdAudioDebug.h"
#include "StdAudioMemory.h"
#include <string.h>
#include "../../StdAudioFilter.h"











// Starts without buffers, ready to read the header of a new file.
StdAudio::StdAudioDecoderWAV::StdAudioDecoderWAV() // FUNCTION: SHH 0x10c356e0
{
	m_pbInput = 0;
	m_pfOutput = 0;
	m_pchCurrent = 0;
	StdAudioDecoderWAV::Reset();

}
// Prepares the decoder for a new file: forgets the position, the open chunks and the sample format.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::Reset() // FUNCTION: SHH 0x10c35760
{
	m_nBytesProcessed = 0;
	m_bExpectHeader = true;
	if (m_pchCurrent)
		ReleaseChunks();
	m_nChunkDepth = 0;
	memset(&m_Fmt, 0, sizeof(m_Fmt));
	return StdAudioProcess::Reset();
}
// Frees the records of the file chunk being read and of the chunks around it.
void StdAudio::StdAudioDecoderWAV::ReleaseChunks() // FUNCTION: SHH 0x10c357d0
{
	while (m_pchCurrent)
	{
		StdAudioChunk* pchParent = m_pchCurrent->pchParent;
		StdAudioMemory::Free(m_pchCurrent);
		m_pchCurrent = pchParent;
		--m_nChunkDepth;
	}
	if (m_nChunkDepth)


		STDAUDIO_DEBUG("Unexpected chunk depth on freeing WAV decoder structure -- was the WAV corrupted?");
}
StdAudio::StdAudioDecoderWAV::~StdAudioDecoderWAV() // FUNCTION: SHH 0x10c35880
{
	ReleaseChunks();
}
// Reads or writes only what every audio process has; a WAV decoder has no settings of its own.
void StdAudio::StdAudioDecoderWAV::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c358e0
{
	StdAudioProcess::XML_Serialize(f);
}
// Works through the file's chunks until it has delivered some sound or skipped a chunk. Gives up at the end.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c35900
{
	SA_ERROR eResult;
	m_bHeartbeatDone = false;
	while (!m_bHeartbeatDone)
	{
		if (m_bExpectHeader)
		{
			eResult = GetChunkHeader();
			if (IsError(eResult))
				return eResult;
			m_bExpectHeader = false;
		}
		else
		{
			if (!m_pchCurrent)
				return SA_ERROR_STREAM_CORRUPT;

			switch (m_pchCurrent->chunk.id)
			{
				case 'FFIR':
					eResult = GetRIFFPayload();
					break;
				case ' tmf':
					eResult = GetFmtPayload();
					break;
				case 'atad':
					eResult = GetDataPayload(timeToWork);
					m_bHeartbeatDone = true;
					break;
				default:
					eResult = GetJunkPayload();
					m_bHeartbeatDone = true;
					break;
			}

			switch (eResult)
			{
				case SA_ERROR_PATCH_EMPTY:
				case SA_ERROR_STREAM_CORRUPT:
					Stop();
				case SA_INFORMATION_PATCH_FULL:
					m_bHeartbeatDone = true;
					break;
				case SA_INFORMATION_IMPEDANCE_CHANGED:
				case SA_ERROR_OK:
					break;
				default:
					return SA_ERROR_STREAM_CORRUPT;
			}

			while (m_pchCurrent && m_pchCurrent->chunk.size + m_pchCurrent->nOffset <= m_nBytesProcessed)
			{
				if (!m_pchCurrent->pchParent)
				{
					Reset();
					GiveUp();
					break;
				}
				else
				{
					StdAudioChunk* pcFinished = m_pchCurrent;
					m_pchCurrent = m_pchCurrent->pchParent;
					StdAudioMemory::Free(pcFinished);
					--m_nChunkDepth;
					m_bExpectHeader = true;
				}
			}
		}
		KickInputPatch();
	}
	return StdAudioProcess::Heartbeat(timeToWork);
}












































// Gets a pointer to exactly sizeInBytes bytes of input and moves the read position on. Fails if fewer bytes are
// available. The caller must release the input buffer when it is done with the data.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::ForceGetInput(void** ppThingToLoad, unsigned int sizeInBytes) // FUNCTION: SHH 0x10c35b60
{
	if (!m_pbInput)
		return SA_ERROR_CANNOT_ATTACH;

	KickInputPatch();
	unsigned int nActualSamples;
	m_pbInput->AcquireOutputBuffer(sizeInBytes, reinterpret_cast<char**>(ppThingToLoad), nActualSamples);
	if (nActualSamples != sizeInBytes)
	{
		m_pbInput->ReleaseOutputBuffer();
		return SA_ERROR_CANNOT_ATTACH;
	}

	m_nBytesProcessed += nActualSamples;
	return SA_ERROR_OK;




}
// Checks that the RIFF file holds WAVE data. The next thing to read is a chunk inside it.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::GetRIFFPayload() // FUNCTION: SHH 0x10c35be0
{
	unsigned long* pRiffType;
	SA_ERROR error = ForceGetInput(reinterpret_cast<void**>(&pRiffType), sizeof(unsigned long));
	if (IsError(error))
		return error;

	unsigned long iRiffType = *pRiffType;
	m_pbInput->ReleaseOutputBuffer();
	LittleEndianToLocal(iRiffType);
	if (iRiffType != 'EVAW')
		return SA_ERROR_STREAM_CORRUPT;

	m_bExpectHeader = true;
	return SA_ERROR_OK;







}
// Reads the sample format and passes it on to the output. Accepts only format 1, uncompressed PCM.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::GetFmtPayload() // FUNCTION: SHH 0x10c35c60
{
	StdAudioPlug* pOutputPlug;
	bool bFormatChanged = false;
	StdAudioChunkFmt* pFmt;
	SA_ERROR eResult = ForceGetInput(reinterpret_cast<void**>(&pFmt), sizeof(StdAudioChunkFmt));
	if (IsError(eResult))
		return eResult;

	m_Fmt = *pFmt;
	LittleEndianToLocal(m_Fmt.dwAvgBytesPerSec);
	LittleEndianToLocal(m_Fmt.dwSamplesPerSec);
	LittleEndianToLocal(m_Fmt.wBitsPerSample);
	LittleEndianToLocal(m_Fmt.wBlockAlign);
	LittleEndianToLocal(m_Fmt.wChannels);
	LittleEndianToLocal(m_Fmt.wFormatTag);

	pOutputPlug = GetOutputPlug();
	if (IsError(pOutputPlug))
	{
		m_pbInput->ReleaseOutputBuffer();
		return SA_ERROR_STREAM_CORRUPT;
	}
	if (m_Fmt.wFormatTag != 1)
	{
		m_pbInput->ReleaseOutputBuffer();
		pOutputPlug->Unlock();
		return SA_ERROR_STREAM_CORRUPT;
	}
	if (pOutputPlug->m_MinorType.m_NumChannels != m_Fmt.wChannels
		|| pOutputPlug->m_MinorType.m_SampleRate != m_Fmt.dwSamplesPerSec)
		bFormatChanged = true;

	pOutputPlug->m_MajorType = SA_PATCH_AUDIO;
	pOutputPlug->m_MinorType.m_Format = SA_PATCH_RAW;
	pOutputPlug->m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
	pOutputPlug->m_MinorType.m_NumChannels = static_cast<unsigned char>(m_Fmt.wChannels);
	pOutputPlug->m_MinorType.m_SampleRate = static_cast<unsigned short>(m_Fmt.dwSamplesPerSec);
	pOutputPlug->m_MinorType.m_BitsPerSample = 32;
	m_MinorType = pOutputPlug->m_MinorType;
	m_pbInput->ReleaseOutputBuffer();
	pOutputPlug->Unlock();

	if (bFormatChanged)
	{
		if (m_ppOutput)
			return m_ppOutput->ChangeImpedance(&pOutputPlug->m_MajorType, &pOutputPlug->m_MinorType);
		else
		{
			AttachToDefaultOutput();
			Attach();
			return SA_INFORMATION_IMPEDANCE_CHANGED;
		}
	}
	return SA_ERROR_OK;
}










// Converts 8-bit, 16-bit or 32-bit float samples to float and adds them to the output, until the output buffer
// or the chunk ends. Returns an error if the input runs dry. Any other sample size makes it loop forever.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::GetDataPayload(const double& timeToWork) // FUNCTION: SHH 0x10c35ea0 // MATCH-PENDING: R17, explicit heartbeat and output pointer comparisons in AcquireOutputBuffer affect only the inline budget.
{
	if (!m_pfOutput || !m_pbInput)
		return SA_ERROR_CANNOT_ATTACH;

	unsigned short wBitsPerSample = m_Fmt.wBitsPerSample;
	unsigned int nRequestedOutgoingFrames = DetermineFramesToProcess(timeToWork) * m_Fmt.wChannels;
	float* pfOutput;
	unsigned int nActualIncomingBytes;
	unsigned int nActualOutgoingFrames;
	m_pfOutput->AcquireInputBuffer(nRequestedOutgoingFrames, &pfOutput, nActualOutgoingFrames);
	if (!nActualOutgoingFrames)
	{
		m_pfOutput->ReleaseInputBuffer();
		return SA_INFORMATION_PATCH_FULL;
	}

	int nRequestedIncomingBytes = (wBitsPerSample / 8) * nActualOutgoingFrames;
	unsigned int nRemainingBytesInPacket = m_pchCurrent->chunk.size + m_pchCurrent->nOffset - m_nBytesProcessed;
	if (static_cast<unsigned int>(nRequestedIncomingBytes) > nRemainingBytesInPacket)
		nRequestedIncomingBytes = nRemainingBytesInPacket;

	unsigned char* pbInput;
	while (nRequestedIncomingBytes)
	{
		KickInputPatch();
		m_pbInput->AcquireOutputBuffer(nRequestedIncomingBytes, reinterpret_cast<char**>(&pbInput), nActualIncomingBytes);
		if (!nActualIncomingBytes)
		{
			m_pfOutput->ReleaseInputBuffer();
			m_pbInput->ReleaseOutputBuffer();
			return SA_ERROR_PATCH_EMPTY;
		}

		nRequestedIncomingBytes -= nActualIncomingBytes;
		m_nBytesProcessed += nActualIncomingBytes;
		unsigned int nBits = wBitsPerSample / m_Fmt.wChannels;
		short i16;
		float f32;
		while (nActualIncomingBytes > 0)
		{
			switch (wBitsPerSample)
			{
				case 8:
					*pfOutput += static_cast<float>(*pbInput++ - 128) / 128.0;
					++pfOutput;
					--nActualIncomingBytes;
					break;
				case 16:
				{
					i16 = *reinterpret_cast<short*>(pbInput);
					LittleEndianToLocal(i16);
					*pfOutput++ += static_cast<float>(i16) / 32768.0;
					pbInput += sizeof(short);
					nActualIncomingBytes -= sizeof(short);
					break;
				}
				case 32:
				{
					f32 = *reinterpret_cast<float*>(pbInput);
					LittleEndianToLocal(f32);
					*pfOutput++ += f32;
					pbInput += sizeof(float);
					nActualIncomingBytes -= sizeof(float);
					break;
				}
			}
		}
		if (nRequestedIncomingBytes < 0)
			nRequestedIncomingBytes = 0;
		m_pbInput->ReleaseOutputBuffer();
	}

	m_pfOutput->ReleaseInputBuffer();
	return SA_ERROR_OK;
}



































// Skips the rest of a chunk that the decoder has no use for. Returns an error if the input runs out first.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::GetJunkPayload() // FUNCTION: SHH 0x10c361b0
{
	if (!m_pfOutput || !m_pbInput)
		return SA_ERROR_CANNOT_ATTACH;

	unsigned int nBytesLeft = m_pchCurrent->chunk.size + m_pchCurrent->nOffset - m_nBytesProcessed;
	while (nBytesLeft)
	{
		KickInputPatch();
		char* pbInput;
		unsigned int nActualIncomingBytes;
		m_pbInput->AcquireOutputBuffer(nBytesLeft, &pbInput, nActualIncomingBytes);
		if (!nActualIncomingBytes)
		{
			m_pbInput->ReleaseOutputBuffer();
			return SA_ERROR_PATCH_EMPTY;
		}
		nBytesLeft -= nActualIncomingBytes;
		m_nBytesProcessed += nActualIncomingBytes;
		m_pbInput->ReleaseOutputBuffer();
	}
	return SA_ERROR_OK;
}

















// Reads the header of the next chunk and makes that chunk the current one, inside the chunk that was current
// before. Returns SA_ERROR_PATCH_EMPTY if there is no input, or another error if the header is incomplete.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::GetChunkHeader() // FUNCTION: SHH 0x10c36270
{
	if (!m_pbInput)
		return SA_ERROR_CANNOT_ATTACH;

	KickInputPatch();
	StdAudioChunkHeader* pChunk;
	unsigned int nActualSamples;
	m_pbInput->AcquireOutputBuffer(sizeof(StdAudioChunkHeader), reinterpret_cast<char**>(&pChunk), nActualSamples);
	if (!nActualSamples)
	{
		m_pbInput->ReleaseOutputBuffer();
		return SA_ERROR_PATCH_EMPTY;
	}
	if (nActualSamples != sizeof(StdAudioChunkHeader))
	{
		m_pbInput->ReleaseOutputBuffer();
		return SA_ERROR_CANNOT_ATTACH;
	}
	StdAudioChunk* pNewChunk = static_cast<StdAudioChunk*>(StdAudioMemory::Malloc(sizeof(StdAudioChunk)));
	pNewChunk->chunk.id = pChunk->id;
	pNewChunk->chunk.size = pChunk->size;
	m_pbInput->ReleaseOutputBuffer();
	m_nBytesProcessed += sizeof(StdAudioChunkHeader);
	pNewChunk->nOffset = m_nBytesProcessed;
	LittleEndianToLocal(pNewChunk->chunk.id);
	LittleEndianToLocal(pNewChunk->chunk.size);
	pNewChunk->pchParent = m_pchCurrent;
	m_pchCurrent = pNewChunk;
	++m_nChunkDepth;
	return SA_ERROR_OK;
}










// Resets the decoder when it is stopped, so that it starts again with a file header. Then leaves the event to
// the base class.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c36390
{
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_STOP:
			if (m_bIsAttached && m_pbInput)
			{
				ReleaseChunks();
				Reset();
			}
			break;
	}

	return StdAudioDecoder::ProcessEvent(pCurrentEvent);


}
// Finds the input and output buffers. Fails unless WAV data comes in and raw float samples go out.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::Attach() // FUNCTION: SHH 0x10c363f0
{
	if (CountInputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;

	SA_PATCH_MAJOR_TYPE* pMajor;
	StdAudioPatchMinorType* pMinor;
	if (IsError(GetInputType(&pMajor, &pMinor)))
		return SA_ERROR_CANNOT_ATTACH;
	if (*pMajor != SA_PATCH_AUDIO)
		return SA_ERROR_CANNOT_ATTACH;
	if (pMinor->m_Format != SA_PATCH_WAV)
		return SA_ERROR_CANNOT_ATTACH;

	m_pbInput = GetInputPatch<StdAudioPatchByte>();
	if (IsError(m_pbInput))
	{
		m_pbInput = 0;
		return SA_ERROR_CANNOT_ATTACH;
	}
	m_pbInput->SetInputAlignment(16);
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








// Forgets the buffers, frees the chunk records and detaches the decoder.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::Detach() // FUNCTION: SHH 0x10c365b0
{
	m_pbInput = 0;
	m_pfOutput = 0;
	ReleaseChunks();
	return StdAudioDecoder::Detach();


}
// Creates the input plug and marks it as taking WAV data.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::CreatePlugs() // FUNCTION: SHH 0x10c365e0
{
	if (IsError(StdAudioDecoder::CreatePlugs()))
		return SA_ERROR_CANNOT_ATTACH;
	StdAudioPlug* ppInput = GetInputPlug();
	if (IsError(ppInput))
		return SA_ERROR_CANNOT_ATTACH;
	ppInput->m_MinorType.m_Format = SA_PATCH_WAV;
	ppInput->Unlock();
	return SA_ERROR_OK;

}
// Adds nothing to the input buffer that the base decoder creates.
StdAudio::SA_ERROR StdAudio::StdAudioDecoderWAV::CreatePatches() // FUNCTION: SHH 0x10c36650
{
	return StdAudioDecoder::CreatePatches();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10c36a70 ??_GStdAudioDecoderWAV@StdAudio@@UAEPAXI@Z

// FUNCTION: SHH 0x10c36ab0 ??$LittleEndianToLocal@K@StdAudio@@YAXAAK@Z
// FUNCTION: SHH 0x10c36ac0 ??$LittleEndianToLocal@G@StdAudio@@YAXAAG@Z
// FUNCTION: SHH 0x10c36ad0 ??$LittleEndianToLocal@F@StdAudio@@YAXAAF@Z
// FUNCTION: SHH 0x10c36ae0 ??$LittleEndianToLocal@M@StdAudio@@YAXAAM@Z
