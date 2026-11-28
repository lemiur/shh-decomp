#ifndef GOTYPES_H
#define GOTYPES_H

#include "../../../Slayer/Standard/TPropertySystem.h"

// The home of TPropertyGroupInterface is not recorded; it is kept with its first user here.
struct TPropertySystem;
struct TPropertyGroupInterface {
	virtual void Prop_Serialize(TPropertySystem*) = 0; // vtbl slot 0
}; // sizeof 0x4

enum CINESTATE {
	CINESTATE_STOP = 0,
	CINESTATE_PLAY = 1,
	CINESTATE_RESUME = 2,
	CINESTATE_DIRECTOR_PLAYING = 3,
}; // sizeof 0x4

struct TGDamage;
struct TPropertySystem;
struct TGHealth : public TPropertyGroupInterface /* +0x0 */ {
	float current; /* +0x004 */
	float max; /* +0x008 */
	bool isDead; /* +0x00C */
	TGHealth(float max); // gotypes.h:123
	void Damage(float rDamage); // gotypes.cpp:38
	void Damage(const TGDamage& aGDamage); // gotypes.cpp:31
	virtual void Prop_Serialize(TPropertySystem* pPropertySystem); // override, gotypes.cpp:46
	void Init(); // gotypes.h:130
}; // sizeof 0x10

struct TParamsMapSet {
	bool jumpToShell; /* +0x000 */
	bool nextInSequence; /* +0x001 */
	const char* pNewName; /* +0x004 */
	int spawnIndex; /* +0x008 */
	bool mapCompleted; /* +0x00C */
	TParamsMapSet(const char* pName, int idx) { nextInSequence = false; jumpToShell = false; pNewName = pName; spawnIndex = idx; mapCompleted = false; } // gotypes.h:283
	TParamsMapSet(); // gotypes.h:282
}; // sizeof 0x10

struct TGTickParams {
	float elapsed; /* +0x000 */
	bool fixedTick; /* +0x004 */
	bool lastFixedTickInFrame; /* +0x005 */
	float interpolateElapsed; /* +0x008 */
	TGTickParams(); // gotypes.h:519
}; // sizeof 0xC

struct IObject;
struct TOwnership {
	IObject* child; /* +0x000 */
	IObject* parent; /* +0x004 */
	IObject* sibling; /* +0x008 */
	TOwnership(); // gotypes.h:538
}; // sizeof 0xC

struct IObject;
struct TDListFields {
	IObject* pNext; /* +0x000 */
	IObject* pPrev; /* +0x004 */
	unsigned char inList; /* +0x008 */
	unsigned char listBack; /* +0x009 */
	unsigned char pad[2]; /* +0x00A */
	TDListFields(); // gotypes.h:550
	void Reset(); // gotypes.h:551
}; // sizeof 0xC

#endif
