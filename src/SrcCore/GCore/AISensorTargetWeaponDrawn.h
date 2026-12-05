#ifndef AISENSORTARGETWEAPONDRAWN_H
#define AISENSORTARGETWEAPONDRAWN_H

#include "AISensorBase.h"

struct TAISensorTargetWeaponDrawn : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorTargetWeaponDrawn() {} // aisensortargetweapondrawn.h:30
	virtual ~TAISensorTargetWeaponDrawn() {} // override, aisensortargetweapondrawn.h:31
	virtual void Save() {} // override, aisensortargetweapondrawn.h:33
	virtual void Load() {} // override, aisensortargetweapondrawn.h:34
	virtual bool UpdateSensor(); // override, aisensortargetweapondrawn.cpp:29
}; // sizeof 0x20

#endif
