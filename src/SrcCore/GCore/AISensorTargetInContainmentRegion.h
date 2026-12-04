#ifndef AISENSORTARGETINCONTAINMENTREGION_H
#define AISENSORTARGETINCONTAINMENTREGION_H

#include "AISensorBase.h"

struct TVector;
struct TAISensorTargetInContainmentRegion : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorTargetInContainmentRegion(); // aisensortargetincontainmentregion.cpp:37
	virtual ~TAISensorTargetInContainmentRegion(); // override, aisensortargetincontainmentregion.cpp:42
	virtual void Save(); // override, aisensortargetincontainmentregion.cpp:61
	virtual void Load(); // override, aisensortargetincontainmentregion.cpp:56
	virtual bool UpdateSensor(); // override, aisensortargetincontainmentregion.cpp:75
protected:
	bool GetTargetPosition(TVector&);
	bool UpdateTarget(); // aisensortargetincontainmentregion.cpp:102
	bool UpdateContainment(); // aisensortargetincontainmentregion.cpp:162
}; // sizeof 0x20

#endif
