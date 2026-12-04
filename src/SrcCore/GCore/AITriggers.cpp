#include "AITriggers.h"
#include "GObjects/InstanceManager.h"
#include "GObjects/IObject.h"




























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

void TAITriggerBase::UpdateProperties() // FUNCTION: SHH 0x10629330
{


	if (GetData())
		GetData()->UpdateProperties();
}

bool TAITriggerBase::Execute(TAI* pAI) // FUNCTION: SHH 0x10629370
{
	if (m_bTriggered && m_bTriggerOnce)
	{
		return false;
	}

	m_bTriggered = true;


	return true;
}
void TAITrigger_Standard::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106293a0
{
	pScriptDef->Prop_AddInstPtrList<IObject>("Trigger objects", m_dTriggerObjects, 0x100, 0)->SetHelpText("Objects to Trigger.");
	pScriptDef->Prop_AddInstPtrList<IObject>("UnTrigger objects", m_dUnTriggerObjects, 0x100, 0)->SetHelpText("Objects to UnTrigger.");
}

bool TAITrigger_Standard::Execute(TAI* pAI) // FUNCTION: SHH 0x10629410
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	for (unsigned int i = 0; i < m_dTriggerObjects.Length(); ++i)
	{
		if (m_dTriggerObjects.At(i))
			IObject::GlobalSendTrigger(m_dTriggerObjects.At(i), false, 0, false, 0, false);
	}

	for (unsigned int i = 0; i < m_dUnTriggerObjects.Length(); ++i)
	{
		if (m_dUnTriggerObjects.At(i))
			IObject::GlobalSendTrigger(m_dUnTriggerObjects.At(i), true, 0, false, 0, false);
	}

	return true;
}

void TAITrigger_Ghosting::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10629540
{
	pScriptDef->Prop_AddInstPtrList<IObject>("Ghost objects", m_dGhostObjects, 0x100, 0)->SetHelpText("Objects to Ghost.");
	pScriptDef->Prop_AddInstPtrList<IObject>("UnGhost objects", m_dUnGhostObjects, 0x100, 0)->SetHelpText("Objects to UnGhost.");
}

bool TAITrigger_Ghosting::Execute(TAI* pAI) // FUNCTION: SHH 0x106295b0
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	for (unsigned int i = 0; i < m_dGhostObjects.Length(); ++i)
	{
		if (m_dGhostObjects.At(i))
			m_dGhostObjects.At(i)->Ghost();
	}

	for (unsigned int i = 0; i < m_dUnGhostObjects.Length(); ++i)
	{
		if (m_dUnGhostObjects.At(i))
			m_dUnGhostObjects.At(i)->UnGhost();
	}

	return true;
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

bool TAITrigger_Command::Execute(TAI* pAI) // FUNCTION: SHH 0x10629780
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	return true;

}

void TAITrigger_Confidence::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106297b0
{
	m_effect.Prop_Serialize(pScriptDef);
}

bool TAITrigger_Confidence::Execute(TAI* pAI) // FUNCTION: SHH 0x106297d0
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	m_effect.Apply(pAI);

	return true;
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

void TAITrigger_Script::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1062a250
{
	pScriptDef->Prop_AddStr("Function Name", m_functionName, 0)->SetHelpText("The script function to be called when event is fired.");
}

bool TAITrigger_Script::Execute(TAI* pAI) // FUNCTION: SHH 0x1062a290
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	return true;


















}

// FUNCTION: SHH 0x1062a6f0 ??1?$TControllerInterface@IUTAITriggerBase@@@@QAE@XZ
template TControllerInterface<unsigned int, TAITriggerBase>::~TControllerInterface();
