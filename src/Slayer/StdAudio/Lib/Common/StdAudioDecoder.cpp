#include "StdAudioDecoder.h"
#include "../../StdAudioPlayer.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioGroup.h"
#include "../../../Standard/StdMemory.h"
#include "StdAudioDebug.h"

namespace
{
// Inferred name for the decoder's unset length and offset.
const double unknownTime = -1.0;
const StdAudio::StdAudioString SA_NAME_INPUT("Input");
enum { SA_DEFAULT_DECODER_INPUT_PATCH_LENGTH = 32768 };
}



StdAudio::StdAudioDecoder::StdAudioDecoder() // FUNCTION: SHH 0x10c31b80
{
	m_pbInput = 0;
	m_pfOutput = 0;
	m_pParentPlayer = 0;
	m_nBytesProcessed = 0;
	m_nBytesInSource = 0;
	m_tOffset = unknownTime;
	m_tLength = unknownTime;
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












StdAudio::SA_ERROR StdAudio::StdAudioDecoder::CreatePatches() // STUB: SHH 0x10c31ec0 // /Ob1 probe: sig probes give ours Float-ctor trial nesting Reset 1, StdAudioPatchBase 2, Length 4, GetBuffer 1, StdAudioBuffer ctor 2, Resize 1; retail 0x78 = the nested Reset not tried while its StdAudioBuffer ctor stays tried, reached by +12 IL in StdAudioPatchBase<T>::Reset (k=12 stores; k<=11 no). X360 Reset matches ours but for the local name; no evidenced +12 spelling.
{ // Exact but for the frame (0x94, retail 0x78): StdAudioPatchFloat's inline ctor is size-rejected here and reserves 0x1c more; with that ctor declared only, the function matches.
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


























bool StdAudio::StdAudioDecoder::DoesProduceSound() // FUNCTION: SHH 0x10c32220
{
	return true;
}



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



unsigned int StdAudio::StdAudioDecoder::GetSourceLength() // FUNCTION: SHH 0x10c32290
{
	if (m_pParentPlayer)
		return m_pParentPlayer->GetSourceLength();
	return SA_ERROR_UNKNOWN_LENGTH;
}




double StdAudio::StdAudioDecoder::GetOffset() // FUNCTION: SHH 0x10c322d0
{
	return unknownTime;
}

double StdAudio::StdAudioDecoder::GetLength() // FUNCTION: SHH 0x10c322f0
{
	return unknownTime;
}

bool StdAudio::StdAudioDecoder::IsPlaying() // FUNCTION: SHH 0x10c32310
{
	return false;
}

bool StdAudio::StdAudioDecoder::IsPrerolling() // FUNCTION: SHH 0x10c32320
{
	return false;
}

bool StdAudio::StdAudioDecoder::IsPaused() // FUNCTION: SHH 0x10c32330
{
	return false;
}

bool StdAudio::StdAudioDecoder::IsStopped() // FUNCTION: SHH 0x10c32340
{
	return true;
}

StdAudio::SA_ERROR StdAudio::StdAudioDecoder::Attach() // FUNCTION: SHH 0x10c32350
{



	if (!m_pParentPlayer)
		return SA_ERROR_CANNOT_ATTACH;
	if (!m_OutputPlugs)
		m_OutputPlugs = m_pParentPlayer->m_OutputPlugs;
	return StdAudioPipe::Attach();




}


StdAudio::SA_ERROR StdAudio::StdAudioDecoder::Detach() // FUNCTION: SHH 0x10c32390
{
	m_pbInput = 0;
	m_pfOutput = 0;
	m_pParentPlayer = 0;
	return StdAudioPipe::Detach();
}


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
