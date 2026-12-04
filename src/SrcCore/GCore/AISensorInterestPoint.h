#ifndef AISENSORINTERESTPOINT_H
#define AISENSORINTERESTPOINT_H

#include "AISensorHintBase.h"

struct TAIHintValidatorStruct;
struct TAI;
struct IAIHint;
struct TAISensorInterestPoint : public TAISensorHintBase
{
	typedef TAISensorHintBase Parent;
	TAISensorInterestPoint(); // aisensorinterestpoint.cpp:33
	virtual void Load(); // override, aisensorinterestpoint.cpp:51
	virtual void Save(); // override, aisensorinterestpoint.cpp:46
protected:
	virtual bool SetupValidator(TAIHintValidatorStruct& validator); // override, aisensorinterestpoint.cpp:56
	static bool HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint); // aisensorinterestpoint.cpp:68
	bool m_bUseFOV; /* +0x048 */
}; // sizeof 0x50

#endif
