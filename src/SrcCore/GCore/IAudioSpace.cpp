#include "IAudioSpace.h"
#include "GObjects/InstanceManager.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"












INSTANCE_IMPLEMENT(IAudioSpace, IEntity) // FUNCTION: SHH 0x104b9730 // FUNCTION: SHH 0x104b9740 // FUNCTION: SHH 0x104b9750 // FUNCTION: SHH 0x104b9760 // FUNCTION: SHH 0x104b9770





IAudioSpace::IAudioSpace() // STUB: SHH 0x104b97b0 // Constructor member initialization order and register operands differ from retail.
	: m_ReverbPreset("")
{
	unk24C = false;
	m_dReverbPresets.Clear();
	m_dReverbPresets.Add(TIDString());
}

// void IAudioSpace::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x104b9880 // Needs the owning type declarations and the retail body.
// {




















// }

// void IAudioSpace::Prop_Serialize() // STUB: SHH 0x104b9a70 // Needs the owning type declarations and the retail body.
// {








// }

void IAudioSpace::Trigger() // FUNCTION: SHH 0x104b9ad0
{
	IEntity::Trigger();
	TSoundAPI::GetSingleton()->SetReverbPreset(m_ReverbPreset);
}


// Compiler-generated in this object:
// STUB: SHH 0x104b9d10 ??_EIAudioSpace@@UAEPAXI@Z // The scalar deleting destructor differs in its emitted extent and the base-destructor call sequence.
// FUNCTION: SHH 0x104ba100 ??_E?$TScriptDefTemplate@UIAudioSpace@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104b9bf0 ?GetTypeInfo@IAudioSpace@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9c20 ?IsTypeOf@IAudioSpace@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9cb0 ?GetParentTypeInfo@IAudioSpace@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9ce0 ?GetTypeName@IAudioSpace@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9d00 ?IsEditorType@IAudioSpace@@UBE_NXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9db0 ?CreateInstance@?$TScriptDefTemplate@UIAudioSpace@@@@UAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9f30 ?GetTypeInfo@?$TScriptDefTemplate@UIAudioSpace@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9f60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAudioSpace@@@@MAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
