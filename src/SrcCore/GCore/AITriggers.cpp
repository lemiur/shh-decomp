#include "XMLHeader.h"
#include "AITriggers.h"
#include "InstanceManager.h"
#include "GObjects/IObject.h"
#include "AIConditionMgr.h"
#include "AI.h"
#include "IAIHint.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "GObjects/GO.h"



















// Deletes the settings object of the selected trigger type.
TAITriggerBase::~TAITriggerBase() // FUNCTION: SHH 0x106291f0
{
	delete m_pData;
	m_pData = 0;
	m_nTrait = 0;


}
// Lets the designer pick a registered trigger type, and choose whether the trigger fires only once.
void TAITriggerBase::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10629290
{
	pScriptDef->Prop_Controller_Begin_("Trigger Type", *GetController(), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");


	TAIConditionMgr::GetInstance()->SerializeTriggers(pScriptDef);

	pScriptDef->Prop_Controller_End();
	pScriptDef->Prop_AddBool("Trigger Only Once", m_bTriggerOnce, 0)->SetHelpText("If True, trigger can only fire once.");
}
// Passes the property update on to the selected trigger type, if there is one.
void TAITriggerBase::UpdateProperties() // FUNCTION: SHH 0x10629330
{


	if (GetData())
		GetData()->UpdateProperties();
}
// Marks the trigger as fired. Returns false if it may fire only once and already has.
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
// Triggers and untriggers the listed objects. Returns false if a one-shot trigger has already fired.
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
// Exposes the list of objects to ghost and the list to unghost.
void TAITrigger_Ghosting::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10629540
{
	pScriptDef->Prop_AddInstPtrList<IObject>("Ghost objects", m_dGhostObjects, 0x100, 0)->SetHelpText("Objects to Ghost.");
	pScriptDef->Prop_AddInstPtrList<IObject>("UnGhost objects", m_dUnGhostObjects, 0x100, 0)->SetHelpText("Objects to UnGhost.");
}
// Ghosts and unghosts the listed objects. Returns false if a one-shot trigger has already fired.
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
// Exposes which script variable to change, and how.
void TAITrigger_UpdateVariable::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106296e0
{
	m_varUpdate.Prop_Serialize(pScriptDef);
}
// Applies the configured variable change with the AI's own character as the subject.
bool TAITrigger_UpdateVariable::Execute(TAI* pAI) // FUNCTION: SHH 0x10629700
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	m_varUpdate.DoUpdate(pAI->m_pCharacter);

	return true;
}
// Refreshes the stored name of the variable from the variable definition list.
void TAITrigger_UpdateVariable::UpdateProperties() // FUNCTION: SHH 0x10629740
{
	m_varUpdate.UpdateProps();
}
// Exposes nothing: the command trigger has no settings.
void TAITrigger_Command::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10629760
{

}
// Does nothing: the command trigger has no settings to refresh.
void TAITrigger_Command::UpdateProperties() // FUNCTION: SHH 0x10629770
{

}
// Only records that the trigger fired; no command is given.
bool TAITrigger_Command::Execute(TAI* pAI) // FUNCTION: SHH 0x10629780
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	return true;

}
// Exposes how the trigger changes the AI's confidence.
void TAITrigger_Confidence::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106297b0
{
	m_effect.Prop_Serialize(pScriptDef);
}
// Adds to, subtracts from or multiplies the AI's confidence, as configured.
bool TAITrigger_Confidence::Execute(TAI* pAI) // FUNCTION: SHH 0x106297d0
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	m_effect.Apply(pAI);

	return true;
}
// Exposes the candidate hints, how to choose among them, and whether the NPC then forgets its enemy.
void TAITrigger_HintList::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10629810
{
	const char* szModes[5] = { "Farthest From Enemy", "Farthest from NPC", "Closest To Enemy", "Closest To NPC", "Random" };

	pScriptDef->Prop_AddInstPtrList<IAIHint>("Hint List", m_dHintList, 0x100, 0)->SetHelpText("List of potential AI hints.");
	pScriptDef->Prop_AddDrp("Hint Selection Mode", m_eListMode, 0, szModes, 5)->SetHelpText("Method for selecting hint to trigger.");
	pScriptDef->Prop_AddBool("Forget Enemy", m_bClearKnowledgeOfEnemy, 0)->SetHelpText("If TRUE, the NPC will clear knowledge of the enemy.");
}
// Sends the AI to a hint from the list. The two "closest" modes never pick one: the best distance starts at 0.
bool TAITrigger_HintList::Execute(TAI* pAI) // FUNCTION: SHH 0x106298c0
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	if (!pAI->GetBrain()->Get_TargetObject())
		return false;

	float fBestDistSq = 0.0f;
	IAIHint* pBestHint = 0;

	if (m_eListMode == Random)
	{
		pBestHint = m_dHintList[TGO::RandInt(m_dHintList.Length() - 1)].GetPtr();
	}
	else
	{
		for (unsigned int iHint = 0; iHint < (unsigned int)m_dHintList.Length(); iHint++)
		{
			IAIHint* pHint = m_dHintList[iHint].GetPtr();
			float fDistSq = 0.0f;

			switch (m_eListMode)
			{
			case FurthestFromEnemy:
				fDistSq = (pHint->GetHintUsePosition(pAI) - pAI->GetBrain()->Get_TargetPosition()).LengthSquared();
				fDistSq *= fDistSq;
				if (fDistSq > fBestDistSq)
				{
					fBestDistSq = fDistSq;
					pBestHint = pHint;
				}
				break;

			case FurthestFromNPC:
				fDistSq = (pHint->GetHintUsePosition(pAI) - pAI->GetPosition()).LengthSquared();
				fDistSq *= fDistSq;
				if (fDistSq > fBestDistSq)
				{
					fBestDistSq = fDistSq;
					pBestHint = pHint;
				}
				break;

			case ClosestToEnemy:
				fDistSq = (pHint->GetHintUsePosition(pAI) - pAI->GetBrain()->Get_TargetPosition()).LengthSquared();
				fDistSq *= fDistSq;
				if (fDistSq < fBestDistSq)
				{
					fBestDistSq = fDistSq;
					pBestHint = pHint;
				}
				break;

			case ClosestToNPC:
				fDistSq = (pHint->GetHintUsePosition(pAI) - pAI->GetPosition()).LengthSquared();
				fDistSq *= fDistSq;
				if (fDistSq < fBestDistSq)
				{
					fBestDistSq = fDistSq;
					pBestHint = pHint;
				}
				break;
			}
		}
	}

	if (pBestHint)
	{
		pBestHint->TriggerCharacter(pAI->GetCharacter());
	}

	if (m_bClearKnowledgeOfEnemy)
	{
		TAIWMFact factQuery;
		factQuery.SetTargetObject(pAI->GetBrain()->Get_TargetObject(), 1.0f);
		factQuery.SetFactType(FACT_Character, 1.0f);
		pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
		factQuery.SetFactType(FACT_Knowledge, 1.0f);
		pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
		factQuery.SetFactType(FACT_Object, 1.0f);
		pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
	}

	return true;
}
// Exposes a script function name. Nothing reads the name, so the function is never called.
void TAITrigger_Script::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1062a250
{
	pScriptDef->Prop_AddStr("Function Name", m_functionName, 0)->SetHelpText("The script function to be called when event is fired.");
}
// Only records that the trigger fired; the named script function is not called here.
bool TAITrigger_Script::Execute(TAI* pAI) // FUNCTION: SHH 0x1062a290
{
	if (!TAITriggerBase::Execute(pAI))
		return false;

	return true;


















}

// FUNCTION: SHH 0x1062a6f0 ??1?$TControllerInterface@IUTAITriggerBase@@@@QAE@XZ

