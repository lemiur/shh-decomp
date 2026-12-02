#include "AITriggers.h"






























TAITriggerBase::~TAITriggerBase() // STUB: SHH 0x106291f0
{

	// blocked: retail sets the vfptr and calls the base dtor; not matched (DIFF 3.2%)
	
	
}

void TAITriggerBase::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10629290
{
	// statement
	// statement


	// statement

	// statement
	// statement
}

void TAITriggerBase::UpdateProperties() // STUB: SHH 0x10629330
{


	// statement
}


bool TAITriggerBase::Execute(TAI* pAI) // STUB: SHH 0x10629370
{
	return false; /* placeholder: TAI is not declared */

	// statement


	// statement

	// statement
}

void TAITrigger_Standard::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x106293a0
{
	// statement
	// statement
}

bool TAITrigger_Standard::Execute(TAI* pAI) // STUB: SHH 0x10629410
{
	return false; /* placeholder: TAI is not declared */
	// statement

	// statement

	// statement
	// statement


	// statement

	// statement
	// statement


	// statement
}

void TAITrigger_Ghosting::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10629540
{
	// statement
	// statement
}

bool TAITrigger_Ghosting::Execute(TAI* pAI) // STUB: SHH 0x106295b0
{
	return false; /* placeholder: TAI is not declared */
	// statement

	// statement

	// statement
	// statement


	// statement

	// statement
	// statement


	// statement
}
#if 0 /* TAITrigger_UpdateVariable needs TUpdateVariable (variableoperations.h, not in src) */
void TAITrigger_UpdateVariable::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x106296e0
{
}


bool TAITrigger_UpdateVariable::Execute(TAI* pAI) // STUB: SHH 0x10629700
{
	// statement
	// statement

	// statement

	// statement
}

void TAITrigger_UpdateVariable::UpdateProperties() // STUB: SHH 0x10629740
{
}
#endif

void TAITrigger_Command::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10629760
{

}

void TAITrigger_Command::UpdateProperties() // FUNCTION: SHH 0x10629770
{

}

bool TAITrigger_Command::Execute(TAI* pAI) // STUB: SHH 0x10629780
{
	return false; /* placeholder: TAI is not declared */




}

void TAITrigger_Confidence::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x106297b0
{
}


bool TAITrigger_Confidence::Execute(TAI* pAI) // STUB: SHH 0x106297d0
{
	return false; /* placeholder: TAI is not declared */
	// statement

	// statement

	// statement
}

void TAITrigger_HintList::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10629810
{


	// statement
	// statement
	// statement
}

bool TAITrigger_HintList::Execute(TAI* pAI) // STUB: SHH 0x106298c0
{
	return false; /* placeholder: TAI is not declared */
	// statement

	// statement
	// statement






	// statement

	// statement

	// statement

	// statement

	// statement

	// statement



	// statement
	// statement
	// statement




	// statement


	// statement
	// statement
	// statement




	// statement


	// statement






	// statement


	// statement
	// statement
	// statement


	// statement








	// statement

	// statement


	// statement



	// statement
	// statement
	// statement
	// statement

	// statement
	// statement

	// statement
	// statement
	// statement

	// statement
}

void TAITrigger_Script::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x1062a250
{
}


bool TAITrigger_Script::Execute(TAI* pAI) // STUB: SHH 0x1062a290
{
	return false; /* placeholder: TAI is not declared */





















}

// FUNCTION: SHH 0x1062a6f0 ??1?$TControllerInterface@IUTAITriggerBase@@@@QAE@XZ
template TControllerInterface<unsigned int, TAITriggerBase>::~TControllerInterface();
