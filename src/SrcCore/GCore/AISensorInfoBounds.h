#ifndef AISENSORINFOBOUNDS_H
#define AISENSORINFOBOUNDS_H

#include "AISensorBase.h"

struct TAISensorInfoBounds : public TAISensorBase
{
	typedef TAISensorBase Parent;
	virtual bool UpdateSensor(); // override, aisensorinfobounds.cpp:38
}; // sizeof 0x20

#endif
