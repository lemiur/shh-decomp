#ifndef GENERICTABLE_H
#define GENERICTABLE_H

#include "StdString.h"

template <class T> struct TArray;

struct TTableLockInfo {
	int lockCount; /* +0x000 */
	TString lockName; /* +0x004 */
}; // sizeof 0x8

struct TGenericTable {
	virtual ~TGenericTable() {} // vtbl slot 0, generictable.h:18
	static bool ReadDamage(TArray<char const *>& dList, short& damage, short& damageTicks, short& damageAttacker, short& damageAttackerTicks, TString& error); // generictable.cpp:12
	const char* GetName() const; // generictable.cpp:82
	TTableLockInfo* pLockInfo; /* +0x004 */
}; // sizeof 0x8

#endif
