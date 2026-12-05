#include "StdAudioPositionerBase.h"
#include "StdAudioSpeaker.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioContext.h"














StdAudio::StdAudioPositionerBase::StdAudioPositionerBase() // FUNCTION: SHH 0x10c519d0
{
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_Type = SA_ITEM_POSITIONER;
	m_Size = sizeof(StdAudioPositionerBase);
	m_pSpeaker = 0;
	m_nChannels = 0;
	m_bLowFrequencyEffectChannel = false;
	for (unsigned int i = 0; i < sizeof(m_fScale) / sizeof(m_fScale[0]); i++)
		m_fScale[i] = 1.0f;
}

StdAudio::SA_ERROR StdAudio::StdAudioPositionerBase::DetermineOutputChannels() // FUNCTION: SHH 0x10c51a70
{
	int idSpeaker = m_pContext->Find("Default Output");
	if (IsError(idSpeaker))
		return SA_ERROR_NOT_FOUND;

	m_pSpeaker = LockTurn<StdAudioSpeaker>(idSpeaker);
	if (IsError(m_pSpeaker))
		return SA_ERROR_CANNOT_LOCK;

	m_nChannels = m_pSpeaker->GetPreferredChannels();
	m_pSpeaker->Unlock();

	if (IsError(m_nChannels))
		return SA_ERROR_CANNOT_ATTACH;

	return SA_ERROR_OK;
}




StdAudio::SA_ERROR StdAudio::StdAudioPositionerBase::Attach() // FUNCTION: SHH 0x10c51ba0
{
	SA_ERROR error = DetermineOutputChannels();
	if (IsError(error))
		return error;
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfInput->AddReader(m_Id);
	m_ppfInput->SetOutputAlignment(1);
	CheckImpedance();
	return StdAudioPipe::Attach();
}









StdAudio::SA_ERROR StdAudio::StdAudioPositionerBase::CheckImpedance() // FUNCTION: SHH 0x10c51c60
{
	StdAudioPlug* pOutput = GetOutputPlug();
	if (!IsError(pOutput) && m_nChannels != pOutput->m_MinorType.m_NumChannels)
	{
		pOutput->m_MinorType.m_NumChannels = static_cast<unsigned char>(m_nChannels);
		pOutput->Unlock();
		AttachToDefaultOutput();
		return SA_INFORMATION_IMPEDANCE_CHANGED;
	}
	pOutput->Unlock();
	return SA_ERROR_OK;
}















StdAudio::SA_ERROR StdAudio::StdAudioPositionerBase::Detach() // FUNCTION: SHH 0x10c51ce0
{
	if (m_ppfInput)
		m_ppfInput->RemoveReader(m_Id);
	m_ppfInput = 0;
	return StdAudioPipe::Detach();


}

StdAudio::SA_ERROR StdAudio::StdAudioPositionerBase::CreatePatches() // FUNCTION: SHH 0x10c51d30
{
	if (m_nChannels == 0)
	{
		SA_ERROR error = DetermineOutputChannels();
		if (IsError(error))
			return error;
	}
	return StdAudioPipe::CreatePatches();
}

StdAudio::SA_ERROR StdAudio::StdAudioPositionerBase::CreatePlugs() // FUNCTION: SHH 0x10c51d80
{


	SA_ERROR result = DetermineOutputChannels();
	if (IsError(result))
		return result;
	result = StdAudioPipe::CreatePlugs();
	if (IsError(result))
		return result;
	StdAudioPlug* pPlug = GetOutputPlug();
	if (IsError(pPlug))
		return SA_ERROR_CANNOT_LOCK;
	pPlug->m_MinorType.m_NumChannels = static_cast<unsigned char>(m_nChannels);
	pPlug->Unlock();
	return AttachToDefaultOutput();











}

unsigned int StdAudio::StdAudioPositionerBase::CalculateRequestedOutputSamples(const double& timeToWork) // FUNCTION: SHH 0x10c51e30
{
	if (!m_nChannels)
		return 0;
	unsigned int nRequestedSamples = DetermineFramesToProcess(timeToWork) * m_nChannels * 3 / 4;
	return nRequestedSamples;








}

unsigned int StdAudio::StdAudioPositionerBase::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c51e80
{
	if (!m_nChannels)
		return 0;
	return m_MinorType.m_NumChannels * nActualOutputSamples / m_nChannels;

}

StdAudio::SA_ERROR StdAudio::StdAudioPositionerBase::GetEffectRatio(unsigned int& nDividend, unsigned int& nDivisor) // FUNCTION: SHH 0x10c51ec0
{
	nDividend = m_MinorType.m_NumChannels;
	nDivisor = m_nChannels;
	if (nDivisor == 0 || nDividend == 0)
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;


}

void StdAudio::StdAudioPositionerBase::RenderMono(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c51f00
{
	unsigned int iFirstIndex = 0;
	unsigned int iSecondIndex = 0;
	float fFirstScalar = 0.0f;
	float fSecondScalar = 0.0f;

	for (unsigned int t = 0; t < m_nChannels; t++)
	{
		if (m_fScale[t] != 0.0)
		{
			if (fFirstScalar == 0.0)
			{
				fFirstScalar = m_fScale[t];
				iFirstIndex = t;
			}
			else
			{
				fSecondScalar = m_fScale[t];
				iSecondIndex = t;
				break;
			}
		}
	}

	unsigned int nChannels = m_nChannels;
	nActualOutputSamples -= m_nChannels * nActualInputSamples;
	while (nActualInputSamples--)
	{
		pfOutput[iFirstIndex] += *pfInput * fFirstScalar;
		pfOutput[iSecondIndex] += *pfInput * fSecondScalar;
		pfInput++;
		pfOutput += nChannels;
	}
}








void StdAudio::StdAudioPositionerBase::RenderLowFrequencyEffect(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c52090
{
	unsigned int nChannels = m_nChannels;
	nActualOutputSamples -= m_nChannels * nActualInputSamples;
	while (nActualInputSamples--)
	{
		pfOutput[5] += *pfInput;
		pfInput++;
		pfOutput += nChannels;
	}
}



void StdAudio::StdAudioPositionerBase::RenderGeneric(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c52120
{
	unsigned int nIncomingMultiSamples = nActualInputSamples / m_MinorType.m_NumChannels;
	unsigned int nOutgoingMultiSamples = nActualOutputSamples / m_nChannels;

	float fTotalScale = 0.0f;
	unsigned int t;
	for (t = 0; t < m_nChannels; t++)
		fTotalScale += m_fScale[t];

	float fSignal[8];
	for (t = 0; t < sizeof(fSignal) / sizeof(fSignal[0]); t++)
		fSignal[t] = 0.0f;

	if (m_MinorType.m_NumChannels == m_nChannels)
	{
		nActualInputSamples -= m_nChannels * nIncomingMultiSamples;
		nActualOutputSamples -= m_nChannels * nIncomingMultiSamples;
		while (nIncomingMultiSamples--)
		{
			for (t = 0; t < m_MinorType.m_NumChannels; t++)
			{
				*pfOutput += *pfInput;
				pfInput++;
				pfOutput++;
			}
		}
	}
	else
	{
		while (nIncomingMultiSamples--)
		{
			for (t = 0; t < m_MinorType.m_NumChannels; t++)
				fSignal[t] = *pfInput++;
			for (t = 0; t < m_nChannels; t++)
			{
				*pfOutput += fSignal[t];
				pfOutput++;
			}
			nActualInputSamples -= m_MinorType.m_NumChannels;
			nActualOutputSamples -= m_nChannels;
		}
	}
}





void StdAudio::StdAudioPositionerBase::RenderStereo(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c52360
{
	unsigned int nInputFrames = nActualInputSamples / m_MinorType.m_NumChannels;
	unsigned int nOutputFrames = nActualOutputSamples / m_nChannels;
	nActualInputSamples -= m_MinorType.m_NumChannels * nInputFrames;
	nActualOutputSamples -= m_nChannels * nInputFrames;
	while (nInputFrames--)
	{
		pfOutput[0] += *pfInput;
		pfInput++;
		pfOutput[2] += *pfInput;
		pfInput++;
		pfOutput += m_nChannels;
	}
}




void StdAudio::StdAudioPositionerBase::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c52460
{
	if (m_MinorType.m_NumChannels == 1)
	{
		if (m_bLowFrequencyEffectChannel && m_nChannels > 2)
		{
			RenderLowFrequencyEffect(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			return;
		}
		else
		{
			RenderMono(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
			return;
		}
	}
	if (m_MinorType.m_NumChannels == 2 && m_nChannels > 2)
	{
		RenderStereo(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
		return;
	}
	RenderGeneric(nActualInputSamples, pfInput, nActualOutputSamples, pfOutput);
}













bool StdAudio::StdAudioPositionerBase::GetLowFrequencyEffectChannel() // FUNCTION: SHH 0x10c52540
{
	return m_bLowFrequencyEffectChannel;
}

StdAudio::SA_ERROR StdAudio::StdAudioPositionerBase::SetLowFrequencyEffectChannel(bool bIsLowFrequencyEffectChannel) // FUNCTION: SHH 0x10c52560
{
	m_bLowFrequencyEffectChannel = bIsLowFrequencyEffectChannel;
	return SA_ERROR_OK;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c52870 ??_EStdAudioPositionerBase@StdAudio@@UAEPAXI@Z
