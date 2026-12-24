#include "IAudioBound.h"
#include "InstanceManager.h"
#include "GObjects/TInstRenderData.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "StdDynArray.hpp"










INSTANCE_IMPLEMENT(IAudioBound, IEntity) // FUNCTION: SHH 0x104b5190 // FUNCTION: SHH 0x104b51a0 // FUNCTION: SHH 0x104b51b0 // FUNCTION: SHH 0x104b51c0 // FUNCTION: SHH 0x104b51d0

// Makes this object the owner of the bound. Always succeeds; the base class is not initialized.
bool IAudioBound::Init() // FUNCTION: SHH 0x104b5210
{
	mBound.SetOwner(this);
	return true;
}

// Sets up the bound in the editor the same way as in the game.
void IAudioBound::SlayEd_Init() // FUNCTION: SHH 0x104b5230
{
	Init();
}

// Shows an audio icon and the shape of the bound in the editor.
void IAudioBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104b5250
{
	dList.Add(new TInstRenderDataSprite("audio", 32.0f));
	mBound.SlayEd_QueryDrawInfo(dList, 0);
	IEntity::SlayEd_QueryDrawInfo(dList);
}

// Exposes the shape and the size of the bound.
void IAudioBound::Prop_Serialize() // FUNCTION: SHH 0x104b5380
{
	TScriptDef* pDef = GetClassScriptDef(); mBound.Prop_Serialize(pDef);
	IEntity::Prop_Serialize();
}
// }

// Starts as a box with sides of 500 units.
IAudioBound::IAudioBound() // FUNCTION: SHH 0x104b53b0
{
	mBound.m_type = TCollisionBound::CB_BOX;
	mBound.m_height = 500.0f;
	mBound.m_width = 500.0f;
	mBound.m_length = 500.0f;
}

// Draws the outline of the bound in green, as part of the debug display for sounds.
void IAudioBound::DisplayDebugInfo() // FUNCTION: SHH 0x104b5450
{
	switch (mBound.m_type)
	{
	case TCollisionBound::CB_SPHERE:
		TRnd3DPrim::Sphere(Mtx_GetWorld(), mBound.m_radius, g_colorGreen, 10, 10, true, false, -1);
		break;
	case TCollisionBound::CB_BOX:
		TRnd3DPrim::Box(Mtx_GetWorld(), mBound.m_length, mBound.m_height, mBound.m_width, g_colorGreen, true, false, -1);
		break;
	case TCollisionBound::CB_CYLINDER:
		TRnd3DPrim::Cylinder(Mtx_GetWorld(), mBound.m_radius, mBound.m_height, g_colorGreen, 10, 10, true, false, -1);
		break;
	}
}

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
