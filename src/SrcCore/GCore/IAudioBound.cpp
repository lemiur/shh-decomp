#include "IAudioBound.h"
#include "GObjects/InstanceManager.h"














INSTANCE_IMPLEMENT(IAudioBound, IEntity) // FUNCTION: SHH 0x104b5190 // FUNCTION: SHH 0x104b51a0 // FUNCTION: SHH 0x104b51b0 // FUNCTION: SHH 0x104b51c0 // FUNCTION: SHH 0x104b51d0


bool IAudioBound::Init() // FUNCTION: SHH 0x104b5210
{
	mBound.SetOwner(this);
	return true;
}


void IAudioBound::SlayEd_Init() // FUNCTION: SHH 0x104b5230
{
	Init();
}


// void IAudioBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x104b5250 // Needs the owning type declarations and the retail body.
// {





// }


void IAudioBound::Prop_Serialize() // FUNCTION: SHH 0x104b5380
{
	TScriptDef* pDef = GetClassScriptDef(); mBound.Prop_Serialize(pDef);
	IEntity::Prop_Serialize();
}
// }


IAudioBound::IAudioBound() // FUNCTION: SHH 0x104b53b0
{
	mBound.m_type = TCollisionBound::CB_BOX;
	mBound.m_height = 500.0f;
	mBound.m_width = 500.0f;
	mBound.m_length = 500.0f;
}


// void IAudioBound::DisplayDebugInfo() // STUB: SHH 0x104b5450 // Needs the owning type declarations and the retail body.
// {














// }

// FUNCTION: SHH 0x104b5740 (no PDB evidence: ?SlayEd_IsLinkable@IAudioBound@@UBE_NXZ)


// Compiler-generated in this object:
// FUNCTION: SHH 0x104b5750 ??_EIAudioBound@@UAEPAXI@Z
// FUNCTION: SHH 0x104b5af0 ??_E?$TScriptDefTemplate@UIAudioBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104b5620 ?GetTypeInfo@IAudioBound@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b5650 ?IsTypeOf@IAudioBound@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b56e0 ?GetParentTypeInfo@IAudioBound@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b5710 ?GetTypeName@IAudioBound@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b5730 ?IsEditorType@IAudioBound@@UBE_NXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b57a0 ?CreateInstance@?$TScriptDefTemplate@UIAudioBound@@@@UAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b5920 ?GetTypeInfo@?$TScriptDefTemplate@UIAudioBound@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104b5950 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAudioBound@@@@MAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
