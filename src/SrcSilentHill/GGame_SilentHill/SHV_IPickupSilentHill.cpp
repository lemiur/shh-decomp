#include "SHV_IPickupSilentHill.h"
#include "InstanceManager.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"
INSTANCE_IMPLEMENT(IPickupSilentHill, IPickup) // FUNCTION: SHH 0x10dd6f40 // FUNCTION: SHH 0x10dd6f50 // FUNCTION: SHH 0x10dd6f60 // FUNCTION: SHH 0x10dd6f70 // FUNCTION: SHH 0x10dd6f80




IPickupSilentHill::IPickupSilentHill() // FUNCTION: SHH 0x10dd6fc0
{

}




bool IPickupSilentHill::Init() // FUNCTION: SHH 0x10dd6fe0
{
	if (!Parent::Init())
		return false;

	return true;
}




void IPickupSilentHill::Prop_Serialize() // FUNCTION: SHH 0x10dd7000
{
	Parent::Prop_Serialize();
}




void IPickupSilentHill::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10dd7020
{
	Parent::SlayEd_QueryDrawInfo(dList);


}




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
