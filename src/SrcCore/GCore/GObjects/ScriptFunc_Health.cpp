#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "IWoundManager.h"






















// STUB: SHH 0x105bbe90 ?Health_SetCritical@TScriptCharacter@scripting@@QAEXM@Z // The PC ICharacter layout is needed for the critical-health member.




// STUB: SHH 0x105bbeb0 ?Health_Critical@TScriptCharacter@scripting@@QAE_NXZ // The health comparison needs the PC ICharacter member layout and verification of the retail receiver.




// STUB: SHH 0x105bbf00 ?Health_GetCriticalPoints@TScriptCharacter@scripting@@QAEMXZ // The PC ICharacter layout is needed for the critical-health member.




// STUB: SHH 0x105bbf20 ?Target_IsDeathInitiated@TScriptCharacter@scripting@@QAE_NXZ // The target-finder call and PC death-state accessor are unresolved.







// STUB: SHH 0x105bbf70 ?Target_Health_Critical@TScriptCharacter@scripting@@QAE_NXZ // The target-finder call and PC health fields are unresolved.







void scripting::TScriptCharacter::Health_InitialSetup(float health) // FUNCTION: SHH 0x105bbff0
{
	m_owner->Health_InitialSetup(health);
}


// STUB: SHH 0x105bc010 ?Health_InitialSetup@TScriptCharacter@scripting@@QAEXMM@Z // The PC ICharacter vtable declaration is needed for the two-argument Health_InitialSetup.




float scripting::TScriptCharacter::Health_GetPercentage() // FUNCTION: SHH 0x105bc050
{
	return m_owner->Health_Get() * 100.0f / m_owner->Health_GetMax();
}

float scripting::TScriptCharacter::Health_GetPoints() // FUNCTION: SHH 0x105bc090
{
	return m_owner->Health_Get();
}

float scripting::TScriptCharacter::Health_GetMax() // FUNCTION: SHH 0x105bc0b0
{
	return m_owner->Health_GetMax();
}

void scripting::TScriptCharacter::Health_SetAmount(float amount) // FUNCTION: SHH 0x105bc0d0
{
	m_owner->Health_SetAmount(amount);
}

// STUB: SHH 0x105bc0f0 ?Health_RestorePoints@TScriptCharacter@scripting@@QAEXM@Z // The PC ICharacter vtable declaration is needed for Health_Change.




// STUB: SHH 0x105bc120 ?Health_RestorePercentage@TScriptCharacter@scripting@@QAEXM@Z // The PC ICharacter vtable declaration is needed for Health_Change.




// STUB: SHH 0x105bc170 ?TargetHealth_GetPercentage@TScriptCharacter@scripting@@QAEMXZ // The target-finder call and target health calculation need reconstruction.












// STUB: SHH 0x105bc210 ?TargetHealth_GetPoints@TScriptCharacter@scripting@@QAEMH@Z // The optional target lookup needs reconstruction.

















// STUB: SHH 0x105bc2c0 ?Damage@TScriptCharacter@scripting@@QAEXMH@Z // Retail body remains to be reconstructed.
















// STUB: SHH 0x105bc3f0 ?Damage_Target@TScriptCharacter@scripting@@QAEXMHH@Z // Retail body remains to be reconstructed.

































void scripting::TScriptCharacter::Damage_Kill() // FUNCTION: SHH 0x105bc590
{
	Damage(Health_GetPoints() + 1.0f, 0);
}


void scripting::TScriptCharacter::Wounds_KillAll(int CharID) // FUNCTION: SHH 0x105bc5c0
{
	GetWoundManager()->KillAll(CharID);
}