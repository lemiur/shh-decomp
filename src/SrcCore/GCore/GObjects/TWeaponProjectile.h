#ifndef TWEAPONPROJECTILE_H
#define TWEAPONPROJECTILE_H

#include "StdDynArray.hpp"

struct TXMLPropertyFormatter;

// TRoundRangeInformation: layout and methods from the PDB (home: tweaponprojectile.h).
struct TRoundRangeInformation {
	float m_RangeLimit; /* +0x000 */
	float m_DamageInRange; /* +0x004 */
	float m_ImpulseInRange; /* +0x008 */
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponprojectile.cpp:2224
	TRoundRangeInformation(); // tweaponprojectile.h:61
}; // sizeof 0xC

#endif
