#include "Slayer\Standard\TXMLPropertyFormatter.h"
#include <TXMLPropertyFormatter.hpp>
#include "../../StdAudioPlayer.h"
#include "StdAudioContext.h"
#include "../../StdAudioCoder.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioPlug.h"
#include "StdAudioPatch.h"
#include "StdAudioDebug.h"
#include "StdAudioLockAuto.h"
#include "../../../Standard/StdMemory.h"
#include <string.h>
#include "../../../Standard/StdFileName.h"
// include: c:\slayer\PC
using namespace StdAudio;
namespace StdAudio {
struct StdAudioConfigPlayerParams {
	char nLoopCount;
	char IsStreaming;
	unsigned short nFileIndex;
};
}
namespace {

// GLOBAL: SHH 0x11b7c980
static int s_Players;
}
#include "../../StdAudioFilter.h"
StdAudioPlayer::StdAudioPlayer() // FUNCTION: SHH 0x10c4dd70
{
	m_Type = SA_ITEM_PLAYER;
	++s_Players;
	m_FormatType = SA_PATCH_RAW;
	m_Source = 0;
	m_Patch = 0;
	m_Decoder = 0;
	m_bIsStreaming = false;
	unk7C.Set(false);
	m_nLoopCount = 0;
	m_nLoopsLeft = 0;
	m_pSource = 0;
	m_pDecoder = 0;
	m_pPatch = 0;
	m_cFileName[0] = 0;
	m_FileName = m_cFileName;
	m_Size = sizeof(StdAudioPlayer);
}

// Nothing to release beyond the members; the player's source and decoder are owned as possessions.
StdAudioPlayer::~StdAudioPlayer() // FUNCTION: SHH 0x10c4deb0
{
}
// Moves the player to another audio context and renumbers the ids of its source, patch and decoder.
int StdAudioPlayer::MoveToContext(StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c4df20
{
	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{
		StdAudioGroup::MoveToContext(context, idHash);
		pNewContext->MapUniqueId(m_Source, idHash);
		pNewContext->MapUniqueId(m_Patch, idHash);
		pNewContext->MapUniqueId(m_Decoder, idHash);
	}
	return m_Id;
}









// Creates the output plug before the possessions that every process has.
SA_ERROR StdAudioPlayer::CreatePossessions() // FUNCTION: SHH 0x10c4dfa0
{
	CreateOutputPlug();
	return StdAudioProcess::CreatePossessions();
}

// Attaches the player and connects its decoder to the given process. Fails while there is no decoder.
SA_ERROR StdAudioPlayer::AttachTo(int idDownstreamProcess) // FUNCTION: SHH 0x10c4dfd0
{
	Attach();
	if (m_pDecoder)
	{
		m_pDecoder->Detach();
		m_pDecoder->m_pParentPlayer = this;
		m_pDecoder->AttachTo(idDownstreamProcess);
		return m_pDecoder->Attach();
	}
	return SA_ERROR_CANNOT_ATTACH;
}










// Creates the plug named "Output" for float samples and the group that holds it, unless the player already has
// output plugs.
SA_ERROR StdAudioPlayer::CreateOutputPlug() // FUNCTION: SHH 0x10c4e060
{
	if (!m_OutputPlugs)
	{
		Mem_PushCategory("Player output plugs", MEMORYGROUP_AUDIO);
		StdAudioGroup* pgOutputs = new StdAudioGroup;
		pgOutputs->Lock();
		InsertToPossessions(pgOutputs->m_Id);
		m_OutputPlugs = pgOutputs->m_Id;

		StdAudioPlug* ppOutput = new StdAudioPlug;
		Mem_PopCategory("Player output plugs");
		ppOutput->Lock();
		InsertToPossessions(ppOutput->m_Id);
		ppOutput->m_bIsInput = false;
		ppOutput->m_MinorType.m_Format = SA_PATCH_RAW;
		ppOutput->m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
		ppOutput->m_MinorType.m_BitsPerSample = 32;
		ppOutput->m_Process = m_Id;
		ppOutput->SetName(SA_NAME_OUTPUT);
		pgOutputs->InsertLockless(ppOutput->m_Id);
		ppOutput->Unlock();
		pgOutputs->Unlock();
	}
	return SA_ERROR_OK;
}





// Sets the file format on the player and on its source. A format other than Ogg does not last: SetFileName(),
// which Attach() calls as well, always sets both back to Ogg. Fails when there is no source.
SA_ERROR StdAudioPlayer::SetFormatType(SA_PATCH_FORMAT_TYPE pfType) // FUNCTION: SHH 0x10c4e1f0
{
	StdAudioPatchMinorType* pMinor;
	StdAudioSource* pSource = LockTurn<StdAudioSource>(m_Source);
	if (IsError(pSource))
		return SA_ERROR_NOT_FOUND;

	pSource->m_pParentPlayer = this;
	m_FormatType = pfType;

	SA_PATCH_MAJOR_TYPE* pMajor;
	if (IsError(pSource->GetOutputType(&pMajor, &pMinor)))
	{
		pSource->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}

	pMinor->m_Format = m_FormatType;
	pSource->Unlock();
	return SA_ERROR_OK;
}





// Always chooses Ogg Vorbis. The early return skips the check of the file extension below it.
SA_ERROR StdAudioPlayer::DetermineFormatTypeFromFileName(StdAudioString fileName) // FUNCTION: SHH 0x10c4e2b0
{
	// NOTE: The PC build forces Ogg decoding before the extension checks.
	m_FormatType = SA_PATCH_OGG;
	return SA_ERROR_OK;

	if (fileName.IsEmpty())
		return SA_ERROR_NULL_POINTER;

	char cNameBuffer[512];
	char* pNameBuffer = cNameBuffer;
	const char* pFileName = *fileName;
	while (*pFileName && *pFileName++ != '.') {}

	if (!*pFileName)
	{

		STDAUDIO_DEBUG("Could not find extension in file name");
		m_FormatType = SA_PATCH_RAW;
		return SA_ERROR_NULL_POINTER;
	}
	while ((*pNameBuffer++ = *pFileName++) != '\0') {}


	StdAudioString sExt(cNameBuffer);
	if (sExt == "wav")
		m_FormatType = SA_PATCH_WAV;
	if (sExt == "ogg")
		m_FormatType = SA_PATCH_OGG;
	if (sExt == "xma")
		m_FormatType = SA_PATCH_XMA;
	if (sExt == "AT3")
		m_FormatType = SA_PATCH_ATRAC3;
	if (sExt == "AC3")
		m_FormatType = SA_PATCH_DOLBY_AC3;

	if (m_FormatType == SA_PATCH_RAW)
	{






		STDAUDIO_DEBUG("Unknown file type");
	}
	return SA_ERROR_OK;
}



// Creates the WAV or Ogg decoder for the current format, along with its plugs and input patch. Every other
// format fails.
SA_ERROR StdAudioPlayer::CreateDecoder() // FUNCTION: SHH 0x10c4e5c0
{
	StdAudioPatchByte* ppbInput;
	StdAudioDecoder* pDecoder = 0;

	Mem_PushCategory("Decoders", MEMORYGROUP_AUDIO);
	switch (m_FormatType)
	{
		case SA_PATCH_WAV:
			pDecoder = new StdAudioDecoderWAV;
			InsertToPossessions(pDecoder->m_Id);
			break;
		case SA_PATCH_OGG:
			pDecoder = new StdAudioDecoderOGG;
			InsertToPossessions(pDecoder->m_Id);
			break;
	}
	Mem_PopCategory("Decoders");

	if (!pDecoder)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(pDecoder->Lock()))
		return SA_ERROR_CANNOT_ATTACH;

	m_Decoder = pDecoder->m_Id;
	pDecoder->CreatePlugs();
	pDecoder->CreatePatches();
	InsertLockless(pDecoder->m_Id);

	ppbInput = pDecoder->GetInputPatch<StdAudioPatchByte>();
	if (IsError(ppbInput))
	{
		pDecoder->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	InsertLockless(ppbInput->m_Id);
	m_Patch = ppbInput->m_Id;
	pDecoder->Unlock();
	ppbInput->Unlock();
	return SA_ERROR_OK;
}






















// Makes the player ready to play its file: creates the source and the decoder if they are missing, and connects
// them through the decoder's input patch. Fails without a file name.
SA_ERROR StdAudioPlayer::Attach() // FUNCTION: SHH 0x10c4e7b0
{
	StdAudioSource* pSource;
	SA_ERROR eResult;
	StdAudioPlug* pipDecoder;
	StdAudioDecoder* pDecoder;

	if (m_FileName == "")
		return SA_ERROR_CANNOT_ATTACH;

	eResult = SetFileName(m_FileName);
	if (IsError(eResult))
		return eResult;
	if (!m_Source)
		return SA_ERROR_CANNOT_ATTACH;

	if (!m_Decoder)
		CreateDecoder();

	pSource = LockTurn<StdAudioSource>(m_Source);
	if (IsError(pSource))
		return SA_ERROR_CANNOT_ATTACH;
	m_pSource = pSource;
	pSource->Unlock();

	pDecoder = LockTurn<StdAudioDecoder>(m_Decoder);
	if (IsError(pDecoder))
		return SA_ERROR_CANNOT_ATTACH;
	m_pDecoder = pDecoder;
	pDecoder->m_pParentPlayer = this;
	pDecoder->Unlock();

	if (!pSource->m_OutputPlugs)
		pSource->CreatePlugs();
	if (!pDecoder->m_OutputPlugs || !pDecoder->m_InputPlugs)
		pDecoder->CreatePlugs();

	StdAudioPatchByte* pPatch = pDecoder->GetInputPatch<StdAudioPatchByte>();
	if (IsError(pPatch))
	{
		pDecoder->CreatePatches();
		pPatch = pDecoder->GetInputPatch<StdAudioPatchByte>();
		m_pPatch = pPatch;
		InsertLockless(pPatch->m_Id);
	}
	else
	{
		m_pPatch = pPatch;
		pPatch->Unlock();
	}

	StdAudioPlug* popSource = pSource->GetOutputPlug();
	if (IsError(popSource))
		return SA_ERROR_CANNOT_ATTACH;

	pipDecoder = pDecoder->GetInputPlug();
	if (IsError(pipDecoder))
	{
		popSource->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	eResult = popSource->ConnectTo(pipDecoder);
	popSource->Unlock();
	pipDecoder->Unlock();
	if (IsError(eResult))
		return SA_ERROR_CANNOT_ATTACH;

	if (IsError(StdAudioGroup::Attach()))
		return SA_ERROR_CANNOT_ATTACH;

	pDecoder = LockTurn<StdAudioDecoder>(m_Decoder);
	if (IsError(pDecoder))
		return SA_ERROR_CANNOT_ATTACH;
	if (!m_OutputPlugs)
		m_OutputPlugs = pDecoder->m_OutputPlugs;
	pDecoder->Unlock();

	return SA_ERROR_OK;
}

























// Queues an event for the player and writes a debug message if that fails.
SA_ERROR StdAudioPlayer::EnqueueEvent(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c4eaf0
{
	SA_ERROR eResult = StdAudioProcess::EnqueueEvent(theEvent);
	if (IsError(eResult))
	{
		STDAUDIO_DEBUG("Player could not enqueue event to self");


		return eResult;
	}
	return SA_ERROR_OK;
}

// On a start, rewinds the source and decoder, restarts the loop count and joins the parent's playlist. On a
// stop, leaves the playlist, but drops the stop if more events are waiting. Every event that is not dropped
// also goes to the children.
SA_ERROR StdAudioPlayer::ProcessEvent(StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c4eb70
{
	SA_ERROR eResult;
	switch (pCurrentEvent->m_EventType)
	{
		case SA_EVENT_START:
			m_nLoopsLeft = m_nLoopCount;
			if (m_pDecoder)
				m_pDecoder->Reset();
			else
				STDAUDIO_DEBUG("Asked to start while decoder not attached");



			if (m_pSource)
			{
				m_pSource->Reset();
				if (m_pSource->m_Type == SA_ITEM_STREAM && m_pSource->IsPlaying())
				{
					m_pSource->Detach();
					m_pSource->Attach();
				}
			}
			else



				STDAUDIO_DEBUG("Asked to start while source not attached");
			if (m_pPatch)
				m_pPatch->Reset();
			else




				STDAUDIO_DEBUG("Asked to start while patch not attached");
			if (m_pParent)
				m_pParent->InsertToPlaylist(m_Id, this);
			break;
		case SA_EVENT_STOP:
		{
			StdAudioGroup* pgIncomingEvents = LockTurn<StdAudioGroup>(m_EventGroup);
			if (IsError(pgIncomingEvents))
				break;
			if (pgIncomingEvents->LengthLockless())
			{
				pgIncomingEvents->Unlock();
				m_pContext->ReleaseEvent(pCurrentEvent);
				return SA_ERROR_OK;
			}
			pgIncomingEvents->Unlock();
			if (m_pParent)
				m_pParent->RemoveFromPlaylist(m_Id, this);
			break;
		}
	}
	eResult = StdAudioGroup::EnqueueEventToChildren(*pCurrentEvent);
	if (IsError(eResult))
	{

























		STDAUDIO_DEBUG("Player could not enqueue event to children");
		return eResult;
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}





// Stops using the source and decoder. A player that is waiting for its deferred deletion also lets go of its
// parent.
SA_ERROR StdAudioPlayer::Detach() // FUNCTION: SHH 0x10c4eea0
{
	if (m_bIsAttached && m_pSource)
	{
		switch (m_pSource->m_Type)
		{
			case SA_ITEM_STREAM:
				static_cast<StdAudioStream*>(m_pSource)->Detach();
				break;
			case SA_ITEM_SAMPLE:
				static_cast<StdAudioSample*>(m_pSource)->Detach();
				break;
			case SA_ITEM_NONE:
				break;
			default:


				STDAUDIO_DEBUG("Unrecognized source type");
				break;
		}
	}
	if (unk7C.Get())
		m_pParent = 0;
	SA_ERROR eResult = StdAudioGroup::Detach();
	m_pDecoder = 0;
	m_pSource = 0;
	m_pFavoriteChild = 0;
	return eResult;
}

// Sets how often the sound repeats after its first pass; a negative count repeats forever. Also detaches the
// player.
SA_ERROR StdAudioPlayer::SetLoopCount(int nLoopCount) // FUNCTION: SHH 0x10c4efc0
{
	m_nLoopCount = nLoopCount;
	return Detach();
}

// Returns true while there are repeats left, and always for a sound that repeats forever.
bool StdAudioPlayer::WillLoop() // FUNCTION: SHH 0x10c4eff0
{
	return m_nLoopsLeft != 0;
}
// Counts off one repeat. A negative count, which repeats forever, stays as it is.
void StdAudioPlayer::DecoderLooped() // FUNCTION: SHH 0x10c4f010
{
	if (m_nLoopsLeft > 0)
		--m_nLoopsLeft;
}
// Turns streaming on or off and detaches the player. A change drops the old source and deletes it if attached.
SA_ERROR StdAudioPlayer::SetStreaming(bool bIsStreaming) // FUNCTION: SHH 0x10c4f040
{
	Lock();
	if (m_bIsStreaming != bIsStreaming)
	{
		if (m_Source)
			RemoveLockless(m_Source);
		if (m_pSource)
		{
			RemoveFromPossessions(m_pSource->m_Id);
			while (m_pSource->Lock() == SA_ERROR_CANNOT_LOCK)
				StdAudioRest::Rest();
			delete m_pSource;
		}
		m_Source = 0;
	}
	Unlock();
	m_bIsStreaming = bIsStreaming;
	return Detach();
}













// Returns true if the file is streamed from disk rather than loaded into memory.
bool StdAudioPlayer::GetStreaming() // FUNCTION: SHH 0x10c4f130
{
	return m_bIsStreaming;
}
// Always returns true, since a player is a source of sound.
bool StdAudioPlayer::DoesProduceSound() // FUNCTION: SHH 0x10c4f150
{
	return true;
}
// Returns the size of the source in bytes, or SA_ERROR_UNKNOWN_LENGTH without a source or before it is known.
unsigned int StdAudioPlayer::GetSourceLength() // FUNCTION: SHH 0x10c4f160
{
	if (!m_pSource)
		return SA_ERROR_UNKNOWN_LENGTH;
	return m_pSource->GetDataLength();
}

// Loads a sample's file into memory ahead of playback. Does nothing for a stream; fails without a source.
SA_ERROR StdAudioPlayer::Prebuffer() // FUNCTION: SHH 0x10c4f1a0
{
	StdAudioSource* pSource = LockTurn<StdAudioSample>(m_Source);
	if (!IsError(pSource))
	{
		SA_ERROR eResult = pSource->Prebuffer();
		pSource->Unlock();
		return eResult;
	}
	return SA_ERROR_NOT_FOUND;
}

// Prebuffers after remembering the new file name, but does not pass that name on to the source.
SA_ERROR StdAudioPlayer::Prebuffer(StdAudioString fileName) // FUNCTION: SHH 0x10c4f220
{
	m_FileName = fileName;
	return Prebuffer();
}
// Sets the file to play and its format. Creates the source, streamed or in memory, if there is none yet.
SA_ERROR StdAudioPlayer::SetFileName(StdAudioString fileName) // FUNCTION: SHH 0x10c4f290
{
	StdAudioPatchMinorType* pMinor;
	StdAudioSource* pSource;
	SA_PATCH_MAJOR_TYPE* pMajor;

	if (!m_Source)
	{
		Mem_PushCategory("Player sources", MEMORYGROUP_AUDIO);
		StdAudioSource* pSource;
		if (!m_bIsStreaming)
		{
			pSource = new StdAudioSample;
			InsertToPossessions(pSource->m_Id);
		}
		else
		{
			pSource = new StdAudioStream;
			InsertToPossessions(pSource->m_Id);
		}
		Mem_PopCategory("Player sources");
		pSource->LockTurn();
		m_Source = pSource->m_Id;
		pSource->CreatePlugs();
		InsertLockless(pSource->m_Id);
		pSource->Unlock();
	}

	pSource = LockTurn<StdAudioSource>(m_Source);
	if (IsError(pSource))
		return SA_ERROR_NOT_FOUND;
	pSource->m_pParentPlayer = this;

	strcpy(m_cFileName, *fileName);
	pSource->m_FileName = m_FileName;
	DetermineFormatTypeFromFileName(fileName);
	if (IsError(pSource->GetOutputType(&pMajor, &pMinor)))
	{
		pSource->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	pMinor->m_Format = m_FormatType;
	pSource->Unlock();
	return SA_ERROR_OK;
}












// Returns the name of the file to play, or an empty string if none was set.
StdAudioString StdAudioPlayer::GetFileName() // FUNCTION: SHH 0x10c4f530
{
	return m_FileName;
}
// Returns the playback position in seconds, or SA_TIME_UNKNOWN when there is no decoder.
double StdAudioPlayer::GetOffset() // FUNCTION: SHH 0x10c4f570
{
	if (!m_pDecoder)
		return SA_TIME_UNKNOWN;
	return m_pDecoder->GetOffset();
}

// Returns the length of the sound in seconds, or SA_TIME_UNKNOWN when it or the decoder is missing.
double StdAudioPlayer::GetLength() // FUNCTION: SHH 0x10c4f5b0
{
	if (!m_pDecoder)
		return SA_TIME_UNKNOWN;
	return m_pDecoder->m_tLength;
}

// Returns true unless the player is stopped, so a paused player counts as playing.
bool StdAudioPlayer::IsPlaying() // FUNCTION: SHH 0x10c4f5e0
{
	return StdAudioProcess::IsPlaying();
}
// Returns true while the decoder is playing but has not read any data yet; false when there is no decoder.
bool StdAudioPlayer::IsPrerolling() // FUNCTION: SHH 0x10c4f600
{
	if (!m_pDecoder)
		return false;
	return m_pDecoder->IsPrerolling();
}

// Always returns false: a paused decoder stays in SA_PROCESS_PAUSING and never gets to SA_PROCESS_PAUSE.
bool StdAudioPlayer::IsPaused() // FUNCTION: SHH 0x10c4f640
{
	if (!m_pDecoder)
		return false;
	return m_pDecoder->IsPaused();
}

// Returns true once the player is stopped and has no events waiting.
bool StdAudioPlayer::IsStopped() // FUNCTION: SHH 0x10c4f680
{
	return StdAudioProcess::IsStopped();
}
SA_ERROR StdAudioPlayer::DestroyDependents() // FUNCTION: SHH 0x10c4f6a0
{
	return StdAudioGroup::DeleteDependents();
}

// Detaches the player and deletes its dependent items. If a stream is still opening or reading its file, it
// only stops them; the I/O thread then deletes them and also the player itself.
SA_ERROR StdAudioPlayer::DeleteDependents() // FUNCTION: SHH 0x10c4f6c0
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(m_pSource);
	if (m_pSource && m_pSource->m_Type == SA_ITEM_STREAM)
	{
		pStream->m_bIsDetaching.Set(true);
		{
			StdAudioLockAuto autoLock(pStream->m_Lock);
			if (pStream->m_bIsOpening.Get() || pStream->m_bIsReadPending.Get())
			{
				StdAudioDecoder* pDecoder;
				{
					StdAudioLockAuto readLock(pStream->m_lReadIssue);
					unk7C.Set(true); // The I/O thread completes the deferred destruction.














					STDAUDIO_DEBUG("Scheduling destroy from I/O thread:");
					DumpToDebug();
					pDecoder = m_pDecoder;
					if (pDecoder)
					{
						SA_ERROR eResult = pDecoder->LockTurn();
						if (IsError(eResult))
						{




							STDAUDIO_DEBUG("Decoder not lockable during scheduled destroy");
							return SA_INFORMATION_ALREADY_INITIALIZED;
						}
						pDecoder->Stop();
						pDecoder->Detach();
						pDecoder->Unlock();
					}
				}
				pStream->Stop();
				pStream->Detach();
				return SA_INFORMATION_ALREADY_INITIALIZED;
			}
		}
		Detach();
		return DestroyDependents();
	}
	Detach();
	return DestroyDependents();
}
void StdAudioPlayer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4f920
{
	StdAudioGroup::XML_Serialize(f);
	f.XML_Attr("LoopCount", m_nLoopCount);
	f.XML_Attr("IsStreaming", m_bIsStreaming);
	f.XML_Attr("Source", reinterpret_cast<unsigned int&>(m_Source));
	f.XML_Attr("Patch", reinterpret_cast<unsigned int&>(m_Patch));
	f.XML_Attr("Decoder", reinterpret_cast<unsigned int&>(m_Decoder));








	if (f.XML_IsReading())
	{
		STDAUDIO_DEBUG("Setting name to temp id!");
		TString name(*m_FileName);
		f.XML_Attr("FileName", name);
		m_FileName = name.GetBufPtr();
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
	f.XML_EnumAttr("MinorFormatType", reinterpret_cast<unsigned int&>(m_FormatType), g_MinorPatchFormatTypeMap);
}
// Serializes the loop count and streaming flag. Text input may give an IsLooping flag instead of a count.
void StdAudioPlayer::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c4fb60
{
	bool bSerializeDefaults = f.XML_IsReading() || f.XML_IsBinary();
	bool bIsLooping = false;
	if (f.XML_IsReading() && !f.XML_IsBinary() && f.XML_Attr("IsLooping", bIsLooping))
		m_nLoopCount = bIsLooping ? -1 : 0;
	else if (bSerializeDefaults || m_nLoopCount != 0)
		f.XML_Attr("LoopCount", m_nLoopCount);
	if (bSerializeDefaults || m_bIsStreaming)
		f.XML_Attr("IsStreaming", m_bIsStreaming);
}
// Loads the loop count and the streaming flag from a packed structure and returns its size in bytes.
long StdAudioPlayer::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c4fcb0
{
	const StdAudioConfigPlayerParams* pParams = reinterpret_cast<const StdAudioConfigPlayerParams*>(pProperties);
	m_nLoopCount = pParams->nLoopCount;
	m_bIsStreaming = pParams->IsStreaming != 0;
	return sizeof(StdAudioConfigPlayerParams);
}


// Writes the loop count and the streaming flag to a packed structure and returns its size in bytes. The file
// index is not written, and bSwapEndian is ignored.
long StdAudioPlayer::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c4fcf0
{
	StdAudioConfigPlayerParams* pParams = reinterpret_cast<StdAudioConfigPlayerParams*>(pProperties);
	pParams->nLoopCount = static_cast<char>(m_nLoopCount);
	pParams->IsStreaming = m_bIsStreaming;
	return sizeof(StdAudioConfigPlayerParams);
}








// FUNCTION: SHH 0x10c506d0 ??_GStdAudioPlayer@StdAudio@@UAEPAXI@Z
// Verify the compiler-generated deleting destructor with the player vtable.

// FUNCTION: SHH 0x10c4fd30 static ValidateName
// Needs the Standard XML name validator at its original header path.
