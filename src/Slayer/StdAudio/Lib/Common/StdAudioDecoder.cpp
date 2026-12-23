#include "StdAudioDecoder.h"
#include "../../StdAudioPlayer.h"
#include "../../StdAudioEvent.h"
#include "StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioGroup.h"
#include "../../../Standard/StdMemory.h"
#include "StdAudioDebug.h"
#include "../../StdAudioFilter.h"
namespace
{



enum { SA_DEFAULT_DECODER_INPUT_PATCH_LENGTH = 32768 };
}


// Starts without buffers and without a player; position and length are unknown.
StdAudio::StdAudioDecoder::StdAudioDecoder() // FUNCTION: SHH 0x10c31b80
{
	m_pbInput = 0;
	m_pfOutput = 0;
	m_pParentPlayer = 0;
	m_nBytesProcessed = 0;
	m_nBytesInSource = 0;
	m_tOffset = SA_TIME_UNKNOWN;
	m_tLength = SA_TIME_UNKNOWN;
	m_bZombie.Set(false);
}
StdAudio::StdAudioDecoder::~StdAudioDecoder() // FUNCTION: SHH 0x10c31c50
{
	if (m_bIsAttached)
	{
		STDAUDIO_DEBUG("Decoder is attached at destroy time!");
		DumpToDebug();
	}
}
// Creates the input plug, which takes raw bytes, unless the decoder already has one.
StdAudio::SA_ERROR StdAudio::StdAudioDecoder::CreatePlugs() // FUNCTION: SHH 0x10c31d20
{ // The input plug construction path has an unresolved stack slot.
	if (m_InputPlugs == 0)
	{
		Mem_PushCategory("Decoder plugs", MEMORYGROUP_AUDIO);
		StdAudioGroup* pgInputs = new StdAudioGroup;
		pgInputs->Lock();
		m_InputPlugs = pgInputs->m_Id;
		InsertToPossessions(m_InputPlugs);
		StdAudioPlug* ppInput = new StdAudioPlug;
		Mem_PopCategory("Decoder plugs");
		ppInput->Lock();
		InsertToPossessions(ppInput->m_Id);
		ppInput->m_bIsInput = true;
		ppInput->m_MinorType.m_Format = SA_PATCH_RAW;
		ppInput->m_MinorType.m_Intrinsic = SA_INTRINSIC_BYTE;
		ppInput->m_MinorType.m_BitsPerSample = 8;
		ppInput->m_Process = m_Id;
		pgInputs->InsertLockless(ppInput->m_Id);
		ppInput->Unlock();
		pgInputs->Unlock();
		ppInput->SetName(SA_NAME_INPUT);
	}
	return StdAudioProcess::CreatePlugs();
}










// Creates the input buffer for the encoded data, with the sample type that the input plug asks for. A byte
// buffer gets room for 32768 bytes. Fails if there is no input plug or its sample type is unknown.
StdAudio::SA_ERROR StdAudio::StdAudioDecoder::CreatePatches() // FUNCTION: SHH 0x10c31ec0
{
	StdAudioPlug* ppInput = GetInputPlug();
	if (ppInput == 0)
		return SA_ERROR_CANNOT_ATTACH;

	switch (ppInput->m_MinorType.m_Intrinsic)
	{
	case SA_INTRINSIC_BYTE:
		{
			Mem_PushCategory("Decoder patch byte", MEMORYGROUP_AUDIO);
			StdAudioPatchByte* ppbPatch = new StdAudioPatchByte;
			Mem_PopCategory("Decoder patch byte");
			ppbPatch->Lock();
			InsertToPossessions(ppbPatch->m_Id);
			ppbPatch->m_MajorType = ppInput->m_MajorType;
			ppbPatch->m_MinorType = ppInput->m_MinorType;
			ppInput->m_Patch = ppbPatch->m_Id;
			ppbPatch->Resize(SA_DEFAULT_DECODER_INPUT_PATCH_LENGTH);
			ppbPatch->SetInputAlignment(1);
			ppbPatch->SetOutputAlignment(1);
			ppbPatch->Unlock();
		}
		break;
	case SA_INTRINSIC_FLOAT:
		{
			Mem_PushCategory("Decoder patch float", MEMORYGROUP_AUDIO);
			StdAudioPatchFloat* ppbPatch = new StdAudioPatchFloat;
			Mem_PopCategory("Decoder patch float");
			ppbPatch->Lock();
			InsertToPossessions(ppbPatch->m_Id);
			ppbPatch->m_MajorType = ppInput->m_MajorType;
			ppbPatch->m_MinorType = ppInput->m_MinorType;
			ppInput->m_Patch = ppbPatch->m_Id;
			ppbPatch->Unlock();
		}
		break;
	case SA_INTRINSIC_INT16:
		{
			StdAudioPatchInt16* ppbPatch = new StdAudioPatchInt16;
			ppbPatch->Lock();
			InsertToPossessions(ppbPatch->m_Id);
			ppbPatch->m_MajorType = ppInput->m_MajorType;
			ppbPatch->m_MinorType = ppInput->m_MinorType;
			ppInput->m_Patch = ppbPatch->m_Id;
			ppbPatch->Unlock();
		}
		break;
	default:
		ppInput->Unlock();
		if (true) // R36: retail tests a constant before this return, as in StdAudioDecoderOGG::CheckType.
			return SA_ERROR_CANNOT_ATTACH;
	}
	ppInput->Unlock();
	return StdAudioProcess::CreatePatches();
}

























// Always returns true, so a decoder counts as a source of sound for its timeline.
bool StdAudio::StdAudioDecoder::DoesProduceSound() // FUNCTION: SHH 0x10c32220
{
	return true;
}


// Leaves the event to the base class; starting and stopping need nothing extra here.
StdAudio::SA_ERROR StdAudio::StdAudioDecoder::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c32230 // MATCH-PENDING: R17, four code-free statements (lines 171-173 in the stop case, 179) at X360 _d lines 161-166 and 170-178 (no code there; owner ruling 2026-12-11)
{
	switch (pCurrentEvent->m_EventType)
	{
	case SA_EVENT_STOP:
		if (0) {}
		if (0) {}
		if (0) {}

		break;
	case SA_EVENT_START:
		if (m_bIsAttached && m_pbInput) IsPlaying();
	}
	if (0) {}







	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}


// Returns the size of the encoded data as known to the parent player, or an error code if there is no player.
unsigned int StdAudio::StdAudioDecoder::GetSourceLength() // FUNCTION: SHH 0x10c32290
{
	if (m_pParentPlayer)
		return m_pParentPlayer->GetSourceLength();
	return SA_ERROR_UNKNOWN_LENGTH;
}



// Always returns "time unknown"; a decoder that knows its position overrides this.
double StdAudio::StdAudioDecoder::GetOffset() // FUNCTION: SHH 0x10c322d0
{
	return SA_TIME_UNKNOWN;
}
// Always returns "time unknown"; a decoder that knows the length of its source overrides this.
double StdAudio::StdAudioDecoder::GetLength() // FUNCTION: SHH 0x10c322f0
{
	return SA_TIME_UNKNOWN;
}
// Always returns false, even while the decoder works, unless a subclass overrides it.
bool StdAudio::StdAudioDecoder::IsPlaying() // FUNCTION: SHH 0x10c32310
{
	return false;
}
// Always returns false; a decoder that can tell when its first data arrives overrides this.
bool StdAudio::StdAudioDecoder::IsPrerolling() // FUNCTION: SHH 0x10c32320
{
	return false;
}
// Always returns false; a decoder that can be paused overrides this.
bool StdAudio::StdAudioDecoder::IsPaused() // FUNCTION: SHH 0x10c32330
{
	return false;
}
// Always returns true, to go with IsPlaying(), which always returns false here.
bool StdAudio::StdAudioDecoder::IsStopped() // FUNCTION: SHH 0x10c32340
{
	return true;
}
// Attaches the decoder, by default to the output plugs of its player. Fails if it has no player.
StdAudio::SA_ERROR StdAudio::StdAudioDecoder::Attach() // FUNCTION: SHH 0x10c32350
{



	if (!m_pParentPlayer)
		return SA_ERROR_CANNOT_ATTACH;
	if (!m_OutputPlugs)
		m_OutputPlugs = m_pParentPlayer->m_OutputPlugs;
	return StdAudioPipe::Attach();




}

// Forgets the buffers and the player, and detaches the decoder.
StdAudio::SA_ERROR StdAudio::StdAudioDecoder::Detach() // FUNCTION: SHH 0x10c32390
{
	m_pbInput = 0;
	m_pfOutput = 0;
	m_pParentPlayer = 0;
	return StdAudioPipe::Detach();
}

// Marks the decoder as dead and stops it and its player, for example because the data is damaged.
StdAudio::SA_ERROR StdAudio::StdAudioDecoder::GiveUp() // FUNCTION: SHH 0x10c323d0
{


	m_bZombie.Set(true);
	SA_ERROR error = Stop();
	if (m_pParentPlayer)
		error = m_pParentPlayer->Stop();
	return error;


}
StdAudio::SA_ERROR StdAudio::StdAudioDecoder::KickInputPatch() // FUNCTION: SHH 0x10c32430
{
	if (m_bIsAttached && m_pbInput && !IsError(m_pbInput->LockTurn()))
	{
		m_pbInput->Heartbeat(0.0);
		m_pbInput->Unlock();
		return SA_ERROR_OK;
	}

	STDAUDIO_DEBUG("Input patch could not be locked for heartbeat");
	return SA_ERROR_CANNOT_LOCK;
}








// Compiler-generated in this object:
// FUNCTION: SHH 0x10c328c0 ??1StdAudioPipe@StdAudio@@UAE@XZ
// FUNCTION: SHH 0x10c32930 ??_EStdAudioDecoder@StdAudio@@UAEPAXI@Z
