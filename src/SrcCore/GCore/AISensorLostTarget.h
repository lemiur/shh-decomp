#ifndef AISENSORLOSTTARGET_H
#define AISENSORLOSTTARGET_H

#include "AISensorBase.h"

struct TAISensorLostTarget : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorLostTarget(); // aisensorlosttarget.cpp:34
	virtual ~TAISensorLostTarget(); // override, aisensorlosttarget.cpp:39
	virtual void Save(); // override, aisensorlosttarget.cpp:58
	virtual void Load(); // override, aisensorlosttarget.cpp:53
	virtual bool UpdateSensor(); // override, aisensorlosttarget.cpp:72
protected:
	void UpdateTargetStatus(bool bLost); // aisensorlosttarget.cpp:138
	bool m_bLostTarget; /* +0x020 */
}; // sizeof 0x28

#endif
