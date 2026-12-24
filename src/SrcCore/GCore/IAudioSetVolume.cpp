#include "IAudioSetVolume.h"
#include "InstanceManager.h"
#include "GObjects/IAudio.h"
#include "StdDynArray.hpp"
#include "GObjects/TInstRenderData.h"

static const float MAX_VOLUME = 102.0f;
static const float MIN_VOLUME = -102.0f;
static const float MIN_RAMP = 0.0f;
static const float MAX_RAMP = 10.0f;





INSTANCE_IMPLEMENT(IAudioSetVolume, IEntity) // FUNCTION: SHH 0x104b8610 // FUNCTION: SHH 0x104b8620 // FUNCTION: SHH 0x104b8630 // FUNCTION: SHH 0x104b8640 // FUNCTION: SHH 0x104b8650










// Limits both volumes to between -102 and 102, and both ramp times to between 0 and 10 seconds. The editor
// calls the volumes offsets in dB, but the sounds take them as a factor and cut them off at 0 and 1. Always
// returns true.
bool IAudioSetVolume::Init() // FUNCTION: SHH 0x104b8690
{
	mfTriggerVolume = (mfTriggerVolume < MIN_VOLUME) ? MIN_VOLUME : mfTriggerVolume;
	mfTriggerVolume = (mfTriggerVolume > MAX_VOLUME) ? MAX_VOLUME : mfTriggerVolume;
	mfUnTriggerVolume = (mfUnTriggerVolume < MIN_VOLUME) ? MIN_VOLUME : mfUnTriggerVolume;
	mfUnTriggerVolume = (mfUnTriggerVolume > MAX_VOLUME) ? MAX_VOLUME : mfUnTriggerVolume;
	mfTriggerRampTime = (mfTriggerRampTime < MIN_RAMP) ? MIN_RAMP : mfTriggerRampTime;
	mfTriggerRampTime = (mfTriggerRampTime > MAX_RAMP) ? MAX_RAMP : mfTriggerRampTime;
	mfUnTriggerRampTime = (mfUnTriggerRampTime < MIN_RAMP) ? MIN_RAMP : mfUnTriggerRampTime;
	mfUnTriggerRampTime = (mfUnTriggerRampTime > MAX_RAMP) ? MAX_RAMP : mfUnTriggerRampTime;
	return true;
}

// Limits the settings to their valid ranges in the editor as well.
void IAudioSetVolume::SlayEd_Init() // FUNCTION: SHH 0x104b88e0
{
	Init();
}

// Shows an audio icon in the editor, and a magenta link to each sound.
void IAudioSetVolume::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104b8900
{
	dList.Add(new TInstRenderDataSprite("audio", 32.0f));
	for (unsigned int i = 0; i < mSoundList.Length(); ++i)
	{
		if (mSoundList[i] != 0)
		{
			dList.Add(new TInstRenderDataLink(this, mSoundList.At(i), TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
		}
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
}

// Exposes the list of sounds, and a volume and a ramp time each for triggering and untriggering.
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

// Adds a sound to the list when the user links it in the editor. Other objects are ignored.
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

// Sets the listed sounds to the trigger volume at once. The ramp time has no effect.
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
// Sets the listed sounds to the untrigger volume at once. The ramp time has no effect.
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
