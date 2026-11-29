#include "../../StdAudioPlayer.h"
#include "../../StdAudioEvent.h"



















StdAudio::StdAudioStream::StdAudioStream() // STUB: SHH 0x10c5f930
{ // The stream member initialization still differs in its exception frame.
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

// StdAudio::StdAudioStream::~StdAudioStream() // STUB: SHH 0x10c5fab0
// Async close requires the Standard file API and hash-backed audio context.






























// StdAudio::SA_ERROR StdAudio::StdAudioStream::Reset() // STUB: SHH 0x10c5fd10
// The pending-read wait requires StdAudioContext::IsDying.


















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

// STUB: SHH 0x10c61330 static StdAudio::StdAudioStreamOpenCallback
// The open callback needs the Standard async file result and stream synchronization helpers.

































// STUB: SHH 0x10c60530 static StdAudio::StdAudioStreamReadCallback
// The read callback needs the Standard async file result and stream synchronization helpers.

















































// STUB: SHH 0x10c608c0 static StdAudio::StdAudioStreamSeekCallback
// The seek callback needs the Standard async file result and stream synchronization helpers.





































// StdAudio::SA_ERROR StdAudio::StdAudioStream::Heartbeat(const double& timeToWork) // STUB: SHH 0x10c5fe60
// The streaming read/seek paths and async callbacks need the Standard file API.











































































































































unsigned int StdAudio::StdAudioStream::GetDataLength() // FUNCTION: SHH 0x10c60940
{
	if (m_Length)
		return m_Length;
	return SA_ERROR_UNKNOWN_LENGTH;

}

// void StdAudio::StdAudioStream::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10c60970
// The serializer needs the Standard XML formatter and file metadata import.
























// StdAudio::SA_ERROR StdAudio::StdAudioStream::Attach() // STUB: SHH 0x10c60b10
// Asynchronous open, buffering and teardown need the Standard file API.






































































































// StdAudio::SA_ERROR StdAudio::StdAudioStream::Detach() // STUB: SHH 0x10c615c0
// The async close and pending-read logic need the Standard file API and context.












































































// StdAudio::SA_ERROR StdAudio::StdAudioStream::CreatePlugs() // STUB: SHH 0x10c61850
// Decoder/plug setup needs the PC decoder and byte-patch declarations.













































// Compiler-generated in this object:
// FUNCTION: SHH 0x10c623f0 ??_EStdAudioStream@StdAudio@@UAEPAXI@Z
