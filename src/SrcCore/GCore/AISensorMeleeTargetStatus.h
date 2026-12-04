#ifndef AISENSORMELEETARGETSTATUS_H
#define AISENSORMELEETARGETSTATUS_H

#include "AISensorBase.h"

struct ICharacter;
struct TAISensorMeleeTargetStatus : public TAISensorBase
{
	typedef TAISensorBase Parent;
	virtual bool UpdateSensor(); // override, aisensormeleetargetstatus.cpp:37
protected:
	bool CharacterIsRecovering(ICharacter*);
	bool CharacterIsDown(ICharacter* pCharacter); // aisensormeleetargetstatus.cpp:166
}; // sizeof 0x20

#endif
