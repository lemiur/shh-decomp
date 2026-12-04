#ifndef SHV_WPNCOMWALLRECOIL_H
#define SHV_WPNCOMWALLRECOIL_H

#include "IWeapon.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdString.h"

struct TXMLPropertyFormatter;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct IObject;

struct TWeaponRecoilData {
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_wpncomwallrecoil.cpp:14
	TIDString m_surfaceMaterial; /* +0x000 */
	TString m_environmentAttackName; /* +0x00C */
}; // sizeof 0x10

struct TWeaponComponentWallRecoil : public TWeaponComponentBase
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); }
	RTTI_DECLARE(TWeaponComponentWallRecoil, TWeaponComponentBase) // FUNCTION: SHH 0x10ee96d0 // FUNCTION: SHH 0x10ee96f0 // FUNCTION: SHH 0x10ee9720 // FUNCTION: SHH 0x10ee97a0 // FUNCTION: SHH 0x10ee97d0
	static const char* XML_GetName() { return "WeaponRecoil"; }
	TWeaponComponentWallRecoil();
	virtual ~TWeaponComponentWallRecoil();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	bool IgnoreRecoilOnObject(IObject* pHitObject);
private:
	TArray<TWeaponRecoilData> m_dRecoilList;
};

#endif
