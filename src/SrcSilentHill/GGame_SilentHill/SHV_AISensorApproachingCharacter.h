#ifndef SHV_AISENSORAPPROACHINGCHARACTER_H
#define SHV_AISENSORAPPROACHINGCHARACTER_H

#include "../../SrcCore/GCore/AISensorBase.h"

struct TAISensorApproachingCharacter : public TAISensorBase
{
	typedef TAISensorBase Parent;
	virtual bool UpdateSensor(); // override, shv_aisensorapproachingcharacter.cpp:41
}; // sizeof 0x20

#endif
