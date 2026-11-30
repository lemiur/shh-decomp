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

#endif
