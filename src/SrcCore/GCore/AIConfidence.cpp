#include "AIConfidence.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "AI.h"
#include "AIBrain.h"
#include "InstanceManager.h"
#include <limits.h>
















// Changes the AI's confidence by adding, subtracting or multiplying with the effect's value. The brain keeps
// the result between 0 and 200.
void TEventConfidenceEffect::Apply(TAI* pAI) const // FUNCTION: SHH 0x105f5a00
{
	switch (m_eEffectOp)
	{
	case OP_Add:
		pAI->GetBrain()->Add_Confidence(m_fEffectValue);
		break;
	case OP_Subtract:
		pAI->GetBrain()->Add_Confidence(-m_fEffectValue);
		break;
	case OP_Multiply:
		pAI->GetBrain()->Mult_Confidence(m_fEffectValue);
		break;
	}
}







// Reads the event name, the value and the operation: "add", "subtract" or "multiply". Any other operation name
// leaves the operation as it was.
void TEventConfidenceEffect::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105f5a90
{
	f.XML_Attr("Event", m_eventName);
	f.XML_Attr("Value", m_fEffectValue);





	f.XML_Attr("Op", eventOpName);
	if (StrICmp(*eventOpName, "add") == 0)
	{
		m_eEffectOp = OP_Add;
	}
	else if (StrICmp(*eventOpName, "subtract") == 0)
	{
		m_eEffectOp = OP_Subtract;
	}
	else if (StrICmp(*eventOpName, "multiply") == 0)
	{
		m_eEffectOp = OP_Multiply;
	}
}








// Exposes the event that sets off the effect, the operation and the size of the change.
void TEventConfidenceEffect::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105f5b60
{
	static const char* s_ConfidenceOpNames[] = { "Add", "Subtract", "Multiply", 0 };

	pScriptDef->Prop_AddIDStr("Event", m_eventName, 0)->SetHelpText("The Event on which to trigger the effect.  You can leave this blank in AITriggers.");
	pScriptDef->Prop_AddDrp("Op", m_eEffectOp, 0, s_ConfidenceOpNames, 3)->SetHelpText("The type of numeric effect.");
	pScriptDef->Prop_AddFlt("Value", m_fEffectValue, 0, -1e38f, 1e38f)->SetHelpText("The magnitude of the change.");
}








// Reads or writes the list of confidence effects, one "On" element for each event.
void TEventConfidenceEffectList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x105f5c10
{ f.XML_ElementList("On", m_dConfidenceEffects, INT_MAX);
}


struct TXMLPropertyFormatter;
struct TEventConfidenceEffect;

// FUNCTION: SHH 0x105f5fc0 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z

// FUNCTION: SHH 0x105f6210 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z

// FUNCTION: SHH 0x105f6350 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z

// FUNCTION: SHH 0x105f6520 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z

// FUNCTION: SHH 0x105f65b0 ?SetLength@?$TArray@UTEventConfidenceEffect@@@@QAEXHABUTEventConfidenceEffect@@@Z

// FUNCTION: SHH 0x105f66f0 ?At@?$TArray@UTEventConfidenceEffect@@@@QAEAAUTEventConfidenceEffect@@H@Z

// FUNCTION: SHH 0x105f5e50 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z
#include "XMLDataLoader.hpp"

