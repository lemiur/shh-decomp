#include "SHV_IPickupSilentHill.h"
#include "InstanceManager.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"
INSTANCE_IMPLEMENT(IPickupSilentHill, IPickup) // FUNCTION: SHH 0x10dd6f40 // FUNCTION: SHH 0x10dd6f50 // FUNCTION: SHH 0x10dd6f60 // FUNCTION: SHH 0x10dd6f70 // FUNCTION: SHH 0x10dd6f80



// Adds no state of its own to the engine's pickup.
IPickupSilentHill::IPickupSilentHill() // FUNCTION: SHH 0x10dd6fc0
{

}



// Sets up the base pickup and returns whether that worked.
bool IPickupSilentHill::Init() // FUNCTION: SHH 0x10dd6fe0
{
	if (!Parent::Init())
		return false;

	return true;
}



// Exposes only the settings of the base pickup.
void IPickupSilentHill::Prop_Serialize() // FUNCTION: SHH 0x10dd7000
{
	Parent::Prop_Serialize();
}



// Draws only what the base pickup draws in the editor.
void IPickupSilentHill::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10dd7020
{
	Parent::SlayEd_QueryDrawInfo(dList);


}



// Passes the call on to the base pickup when a character takes the item in hand.
void IPickupSilentHill::BeHeld(ICharacter* pCharacter, bool bShow) // FUNCTION: SHH 0x10dd7040
{
	Parent::BeHeld(pCharacter, bShow);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd71e0 ??_EIPickupSilentHill@@UAEPAXI@Z
// FUNCTION: SHH 0x10dd7570 ??_G?$TScriptDefTemplate@UIPickupSilentHill@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10dd7220
// FUNCTION: SHH 0x10dd73a0
// FUNCTION: SHH 0x10dd73d0
