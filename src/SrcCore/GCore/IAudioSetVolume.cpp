#include "IAudioSetVolume.h"
#include "GObjects/InstanceManager.h"
#include "GObjects/IAudio.h"
#include "StdDynArray.hpp"












INSTANCE_IMPLEMENT(IAudioSetVolume, IEntity) // FUNCTION: SHH 0x104b8610 // FUNCTION: SHH 0x104b8620 // FUNCTION: SHH 0x104b8630 // FUNCTION: SHH 0x104b8640 // FUNCTION: SHH 0x104b8650













// bool IAudioSetVolume::Init() // STUB: SHH 0x104b8690 // Needs the owning type declarations and the retail body.
// {













// }


void IAudioSetVolume::SlayEd_Init() // FUNCTION: SHH 0x104b88e0
{
	Init();
}


// void IAudioSetVolume::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x104b8900 // Needs the owning type declarations and the retail body.
// {







// }


void IAudioSetVolume::Prop_Serialize() // FUNCTION: SHH 0x104b8ba0
{
	TScriptDef* pScriptDef = GetClassScriptDef();
	pScriptDef->Prop_AddInstPtrList<IObject>("IAudio Objects", mSoundList, 0x1e, 0);
	pScriptDef->Prop_AddFlt("Trigger Volume (dB offset)", mfTriggerVolume, 0xff9a, 102.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Trigger time to full volume (s)", mfTriggerRampTime, 0, 10.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Untrigger Volume (dB offset)", mfUnTriggerVolume, 0xff9a, 102.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("UnTrigger time to full volume (s)", mfUnTriggerRampTime, 0, 10.0f, 1.0e38f);
	IObject::Prop_Serialize();


}


void IAudioSetVolume::SlayEd_Link(IInstance* pInstance) // FUNCTION: SHH 0x104b8cb0
{
	IAudio* pAudio = rtti_cast<IAudio>(pInstance);
	if (pAudio)
	{
		if (!mSoundList.Contains(pAudio))
		{
			mSoundList.Add(pAudio);
		}
	}

}


void IAudioSetVolume::Trigger() // FUNCTION: SHH 0x104b8db0
{
	for (unsigned int i = 0; i < mSoundList.Length(); ++i)
	{
		IAudio* pAudio = rtti_cast<IAudio>(mSoundList.At(i).GetPtr());
		if (pAudio)
		{
			pAudio->SetVolume(mfTriggerVolume);
		}
	}
}

void IAudioSetVolume::UnTrigger() // FUNCTION: SHH 0x104b8e40
{
	for (unsigned int i = 0; i < mSoundList.Length(); ++i)
	{
		IAudio* pAudio = rtti_cast<IAudio>(mSoundList.At(i).GetPtr());
		if (pAudio)
		{
			pAudio->SetVolume(mfUnTriggerVolume);
		}
	}
}
// FUNCTION: SHH 0x104b9640 (no PDB evidence: ?SlayEd_IsLinkable@IAudioSetVolume@@UBE_NXZ)


// Compiler-generated in this object:
// FUNCTION: SHH 0x104b9650 ??_EIAudioSetVolume@@UAEPAXI@Z // The scalar deleting destructor differs in its emitted extent and the base-destructor call sequence.
// FUNCTION: SHH 0x104b96e0 ??_G?$TScriptDefTemplate@UIAudioSetVolume@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104b9100 ?CreateInstance@?$TScriptDefTemplate@UIAudioSetVolume@@@@UAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9280 ?GetTypeInfo@?$TScriptDefTemplate@UIAudioSetVolume@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b92b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAudioSetVolume@@@@MAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9450 ??0IAudioSetVolume@@QAE@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9520 ?GetTypeInfo@IAudioSetVolume@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9550 ?IsTypeOf@IAudioSetVolume@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b95e0 ?GetParentTypeInfo@IAudioSetVolume@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9610 ?GetTypeName@IAudioSetVolume@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b9630 ?IsEditorType@IAudioSetVolume@@UBE_NXZ // Needs the corresponding declaration, inline body or caller.
