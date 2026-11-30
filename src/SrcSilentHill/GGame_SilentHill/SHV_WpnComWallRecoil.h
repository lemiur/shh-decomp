#ifndef SHV_WPNCOMWALLRECOIL_H
#define SHV_WPNCOMWALLRECOIL_H

#include "StdIDString.hpp"
#include "StdString.h"

struct TXMLPropertyFormatter;
struct TWeaponRecoilData {
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_wpncomwallrecoil.cpp:14
	TIDString m_surfaceMaterial; /* +0x000 */
	TString m_environmentAttackName; /* +0x00C */
}; // sizeof 0x10

#endif
