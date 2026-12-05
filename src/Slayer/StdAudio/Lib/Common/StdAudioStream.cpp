#include "../../StdAudioPlayer.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "StdAudioDebug.h"
#include "StdAudioLockAuto.h"
#include "../../../Standard/StdFileRequest.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdFileName.h"
#include "../../../StdGlobal/EGInterface.h"
#include <TXMLPropertyFormatter.hpp>
using namespace StdAudio;
namespace StdAudio {
// GLOBAL: SHH 0x11b7ce74
unsigned int s_nStreams = 0;
static StdAudioString SA_NAME_OUTPUT("Output");
// GLOBAL: SHH 0x11b7ce88
StdAudioLock s_lStreamCount; }
StdAudio::StdAudioStream::StdAudioStream() // FUNCTION: SHH 0x10c5f930
{
	m_Length = 0;
	m_hFile = 0;
	m_pbOutput = 0;
	m_Size = sizeof(StdAudioStream);
	m_Type = SA_ITEM_STREAM;
	m_cQualifiedFileAndPathBuffer[0] = '\0';
	m_sQualifiedFileAndPath = m_cQualifiedFileAndPathBuffer;
	m_bIsCounted = false;
	m_bIsReadPending.Set(false);
	m_bIsOpening.Set(false);
	m_bIsDetaching.Set(false);
	unk5C.Set(false);
	StdAudioStream::Reset();
}
StdAudio::StdAudioStream::~StdAudioStream() // FUNCTION: SHH 0x10c5fab0
{
	unk5C.Set(true);
	if (m_bIsAttached)
	{






		STDAUDIO_DEBUG("Stream is attached at destroy time!");
		DumpToDebug();
	}
	while ((m_bIsOpening.Get() || m_bIsReadPending.Get()) && !m_pContext->IsDying())
	{

		STDAUDIO_DEBUG("Read or opening pending during object destruction; waiting");
		StdAudioRest::Rest();
	}
	StdAudioLockAuto autoLock(m_lReadIssue);
	if (m_hFile)
	{



		STDAUDIO_DEBUG("Closing file");
		StdFile::AsyncClose(m_hFile, 0, 0, 0);
	}
	{
		StdAudioLockAuto autoLock(s_lStreamCount);
		if (m_bIsCounted)
		{
			s_nStreams--;
			m_bIsCounted = false;
		}
	}
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::Reset() // FUNCTION: SHH 0x10c5fd10
{
	while (m_bIsReadPending.Get() && !m_pContext->IsDying())
	{










		STDAUDIO_DEBUG("Read or opening pending during stream reset; waiting");
		StdAudioRest::Rest();
	}
	m_nReadHead = 0;
	return StdAudioProcess::Reset();
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::Prebuffer() // FUNCTION: SHH 0x10c5fda0
{
	return SA_ERROR_OK;
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::Prebuffer(StdAudioString sFileName) // FUNCTION: SHH 0x10c5fdb0
{
	m_FileName = sFileName;
	return Prebuffer();
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c5fe20
{
	switch (pCurrentEvent->m_EventType)
	{
	case SA_EVENT_STOP:
		Detach();
		break;
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}
namespace StdAudio
{
static bool CheckDeferredDestroy(StdAudioStream* pStream)
{
	StdAudioPlayer* pPlayer = 0;
	if (pStream)
		pPlayer = pStream->m_pParentPlayer;
	if (pPlayer && pPlayer->unk7C.Get())
	{













		STDAUDIO_DEBUG("Deferred destruction of player and dependents occurring on I/O:");
		pPlayer->DumpToDebug();
		pStream->m_bIsOpening.Set(false);
		pStream->m_bIsReadPending.Set(false);
		pPlayer->Detach();
		pPlayer->DestroyDependents();
		delete pPlayer;
		return true;
	}
	return false;
}
static void StdAudioStreamOpenCallback(StdFileCallbackResults& results, void* pData) // FUNCTION: SHH 0x10c61330 static StdAudio::StdAudioStreamOpenCallback
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(pData);
	if (!pStream->m_pContext || !pStream->m_Id || IsError(pStream->m_Id))
	{













		STDAUDIO_DEBUG("Invalid context callback on open -- audio engine may have been shut down");
		return;
	}
	if (results.ErrorCode)
	{

		STDAUDIO_DEBUG(*TString("Error in AsyncOpen: file name %s: does input stream file exist?", *pStream->m_sQualifiedFileAndPath));
		if (pStream->m_pParentPlayer)
			pStream->m_pParentPlayer->Stop();
		else
			pStream->Stop();
		pStream->m_bIsOpening.Set(false);
		return;
	}
	else
	{
		pStream->m_Length = StdFile::Length(*pStream->m_sQualifiedFileAndPath);
		if (pStream->m_Length <= 0)
		{











			STDAUDIO_DEBUG(*TString("Stream not found: %s", *pStream->m_sQualifiedFileAndPath));
			pStream->m_pbOutput->Unlock();
			if (pStream->m_pParentPlayer)
				pStream->m_pParentPlayer->Stop();
			else
				pStream->Stop();
		}
		if (CheckDeferredDestroy(pStream))
			return;
		pStream->m_bIsOpening.Set(false);
	}
}
static void StdAudioStreamReadCallback(StdFileCallbackResults& results, void* pData) // FUNCTION: SHH 0x10c60530 static StdAudio::StdAudioStreamReadCallback
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(pData);
	if (!pStream->m_pContext || !pStream->m_Id || IsError(pStream->m_Id))
	{

























		STDAUDIO_DEBUG("Invalid context callback on read -- engine may have been shut down");
		return;
	}
	if (results.ErrorCode)
	{

		STDAUDIO_DEBUG("Error in AsyncRead: does input stream file exist?");
		pStream->Stop();
		return;
	}
	StdAudioPatchByte* ppbOutput = pStream->m_pbOutput;
	if (ppbOutput)
	{
		if (IsError(ppbOutput->m_Id))
		{





			STDAUDIO_DEBUG("Async callback received after outgoing patch was destroyed!");
			return;
		}
		SA_ERROR eResult;
		while (IsError(eResult = ppbOutput->Lock()))
		{
			if (eResult == SA_ERROR_CANNOT_LOCK)
				StdAudioRest::Rest();
			else


				STDAUDIO_DEBUG("Could not lock downstream patch for release of buffer");
		}
		ppbOutput->unk5C.Set(false);
		ppbOutput->ReleaseInputBuffer();
		ppbOutput->Unlock();
	}
	else
	{



		STDAUDIO_DEBUG("Input buffer vanished -- was stream detached?");
	}
	if (!ppbOutput->m_bBufferEnabled.Get())
	{

		STDAUDIO_DEBUG("Buffer disabled at conclusion of read!");
		pStream->DumpToDebug();
	}
	if (CheckDeferredDestroy(pStream))
		return;
	pStream->m_bIsReadPending.Set(false);
}
static void StdAudioStreamSeekCallback(StdFileCallbackResults& results, void* pData) // FUNCTION: SHH 0x10c608c0 static StdAudio::StdAudioStreamSeekCallback
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(pData);
	if (results.ErrorCode)
	{








		STDAUDIO_DEBUG("Error in AsyncSeek: does input stream file exist?");
		pStream->Stop();
	}
	else
	{
		pStream->m_bIsReadPending.Set(false);
	}
}
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c5fe60
{
	unsigned int nRequestedSamples;
	StdAudioLockAuto autoLock(m_lReadIssue);
	if (m_bIsOpening.Get() || m_bIsReadPending.Get() || m_bIsDetaching.Get() || !m_pParentPlayer || (m_pParentPlayer && m_pParentPlayer->unk7C.Get()) || !m_hFile || !m_Length || !m_bIsAttached)
		return StdAudioProcess::Heartbeat(timeToWork);
	if (m_pbOutput && m_pbOutput->HasWriters())
		m_pbOutput->Heartbeat(0.0);
	if (m_nReadHead >= static_cast<unsigned int>(m_Length) && m_pParentPlayer && m_pParentPlayer->WillLoop())
	{
		m_bIsReadPending.Set(true);
		m_nReadHead = 0;
		int sfErr = StdFile::AsyncSeek(m_hFile, SeekPosStart, 0, StdAudioStreamSeekCallback, 0, this);
		if (sfErr)
		{


























































			STDAUDIO_DEBUG("Async seek request rejected");
			Stop();
			return SA_ERROR_PATCH_EMPTY;
		}
		return StdAudioProcess::Heartbeat(timeToWork);
	}
	if (m_nReadHead >= static_cast<unsigned int>(m_Length))
		return StdAudioProcess::Heartbeat(timeToWork);
	nRequestedSamples = 0x30000;
	if (!m_pbOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (m_pbOutput->HasWriters())
		return StdAudioProcess::Heartbeat(timeToWork);
	if (IsError(m_pbOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;
	if (m_nReadHead + 0x30000 > static_cast<unsigned int>(m_Length))
		nRequestedSamples = m_Length - m_nReadHead;
	if (m_nReadHead + 0x2000 >= static_cast<unsigned int>(m_Length))
	{
		m_pbOutput->SetInputAlignment(1);
		nRequestedSamples = m_Length - m_nReadHead;
		if (m_nReadHead >= static_cast<unsigned int>(m_Length))
		{
			m_pbOutput->Unlock();




































			STDAUDIO_DEBUG("Read head exceeded length");
			return StdAudioProcess::Heartbeat(timeToWork);
		}
	}
	unsigned int nActualSamples;
	m_pbOutput->AcquireInputBuffer(nRequestedSamples, &m_pReadBuffer, nActualSamples);
	if (nActualSamples)
	{
		m_bIsReadPending.Set(true);
		m_pbOutput->unk5C.Set(true);
		m_nReadHead += nActualSamples;
		int sfErr = StdFile::AsyncRead(m_hFile, nActualSamples, m_pReadBuffer, StdAudioStreamReadCallback, 0, this);
		if (sfErr)
		{












			STDAUDIO_DEBUG("Async read request rejected");
			Stop();
			m_pbOutput->ReleaseInputBuffer();
			m_pbOutput->Unlock();
			return SA_ERROR_PATCH_EMPTY;
		}
	}
	else
	{
		m_pbOutput->ReleaseInputBuffer();
	}
	m_pbOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);
}
unsigned int StdAudio::StdAudioStream::GetDataLength() // FUNCTION: SHH 0x10c60940
{
	if (m_Length)
		return m_Length;
	return SA_ERROR_UNKNOWN_LENGTH;
}
void StdAudio::StdAudioStream::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c60970
{
	StdAudioProcess::XML_Serialize(f);
	if (f.XML_IsReading())
	{
		TString fileName;
		fileName = *m_FileName;










		STDAUDIO_DEBUG("Serializing into temp name!");
		f.XML_Attr("FileName", fileName);
		m_FileName = fileName.GetBufPtr();
	}
	else
	{
		TString fileName;
		if (!m_FileName.IsEmpty())
		{
			TFileName tfnFile(*m_FileName, LOWERCASE);
			fileName = tfnFile.GetFile(REMOVE_EXT);
		}
		f.XML_Attr("FileName", fileName);
	}
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::Attach() // FUNCTION: SHH 0x10c60b10
{
	m_bIsDetaching.Set(false);
	StdAudioLockAuto readLock(m_lReadIssue);
	if (!m_pParentPlayer || (m_pParentPlayer && m_pParentPlayer->unk7C.Get()))
	{





		STDAUDIO_DEBUG("Can't attach right now; parent player is being destroyed");
		return SA_ERROR_CANNOT_ATTACH;
	}
	if (m_pContext->GetPreCaching())
	{


		STDAUDIO_DEBUG(*TString("Attempted to attach stream %s during precache phase", *m_FileName));
		if (true)
			return SA_ERROR_CANNOT_ATTACH;
		return SA_ERROR_CANNOT_ATTACH;
	}
	if (m_FileName == "")
		return SA_ERROR_CANNOT_ATTACH;
	if (CountOutputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;
	StdAudioPlug* ppOutput = GetOutputPlug();
	if (ppOutput->m_MajorType != SA_PATCH_AUDIO || ppOutput->m_MinorType.m_Intrinsic != SA_INTRINSIC_BYTE)
	{
		ppOutput->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	ppOutput->Unlock();
	if (m_sQualifiedFileAndPath.IsEmpty())
	{
		strcpy(m_cQualifiedFileAndPathBuffer, *m_FileName);
		if (m_pContext->GetFileAccessMethod() == SA_USING_RESOURCE_MANAGER)
		{
			TFileName tfnInput(*m_sQualifiedFileAndPath, LOWERCASE);
			TFileName tfnOutput;
			if (IStandard->base.pIF->pRes->QueryPath(tfnInput.GetFile(REMOVE_EXT), RESOURCETYPE_OGG_VORBIS, tfnOutput))
			{
				tfnOutput.GetFullFilePath(m_cQualifiedFileAndPathBuffer);
			}
			else
			{













				STDAUDIO_DEBUG(*TString("Stream not found: %s", *m_sQualifiedFileAndPath));
				if (true)
					return SA_ERROR_CANNOT_ATTACH;
			}
		}
	}
	if (IsError(Prebuffer()))
		return SA_ERROR_CANNOT_ATTACH;
	m_pbOutput = GetOutputPatch<StdAudioPatchByte>();
	if (IsError(m_pbOutput))
		return SA_ERROR_CANNOT_ATTACH;
	if (m_pbOutput->GetSize() != 0x30000)
	{
		m_pbOutput->Resize(0x30000);
		m_pbOutput->SetInputAlignment(0x2000);
	}
	if (!m_hFile)
	{
		m_bIsOpening.Set(true);
		m_hFile = StdFile::AsyncOpen(ReadAccess, *m_sQualifiedFileAndPath, StdAudioStreamOpenCallback, 0, this);
	}
	m_pbOutput->Unlock();
	StdAudioLockAuto streamLock(s_lStreamCount);
	if (!m_bIsCounted)
	{
		if (++s_nStreams > 8)
		{
			--s_nStreams;


















			STDAUDIO_DEBUG(*TString("Too many simultaneous streams; refusing request to play %s", *m_sQualifiedFileAndPath));
			return SA_ERROR_CANNOT_ATTACH;
		}
	}
	m_bIsCounted = true;
	return StdAudioProcess::Attach();
}
// Compiler-generated in this object:
// FUNCTION: SHH 0x10c623f0 ??_EStdAudioStream@StdAudio@@UAEPAXI@Z
StdAudio::SA_ERROR StdAudio::StdAudioStream::Detach() // FUNCTION: SHH 0x10c615c0
{
	StdAudioLockAuto autoLock(m_lReadIssue);
	m_bIsDetaching.Set(true);
	{
		StdAudioLockAuto autoLock(s_lStreamCount);
		if (m_bIsCounted)
		{
			s_nStreams--;
			m_bIsCounted = false;
		}
	}
	if (m_hFile)
	{
		StdFile::AsyncClose(m_hFile, 0, 0, 0);
		m_hFile = 0;
	}
	if (m_bIsReadPending.Get() && !m_pContext->IsDying())
	{
		m_pParentPlayer->unk7C.Set(true);







		STDAUDIO_DEBUG("Rejecting read request; can't detach right now");
		DumpToDebug();
		return SA_ERROR_CANNOT_DETACH;
	}
	if (m_bIsOpening.Get())
	{






		STDAUDIO_DEBUG("Closing while opening!");
		StdAudioRest::Rest();
	}
	if (m_bIsReadPending.Get())
	{
		STDAUDIO_DEBUG("Pending read somehow set up during detach; memory stomp may occur");
	}
	Reset();
	if (m_bIsReadPending.Get())
	{






		STDAUDIO_DEBUG("Pending read set up somehow during detach; memory stomp may occur");
	}
	m_bIsAttached = false;
	return SA_ERROR_OK;
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::CreatePlugs() // FUNCTION: SHH 0x10c61850
{
	StdAudioGroup* pgOutputs = 0;
	StdAudioPlug* pplOutput = 0;
	unsigned int nOutputs = CountOutputPlugs();
	Mem_PushCategory("Stream plugs", MEMORYGROUP_AUDIO);
	if (!m_OutputPlugs)
	{
		pgOutputs = new StdAudioGroup;
		pgOutputs->Lock();
		InsertToPossessions(pgOutputs->m_Id);
		m_OutputPlugs = pgOutputs->m_Id;
	}
	if (!nOutputs)
	{
		pplOutput = new StdAudioPlug;
		pplOutput->Lock();
		pplOutput->SetName(SA_NAME_OUTPUT);
		InsertToPossessions(pplOutput->m_Id);
		pplOutput->m_Process = m_Id;
		pplOutput->m_bIsInput = false;
		pplOutput->m_MinorType.m_Format = SA_PATCH_RAW;
		pplOutput->m_MinorType.m_Intrinsic = SA_INTRINSIC_BYTE;
		pplOutput->m_MinorType.m_BitsPerSample = 8;
	}
	Mem_PopCategory("Stream plugs");
	if (pgOutputs && pplOutput)
	{
		pgOutputs->InsertLockless(pplOutput->m_Id);
		pgOutputs->Unlock();
		pplOutput->Unlock();
	}
	return StdAudioEmitter::CreatePlugs();
}
