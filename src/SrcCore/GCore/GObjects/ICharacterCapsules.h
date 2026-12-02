#ifndef ICHARACTERCAPSULES_H
#define ICHARACTERCAPSULES_H

#include "IObject.h"

struct ICharacterCapsules : public IObject
{
	void Cap_DefenseStatus(int index, bool enabled);
	void Cap_OffenseStatus(int index, bool enabled);
	void Cap_OffenseStatusAll(bool enabled);
	void Cap_HomingState(int index, bool enabled);
};

#endif
