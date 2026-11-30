#ifndef AIMOVEMENTCONTROLLERBASE_H
#define AIMOVEMENTCONTROLLERBASE_H

#include "StdDynArray.h"

struct TXMLPropertyFormatter;
struct TMovementControllerEntry;
struct TMovementControllerEntryList {
	// vfptr /* +0x000 */, 1-slot vtable
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 0, aimovementcontrollerbase.cpp:69
	TArray<TMovementControllerEntry> m_dEntries; /* +0x004 */
}; // sizeof 0x24

#endif
