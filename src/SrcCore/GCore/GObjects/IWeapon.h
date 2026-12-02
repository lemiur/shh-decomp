#ifndef IWEAPON_H
#define IWEAPON_H

#include "StdDynArray.hpp"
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
struct TWeaponComponentBase;
struct TWeaponXMLPreCacher {
	struct TAnimation {
		TString m_strAnimName; /* +0x000 */
		void XML_Serialize(TXMLPropertyFormatter& f); // iweapon.cpp:1139
	}; // sizeof 0x4
	TString m_Mesh; /* +0x000 */
	TString m_ChunkMesh; /* +0x004 */
	TIDString m_idsBreakFX; /* +0x008 */
	TArray<TWeaponXMLPreCacher::TAnimation> m_animations; /* +0x014 */
	TArray<TWeaponComponentBase *> m_dummy; /* +0x034 */
	TString m_destroyedWeaponName; /* +0x054 */
	void XML_Serialize(TXMLPropertyFormatter& f); // iweapon.cpp:1154
	void Precache(); // iweapon.cpp:1173
}; // sizeof 0x58
struct TWeaponAnimationData {
	TIDString m_animationName; /* +0x000 */
	TResource<HavokAnimationAPI::THavokAnimData> m_animationHandle; /* +0x00C */
	void XML_Serialize(TXMLPropertyFormatter& f); // iweapon.cpp:91
}; // sizeof 0x10

#endif
