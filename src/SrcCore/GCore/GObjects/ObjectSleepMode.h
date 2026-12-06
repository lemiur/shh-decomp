#ifndef OBJECTSLEEPMODE_H
#define OBJECTSLEEPMODE_H

struct TSleepMode {
	TSleepMode() { inSector = -1; neverSleep = asleep = false; } // objectsleepmode.h:29
	bool Asleep() { return asleep; } // objectsleepmode.h:30
	short inSector; /* +0x000 */
	bool neverSleep; /* +0x002 */
private: friend struct IObject;
	friend struct TGO;
	friend struct TManager_Object;
	bool asleep; /* +0x003 */
}; // sizeof 0x4

#endif
