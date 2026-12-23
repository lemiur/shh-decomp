#include "../../StdAudioPlug.h"
#include "StdAudioContext.h"
#include "../../StdAudioProcess.h"
#include "../../StdAudioFilter.h"













// Moves the plug to another audio context and renumbers the ids of its process and patch to match.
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
// Checks that the plugs are an input and an output of the same major type. Speakers also need the same format.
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
// Connects two plugs so that the output writes to the input's patch, after adapting the sample format.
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
