#ifndef SHV_AISENSORPARTNERISINCOMBAT_H
#define SHV_AISENSORPARTNERISINCOMBAT_H

#include "../../SrcCore/GCore/AISensorBase.h"

struct TAISensorPartnerIsInCombat : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorPartnerIsInCombat(); // shv_aisensorpartnerisincombat.cpp:38
	virtual bool UpdateSensor(); // override, shv_aisensorpartnerisincombat.cpp:51
protected:
	void CreateFleeDesire(); // shv_aisensorpartnerisincombat.cpp:94
	void ClearFleeDesire(); // shv_aisensorpartnerisincombat.cpp:116
	unsigned int m_nFleeDesireMemFactID; /* +0x020 */
}; // sizeof 0x28

#endif
