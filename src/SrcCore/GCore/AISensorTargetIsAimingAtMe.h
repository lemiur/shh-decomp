#ifndef AISENSORTARGETISAIMINGATME_H
#define AISENSORTARGETISAIMINGATME_H

#include "AISensorBase.h"

struct ICharacter;
struct TAISensorTargetIsAimingAtMe : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorTargetIsAimingAtMe(); // aisensortargetisaimingatme.cpp:31
	virtual ~TAISensorTargetIsAimingAtMe(); // override, aisensortargetisaimingatme.cpp:36
	virtual bool UpdateSensor(); // override, aisensortargetisaimingatme.cpp:41
protected:
	bool TargetIsLookingAtMe(ICharacter* pTargetChar); // aisensortargetisaimingatme.cpp:88
	bool TargetIsAimingAtMe(ICharacter* pTargetChar); // aisensortargetisaimingatme.cpp:118
	float m_fTimeAtLastCheck; /* +0x020 */
	unsigned int m_hTarget; /* +0x024 */
}; // sizeof 0x28

#endif
