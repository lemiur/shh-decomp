#ifndef AISENSORATTACKOPPORTUNITIES_H
#define AISENSORATTACKOPPORTUNITIES_H

#include "AISensorBase.h"

struct TAISensorAttackOpportunities : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorAttackOpportunities(); // aisensorattackopportunities.cpp:35
	virtual bool UpdateSensor(); // override, aisensorattackopportunities.cpp:48
	unsigned int GetTargetWhenUpdated();
protected:
	unsigned int m_hTargetWhenUpdated; /* +0x020 */
}; // sizeof 0x28

#endif
