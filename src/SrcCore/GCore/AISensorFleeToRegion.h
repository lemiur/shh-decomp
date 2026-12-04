#ifndef AISENSORFLEETOREGION_H
#define AISENSORFLEETOREGION_H

#include "AISensorHintBase.h"

struct TAIHintValidatorStruct;
struct TAI;
struct IAIHint;
struct TAISensorFleeToRegion : public TAISensorHintBase
{
	typedef TAISensorHintBase Parent;
	TAISensorFleeToRegion(); // aisensorfleetoregion.cpp:39
	virtual void Load(); // override, aisensorfleetoregion.cpp:57
	virtual void Save(); // override, aisensorfleetoregion.cpp:52
protected:
	virtual bool SetupValidator(TAIHintValidatorStruct& validator); // override, aisensorfleetoregion.cpp:62
	static bool HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint); // aisensorfleetoregion.cpp:74
	bool m_bUseFOV; /* +0x048 */
}; // sizeof 0x50

#endif
