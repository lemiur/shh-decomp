#ifndef AICONFIDENCE_H
#define AICONFIDENCE_H

#include "StdDynArray.h"

struct TXMLPropertyFormatter;
struct TEventConfidenceEffect;
struct TEventConfidenceEffectList {
	// vfptr /* +0x000 */, 1-slot vtable
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 0, aiconfidence.cpp:100
	TArray<TEventConfidenceEffect> m_dConfidenceEffects; /* +0x004 */
}; // sizeof 0x24

#endif
