#include "SHV_IToggleAIEnabled.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "ICharacter.h"
#include "AI.h"
#include "AIMgr.h"
INSTANCE_IMPLEMENT(IToggleAIEnabled, IEntity) // FUNCTION: SHH 0x10e34920 // FUNCTION: SHH 0x10e34930 // FUNCTION: SHH 0x10e34940 // FUNCTION: SHH 0x10e34950 // FUNCTION: SHH 0x10e34960
#include "TInstRenderData.h"
#include "StdMem_Helper.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"



// Defaults to the listed characters only, and assumes that every AI starts out enabled.
IToggleAIEnabled::IToggleAIEnabled() : m_bAllCharacters(false), m_bAllCharactersLastValue(true), m_bToggled(false) // FUNCTION: SHH 0x10e349a0
{

}
// Exposes the list of characters to toggle, and the option to toggle all characters instead.
void IToggleAIEnabled::Prop_Serialize() // FUNCTION: SHH 0x10e34a20
{
	Parent::Prop_Serialize();


	GetClassScriptDef()->Prop_AddBool("Toggle All Characters", m_bAllCharacters, 0)->SetHelpText("If true, all characters will be affected by the trigger.");

	TArray<TTypeInfoPrim> dTypes;
	dTypes.Add(ICharacter::GetRTTI());

	GetClassScriptDef()->Prop_AddInstPtrList("Characters to Toggle", m_dCharacters, 0x100, 0, dTypes)->SetHelpText("A list of characters to toggle.");
}
// Switches the AI of the chosen characters off, or back on.
void IToggleAIEnabled::Trigger() // FUNCTION: SHH 0x10e34b10
{
	Parent::Trigger();
	Toggle();
}
// Switches the AI of the chosen characters again, just like Trigger. It does not force it on or off.
void IToggleAIEnabled::UnTrigger() // FUNCTION: SHH 0x10e34b30
{
	Parent::UnTrigger();
	Toggle();
}
// Toggles the AI again if the saved flag is set. This also flips the flag back to false.
void IToggleAIEnabled::InitInLevel() // FUNCTION: SHH 0x10e34b50
{
	Parent::InitInLevel();
	if (m_bToggled)
		Toggle();

}
// Flips the AI of each listed character, or switches all AIs in the level off or on together.
void IToggleAIEnabled::Toggle() // FUNCTION: SHH 0x10e34b80
{
	m_bToggled = !m_bToggled;



	if (m_bAllCharacters)
	{
		const TArray<TAI*>* pdAIs = TAIMgr::GetRegisteredAIList();
		if (pdAIs)
		{
			for (unsigned int i = 0; i < pdAIs->Length(); i++)
			{
				(*pdAIs)[i]->Enable(!m_bAllCharactersLastValue);
			}
		}
		m_bAllCharactersLastValue = !m_bAllCharactersLastValue;
	}
	else
	{



		for (unsigned int i = 0; i < m_dCharacters.Length(); i++)
		{
			ICharacter* pCharacter = m_dCharacters.At(i);
			if (pCharacter)
			{
				pCharacter->GetAI()->Enable(!pCharacter->GetAI()->Enabled());
			}
		}
	}
}
// Saves or loads whether the toggle is in effect. Returns false if the archive reports an error.
bool IToggleAIEnabled::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e34cd0
{
	if (!Parent::SerializePersistentData(aArchive))
		return false;
	aArchive << m_bToggled;
	return !aArchive.errorMessage;




}
// Draws green editor links to the listed characters.
void IToggleAIEnabled::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e34d20
{
	Parent::SlayEd_QueryDrawInfo(dList);
	for (unsigned int i = 0; i < m_dCharacters.Length(); i++)
	{
		ICharacter* pCharacter = m_dCharacters.At(i);
		if (pCharacter)
			dList.Add(new TInstRenderDataLink(this, pCharacter, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
}
// Returns the name of the icon that marks the toggle in the editor.
const char* IToggleAIEnabled::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e34f00
{
	
return "toggleai";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e351b0 ??_EIToggleAIEnabled@@UAEPAXI@Z
// FUNCTION: SHH 0x10e35590 ??_E?$TScriptDefTemplate@UIToggleAIEnabled@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e35240 ?CreateInstance@?$TScriptDefTemplate@UIToggleAIEnabled@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e353c0 ?GetTypeInfo@?$TScriptDefTemplate@UIToggleAIEnabled@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e353f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIToggleAIEnabled@@@@MAEPAUIInstance@@XZ
