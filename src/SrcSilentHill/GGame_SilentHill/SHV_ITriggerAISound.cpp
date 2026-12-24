#include "SHV_ITriggerAISound.h"
#include "InstanceManager.h"
#include "GO.h"
#include "TInstRenderData.h"
#include "StdMem_Helper.h"
#include "../../SrcCore/GCore/AIEnumStrings.h"
#include "SHV_AIEnumStringsSHV.h"
#include "StdDynArray.hpp"
#include "SHV_CharClassNames.h"








INSTANCE_IMPLEMENT(ITriggerAISound, IEntity) // FUNCTION: SHH 0x10e37bc0 // FUNCTION: SHH 0x10e37bd0 // FUNCTION: SHH 0x10e37be0 // FUNCTION: SHH 0x10e37bf0 // FUNCTION: SHH 0x10e37c00

TArray<const char*> ITriggerAISound::sm_dStimTypeNames; // GLOBAL: SHH 0x11dedd10



// Defaults to full volume and no stimulus type, which means that the trigger does nothing.
ITriggerAISound::ITriggerAISound() : m_pNoiseMaker(0), m_fVolume(100.0f), m_iStimType(0) // FUNCTION: SHH 0x10e37c40
{
}
// Makes the player the source of the noise if no other object is assigned.
void ITriggerAISound::InitInLevel() // FUNCTION: SHH 0x10e37ca0
{
	Parent::InitInLevel();

	if (!m_pNoiseMaker)
	{
		m_pNoiseMaker = TGO::GetPlayer();
	}
}
// Lets the AI hear a noise at the source's position. It plays no sound, and does nothing without a type.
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
// Turns the drop-down choice into a stimulus flag. "[None]" gives STIMTYPE_INVALID.
EAIStimulusType ITriggerAISound::GetStimType() // FUNCTION: SHH 0x10e37db0
{
	EAIStimulusType eType = STIMTYPE_INVALID;
	if (m_iStimType > 0)
		eType = static_cast<EAIStimulusType>(1 << (m_iStimType - 1));
	return eType;




}
// Exposes the stimulus type, the volume and the object that makes the noise.
void ITriggerAISound::Prop_Serialize() // FUNCTION: SHH 0x10e37df0
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;

	LoadStimulusTypes();

	pProp = GetClassScriptDef()->Prop_AddDrp("Stimulus Type", m_iStimType, 0, sm_dStimTypeNames);
	pProp->SetHelpText("The type of sound in relation to AI.");
	pProp = GetClassScriptDef()->Prop_AddFlt("Volume", m_fVolume, 0, -1.0e38f, 1.0e38f);
	pProp->SetHelpText("The volume of the stimulus.  100 = Default.");
	pProp = GetClassScriptDef()->Prop_AddInstPtr("Optional Noisemaker", m_pNoiseMaker, 0);
	pProp->SetHelpText("The assigned object will be the source of the sound, otherwise the player will be.");
}
// Draws a green editor link to the object that makes the noise.
void ITriggerAISound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e37ed0
{
	if (m_pNoiseMaker)
	{
		dList.Add(new TInstRenderDataLink(this, m_pNoiseMaker, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}

	Parent::SlayEd_QueryDrawInfo(dList);
}
// Makes sure that the stimulus names are loaded when the object is selected or deselected in the editor.
void ITriggerAISound::SlayEd_Select(bool bSelected) // FUNCTION: SHH 0x10e38050
{
	LoadStimulusTypes();

}

// Fills the drop-down list with "[None]", the engine's stimulus names and the game's own one.
void ITriggerAISound::LoadStimulusTypes() // FUNCTION: SHH 0x10e38070
{
	if (sm_dStimTypeNames.Length() <= 1)
	{
		sm_dStimTypeNames.Clear();
		sm_dStimTypeNames.Reserve(15);
		sm_dStimTypeNames.Add("[None]");



		for (unsigned int i = 0; i < 13; i++)
			sm_dStimTypeNames.Add(s_stimulusTypesNames[i]);


		for (unsigned int i = 0; i < 1; i++)
			sm_dStimTypeNames.Add(s_shvStimTypeNames[i]);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e383a0 ??_EITriggerAISound@@UAEPAXI@Z
// FUNCTION: SHH 0x10e38730 ??_G?$TScriptDefTemplate@UITriggerAISound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e383e0 ?CreateInstance@?$TScriptDefTemplate@UITriggerAISound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e38560 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerAISound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e38590 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerAISound@@@@MAEPAUIInstance@@XZ
