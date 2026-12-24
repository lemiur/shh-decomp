#include "../../StdAudioEffect.h"
#include "../../StdAudioEvent.h"
#include "StdAudioPatch.h"
#include "StdAudioContext.h"
#include "../../StdAudioPlug.h"
#include "../../../Standard/StdMemory.h"
#include "StdAudioRest.h"
#include "StdAudioDebug.h"













// Starts as an ordinary effect, not as a bus that several sounds are mixed on.
StdAudio::StdAudioEffect::StdAudioEffect() // FUNCTION: SHH 0x10c36af0
{
	m_bIsBusProcess = false;
	m_bOutputSizeForced = false;
}
// Returns the buffer of the named input, creating it if the plug has none; an error code if there is no plug.
StdAudio::StdAudioPatchFloat* StdAudio::StdAudioEffect::ProvideInputPatch(StdAudio::StdAudioString sPatchName) // FUNCTION: SHH 0x10c36b20
{
	StdAudioPatchFloat* ppfInput = CacheInputPatch<StdAudioPatchFloat>(sPatchName);
	if (!ppfInput)
	{
		StdAudioGroup* pInputPlugs = LockTurn<StdAudioGroup>(m_InputPlugs);
		if (IsError(pInputPlugs))
			return reinterpret_cast<StdAudioPatchFloat*>(SA_ERROR_CANNOT_ATTACH);

		int idNewPlug = pInputPlugs->Find(sPatchName);
		if (IsError(idNewPlug))
		{
			pInputPlugs->Unlock();
			return reinterpret_cast<StdAudioPatchFloat*>(SA_ERROR_CANNOT_ATTACH);
		}

		StdAudioPlug* pNewPlug = LockTurn<StdAudioPlug>(idNewPlug);
		if (IsError(pNewPlug))
		{
			pInputPlugs->Unlock();
			return reinterpret_cast<StdAudioPatchFloat*>(SA_ERROR_CANNOT_ATTACH);
		}

		Mem_PushCategory("Effect patch", MEMORYGROUP_AUDIO);
		StdAudioPatchFloat* pNewPatch = new StdAudioPatchFloat;
		Mem_PopCategory("Effect patch");

		InsertToPossessions(pNewPatch->m_Id);
		pNewPatch->Resize(16);
		pNewPatch->SetInputAlignment(2);
		pNewPatch->SetOutputAlignment(2);
		pNewPatch->Lock();
		pNewPlug->m_Patch = pNewPatch->m_Id;
		pNewPatch->Unlock();
		pNewPlug->Unlock();
		pInputPlugs->Unlock();
		ppfInput = pNewPatch;
	}
	return ppfInput;
}













// Returns the plug for a named control input, such as "Volume", and creates it if the effect has no such input
// with a buffer. Returns an error code instead of a pointer on failure.
StdAudio::StdAudioPlug* StdAudio::StdAudioEffect::ProvideInputPlug(StdAudio::StdAudioString sPatchName) // FUNCTION: SHH 0x10c36d90
{
	StdAudioPatchFloat* ppfInput = CacheInputPatch<StdAudioPatchFloat>(sPatchName);
	if (!ppfInput)
	{
		StdAudioGroup* pInputPlugs = LockTurn<StdAudioGroup>(m_InputPlugs);
		if (IsError(pInputPlugs))
			return reinterpret_cast<StdAudioPlug*>(SA_ERROR_CANNOT_ATTACH);

		Mem_PushCategory("Effect plug", MEMORYGROUP_AUDIO);
		StdAudioPlug* pNewPlug = new StdAudioPlug;
		Mem_PopCategory("Effect plug");

		pNewPlug->SetName(sPatchName);
		pNewPlug->Lock();
		InsertToPossessions(pNewPlug->m_Id);
		pNewPlug->m_bIsInput = true;
		pNewPlug->m_Process = m_Id;
		pNewPlug->m_bControlDataRate = true;
		pInputPlugs->InsertLockless(pNewPlug);
		pNewPlug->Unlock();
		pInputPlugs->Unlock();
	}

	StdAudioGroup* pInputPlugs = m_pContext->LockTurn<StdAudioGroup>(m_InputPlugs);
	if (IsError(pInputPlugs))
		return reinterpret_cast<StdAudioPlug*>(SA_ERROR_CANNOT_ATTACH);

	int idNamedPlug = pInputPlugs->Find(sPatchName);
	pInputPlugs->Unlock();
	if (IsError(idNamedPlug))
		return reinterpret_cast<StdAudioPlug*>(SA_ERROR_CANNOT_ATTACH);

	StdAudioPlug* pNamedPlug = m_pContext->LockTurn<StdAudioPlug>(idNamedPlug);
	if (IsError(pNamedPlug))
		return reinterpret_cast<StdAudioPlug*>(SA_ERROR_CANNOT_ATTACH);

	pNamedPlug->Unlock();
	return pNamedPlug;
}




// Reads the newest value from a control input and drops the older ones. Returns true if the value has changed.
// Otherwise fControlValue stays as it is.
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
// Returns how many samples to render per update: 15/16 of the usual amount, or 5/8 of it for a bus.
unsigned int StdAudio::StdAudioEffect::CalculateRequestedOutputSamples(const double& timeToWork) // FUNCTION: SHH 0x10c37170
{
	if (!m_bIsBusProcess)
		return DetermineFramesToProcess(timeToWork) * m_MinorType.m_NumChannels * 15 / 16;
	return DetermineFramesToProcess(timeToWork) * m_MinorType.m_NumChannels * 5 / 8;
}
// Returns how many input samples are needed for that much output: just as many, unless overridden.
unsigned int StdAudio::StdAudioEffect::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c371e0
{
	return nActualOutputSamples;
}
// Does nothing; effects with control inputs override it to read their newest values.
StdAudio::SA_ERROR StdAudio::StdAudioEffect::PollControlPatches() // FUNCTION: SHH 0x10c371f0
{
	return SA_ERROR_OK;
}
// Stops the input buffer along with the effect, then leaves the event to the base class.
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
// Returns the ratio between input and output samples: 1 to 1, unless an effect overrides it.
StdAudio::SA_ERROR StdAudio::StdAudioEffect::GetEffectRatio(unsigned int& nDividend, unsigned int& nDivisor) // FUNCTION: SHH 0x10c372a0
{
	nDividend = 1;
	nDivisor = 1;
	return SA_ERROR_OK;
}


















// Takes samples from the input buffer, runs them through Render() and puts the result in the output buffer.
// Renders nothing in the state SA_PROCESS_PAUSE, which only a gain reaches; other effects carry on while
// paused. Returns an error if there is no input to read, or if the output buffer is full.
StdAudio::SA_ERROR StdAudio::StdAudioEffect::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c372d0
{
	if (!m_ppOutput || !m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;









	if (!m_ppOutput->m_Id)
	{
		STDAUDIO_DEBUG("Output patch has been trashed");
		DumpToDebug();
		Detach();
	}

	if (IsError(KickInputPatch()))
	{
		STDAUDIO_DEBUG("Cannot lock upstream patch; pending deletion?");
		return SA_ERROR_CANNOT_LOCK;
	}






	if (m_State == SA_PROCESS_PAUSE)
		return SA_ERROR_OK;

	unsigned int nRequestedOutputSamples = CalculateRequestedOutputSamples(timeToWork);
	if (!nRequestedOutputSamples)
		return SA_ERROR_OK;

	if (IsError(m_ppOutput->LockTurn()))
	{
		STDAUDIO_DEBUG("Can't lock output of effect!");
		Detach();
		return SA_ERROR_CANNOT_LOCK;
	}

	if (nRequestedOutputSamples < m_ppOutput->GetInputAlignment())
		nRequestedOutputSamples = m_ppOutput->GetInputAlignment();

	float* pfOutput;
	unsigned int nActualOutputSamples;
	m_ppOutput->AcquireInputBuffer(nRequestedOutputSamples, &pfOutput, nActualOutputSamples);

	m_bOutputSizeForced = false;
	if (nRequestedOutputSamples < nActualOutputSamples)
		m_bOutputSizeForced = true;

	if (!nActualOutputSamples)
	{
		m_ppOutput->ReleaseInputBuffer();
		m_ppOutput->Unlock();
		return SA_INFORMATION_PATCH_FULL;
	}

	PollControlPatches();

	int nRequestedInputSamples = CalculateRequestedInputSamples(nActualOutputSamples);
	bool bSomeInputSamplesProcessed = false;

	float* pfInput;
	unsigned int nActualInputSamples;
	while (nRequestedInputSamples > 0)
	{









		m_ppfInput->AcquireOutputBuffer(nRequestedInputSamples, &pfInput, nActualInputSamples);
		if (!nActualInputSamples)
		{
			if (m_bOutputSizeForced)
			{
				STDAUDIO_DEBUG("Output size forced, with insufficient data to deliver down -- skip imminent");
			}
			m_ppfInput->ReleaseOutputBuffer();
			m_ppfInput->Unlock();
			m_ppOutput->ReleaseInputBuffer();
			m_ppOutput->Unlock();
			return SA_ERROR_PATCH_EMPTY;
		}






		bSomeInputSamplesProcessed = true;

		nRequestedInputSamples -= nActualInputSamples;
		if (nRequestedInputSamples < 0)
		{
			STDAUDIO_DEBUG("Requested input samples just went negative -- why?");
		}

		Render(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);

		m_ppfInput->ReleaseOutputBuffer();
		m_ppfInput->Unlock();

		if (nRequestedInputSamples)
		{
			if (IsError(KickInputPatch()) || IsError(m_ppfInput->Lock()))
			{
				m_ppOutput->ReleaseInputBuffer();
				m_ppOutput->Unlock();
				STDAUDIO_DEBUG("Cannot lock upstream patch; pending deletion?");
				return SA_ERROR_CANNOT_LOCK;
			}
		}
	}
	if (nRequestedInputSamples || nActualOutputSamples)
	{
		STDAUDIO_DEBUG(*TString("Input or output samples were dropped by the renderer; a skip is about to occur", m_Id));
	}


	SA_ERROR eResult = m_ppOutput->ReleaseInputBuffer();
	if (eResult == SA_ERROR_INVALID_SIGNAL)
	{
		STDAUDIO_DEBUG(*TString("Invalid signal rendered: this=%x, id=%d, type=%d", this, m_Id, m_Type));
		DumpToDebug();
	}

	m_ppOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);
}

// Adds the input to the output unchanged. Effects override it with their own processing.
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

// Switches the effect to another sample format and passes the change on to its output. Fails for a bus, whose
// format is fixed.
StdAudio::SA_ERROR StdAudio::StdAudioEffect::ChangeImpedance(StdAudio::SA_PATCH_MAJOR_TYPE* pMajorType, StdAudio::StdAudioPatchMinorType* pMinorType) // FUNCTION: SHH 0x10c37a80
{
	if (m_bIsBusProcess)
	{
		STDAUDIO_DEBUG("Trying to change impedance on a 'bus' process");
		return SA_ERROR_CANNOT_ATTACH;
	}

	if (pMinorType && *pMinorType != m_MinorType)
	{
		memcpy(&m_MinorType, pMinorType, sizeof(StdAudioPatchMinorType));

		StdAudioPlug* pPlug = GetInputPlug();
		if (!IsError(pPlug))
		{
			pPlug->m_MajorType = *pMajorType;
			pPlug->m_MinorType = m_MinorType;
			pPlug->Unlock();
		}

		pPlug = GetOutputPlug();
		if (!IsError(pPlug))
		{
			pPlug->m_MajorType = *pMajorType;
			pPlug->m_MinorType = m_MinorType;
			pPlug->Unlock();
		}

		if (m_ppOutput)
			return m_ppOutput->ChangeImpedance(pMajorType, pMinorType);
	}

	return SA_INFORMATION_IMPEDANCE_CHANGED;
}
// Turns the effect into a bus with as many channels as the speaker, and fixes its format from then on.
StdAudio::SA_ERROR StdAudio::StdAudioEffect::BecomeBusProcess() // FUNCTION: SHH 0x10c37c60
{
	if (!m_bIsBusProcess)
	{
		SA_PATCH_MAJOR_TYPE majorType = SA_PATCH_AUDIO;
		StdAudioPatchMinorType minorType = m_MinorType;

		minorType.m_NumChannels = static_cast<unsigned char>(m_pContext->GetPreferredChannels());

		StdAudioPlug* pPlug = GetInputPlug();
		if (!IsError(pPlug))
		{
			pPlug->Unlock();
			StdAudioPatchFloat* ppfInput = LockTurn<StdAudioPatchFloat>(pPlug->m_Patch);
			if (!IsError(ppfInput))
			{
				ppfInput->Unlock();
				SA_ERROR eResult = ppfInput->ChangeImpedance(&majorType, &minorType);
				if (IsError(eResult) && eResult != SA_INFORMATION_IMPEDANCE_CHANGED)
					return eResult;
			}
		}

		if (!m_bIsAttached)
		{
			SA_ERROR eResult = ChangeImpedance(&majorType, &minorType);
			if (IsError(eResult) && eResult != SA_INFORMATION_IMPEDANCE_CHANGED)
				return eResult;
		}

		m_bIsBusProcess = true;
	}
	return SA_ERROR_OK;
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10c38450 ??_GStdAudioEffect@StdAudio@@UAEPAXI@Z
