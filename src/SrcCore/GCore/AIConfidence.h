#ifndef AICONFIDENCE_H
#define AICONFIDENCE_H

#include "StdDynArray.h"
#include "StdString.h"
#include "StdIDString.hpp"

struct TXMLPropertyFormatter;
struct TAI;
struct TScriptDef;
struct TEventConfidenceEffect {
	// vfptr /* +0x000 */, 1-slot vtable
	enum EConfidenceOp {
		OP_Add = 0,
		OP_Subtract = 1,
		OP_Multiply = 2,
	}; // sizeof 0x4
	TEventConfidenceEffect() : m_eEffectOp(OP_Add), m_fEffectValue(0.0f) {} // FUNCTION: SHH 0x105f6170
	void Apply(TAI* pAI) const; // aiconfidence.cpp:27
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 0, aiconfidence.cpp:51
	void Prop_Serialize(TScriptDef* pScriptDef); // aiconfidence.cpp:83
	TIDString m_eventName; /* +0x004 */
	unsigned int m_eEffectOp; /* +0x010 */
	float m_fEffectValue; /* +0x014 */
	TString eventOpName; /* +0x018 */
}; // sizeof 0x1C

struct TEventConfidenceEffectList {
	// vfptr /* +0x000 */, 1-slot vtable
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 0, aiconfidence.cpp:100
	TArray<TEventConfidenceEffect> m_dConfidenceEffects; /* +0x004 */
}; // sizeof 0x24

#endif
