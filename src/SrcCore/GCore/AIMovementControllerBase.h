#ifndef AIMOVEMENTCONTROLLERBASE_H
#define AIMOVEMENTCONTROLLERBASE_H

#include "AIXML.h"
#include "StdDynArray.h"

struct TXMLPropertyFormatter;
struct TMovementControllerEntry : public TXMLCustomFieldContainer
{
	TMovementControllerEntry();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	EAIMovementController m_eController;
	EAIMovementControllerBehavior m_eBehavior;
	int m_nBypassWeight;
	TString controllerName;
	TString controllerBehavior;
};
struct TMovementControllerEntryList {
	// vfptr /* +0x000 */, 1-slot vtable
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 0, aimovementcontrollerbase.cpp:69
	TArray<TMovementControllerEntry> m_dEntries; /* +0x004 */
}; // sizeof 0x24

#endif
