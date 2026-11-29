#include "ITriggerForceTarget.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "TInstRenderData.h"
#include "GO.h"
#include "StdDynArray.hpp"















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

void ITriggerForceTarget::TriggerCharacter(ICharacter* pCharacter) // STUB: SHH 0x106d3bc0
{
	// Requires the character AI's forced-target setter.



}

void ITriggerForceTarget::UnTriggerCharacter(ICharacter* pCharacter) // STUB: SHH 0x106d3c40
{
	// Requires the character AI's forced-target setter.



}

void ITriggerForceTarget::Trigger() // STUB: SHH 0x106d3c80
{
	// Requires the character AI's target and update setters.


















}

void ITriggerForceTarget::UnTrigger() // STUB: SHH 0x106d3d90
{
	// Requires the character AI's forced-target setter.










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








void ITriggerForceTarget::Tick(const TGTickParams& params) // STUB: SHH 0x106d4200
{

	// Requires TAITools::ObjectIsDead before clearing the trigger.



}




// Compiler-generated in this object:
// FUNCTION: SHH 0x106d45a0 ??_EITriggerForceTarget@@UAEPAXI@Z
// FUNCTION: SHH 0x106d4980 ??_E?$TScriptDefTemplate@UITriggerForceTarget@@@@UAEPAXI@Z
