#include "IAudioSpace.h"
#include "InstanceManager.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "StdDynArray.hpp"
#include "GObjects/TInstRenderData.h"










INSTANCE_IMPLEMENT(IAudioSpace, IEntity) // FUNCTION: SHH 0x104b9730 // FUNCTION: SHH 0x104b9740 // FUNCTION: SHH 0x104b9750 // FUNCTION: SHH 0x104b9760 // FUNCTION: SHH 0x104b9770



// Starts without a reverb preset. The list of presets for the editor holds one empty name until the real ones
// are known.
IAudioSpace::IAudioSpace() // FUNCTION: SHH 0x104b97b0
	: m_ReverbPreset("")
{
	unk24C = false;
	m_dReverbPresets.Clear();
	m_dReverbPresets.Add(TIDString());
}
// Shows a reverb icon in the editor. Also fills the list of preset names as soon as there are any.
void IAudioSpace::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104b9880
{
	dList.Add(new TInstRenderDataSprite("reverbsource", 32.0f));
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (!unk24C)
	{
		m_dReverbPresets.Clear();
		for (int i = 0, len = TSoundAPI::GetSingleton()->GetReverbPresetNameStringIds().Length(); i < len; ++i)
		{
			m_dReverbPresets.Add(TSoundAPI::GetSingleton()->GetReverbPresetNameStringIds()[i]);
		}
		if (m_dReverbPresets.Length() > 0)
			unk24C = true;
		else
			m_dReverbPresets.Add(TIDString());
	}
}
// Exposes the reverb preset, which is chosen from the list of known names.
void IAudioSpace::Prop_Serialize() // FUNCTION: SHH 0x104b9a70
{
	IObject::Prop_Serialize();

	GetClassScriptDef()->Prop_AddDataDrpIDStr("Reverb Preset Name", m_ReverbPreset, 0, m_dReverbPresets)->SetHelpText("Reverb Preset")->nSlayEdPropType = 2;





}
// Makes this object's reverb preset the current one for the game's sound.
void IAudioSpace::Trigger() // FUNCTION: SHH 0x104b9ad0
{
	IEntity::Trigger();
	TSoundAPI::GetSingleton()->SetReverbPreset(m_ReverbPreset);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104b9d10 ??_EIAudioSpace@@UAEPAXI@Z
// FUNCTION: SHH 0x104ba100 ??_E?$TScriptDefTemplate@UIAudioSpace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104b9bf0 ?GetTypeInfo@IAudioSpace@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9c20 ?IsTypeOf@IAudioSpace@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9cb0 ?GetParentTypeInfo@IAudioSpace@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9ce0 ?GetTypeName@IAudioSpace@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9d00 ?IsEditorType@IAudioSpace@@UBE_NXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9db0 ?CreateInstance@?$TScriptDefTemplate@UIAudioSpace@@@@UAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9f30 ?GetTypeInfo@?$TScriptDefTemplate@UIAudioSpace@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9f60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAudioSpace@@@@MAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
