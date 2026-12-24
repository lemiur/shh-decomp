
#include "../../StdAudioEffect.h"
#include "StdAudioPatch.h"
#include "StdAudioProperty.h"
#include "../../StdAudioMath.h"
#include "../../StdAudioFilter.h"
#include "StdAudioContext.h"
#include "../../StdAudioPlug.h"
#include <TXMLPropertyFormatter.hpp>
namespace
{
const float DefaultVolume = 0.0f;
const float DefaultVolumeMin = 0.0f;
const float DefaultVolumeMax = 0.0f;
}






// Starts at 0 decibels, which leaves the sound unchanged, without random variation and not paused.
StdAudio::StdAudioGain::StdAudioGain() // FUNCTION: SHH 0x10c3d030
{

	m_fVolume = DefaultVolume;
	m_fVolumeMin = DefaultVolumeMin;
	m_fVolumeMax = DefaultVolumeMax;
	m_fVolumeStart = 0.0f;
	m_fVolumeEnd = 0.0f;
	m_fVolumeAccel = 0.0f;
	m_fRandomVolMod = 0.0f;
	m_fPause = 1.0f;
	m_ppfVolume = 0;
	m_ppfVolumeMax = 0;
	m_ppfVolumeMin = 0;
	m_ppfPause = 0;
	m_ppfInput = 0;
	m_ppOutput = 0;
	m_pPauseTrimmer = 0;
	m_Type = SA_ITEM_GAIN;
	m_Size = sizeof(StdAudioGain);
}
// Nothing to release here; the pause trimmer belongs to the gain's possessions.
StdAudio::StdAudioGain::~StdAudioGain() // FUNCTION: SHH 0x10c3d140
{
}
// Reads the control inputs and computes the gain at the start and end of this block. Ends a pause fade.
StdAudio::SA_ERROR StdAudio::StdAudioGain::PollControlPatches() // FUNCTION: SHH 0x10c3d1b0
{
	m_fVolumeEnd = m_fVolume + m_fRandomVolMod;
	m_fVolumeStart = m_fVolumeEnd;
	float fOriginalVolume = m_fVolume;
	if (PollControlPatch(m_ppfVolume, m_fVolume))
	{
	}
	PollControlPatch(m_ppfVolumeMax, m_fVolumeMax);
	PollControlPatch(m_ppfVolumeMin, m_fVolumeMin);
	float fLastPause = m_fPause;
	PollControlPatch(m_ppfPause, m_fPause);
	m_fVolumeEnd = m_fVolume + m_fRandomVolMod;
	m_fVolumeStart = StdAudioMath::DecibelsToVoltage(m_fVolumeStart) * fLastPause;
	m_fVolumeEnd = StdAudioMath::DecibelsToVoltage(m_fVolumeEnd) * m_fPause;
	if (m_pPauseTrimmer && !m_pPauseTrimmer->IsSlewing())
	{
		if (m_fPause == 0.0 && m_State == SA_PROCESS_PAUSING)
			m_State = SA_PROCESS_PAUSE;
		if (m_fPause == 1.0 && m_State == SA_PROCESS_UNPAUSING)
			m_State = SA_PROCESS_PLAY;
	}
	return SA_ERROR_OK;
}


// Looks up the buffers for the sound, the volume, its random variation and the pause fade, and registers as a
// reader of the sound. Fails if there is no sound input.
StdAudio::SA_ERROR StdAudio::StdAudioGain::Attach() // FUNCTION: SHH 0x10c3d3b0
{
	m_ppfInput = CacheInputPatch<StdAudioPatchFloat>("Input");
	if (!m_ppfInput)
		return SA_ERROR_CANNOT_ATTACH;
	if (m_ppfInput)
		m_ppfInput->AddReader(m_Id);
	m_ppfVolume = CacheInputPatch<StdAudioPatchFloat>("Volume");
	m_ppfVolumeMax = CacheInputPatch<StdAudioPatchFloat>("VolVarMax");
	m_ppfVolumeMin = CacheInputPatch<StdAudioPatchFloat>("VolVarMin");
	m_ppfPause = CacheInputPatch<StdAudioPatchFloat>("Pause");
	return StdAudioPipe::Attach();
}




// Forgets all buffers and detaches the gain. The gain stays registered as the reader of its input buffer,
// because RemoveReader() does nothing.
StdAudio::SA_ERROR StdAudio::StdAudioGain::Detach() // FUNCTION: SHH 0x10c3d4d0
{
	if (m_ppfInput)
		m_ppfInput->RemoveReader(m_Id);
	m_ppfVolume = 0;
	m_ppfVolumeMax = 0;
	m_ppfVolumeMin = 0;
	m_ppfInput = 0;
	m_ppfPause = 0;
	return StdAudioPipe::Detach();

}
// Picks a random volume offset on start. On pause, fades out with a trimmer that is created if needed.
StdAudio::SA_ERROR StdAudio::StdAudioGain::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c3d540
{
	switch (pCurrentEvent->m_EventType)
	{
		SA_ERROR eResult;
	case SA_EVENT_START:
		m_fRandomVolMod = StdAudioMath::RandomFloat(m_fVolumeMax, m_fVolumeMin);
		if (m_pPauseTrimmer)
		{
			if (IsError(m_pPauseTrimmer->LockTurn()))
			{
				STDAUDIO_DEBUG("Could not lock trimmer for start");
				break;
			}
			m_pPauseTrimmer->Set(1.0f);
			m_pPauseTrimmer->Unlock();
		}
		break;





	case SA_EVENT_PAUSE:
		if (!m_pPauseTrimmer)
		{
			m_pPauseTrimmer = new StdAudioTrimmer;
			if (IsError(m_pPauseTrimmer->LockTurn()))
			{
				STDAUDIO_DEBUG("Could not lock trimmer for creation");
			}
			m_pPauseTrimmer->Attach();
			m_pPauseTrimmer->m_bSerializeInContext = false;
			InsertToPossessions(m_pPauseTrimmer->m_Id);
			m_pPauseTrimmer->SetVelocity(0.002f);
			m_pPauseTrimmer->SetInstantly(1.0f);

			StdAudioGroup* pgInputPlugs = m_pContext->LockTurn<StdAudioGroup>(m_InputPlugs);
			if (!IsError(pgInputPlugs))
			{
				pgInputPlugs->Unlock();
				int idPausePlug = pgInputPlugs->Find("Pause");
				if (!IsError(idPausePlug))
				{
					StdAudioPlug* pipPausePlug = m_pContext->LockTurn<StdAudioPlug>(idPausePlug);
					if (!IsError(pipPausePlug))
					{
						pipPausePlug->Unlock();
						StdAudioPlug* popPauseTrimmer = m_pPauseTrimmer->GetOutputPlug();
						if (!IsError(popPauseTrimmer))
						{
							popPauseTrimmer->Unlock();
							eResult = popPauseTrimmer->ConnectTo(pipPausePlug);
							m_pPauseTrimmer->Attach();








							if (IsError(eResult))
							{
								STDAUDIO_DEBUG("Cannot connect pause trimmer to gain");
							}
						}
					}
				}
			}
			m_pPauseTrimmer->Unlock();
		}


		if (IsError(m_pPauseTrimmer->LockTurn()))
		{
			STDAUDIO_DEBUG("Could not lock trimmer to begin gain slew");
			break;
		}
		m_pPauseTrimmer->Set(0.0f);
		m_pPauseTrimmer->Unlock();
		m_pPauseTrimmer->Play();
		break;
	}
	return StdAudioEffect::ProcessEvent(pCurrentEvent);
}
























































































// Works out how much the gain has to change per sample to get from its start to its end value in this block.
// Needs as many input samples as there are output samples.
unsigned int StdAudio::StdAudioGain::CalculateRequestedInputSamples(unsigned int nActualOutputSamples) // FUNCTION: SHH 0x10c3da20
{
	if (m_fVolumeStart != m_fVolumeEnd)
		m_fVolumeAccel = (m_fVolumeEnd - m_fVolumeStart) / nActualOutputSamples;
	else
		m_fVolumeAccel = 0.0f;
	return nActualOutputSamples;




}

// Adds the input to the output, with the gain sliding to its end value. Adds nothing if it starts at 0.
void StdAudio::StdAudioGain::Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput) // FUNCTION: SHH 0x10c3da90
{
	float fVolume = m_fVolumeStart;
	if (fVolume == 0.0)
	{
		nActualOutputSamples -= nActualInputSamples;
		nActualInputSamples = 0;
		return;
	}
	nActualOutputSamples -= nActualInputSamples;
	if (!nActualInputSamples)
		return;

	if (m_fVolumeAccel == 0.0)
	{
		while (nActualInputSamples--)
		{
			*pfOutput += *pfInput * fVolume;
			pfInput++;
			pfOutput++;
		}
	}
	else
	{
		while (nActualInputSamples--)
		{
			fVolume += m_fVolumeAccel;
			*pfOutput += *pfInput * fVolume;
			pfInput++;
			pfOutput++;
		}
	}
}




// Creates the buffers for the sound input and for the four control inputs: volume, its maximum and minimum
// random offset, and pause. Returns an error if one of them can't be created.
StdAudio::SA_ERROR StdAudio::StdAudioGain::CreatePatches() // FUNCTION: SHH 0x10c3dbf0
{
	SA_ERROR error = StdAudioPipe::CreatePatches();
	if (IsError(error))
		return error;
	m_ppfVolume = ProvideInputPatch("Volume");
	if (IsError(m_ppfVolume))
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfVolumeMax = ProvideInputPatch("VolVarMax");
	if (IsError(m_ppfVolumeMax))
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfVolumeMin = ProvideInputPatch("VolVarMin");
	if (IsError(m_ppfVolumeMin))
		return SA_ERROR_CANNOT_ATTACH;
	m_ppfPause = ProvideInputPatch("Pause");
	if (IsError(m_ppfPause))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;
}









// Creates the plugs for the sound and for the control inputs "Volume", "VolVarMax", "VolVarMin" and "Pause".
// Returns an error if one of them can't be created.
StdAudio::SA_ERROR StdAudio::StdAudioGain::CreatePlugs() // FUNCTION: SHH 0x10c3dd40
{
	SA_ERROR error = StdAudioPipe::CreatePlugs();
	if (IsError(error))
		return error;
	if (IsError(ProvideInputPlug("Volume")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("VolVarMax")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("VolVarMin")))
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(ProvideInputPlug("Pause")))
		return SA_ERROR_CANNOT_ATTACH;
	return SA_ERROR_OK;
}








// Returns the volume or a limit of its random variation, in decibels, by plug name. Other names, "Pause" among
// them, are left to the base class.
float StdAudio::StdAudioGain::GetPlugControlVariable(StdAudio::StdAudioString sPlugName) const // FUNCTION: SHH 0x10c3de60
{
	if (sPlugName == "Volume")
		return m_fVolume;
	else if (sPlugName == "VolVarMax")
		return m_fVolumeMax;
	else if (sPlugName == "VolVarMin")
		return m_fVolumeMin;
	return StdAudioProcess::GetPlugControlVariable(sPlugName);
}


// Sets the volume or a limit of its random variation, in decibels, by plug name. A new variation is only used
// the next time the sound starts. Other names go to the base class.
void StdAudio::StdAudioGain::SetPlugControlVariable(StdAudio::StdAudioString sPlugName, float fValue) // FUNCTION: SHH 0x10c3df80
{
	if (sPlugName == "Volume")
		m_fVolume = fValue;
	else if (sPlugName == "VolVarMax")
		m_fVolumeMax = fValue;
	else if (sPlugName == "VolVarMin")
		m_fVolumeMin = fValue;
	else
		StdAudioProcess::SetPlugControlVariable(sPlugName, fValue);
}


// Reads or writes the settings of the base process, the volume and the limits of its random variation.
void StdAudio::StdAudioGain::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c3e060 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Volume", m_fVolume);
	f.XML_Attr("VolVarMax", m_fVolumeMax);
	f.XML_Attr("VolVarMin", m_fVolumeMin);
}

// Reads or writes the volume and its random variation. Written text leaves out values of 0.
void StdAudio::StdAudioGain::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c3e0c0 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || m_fVolume != DefaultVolume)
		f.XML_Attr("Volume", m_fVolume);
	if (bReadOrBinary || m_fVolumeMin != DefaultVolumeMin)
		f.XML_Attr("VolVarMin", m_fVolumeMin);
	if (bReadOrBinary || m_fVolumeMax != DefaultVolumeMax)
		f.XML_Attr("VolVarMax", m_fVolumeMax);
}


// Takes the volume and its lowest and highest random offset from the property data of a configuration file.
// Returns the size of that data.
long StdAudio::StdAudioGain::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c3e1e0
{

	const float* pValues = reinterpret_cast<const float*>(pProperties);
	m_fVolume = pValues[0];
	m_fVolumeMin = pValues[1];
	m_fVolumeMax = pValues[2];
	return 3 * sizeof(float);
}
// Stores the volume and its random variation as property data, with the byte order swapped if asked.
long StdAudio::StdAudioGain::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c3e220
{
	float* pValues = reinterpret_cast<float*>(pProperties);
	pValues[0] = m_fVolume;
	pValues[1] = m_fVolumeMin;
	pValues[2] = m_fVolumeMax;
	if (bSwapEndian)
	{
		SA_SWAP_PROPERTY_ENDIAN(reinterpret_cast<char*>(pValues));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 1));
		SwapPropertyEndian(reinterpret_cast<char*>(pValues + 2));
	}
	return 3 * sizeof(float);
}






// Compiler-generated in this object:
// FUNCTION: SHH 0x10c3e980 ??_GStdAudioGain@StdAudio@@UAEPAXI@Z
