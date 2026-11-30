#ifndef ATTACKTABLE_H
#define ATTACKTABLE_H

#include "StdString.h"
#include "StdDynArray.h"

struct TItemBase;
struct TAttackEntry;
struct TTableField {
	// vfptr /* +0x000 */, 1-slot vtable
	TString fieldName; /* +0x004 */
	TArray<TItemBase *> dData; /* +0x008 */
	TTableField(const TString& _fieldName); // attacktable.cpp:51
	~TTableField(); // attacktable.cpp:52
	virtual void Process(TAttackEntry& entry, TArray<char const *>& dList); // vtbl slot 0, attacktable.cpp:1211
}; // sizeof 0x28

struct TItemBase {
	// vfptr /* +0x000 */, 2-slot vtable
	bool optional; /* +0x004 */
	int offset; /* +0x008 */
	TItemBase(); // attacktable.cpp:40
	virtual ~TItemBase(); // vtbl slot 0, attacktable.cpp:41
	TItemBase* Optional(); // attacktable.cpp:43
	virtual void Process(void*, const char*) = 0; // vtbl slot 1
}; // sizeof 0xC

struct TTableRep_Homing {
	unsigned char nTicks; /* +0x000 */
	unsigned char offset; /* +0x001 */
	short degreesPerSecond; /* +0x002 */
	short scootDistance; /* +0x004 */
	short maxScootMove; /* +0x006 */
	void Clear(); // attacktable.h:97
}; // sizeof 0x8

struct TTableRep_MomentumAttack {
	short x; /* +0x000 */
	short y; /* +0x002 */
	short z; /* +0x004 */
	short block; /* +0x006 */
	unsigned char bSpecified; /* +0x008 */
	unsigned char pad_2; /* +0x009 */
	void Clear(); // attacktable.h:76
}; // sizeof 0xA

#endif
