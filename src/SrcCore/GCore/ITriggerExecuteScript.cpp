#include "ITriggerExecuteScript.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "GO.h"
#include "StdAssert.h"
#include "StdDynArray.hpp"
#include "TInstRenderData.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"


INSTANCE_IMPLEMENT(ITriggerExecuteScript, IEntity) // FUNCTION: SHH 0x1084c450 // FUNCTION: SHH 0x1084c460 // FUNCTION: SHH 0x1084c470 // FUNCTION: SHH 0x1084c480 // FUNCTION: SHH 0x1084c490











// Starts without a character, which stands for the player.
ITriggerExecuteScript::ITriggerExecuteScript() : m_pCharacter(0) // FUNCTION: SHH 0x1084c4d0
{
}




// Draws a white line in the editor to the character that runs the script, if one is set.
void ITriggerExecuteScript::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x1084c550
{
	Parent::SlayEd_QueryDrawInfo(dList);

	if (m_pCharacter)
		dList.Add(new TInstRenderDataLink(this, m_pCharacter, TRGB(1.0f, 1.0f, 1.0f), true, 1.0f, false));
}




// Exposes the name of the script and the character that runs it.
void ITriggerExecuteScript::Prop_Serialize() // FUNCTION: SHH 0x1084c6d0
{
	Parent::Prop_Serialize();

	GetScriptDef()->Prop_AddStr("ScriptName", m_ScriptName, 0);
	TProperty* pProp = GetScriptDef()->Prop_AddInstPtr("Character", m_pCharacter, 0);
	pProp->SetHelpText("Character to ExecuteScript on. Leave empty for the player.");
	pProp->nSlayEdPropType = 2;
}




// Runs the script on the chosen character, or on the player if none is set.
void ITriggerExecuteScript::Trigger() // FUNCTION: SHH 0x1084c760
{
	ICharacter* pChar = m_pCharacter;

	ASSERT(TGO::GetPlayer()->IsTypeOf( GETID( ICharacter ) ));

	if (!pChar)
		pChar = static_cast<ICharacter*>(TGO::GetPlayer());

	pChar->ExecuteScript(TIDString(m_ScriptName), 0.0f, 0);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1084ca80 ??_GITriggerExecuteScript@@UAEPAXI@Z
// FUNCTION: SHH 0x1084ce60 ??_G?$TScriptDefTemplate@UITriggerExecuteScript@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1084cb10 ?CreateInstance@?$TScriptDefTemplate@UITriggerExecuteScript@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1084cc90 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerExecuteScript@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1084ccc0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerExecuteScript@@@@MAEPAUIInstance@@XZ
