#ifndef IWEAPON_H
#define IWEAPON_H

#include "IPickup.h"
#include "StdIDString.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

// The base and RTTI accessor are used by the instance property templates.
// The pickup and weapon members require further reconstruction.
struct IWeapon : public IPickup
{
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("IWeapon", sizeof("IWeapon"), (unsigned char*)"IWeapon"); }
};

namespace HavokAnimationAPI { struct THavokAnimData; }
struct TXMLPropertyFormatter;
struct TWeaponAnimationData {
	TIDString m_animationName; /* +0x000 */
	TResource<HavokAnimationAPI::THavokAnimData> m_animationHandle; /* +0x00C */
	void XML_Serialize(TXMLPropertyFormatter& f); // iweapon.cpp:91
}; // sizeof 0x10

#endif
