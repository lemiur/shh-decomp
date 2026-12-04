#ifndef SHV_AISENSORPARTNERPOSITION_H
#define SHV_AISENSORPARTNERPOSITION_H

#include "../../SrcCore/GCore/AISensorBase.h"

struct TAI;
struct TAISensorPartnerPosition : public TAISensorBase
{
	typedef TAISensorBase Parent;
	virtual void InitSensor(EAISensorType eSensorType, TAI* pAI); // override, shv_aisensorpartnerposition.cpp:43
	virtual bool UpdateSensor(); // override, shv_aisensorpartnerposition.cpp:86
	virtual void NotifyDatabaseRefreshed(); // override, shv_aisensorpartnerposition.cpp:61
protected:
	void CheckIfBlockingPartner(unsigned int hPartner); // shv_aisensorpartnerposition.cpp:124
	float m_fPartnerEncroachmentDistance; /* +0x020 */
	float m_fDistanceToMove; /* +0x024 */
}; // sizeof 0x28

#endif
