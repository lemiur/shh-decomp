#ifndef IPICKUP_H
#define IPICKUP_H

#include "IMesh.h"

// The base and RTTI accessor are used by the instance property templates.
// The pickup and weapon members require further reconstruction.
struct IPickup : public IMesh
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("IPickup", sizeof("IPickup"), (unsigned char*)"IPickup"); }
};

#endif
