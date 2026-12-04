#include "SHV_IToggleAIEnabled.h"
#include "InstanceManager.h"
#include "StdArchive.h"



INSTANCE_IMPLEMENT(IToggleAIEnabled, IEntity) // FUNCTION: SHH 0x10e34920 // FUNCTION: SHH 0x10e34930 // FUNCTION: SHH 0x10e34940 // FUNCTION: SHH 0x10e34950 // FUNCTION: SHH 0x10e34960








IToggleAIEnabled::IToggleAIEnabled() : m_bAllCharacters(false), m_bAllCharactersLastValue(true), m_bToggled(false) // FUNCTION: SHH 0x10e349a0
{

}

void IToggleAIEnabled::Prop_Serialize() // STUB: SHH 0x10e34a20
{
	// Pending the original property registrations and defaults.








}

void IToggleAIEnabled::Trigger() // FUNCTION: SHH 0x10e34b10
{
	Parent::Trigger();
	Toggle();
}

void IToggleAIEnabled::UnTrigger() // FUNCTION: SHH 0x10e34b30
{
	Parent::UnTrigger();
	Toggle();
}

void IToggleAIEnabled::InitInLevel() // FUNCTION: SHH 0x10e34b50
{
	Parent::InitInLevel();
	if (m_bToggled)
		Toggle();

}

void IToggleAIEnabled::Toggle() // STUB: SHH 0x10e34b80
{
	// Pending the AI enable-state update for the selected characters.





























}

bool IToggleAIEnabled::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e34cd0
{
	if (!Parent::SerializePersistentData(aArchive))
		return false;
	aArchive << m_bToggled;
	return !aArchive.errorMessage;




}

void IToggleAIEnabled::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // STUB: SHH 0x10e34d20
{
	// Pending the editor visualization for the affected characters.
}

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
#include "ICharacter.h"
