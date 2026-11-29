#include "../../StdAudioEffect.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioPatch.h"
#include "StdAudioRest.h"
#include "StdAudioDebug.h"

















StdAudio::StdAudioEffect::StdAudioEffect() // FUNCTION: SHH 0x10c36af0
{
	m_bIsBusProcess = false;
	m_bOutputSizeForced = false;
}

// StdAudio::StdAudioPatchFloat* StdAudio::StdAudioEffect::ProvideInputPatch(StdAudio::StdAudioString) // STUB: SHH 0x10c36b20
// The locked patch lookup still needs the context and group traversal.


















































// StdAudio::StdAudioPlug* StdAudio::StdAudioEffect::ProvideInputPlug(StdAudio::StdAudioString) // STUB: SHH 0x10c36d90
// The locked plug lookup still needs the context and group traversal.















































bool StdAudio::StdAudioEffect::PollControlPatch(StdAudio::StdAudioPatchFloat* ppfControlPatch, float& fControlValue) // FUNCTION: SHH 0x10c37070
{
	if (ppfControlPatch)
	{
		if (IsError(ppfControlPatch->LockTurn()))
		{
			STDAUDIO_DEBUG("Control patch vanished?");
			return false;
		}
		ppfControlPatch->Heartbeat(0.0);

		float* pfControlValues;
		unsigned int nActualControlInputSamples;
		enum { MAX_CONTROL_SAMPLES = 3 * 65536 };
		ppfControlPatch->AcquireOutputBuffer(MAX_CONTROL_SAMPLES, &pfControlValues, nActualControlInputSamples);

		if (nActualControlInputSamples && fControlValue != pfControlValues[nActualControlInputSamples - 1])
		{
			fControlValue = pfControlValues[nActualControlInputSamples - 1];
			ppfControlPatch->ReleaseOutputBuffer();
			ppfControlPatch->Unlock();
			return true;
		}
		ppfControlPatch->ReleaseOutputBuffer();
		ppfControlPatch->Unlock();
	}
	return false;
}





































unsigned int StdAudio::StdAudioEffect::CalculateRequestedOutputSamples(const double& timeToWork) // FUNCTION: SHH 0x10c37170
{
	if (!m_bIsBusProcess)
		return DetermineFramesToProcess(timeToWork) * m_MinorType.m_NumChannels * 15 / 16;
	return DetermineFramesToProcess(timeToWork) * m_MinorType.m_NumChannels * 5 / 8;

}

unsigned int StdAudio::StdAudioEffect::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c371e0
{
	return nActualOutputSamples;
}

StdAudio::SA_ERROR StdAudio::StdAudioEffect::PollControlPatches() // FUNCTION: SHH 0x10c371f0
{
	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioEffect::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c37200
{
	switch (pCurrentEvent->m_EventType)
	{
	case SA_EVENT_STOP:
		if (m_bIsAttached && m_ppfInput)
		{
			SA_ERROR error;
			while ((error = m_ppfInput->Lock()) == SA_ERROR_CANNOT_LOCK)
				StdAudioRest::Rest();
			if (IsError(error))
				break;
			m_ppfInput->Stop();
			m_ppfInput->Unlock();
		}
		break;
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}




























StdAudio::SA_ERROR StdAudio::StdAudioEffect::GetEffectRatio(unsigned int& nDividend, unsigned int& nDivisor) // FUNCTION: SHH 0x10c372a0
{
	nDividend = 1;
	nDivisor = 1;
	return SA_ERROR_OK;

}

// StdAudio::SA_ERROR StdAudio::StdAudioEffect::Heartbeat(const double& timeToWork) // STUB: SHH 0x10c372d0
// The input/output scheduling and cleanup paths still need reconstruction.































































































void StdAudio::StdAudioEffect::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c37950
{
	// The input count wraps when the final decrement tests zero.
	while (nActualInputSamples--)
	{
		*pfOutput += *pfInput;
		pfInput++;
		pfOutput++;
		nActualOutputSamples--;
	}
}
StdAudio::SA_ERROR StdAudio::StdAudioEffect::KickInputPatch() // FUNCTION: SHH 0x10c379c0
{
	if (m_bIsAttached && m_ppfInput)
	{
		if (!IsError(m_ppfInput->LockTurn()))
		{
			m_ppfInput->Heartbeat(0.0);
			m_ppfInput->Unlock();
			return SA_ERROR_OK;
		}
	}
	STDAUDIO_DEBUG("Input patch could not be locked for heartbeat");
	return SA_ERROR_CANNOT_LOCK;
}














// StdAudio::SA_ERROR StdAudio::StdAudioEffect::ChangeImpedance(StdAudio::SA_PATCH_MAJOR_TYPE* pMajorType, StdAudio::StdAudioPatchMinorType* pMinorType) // STUB: SHH 0x10c37a80
// The impedance propagation needs the original input and output patch calls.






































// StdAudio::SA_ERROR StdAudio::StdAudioEffect::BecomeBusProcess() // STUB: SHH 0x10c37c60
// The bus setup needs the original context-owned patch and plug allocation path.






































// Compiler-generated in this object:
// FUNCTION: SHH 0x10c38450 ??_GStdAudioEffect@StdAudio@@UAEPAXI@Z
