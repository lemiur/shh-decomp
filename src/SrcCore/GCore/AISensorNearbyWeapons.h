#ifndef AISENSORNEARBYWEAPONS_H
#define AISENSORNEARBYWEAPONS_H

#include "AISensorBase.h"
#include "StdDynArray.h"

struct IObject;
struct TAISensorNearbyWeapons : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorNearbyWeapons(); // aisensornearbyweapons.cpp:31
	virtual ~TAISensorNearbyWeapons(); // override, aisensornearbyweapons.cpp:36
	virtual bool UpdateSensor(); // override, aisensornearbyweapons.cpp:49
protected:
	void CreateWeaponMemoryFacts(const TArray<IObject *>& dList); // aisensornearbyweapons.cpp:83
	void FilterWeapons(TArray<IObject *>& dList); // aisensornearbyweapons.cpp:129
	TArray<IObject*> m_dNearbyWeapons; // PC stores the nearby-object query results on the sensor.
}; // sizeof 0x40

#endif
