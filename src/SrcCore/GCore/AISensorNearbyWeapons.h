#ifndef AISENSORNEARBYWEAPONS_H
#define AISENSORNEARBYWEAPONS_H

#include "AISensorBase.h"

template <class T> struct TArray;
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
}; // sizeof 0x20

#endif
