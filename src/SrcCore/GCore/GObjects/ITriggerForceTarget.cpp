#include "ITriggerForceTarget.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "TInstRenderData.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "../AIBrain.h"

#include "../AITools.h"











INSTANCE_IMPLEMENT(ITriggerForceTarget, IEntity) // FUNCTION: SHH 0x106d3a40 // FUNCTION: SHH 0x106d3a50 // FUNCTION: SHH 0x106d3a60 // FUNCTION: SHH 0x106d3a70 // FUNCTION: SHH 0x106d3a80






ITriggerForceTarget::ITriggerForceTarget() : m_pForcedTarget(0) // FUNCTION: SHH 0x106d3ac0
{

}

bool ITriggerForceTarget::Init() // FUNCTION: SHH 0x106d3b40
{


	if (!m_pForcedTarget)

		m_pForcedTarget = TGO::GetPlayer();


	return true;
}

void ITriggerForceTarget::TriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106d3bc0
{
	if (pCharacter && m_pForcedTarget)
	{
		pCharacter->GetAI()->GetBrain()->Set_ScriptedTargetObject(m_pForcedTarget->GetID());
	}
}

void ITriggerForceTarget::UnTriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106d3c40
{
	if (pCharacter)
	{
		pCharacter->GetAI()->GetBrain()->Set_ScriptedTargetObject(0);
	}
}

void ITriggerForceTarget::Trigger() // STUB: SHH 0x106d3c80 // The smart-pointer guard still emits a different boolean conversion.
{






	if (static_cast<bool>(m_pForcedTarget))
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

void ITriggerForceTarget::Prop_Serialize() // FUNCTION: SHH 0x106d3e30
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInstPtr("Target", m_pForcedTarget, 0)->SetHelpText("The target the specified characters should attack.  If blank, the player will be used.");
	GetClassScriptDef()->Prop_AddInstPtrList("Characters", m_dForceTargetForCharacters, 256, 0)->SetHelpText("A list of characters that, when this object is triggered, will attack the specified target.  On UnTrigger, they will resume autonomous target evaluation.");
}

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
