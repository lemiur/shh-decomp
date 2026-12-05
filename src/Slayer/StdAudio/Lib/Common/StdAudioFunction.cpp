#include "../../StdAudioEffect.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioCurve.h"
#include "StdAudioDebug.h"
#include <limits.h>
#include <TXMLPropertyFormatter.hpp>













StdAudio::StdAudioFunction::StdAudioFunction() // FUNCTION: SHH 0x10c3c390
{
	m_Curve = 0;
	m_pCurve = 0;
	m_fInput = 0.0f;
	m_Size = sizeof(StdAudioFunction);
	m_Type = SA_ITEM_FUNCTION;
	m_ppfInput = 0;
}
StdAudio::StdAudioFunction::~StdAudioFunction() // FUNCTION: SHH 0x10c3c3f0
{
}
StdAudio::SA_ERROR StdAudio::StdAudioFunction::Attach() // FUNCTION: SHH 0x10c3c460
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;
	if (m_Curve)
	{
		m_pCurve = LockTurn<StdAudioCurve>(m_Curve);
		if (IsError(m_pCurve))
			return SA_ERROR_CANNOT_ATTACH;
		m_pCurve->Unlock();
		if (m_pCurve->m_Type != SA_ITEM_CURVE)
		{
			STDAUDIO_DEBUG("Incorrect curve type!");
			return SA_ERROR_CANNOT_ATTACH;
		}
	}
	return StdAudioPipe::Attach();
}






















StdAudio::SA_ERROR StdAudio::StdAudioFunction::Detach() // FUNCTION: SHH 0x10c3c570
{
	m_pCurve = 0;
	m_ppfInput = 0;
	return StdAudioPipe::Detach();
}

StdAudio::SA_ERROR StdAudio::StdAudioFunction::CreatePlugs() // FUNCTION: SHH 0x10c3c5a0
{
	SA_ERROR eResult = StdAudioPipe::CreatePlugs();
	if (IsError(eResult))
		return eResult;
	StdAudioPlug* pInputPlug = GetInputPlug();
	if (pInputPlug)
	{
		pInputPlug->m_bControlDataRate = true;
		pInputPlug->Unlock();
	}
	return SA_ERROR_OK;
}
















StdAudio::SA_ERROR StdAudio::StdAudioFunction::CreatePatches() // FUNCTION: SHH 0x10c3c600
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;

	m_ppfInput->LockTurn();
	m_ppfInput->Resize(16);
	m_ppfInput->Unlock();
	m_ppfInput = 0;
	return SA_ERROR_OK;
}



















float StdAudio::StdAudioFunction::GetPlugControlVariable(StdAudioString sPlugName) const // FUNCTION: SHH 0x10c3c6b0
{
	if (sPlugName == "Input")
		return m_fInput;
	return StdAudioProcess::GetPlugControlVariable(sPlugName);

}

void StdAudio::StdAudioFunction::SetPlugControlVariable(StdAudioString sPlugName, float fValue) // FUNCTION: SHH 0x10c3c760
{
	if (sPlugName == "Input")
		m_fInput = fValue;
	else
		StdAudioProcess::SetPlugControlVariable(sPlugName, fValue);
}

void StdAudio::StdAudioFunction::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c3c7f0
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Curve", m_Curve);
}

long StdAudio::StdAudioFunction::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c3c830
{
	m_Curve = *reinterpret_cast<const int*>(pProperties);
	if (m_Curve)
		SetCurve(m_Curve);
	return sizeof(m_Curve);

}

long StdAudio::StdAudioFunction::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c3c870
{
	*reinterpret_cast<int*>(pProperties) = m_Curve;
	if (bSwapEndian)
	{
		char ch = pProperties[0];
		pProperties[0] = pProperties[3];
		pProperties[3] = ch;
		ch = pProperties[1];
		pProperties[1] = pProperties[2];
		pProperties[2] = ch;
	}
	return sizeof(m_Curve);
}
void StdAudio::StdAudioFunction::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c3c8e0
{
	if (nActualInputSamples > 0)
	{
		if (!m_pCurve)
		{
			while (nActualOutputSamples-- && nActualInputSamples--)
			{
				*pfOutput = *pfInput;
				m_fInput = *pfOutput;
				pfOutput++;
				pfInput++;
			}
			// The last postfix decrement can wrap, or leave one output sample unfilled.
			if (nActualOutputSamples != UINT_MAX)
			{
				nActualOutputSamples++;
				while (nActualOutputSamples--)
				{
					*pfOutput = m_fInput;
					pfOutput++;
				}
			}
		}
		else
		{
			while (nActualOutputSamples-- && nActualInputSamples--)
			{
				*pfOutput = m_pCurve->GetValue(*pfInput++);
				m_fInput = *pfOutput;
				pfOutput++;
			}
			if (nActualOutputSamples != UINT_MAX)
			{
				nActualOutputSamples++;
				while (nActualOutputSamples--)
				{
					*pfOutput = m_fInput;
					pfOutput++;
				}
			}
		}
	}
	else if (!m_pCurve)
	{
		while (nActualOutputSamples--)
		{
			*pfOutput = m_fInput;
			pfOutput++;
		}
	}
	else
	{
		while (nActualOutputSamples--)
		{
			*pfOutput = m_pCurve->GetValue(m_fInput);
			pfOutput++;
		}
	}
}





















































StdAudio::SA_ERROR StdAudio::StdAudioFunction::BecomeBusProcess() // FUNCTION: SHH 0x10c3cb00
{
	return StdAudioProcess::BecomeBusProcess();
}


StdAudio::SA_ERROR StdAudio::StdAudioFunction::SetCurve(StdAudio::StdAudioCurve* pCurve) // FUNCTION: SHH 0x10c3cb20
{
	if (IsError(LockTurn<StdAudioFunction>(m_Id)))
		return SA_ERROR_CANNOT_LOCK;
	Detach();
	if (pCurve)
		m_Curve = pCurve->m_Id;
	else
		m_Curve = 0;
	Unlock();
	return SA_ERROR_OK;
}













StdAudio::SA_ERROR StdAudio::StdAudioFunction::SetCurve(int Id) // FUNCTION: SHH 0x10c3cbb0
{
	if (IsError(LockTurn<StdAudioFunction>(m_Id)))
		return SA_ERROR_CANNOT_LOCK;
	Detach();
	m_Curve = Id;
	Unlock();
	return SA_ERROR_OK;
}











// Compiler-generated in this object:
// FUNCTION: SHH 0x10c3cff0 ??_GStdAudioFunction@StdAudio@@UAEPAXI@Z
