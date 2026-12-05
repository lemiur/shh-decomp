#include "StdAudioPipe.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioGroup.h"
#include "../../../Standard/StdMemory.h"
#include <string.h>

namespace StdAudio
{
// GLOBAL: SHH 0x11b7c834
static StdAudioString SA_NAME_INPUT("Input");
}














StdAudio::StdAudioPipe::StdAudioPipe() // FUNCTION: SHH 0x10c490a0
{
	m_MinorType.m_Format = SA_PATCH_RAW;
	m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
	m_MinorType.m_NumChannels = 1;
	m_MinorType.m_BitsPerSample = 32;
	m_MinorType.m_SampleRate = 44100;
	m_ppOutput = 0;
	m_Size = sizeof(StdAudioPipe);


}

StdAudio::SA_ERROR StdAudio::StdAudioPipe::CreatePossessions() // FUNCTION: SHH 0x10c49140
{
	CreatePlugs();
	CreatePatches();
	return StdAudioProcess::CreatePossessions();

}

StdAudio::StdAudioPlug* StdAudio::StdAudioPipe::GetInputPlug() // FUNCTION: SHH 0x10c49180
{
	StdAudioPlug* pPlug = GetNamedPlug("Input", m_InputPlugs);
	return pPlug;

}

StdAudio::StdAudioPlug* StdAudio::StdAudioPipe::GetOutputPlug() // FUNCTION: SHH 0x10c491f0
{
	StdAudioPlug* pPlug = GetNamedPlug("Output", m_OutputPlugs);
	return pPlug;
}

StdAudio::SA_ERROR StdAudio::StdAudioPipe::Attach() // FUNCTION: SHH 0x10c49260
{
	StdAudioGroup* pInputPlugs;
	StdAudioPlug* pInputFirstPlug;
	StdAudioGroup* pOutputPlugs;
	StdAudioPlug* pOutputFirstPlug;

	if (!m_OutputPlugs)
		AttachToDefaultOutput();

	if (m_InputPlugs)
	{
		while (IsError(pInputPlugs = Lock<StdAudioGroup>(m_InputPlugs)))
		{
			if (pInputPlugs == reinterpret_cast<StdAudioGroup*>(SA_ERROR_NOT_FOUND))
				return SA_ERROR_CANNOT_ATTACH;
			StdAudioRest::Rest();
		}

		while (IsError(pInputFirstPlug = Lock<StdAudioPlug>(pInputPlugs->GetFirstLockless())))
		{
			if (pInputFirstPlug == reinterpret_cast<StdAudioPlug*>(SA_ERROR_NOT_FOUND))
			{
				pInputPlugs->Unlock();
				return SA_ERROR_CANNOT_ATTACH;
			}
			StdAudioRest::Rest();
		}

		if (pInputFirstPlug->m_Type != SA_ITEM_PLUG || !pInputFirstPlug->m_bIsInput)
		{
			pInputFirstPlug->Unlock();
			pInputPlugs->Unlock();
			return SA_ERROR_CANNOT_ATTACH;
		}

		pInputFirstPlug->Unlock();
		pInputPlugs->Unlock();
	}

	if (m_OutputPlugs)
	{
		while (IsError(pOutputPlugs = Lock<StdAudioGroup>(m_OutputPlugs)))
		{
			if (pOutputPlugs == reinterpret_cast<StdAudioGroup*>(SA_ERROR_NOT_FOUND))
				return SA_ERROR_CANNOT_ATTACH;
			StdAudioRest::Rest();
		}

		if (pOutputPlugs->LengthLockless() != 1)
		{
			pOutputPlugs->Unlock();
			return SA_ERROR_CANNOT_ATTACH;
		}

		while (IsError(pOutputFirstPlug = Lock<StdAudioPlug>(pOutputPlugs->GetFirstLockless())))
		{
			if (pOutputFirstPlug == reinterpret_cast<StdAudioPlug*>(SA_ERROR_NOT_FOUND))
				return SA_ERROR_CANNOT_ATTACH;
			StdAudioRest::Rest();
		}

		if (pOutputFirstPlug->m_Type != SA_ITEM_PLUG || pOutputFirstPlug->m_bIsInput)
		{
			pOutputFirstPlug->Unlock();
			pOutputPlugs->Unlock();
			return SA_ERROR_CANNOT_ATTACH;
		}

		if (pOutputFirstPlug->m_MinorType.m_Intrinsic == SA_INTRINSIC_FLOAT)
		{
			m_ppOutput = LockTurn<StdAudioPatchFloat>(pOutputFirstPlug->m_Patch);
			if (IsError(m_ppOutput))
			{
				pOutputFirstPlug->Unlock();
				pOutputPlugs->Unlock();
				m_ppOutput = 0;
				return AttachToDefaultOutput();
			}
			if (m_ppOutput->m_Type != SA_ITEM_PATCH)
			{
				pOutputFirstPlug->Unlock();
				pOutputPlugs->Unlock();
				m_OutputPlugs = 0;
				return AttachToDefaultOutput();
			}
			m_ppOutput->Unlock();
		}

		pOutputFirstPlug->Unlock();
		pOutputPlugs->Unlock();
	}

	return StdAudioProcess::Attach();
}























StdAudio::SA_ERROR StdAudio::StdAudioPipe::Detach() // FUNCTION: SHH 0x10c49510
{
	m_ppOutput = 0;
	return StdAudioProcess::Detach();





}




StdAudio::SA_ERROR StdAudio::StdAudioPipe::ChangeImpedance(StdAudio::SA_PATCH_MAJOR_TYPE* pMajorType, StdAudio::StdAudioPatchMinorType* pMinorType) // FUNCTION: SHH 0x10c49530
{
	if (pMinorType && *pMinorType != m_MinorType)
	{
		memcpy(&m_MinorType, pMinorType, sizeof(m_MinorType));
		if (m_ppOutput)
			return m_ppOutput->ChangeImpedance(pMajorType, pMinorType);
	}
	return SA_ERROR_OK;



}


StdAudio::SA_ERROR StdAudio::StdAudioPipe::CreatePlugs() // FUNCTION: SHH 0x10c495a0
{
	CreateInputPlug();
	CreateOutputPlug();
	return SA_ERROR_OK;

}

StdAudio::SA_ERROR StdAudio::StdAudioPipe::CreateInputPlug() // FUNCTION: SHH 0x10c495d0
{ // The plug and group construction still differs in its exception frame.
	if (!m_InputPlugs)
	{
		Mem_PushCategory("Pipe input plugs", MEMORYGROUP_AUDIO);
		StdAudioPlug* pPlug = new StdAudioPlug;
		StdAudioGroup* pPlugs = new StdAudioGroup;
		Mem_PopCategory("Pipe input plugs");

		pPlug->Lock();
		pPlugs->Lock();
		InsertToPossessions(pPlug->m_Id);
		InsertToPossessions(pPlugs->m_Id);
		pPlug->m_bIsInput = true;
		pPlug->m_Process = m_Id;
		pPlugs->InsertLockless(pPlug);
		m_InputPlugs = pPlugs->m_Id;
		pPlug->Unlock();
		pPlugs->Unlock();
		pPlug->SetName(SA_NAME_INPUT);
	}
	return SA_ERROR_OK;
}


































StdAudio::SA_ERROR StdAudio::StdAudioPipe::CreateOutputPlug() // FUNCTION: SHH 0x10c49740
{
	if (!m_OutputPlugs)
		AttachToDefaultOutput();
	return SA_ERROR_OK;

}

StdAudio::SA_ERROR StdAudio::StdAudioPipe::CreateInputPatch() // FUNCTION: SHH 0x10c49770
{
	StdAudioPatchFloat* ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (ppfInput)
		return SA_ERROR_OK;

	ppfInput = new StdAudioPatchFloat;

	StdAudioGroup* pgInputPlugs = m_pContext->LockTurn<StdAudioGroup>(m_InputPlugs);
	if (IsError(pgInputPlugs))
		return SA_ERROR_CANNOT_ATTACH;
	pgInputPlugs->Unlock();

	int idInputPlug = pgInputPlugs->Find("Input");
	StdAudioPlug* pInputPlug = m_pContext->LockTurn<StdAudioPlug>(idInputPlug);
	if (IsError(pInputPlug))
		return SA_ERROR_CANNOT_ATTACH;

	ppfInput->Lock();
	InsertToPossessions(ppfInput->m_Id);
	pInputPlug->m_Patch = ppfInput->m_Id;
	ppfInput->Unlock();
	pInputPlug->Unlock();
	return SA_ERROR_OK;
}










StdAudio::SA_ERROR StdAudio::StdAudioPipe::CreatePatches() // FUNCTION: SHH 0x10c49920
{
	return CreateInputPatch();
}



// Compiler-generated in this object:
// FUNCTION: SHH 0x10c49ce0 ??_EStdAudioPipe@StdAudio@@UAEPAXI@Z
