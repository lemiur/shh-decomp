#include "XMLHeader.h"
#include "IInfoBound.h"
#include "InstanceManager.h"
#include "GWatchState.h"
#include "TProperty.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "TInstRenderData.h"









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










// Starts with an undefined type, which the level designer has to set.
IInfoBound::IInfoBound() // FUNCTION: SHH 0x1035b340
{
	m_bShowFacing = false;
	m_type = 0;
	managerFlags |= MANAGERFLAG_UNK80;
}
// Exposes the type of the bound and whether the editor shows its facing.
void IInfoBound::Prop_Serialize() // FUNCTION: SHH 0x1035b390
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddDrp("Type", m_type, 0, g_dInfoBoundDesc, INFOBOUND_TYPE_COUNT)->SetHelpText("You must select a type.");
	GetClassScriptDef()->Prop_AddBool("Show Facing", m_bShowFacing, 0)->SetHelpText("If True, facing direction will be displayed.")->nSlayEdPropType = 2; // the name of SlayEd property type 2 is not recorded
}
// Returns true if the object touches an info bound of this type, and fills in its facing, ID and name.
bool IInfoBound::IsInInfoBound(IObject* pObject, unsigned int type, TVector* pvGrabBoundFacing, int* pBoundID, TString* pBoundName) // FUNCTION: SHH 0x1035b420
{
	if (type >= INFOBOUND_TYPE_COUNT)
	{
		ASSERTMSG(FALSE, "Unknown Info Bound type.");
		return false;
	}

	if (!pObject)
		return false;


	for (int i = 0; i < pObject->m_dTouching.Length(); i++)
	{
		IObject* pTouching = TGO::GetObject(pObject->m_dTouching[i].objectId, false);

		if (pTouching && pTouching->IsTypeOf(IInfoBound::GetRTTI()))
		{

			IInfoBound* pInfoBound = (IInfoBound*)pTouching;

			if (pInfoBound->m_type == type)
			{
				if (pBoundID) *pBoundID = pInfoBound->GetID();
				if (pBoundName) *pBoundName = pInfoBound->GetName();
				if (pvGrabBoundFacing) *pvGrabBoundFacing = pInfoBound->Mtx_GetWorld().rz;

				return true;
			}
		}
	}

	return false;
}
// Returns the first info bound of any of the given types that the object touches, or null.
IObject* IInfoBound::GetTouchingInfoBound(IObject* pObject, int nTypes, unsigned int* types) // FUNCTION: SHH 0x1035b5f0
{

	for (int i = 0; i < nTypes; i++)
	{
		if (types[i] >= INFOBOUND_TYPE_COUNT)
		{
			ASSERTMSG(FALSE, "Unknown Info Bound type.");
			return 0;
		}
	}

	if (!pObject)
		return 0;

	for (int i = 0; i < pObject->m_dTouching.Length(); i++)
	{
		IObject* pTouching = TGO::GetObject(pObject->m_dTouching[i].objectId, false);

		if (pTouching && pTouching->IsTypeOf(IInfoBound::GetRTTI()))
		{
			for (int j = 0; j < nTypes; j++)
			{
				if (((IInfoBound*)pTouching)->m_type == types[j])
					return pTouching;
			}
		}
	}

	return 0;
}
// Adds a marker for the bound's facing in the editor, if that option is on.
void IInfoBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x1035b790
{
	Parent::SlayEd_QueryDrawInfo(dList);

	if (m_bShowFacing)
	{
		dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	}
}



// Adds the name of the bound's type to its debug text. Always returns true.
bool IInfoBound::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1035b890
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


// FUNCTION: SHH 0x1035be20 ?At@?$TArray@UTOverlapData@@@@QAEAAUTOverlapData@@H@Z

// Compiler-generated in this object:
// FUNCTION: SHH 0x1035bde0 ??_EIInfoBound@@UAEPAXI@Z
// FUNCTION: SHH 0x1035c260 ??_E?$TScriptDefTemplate@UIInfoBound@@@@UAEPAXI@Z
