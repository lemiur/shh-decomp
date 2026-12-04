#include "../../StdAudioPlug.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioProcess.h"















int StdAudio::StdAudioPlug::MoveToContext(StdAudio::StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c50710
{




	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{

		StdAudioItem::MoveToContext(context, idHash);


		pNewContext->MapUniqueId(m_Process, idHash);
		pNewContext->MapUniqueId(m_Patch, idHash);
	}
	return m_Id;
}

StdAudio::SA_ERROR StdAudio::StdAudioPlug::CanConnectTo(const StdAudio::StdAudioPlug* otherPlug) const // FUNCTION: SHH 0x10c50780
{

	if (otherPlug->m_bIsInput == m_bIsInput)
		return SA_ERROR_CANNOT_ATTACH;

	if (m_MajorType != otherPlug->m_MajorType)
		return SA_ERROR_CANNOT_ATTACH;

	if (m_MinorType != otherPlug->m_MinorType)
	{
		StdAudioProcess* pDownstreamProcess;
		int idProcess = otherPlug->m_Process;
		if (m_bIsInput)
			idProcess = m_Process;
		pDownstreamProcess = m_pContext->LockTurn<StdAudioProcess>(idProcess);
		if (!IsError(pDownstreamProcess))
		{
			pDownstreamProcess->Unlock();





			const SA_ITEM_TYPE itProcess = pDownstreamProcess->m_Type;
			if (itProcess == SA_ITEM_SPEAKER)
				return SA_ERROR_CANNOT_ATTACH;
		}
	}
	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioPlug::ConnectTo(StdAudio::StdAudioPlug* otherPlug) // FUNCTION: SHH 0x10c50860
{
	SA_ERROR result = CanConnectTo(otherPlug);
	if (result == SA_ERROR_OK)
	{

		StdAudioPlug* popOutput;
		StdAudioPlug* pipInput;
		if (m_bIsInput)
		{
			pipInput = this;
			popOutput = otherPlug;
		}
		else
		{
			pipInput = otherPlug;
			popOutput = this;
		}




		if (pipInput->m_MinorType != popOutput->m_MinorType)
		{
			StdAudioProcess* pDownstreamProcess = m_pContext->LockTurn<StdAudioProcess>(pipInput->m_Process);
			if (!IsError(pDownstreamProcess))
			{
				pDownstreamProcess->Unlock();




				const SA_ITEM_TYPE itProcess = pDownstreamProcess->m_Type;
				if (itProcess != SA_ITEM_SPEAKER)
				{
					pDownstreamProcess->ChangeImpedance(&popOutput->m_MajorType, &popOutput->m_MinorType);
				}
				else
					return SA_ERROR_CANNOT_ATTACH;
			}

			else
			{
				STDAUDIO_DEBUG("Could not lock downstream process for impedance change");
			}
		}


		popOutput->m_Patch = pipInput->m_Patch;
	}

	return result;
}

// GLOBAL: SHH 0x118f37e0
const char* StdAudio::g_MajorPatchTypeMap[] =
{
	"SA_PATCH_NONE",
	"SA_PATCH_AUDIO",
	"SA_PATCH_SERIAL",
	"SA_PATCH_FILE_SYSTEM",
	0
};

// GLOBAL: SHH 0x118f37f4
const char* StdAudio::g_MinorPatchFormatTypeMap[] =
{
	"SA_PATCH_RAW",
	"SA_PATCH_WAV",
	"SA_PATCH_ADPCM",
	"SA_PATCH_OGG",
	"SA_PATCH_XMA",
	"SA_PATCH_ATRAC3",
	"SA_PATCH_DOLBY_PRO_LOGIC_II",
	"SA_PATCH_DOLBY_AC3",
	"SA_PATCH_XML",
	"SA_PATCH_MEMORY_IMAGE",
	0
};

// GLOBAL: SHH 0x118f3820
const char* StdAudio::g_IntrinsicTypeMap[] =
{
	"SA_INTRINSIC_NONE",
	"SA_INTRINSIC_PVOID",
	"SA_INTRINSIC_PBYTE",
	"SA_INTRINSIC_BYTE",
	"SA_INTRINSIC_UINT16",
	"SA_INTRINSIC_INT32",
	"SA_INTRINSIC_UINT32",
	"SA_INTRINSIC_INT64",
	"SA_INTRINSIC_UINT64",
	"SA_INTRINSIC_STRING",
	"SA_INTRINSIC_FLOAT",
	"SA_INTRINSIC_FLOAT32",
	"SA_INTRINSIC_FLOAT64",
	"SA_INTRINSIC_VECTOR4",
	0
};
