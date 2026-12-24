#include "../../StdAudioCue.h"
#include "../../StdAudioPositioner.h"
#include "../../StdAudioEffect.h"
#include "../../../Standard/StdMathVector.h"
#include "StdAudioDebug.h"
#include "StdAudioProperty.h"
#include "StdAudioContext.h"
#include "../../../Standard/StdMemory.h"
#include <TXMLPropertyFormatter.hpp>














// Starts without a timeline, pitch gain and positioner; CreatePossessions() makes them. The cue ends by itself
// when its last sound has finished.
StdAudio::StdAudioCue::StdAudioCue() // FUNCTION: SHH 0x10c2ea60
{
	m_idPitchGain = 0;
	m_pPitchGain = 0;
	m_idPositioner = 0;
	m_pPositioner = 0;
	m_idInternalTimeline = 0;
	m_pInternalTimeline = 0;
	m_Size = sizeof(StdAudioCue);
	m_Type = SA_ITEM_CUE;
	m_bFermata = true;
}
StdAudio::StdAudioCue::~StdAudioCue() // FUNCTION: SHH 0x10c2eae0
{
	StdAudioCue::DeleteDependents();
}
// Creates the cue's timeline, pitch gain and positioner if missing, and sends the pitch gain to the positioner.
StdAudio::SA_ERROR StdAudio::StdAudioCue::CreatePossessions() // FUNCTION: SHH 0x10c2eb40
{
	Mem_PushCategory("Cue possessions", MEMORYGROUP_AUDIO);

	if (!m_idInternalTimeline)
	{
		m_pInternalTimeline = new StdAudioTimeline;
		m_pInternalTimeline->Lock();
		m_idInternalTimeline = m_pInternalTimeline->m_Id;
		InsertToPossessions(m_idInternalTimeline);
		m_pInternalTimeline->CreatePossessions();
		m_pInternalTimeline->Unlock();
		InsertLockless(m_idInternalTimeline);
	}

	if (!m_idPitchGain)
	{
		m_pPitchGain = new StdAudioPitchGainStripped;
		m_pPitchGain->Lock();
		m_idPitchGain = m_pPitchGain->m_Id;
		InsertToPossessions(m_idPitchGain);
		m_pPitchGain->CreatePossessions();
		m_pPitchGain->Unlock();
		InsertLockless(m_idPitchGain);
	}

	if (!m_idPositioner)
	{
		m_pPositioner = new StdAudioPositioner;
		m_pPositioner->Lock();
		m_idPositioner = m_pPositioner->m_Id;
		InsertToPossessions(m_idPositioner);
		m_pPositioner->CreatePossessions();
		m_pPositioner->Unlock();
		InsertLockless(m_idPositioner);
	}

	m_pPitchGain = LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (IsError(m_pPitchGain->AttachTo(m_idPositioner)))








		STDAUDIO_DEBUG("Could not attach pitchgain to positioner");
	m_pPitchGain->Unlock();

	Mem_PopCategory("Cue possessions");
	return StdAudioProcess::CreatePossessions();
}















// Turns the cue's use of the subwoofer (LFE) channel on or off. The positioner stores the setting, so the cue
// is attached first if it has none; returns an error if that fails.
StdAudio::SA_ERROR StdAudio::StdAudioCue::SetLowFrequencyEffectChannel(bool bIsLFE) // FUNCTION: SHH 0x10c2ee60
{
	if (!m_pPositioner && IsError(Attach()))
		return SA_ERROR_CANNOT_ATTACH;
	if (m_pPositioner)
		return m_pPositioner->SetLowFrequencyEffectChannel(bIsLFE);
	return SA_ERROR_OK;





}
// Returns true if the cue uses the subwoofer (LFE) channel. Attaches the cue first if it has no positioner.
bool StdAudio::StdAudioCue::GetLowFrequencyEffectChannel() // FUNCTION: SHH 0x10c2eed0
{
	if (!m_pPositioner && IsError(Attach()))
		return false;
	if (m_pPositioner)
		return m_pPositioner->GetLowFrequencyEffectChannel();
	return false;






}
// Deletes the items in the cue's timeline. The timeline, pitch gain and positioner themselves stay.
StdAudio::SA_ERROR StdAudio::StdAudioCue::DeleteDependents() // FUNCTION: SHH 0x10c2ef30
{
	SA_ERROR error = SA_ERROR_CANNOT_LOCK;
	if (m_idInternalTimeline)
	{
		StdAudioTimeline* pTimeline = LockTurn<StdAudioTimeline>(m_idInternalTimeline);
		if (!IsError(pTimeline))
		{
			error = pTimeline->DeleteDependents();
			pTimeline->Unlock();
		}
	}
	return error;
}
void StdAudio::StdAudioCue::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c2efb0 // The existing XML_Attr dispatch expands differently from the retail stream helpers.
{
	StdAudioTimeline::XML_Serialize(f);
	f.XML_Attr("Timeline", m_idInternalTimeline);
	f.XML_Attr("PitchGain", m_idPitchGain);
	f.XML_Attr("Positioner", m_idPositioner);
}

// Reads or writes the priority, the LFE channel and the properties of the pitch gain. The positioner and the
// timeline add nothing. A default priority or LFE setting is left out when writing text.
void StdAudio::StdAudioCue::SerializeProperties(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c2f010
{
	bool bReadOrBinary = f.XML_IsReading() || f.XML_IsBinary();
	if (bReadOrBinary || GetPriority() != 127)
		f.XML_Attr("Priority", m_nPriority);

	bool bLowFrequencyEffect = GetLowFrequencyEffectChannel();
	if (bReadOrBinary || bLowFrequencyEffect)
		f.XML_Attr("LFEChannel", bLowFrequencyEffect);
	SetLowFrequencyEffectChannel(bLowFrequencyEffect);

	StdAudioPitchGainStripped* pPitchGain = LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (!IsError(pPitchGain))
	{
		pPitchGain->SerializeProperties(f);
		pPitchGain->Unlock();
	}

	StdAudioPositioner* pPositioner = LockTurn<StdAudioPositioner>(m_idPositioner);
	if (!IsError(pPositioner))
	{
		pPositioner->SerializeProperties(f);
		pPositioner->Unlock();
	}

	StdAudioTimeline* pTimeline = LockTurn<StdAudioTimeline>(m_idInternalTimeline);
	if (!IsError(pTimeline))
	{
		pTimeline->SerializeProperties(f);
		pTimeline->Unlock();
	}
}




// Applies the parameters from a configuration file: priority, LFE channel, pitch, volume and falloff curve.
// Returns the size of the parameter block.
long StdAudio::StdAudioCue::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c2f210
{
	const StdAudioConfigCueParams* pParams = reinterpret_cast<const StdAudioConfigCueParams*>(pProperties);
	SetPriority(pParams->nPriority);
	SetLowFrequencyEffectChannel(static_cast<bool>(pParams->bLowFrequencyChannel));

	StdAudioPitchGainStripped* pPitchGain = LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (!IsError(pPitchGain))
	{
		pPitchGain->SetProperties(reinterpret_cast<const char*>(&pParams->pitchgainParams));
		pPitchGain->Unlock();
	}
	StdAudioPositioner* pPositioner = LockTurn<StdAudioPositioner>(m_idPositioner);
	if (!IsError(pPositioner))
	{
		pPositioner->SetProperties(reinterpret_cast<const char*>(&pParams->falloffCurveId));
		pPositioner->Unlock();
	}
	return sizeof(StdAudioConfigCueParams);
}


// Fills in the parameters for a configuration file, with the byte order swapped if asked. Returns the size of
// the parameter block.
long StdAudio::StdAudioCue::GetProperties(char* pProperties, bool bSwapEndian) // FUNCTION: SHH 0x10c2f310
{
	StdAudioConfigCueParams* pParams = reinterpret_cast<StdAudioConfigCueParams*>(pProperties);
	pParams->nPriority = m_nPriority;
	if (bSwapEndian)
		SwapPropertyEndian(reinterpret_cast<char*>(&pParams->nPriority));
	pParams->bLowFrequencyChannel = GetLowFrequencyEffectChannel();

	StdAudioPitchGainStripped* pPitchGain = m_pContext->LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (!IsError(pPitchGain))
	{
		pPitchGain->GetProperties(reinterpret_cast<char*>(&pParams->pitchgainParams), bSwapEndian);
		pPitchGain->Unlock();
	}
	StdAudioPositioner* pPositioner = m_pContext->LockTurn<StdAudioPositioner>(m_idPositioner);
	if (!IsError(pPositioner))
	{
		pPositioner->GetProperties(reinterpret_cast<char*>(&pParams->falloffCurveId), bSwapEndian);
		pPositioner->Unlock();
	}
	return sizeof(StdAudioConfigCueParams);
}



// Looks up the cue's timeline, pitch gain and positioner by ID and attaches the cue, which it needs for
// playing. Fails if one of them does not exist.
StdAudio::SA_ERROR StdAudio::StdAudioCue::Attach() // FUNCTION: SHH 0x10c2f470
{
	m_pInternalTimeline = LockTurn<StdAudioTimeline>(m_idInternalTimeline);
	if (IsError(m_pInternalTimeline))
		return SA_ERROR_CANNOT_ATTACH;
	m_pInternalTimeline->Unlock();

	m_pPitchGain = LockTurn<StdAudioPitchGainStripped>(m_idPitchGain);
	if (IsError(m_pPitchGain))
		return SA_ERROR_CANNOT_ATTACH;
	m_pPitchGain->Unlock();

	m_pPositioner = LockTurn<StdAudioPositioner>(m_idPositioner);
	if (IsError(m_pPositioner))
		return SA_ERROR_CANNOT_ATTACH;
	m_pPositioner->Unlock();

	CreatePossessions();
	if (m_OutputPlugs && !m_pPositioner->m_OutputPlugs)
		m_pPositioner->m_OutputPlugs = m_OutputPlugs;

	return StdAudioTimeline::Attach();
}



// Forgets the pointers to the cue's timeline, pitch gain and positioner and detaches the cue. The items
// themselves stay alive.
StdAudio::SA_ERROR StdAudio::StdAudioCue::Detach() // FUNCTION: SHH 0x10c2f5d0
{
	m_pInternalTimeline = 0;
	m_pPitchGain = 0;
	m_pPositioner = 0;
	return StdAudioTimeline::Detach();
}

// Not implemented; changes nothing and returns a warning code.
StdAudio::SA_ERROR StdAudio::StdAudioCue::Set3D(bool bIs3D) // FUNCTION: SHH 0x10c2f610
{
	return SA_WARNING_NOT_IMPLEMENTED;
}
// Always returns true; a cue can't be switched to 2D.
bool StdAudio::StdAudioCue::Get3D() // FUNCTION: SHH 0x10c2f630
{
	return true;
}
// Returns the ID of the process that sets the cue's pitch and volume, or 0 if it does not exist yet.
int StdAudio::StdAudioCue::GetPitchGain() // FUNCTION: SHH 0x10c2f640
{
	return m_idPitchGain;
}
// Returns the ID of the process that places the cue in the world, or 0 if it does not exist yet.
int StdAudio::StdAudioCue::GetPositioner() // FUNCTION: SHH 0x10c2f660
{
	return m_idPositioner;
}
// Returns the ID of the timeline that holds the cue's sounds, or 0 if it does not exist yet.
int StdAudio::StdAudioCue::GetInternalTimeline() // FUNCTION: SHH 0x10c2f680
{
	return m_idInternalTimeline;
}
// Moves the cue in the world. Returns an error if it has no positioner, for example after Detach().
StdAudio::SA_ERROR StdAudio::StdAudioCue::SetPosition(const TVector& position) // FUNCTION: SHH 0x10c2f6a0
{
	if (!m_pPositioner)
		return SA_ERROR_CANNOT_ATTACH;
	return m_pPositioner->SetPosition(position);
}

// Returns the cue's position in the world, or the origin if it has no positioner.
TVector StdAudio::StdAudioCue::GetPosition() // FUNCTION: SHH 0x10c2f6e0
{
	if (!m_pPositioner)
	{
		TVector position(0.0f, 0.0f, 0.0f);
		return position;
	}
	return m_pPositioner->GetPosition();
}








// Compiler-generated in this object:
// FUNCTION: SHH 0x10c2fc60 ??_EStdAudioCue@StdAudio@@UAEPAXI@Z
