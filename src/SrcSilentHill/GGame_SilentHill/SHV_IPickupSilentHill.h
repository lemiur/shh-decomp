#ifndef SHV_IPICKUPSILENTHILL_H
#define SHV_IPICKUPSILENTHILL_H

#include "IPickup.h"






struct IPickupSilentHill : public IPickup
{
	INSTANCE_DECLARE(IPickupSilentHill, IPickup, true) // FUNCTION: SHH 0x10dd70b0 // FUNCTION: SHH 0x10dd70e0 // FUNCTION: SHH 0x10dd7180 // FUNCTION: SHH 0x10dd71b0 // FUNCTION: SHH 0x10dd71d0

	IPickupSilentHill();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void BeHeld(ICharacter* pCharacter, bool bShow);
};

#endif
