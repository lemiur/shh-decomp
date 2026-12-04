#ifndef AISENSORCOVERREGION_H
#define AISENSORCOVERREGION_H

#include "AISensorHintBase.h"

struct TAIHintValidatorStruct;
struct TAISensorCoverRegion : public TAISensorHintBase
{
	typedef TAISensorHintBase Parent;
	TAISensorCoverRegion(); // aisensorcoverregion.cpp:39
	virtual void Load(); // override, aisensorcoverregion.cpp:57
	virtual void Save(); // override, aisensorcoverregion.cpp:52
protected:
	virtual bool SetupValidator(TAIHintValidatorStruct& validator); // override, aisensorcoverregion.cpp:63
	bool m_bUseFOV; /* +0x048 */
}; // sizeof 0x50

#endif
