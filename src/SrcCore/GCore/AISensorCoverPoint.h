#ifndef AISENSORCOVERPOINT_H
#define AISENSORCOVERPOINT_H

#include "AISensorHintBase.h"

struct TAIHintValidatorStruct;
struct TAI;
struct IAIHint;
struct TAISensorCoverPoint : public TAISensorHintBase
{
	typedef TAISensorHintBase Parent;
	TAISensorCoverPoint(); // aisensorcoverpoint.cpp:40
	virtual void Load(); // override, aisensorcoverpoint.cpp:58
	virtual void Save(); // override, aisensorcoverpoint.cpp:53
	friend struct TAISensorCoverRegion;
protected:
	virtual bool SetupValidator(TAIHintValidatorStruct& validator); // override, aisensorcoverpoint.cpp:63
	static bool HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint); // aisensorcoverpoint.cpp:89
	bool m_bUseFOV; /* +0x048 */
}; // sizeof 0x50

#endif
