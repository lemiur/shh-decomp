#ifndef ICHARACTER_H
#define ICHARACTER_H

#include "IEntity.h"

// Partial: only the members that the units in this tree call. The X360 PDB records the whole class
// (icharacter.h, sizeof 0xA60 on X360); its layout and vtable are open work.
struct ICharacter : public IEntity /* +0x0 */ {
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("ICharacter", sizeof("ICharacter"), (unsigned char*)"ICharacter"); }
	void Rumble(const char* pName, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range); // icharacter.cpp:5024
};

#endif
