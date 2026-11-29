#ifndef IWEAPON_H
#define IWEAPON_H

#include "IPickup.h"

// The base and RTTI accessor are used by the instance property templates.
// The pickup and weapon members require further reconstruction.
struct IWeapon : public IPickup
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("IWeapon", sizeof("IWeapon"), (unsigned char*)"IWeapon"); }
};

#endif
