#include "SHV_ITriggerAISound.h"
#include "InstanceManager.h"
#include "GO.h"














INSTANCE_IMPLEMENT(ITriggerAISound, IEntity) // FUNCTION: SHH 0x10e37bc0 // FUNCTION: SHH 0x10e37bd0 // FUNCTION: SHH 0x10e37be0 // FUNCTION: SHH 0x10e37bf0 // FUNCTION: SHH 0x10e37c00






ITriggerAISound::ITriggerAISound() : m_pNoiseMaker(0), m_fVolume(100.0f), m_iStimType(0) // FUNCTION: SHH 0x10e37c40
{
}

void ITriggerAISound::InitInLevel() // FUNCTION: SHH 0x10e37ca0
{
	Parent::InitInLevel();

	if (!m_pNoiseMaker)
	{
		m_pNoiseMaker = TGO::GetPlayer();
	}
}

void ITriggerAISound::Trigger() // FUNCTION: SHH 0x10e37d20
{
	Parent::Trigger();

	if (m_pNoiseMaker)
	{
		EAIStimulusType eType = GetStimType();

		if (eType != STIMTYPE_INVALID)
		{
			TGO::MakeNoise(m_pNoiseMaker, m_pNoiseMaker->Mtx_GetPosition(), m_fVolume, eType, 0);
		}
	}
}

EAIStimulusType ITriggerAISound::GetStimType() // FUNCTION: SHH 0x10e37db0
{
	EAIStimulusType eType = STIMTYPE_INVALID;
	if (m_iStimType > 0)
		eType = static_cast<EAIStimulusType>(1 << (m_iStimType - 1));
	return eType;




}

void ITriggerAISound::Prop_Serialize() // STUB: SHH 0x10e37df0
{
	// Pending the original property registrations and defaults.











}

void ITriggerAISound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10e37ed0
{
	// Pending the editor visualization and object references.





}

void ITriggerAISound::SlayEd_Select(bool bSelected) // FUNCTION: SHH 0x10e38050
{
	LoadStimulusTypes();

}


void ITriggerAISound::LoadStimulusTypes() // STUB: SHH 0x10e38070
{
	// Pending the stimulus-name list construction.














}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e383a0 ??_EITriggerAISound@@UAEPAXI@Z
// FUNCTION: SHH 0x10e38730 ??_G?$TScriptDefTemplate@UITriggerAISound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e383e0 ?CreateInstance@?$TScriptDefTemplate@UITriggerAISound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e38560 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerAISound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e38590 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerAISound@@@@MAEPAUIInstance@@XZ
