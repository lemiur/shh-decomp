#ifndef SHV_WPNCOMSHVWEAR_H
#define SHV_WPNCOMSHVWEAR_H

#include "IWeapon.h"

struct TTypeInfoPrim;
struct TGMAttachment;
struct IWeapon;
struct TGTickParams;
struct TMatrix4;
struct TXMLPropertyFormatter;
struct TWeaponComponentSHVWear : public TWeaponComponentBase
{
	RTTI_DECLARE(TWeaponComponentSHVWear, TWeaponComponentBase)
 // FUNCTION: SHH 0x10ee8a70 // FUNCTION: SHH 0x10ee8aa0 // FUNCTION: SHH 0x10ee8b20 // FUNCTION: SHH 0x10ee8b50
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10ee8a50
	static const char* XML_GetName() { return "SHVWear"; }
private:
	TIDString m_attachBone; /* +0x010 */
	TGMAttachment* m_pAttachment; /* +0x01C */
public:
	TWeaponComponentSHVWear(); // shv_wpncomshvwear.cpp:18
	virtual bool BeginAction(const int actionToFulfill, void* actionData); // override, shv_wpncomshvwear.cpp:22
	virtual bool EndAction(const int actionToFinish); // override, shv_wpncomshvwear.cpp:60
	virtual bool HasActionAvailable(const int actionToFulfill, void* actionData); // override, shv_wpncomshvwear.cpp:83
	virtual bool Init(IWeapon* owner); // override, shv_wpncomshvwear.cpp:91
	virtual void Tick(const TGTickParams& params); // override, shv_wpncomshvwear.cpp:98
	TMatrix4 UpdateHeldPosition(); // shv_wpncomshvwear.cpp:106
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_wpncomshvwear.cpp:140
}; // sizeof 0x20

#endif
