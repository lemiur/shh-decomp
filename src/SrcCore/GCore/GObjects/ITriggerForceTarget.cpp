#include "ITriggerForceTarget.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "TInstRenderData.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "AIBrain.h"

#include "../AITools.h"
#include "VariableOperationNames.h"










INSTANCE_IMPLEMENT(ITriggerForceTarget, IEntity) // FUNCTION: SHH 0x106d3a40 // FUNCTION: SHH 0x106d3a50 // FUNCTION: SHH 0x106d3a60 // FUNCTION: SHH 0x106d3a70 // FUNCTION: SHH 0x106d3a80





// Starts without a target; Init() then chooses the player.
ITriggerForceTarget::ITriggerForceTarget() : m_pForcedTarget(0) // FUNCTION: SHH 0x106d3ac0
{

}
// Uses the player as the target if none is set. Skips the base class and always returns true.
bool ITriggerForceTarget::Init() // FUNCTION: SHH 0x106d3b40
{


	if (!m_pForcedTarget)

		m_pForcedTarget = TGO::GetPlayer();


	return true;
}
// Makes one character attack the forced target. The character must have an AI.
void ITriggerForceTarget::TriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106d3bc0
{
	if (pCharacter && m_pForcedTarget)
	{
		pCharacter->GetAI()->GetBrain()->Set_ScriptedTargetObject(m_pForcedTarget->GetID());
	}
}
// Lets one character choose its own targets again. The character must have an AI.
void ITriggerForceTarget::UnTriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106d3c40
{
	if (pCharacter)
	{
		pCharacter->GetAI()->GetBrain()->Set_ScriptedTargetObject(0);
	}
}
// Makes the listed characters attack the forced target and drop the one they have now.
void ITriggerForceTarget::Trigger() // FUNCTION: SHH 0x106d3c80
{






	if (m_pForcedTarget != 0)
	{

		for (IInstancePtr<ICharacter>* it = m_dForceTargetForCharacters.Begin(); it != m_dForceTargetForCharacters.End(); ++it)
		{
			ICharacter* pChar = *it;
			if (pChar && pChar->GetAI())
			{
				pChar->GetAI()->GetBrain()->Set_ScriptedTargetObject(m_pForcedTarget->GetID());
				pChar->GetAI()->GetBrain()->Set_InvalidateTarget(true);
			}
		}
	}
}
// Lets the listed characters choose their own targets again.
void ITriggerForceTarget::UnTrigger() // FUNCTION: SHH 0x106d3d90
{



	for (IInstancePtr<ICharacter>* it = m_dForceTargetForCharacters.Begin(); it != m_dForceTargetForCharacters.End(); ++it)
	{
		ICharacter* pChar = *it;
		if (pChar && pChar->GetAI())
		{
			pChar->GetAI()->GetBrain()->Set_ScriptedTargetObject(0);
		}
	}
}
// Exposes the target and the list of characters that attack it.
void ITriggerForceTarget::Prop_Serialize() // FUNCTION: SHH 0x106d3e30
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInstPtr("Target", m_pForcedTarget, 0)->SetHelpText("The target the specified characters should attack.  If blank, the player will be used.");
	GetClassScriptDef()->Prop_AddInstPtrList("Characters", m_dForceTargetForCharacters, 256, 0)->SetHelpText("A list of characters that, when this object is triggered, will attack the specified target.  On UnTrigger, they will resume autonomous target evaluation.");
}
// Shows a red line to the target and green lines to the characters.
void ITriggerForceTarget::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x106d3eb0
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataLink(this, m_pForcedTarget, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));

	for (IInstancePtr<ICharacter>* it = m_dForceTargetForCharacters.Begin(); it != m_dForceTargetForCharacters.End(); ++it)
	{
		ICharacter* pCharacter = *it;
		if (pCharacter)
			dList.Add(new TInstRenderDataLink(this, pCharacter, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
}







// Calls UnTrigger() once the forced target is dead. Nothing in this class turns its ticking on, though.
void ITriggerForceTarget::Tick(const TGTickParams& params) // FUNCTION: SHH 0x106d4200
{

	if (m_pForcedTarget && TAITools::ObjectIsDead(m_pForcedTarget->GetID()))
	{
		UnTrigger();
	}
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x106d45a0 ??_EITriggerForceTarget@@UAEPAXI@Z
// FUNCTION: SHH 0x106d4980 ??_E?$TScriptDefTemplate@UITriggerForceTarget@@@@UAEPAXI@Z
