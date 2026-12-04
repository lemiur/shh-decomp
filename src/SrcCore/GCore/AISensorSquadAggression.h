#ifndef AISENSORSQUADAGGRESSION_H
#define AISENSORSQUADAGGRESSION_H

#include "AISensorBase.h"
#include "AIBrain.h"

struct TAISensorSquadAggression : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorSquadAggression(); // aisensorsquadaggression.cpp:29
	virtual bool UpdateSensor(); // override, aisensorsquadaggression.cpp:42
protected:
	EAIAggressionLevel m_ePrevSquadAggression; /* +0x020 */
}; // sizeof 0x28

#endif
