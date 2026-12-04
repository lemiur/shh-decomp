#ifndef SHV_AISENSORNEEDLERRETREATPOSITION_H
#define SHV_AISENSORNEEDLERRETREATPOSITION_H

#include "../../SrcCore/GCore/AISensorBase.h"

struct TAI;
struct TAISensorNeedlerRetreatPosition : public TAISensorBase
{
	typedef TAISensorBase Parent;
	virtual void InitSensor(EAISensorType eSensorType, TAI* pAI); // override, shv_aisensorneedlerretreatposition.cpp:37
	virtual bool UpdateSensor(); // override, shv_aisensorneedlerretreatposition.cpp:54
	virtual void NotifyDatabaseRefreshed(); // override, shv_aisensorneedlerretreatposition.cpp:165
protected:
	float m_fDesiredRetreatDistance; /* +0x020 */
}; // sizeof 0x28

#endif
