#include "IInfoBound.h"
#include "InstanceManager.h"
#include "GWatchState.h"
#include "../../../Slayer/Standard/TProperty.h"
#include "GO.h"
#include "../../../Slayer/Standard/StdDynArray.inl"











INSTANCE_IMPLEMENT(IInfoBound, ITriggerBound) // FUNCTION: SHH 0x1035b2c0 // FUNCTION: SHH 0x1035b2d0 // FUNCTION: SHH 0x1035b2e0 // FUNCTION: SHH 0x1035b2f0 // FUNCTION: SHH 0x1035b300

// GLOBAL: SHH 0x118e4058
const char* g_dInfoBoundDesc[] =
{
	"Undefined",
	"No Falling Damage",
	"Crouching Placeholder",
	"Fire Bound",
	"Safe Ledge Jump",
	"Crunch Cam Alert",
	"Hide Bound",
	"Danger Bound",
	"Imbalance Bound",
	"Shallow Blood",
	"Stop NDL Ceil Nav",
	"Cinematic End for 1-3",
	"Force Wall Hug",
	"Static Subway",
	"Gabe Cinematic Bound",
	"Wall Hug - Ground to Right",
	"Wall Hug - Ground to Left",
	"E3 - 2 on 2 Battle",
	"Shanna Ray -vs- Trane Toss Bound",
	"Shanna Ray -vs- Trane Final Side Battle",
	"No Spin - Allow key pickup",
	"Trane and Gabe - Buddy VSB",
	"Vertical Nav - AI Let Go",
	"Force Combat Camera",
	"Medium Interior",
	"Small Interior",
	"Shallow Water",
	"Waist-High Water",
	"Deep Water",
	"Steam Damage",
	"Flashlight Disabled",
	"Feral Takedown Disabled",
	"AI Crouch",
	"M05 Elevator",
	0
};











IInfoBound::IInfoBound() // FUNCTION: SHH 0x1035b340
{
	m_bShowFacing = false;
	m_type = 0;
	managerFlags |= MANAGERFLAG_UNK80;
}

void IInfoBound::Prop_Serialize() // FUNCTION: SHH 0x1035b390
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddDrp("Type", m_type, 0, g_dInfoBoundDesc, INFOBOUND_TYPE_COUNT)->SetHelpText("You must select a type.");
	GetClassScriptDef()->Prop_AddBool("Show Facing", m_bShowFacing, 0)->SetHelpText("If True, facing direction will be displayed.")->nSlayEdPropType = 2; // the name of SlayEd property type 2 is not recorded
}

// STUB: SHH 0x1035b420 ?IsInInfoBound@IInfoBound (lines 86-118): reconstructed in scratch (byte-exact) and parked until FALSE is defined (its assert text is "FALSE") and TArray::operator[] forwards to At (the lane report has both)


































// STUB: SHH 0x1035b5f0 ?GetTouchingInfoBound@IInfoBound (lines 121-150): as IsInInfoBound































// STUB: SHH 0x1035b790 ?SlayEd_QueryDrawInfo@IInfoBound (lines 153-163): needs TInstRenderDataDirection and the TMatrix4 methods (StdMathMatrix.h)












bool IInfoBound::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // STUB: SHH 0x1035b890 (matches once TColor() is an inline empty constructor in StdColor.h)
{
	Parent::GetDebugWatchInfo(dList, mode, worldOrigin);

	if (m_type < 0 || m_type >= INFOBOUND_TYPE_COUNT)
		return true;

	TWatchText text;
	text.color = TColor(255, 255, 255, 0);
	text.string = TString("Type %s", g_dInfoBoundDesc[m_type]);
	dList.Add(text);

	return true;
}


// STUB: SHH 0x1035be20 ?At@?$TArray@UTOverlapData@@@@QAEAAUTOverlapData@@H@Z: emitted with IsInInfoBound (the StdDynArray.inl body matches)

// Compiler-generated in this object:
// FUNCTION: SHH 0x1035bde0 ??_EIInfoBound@@UAEPAXI@Z
// FUNCTION: SHH 0x1035c260 ??_E?$TScriptDefTemplate@UIInfoBound@@@@UAEPAXI@Z
