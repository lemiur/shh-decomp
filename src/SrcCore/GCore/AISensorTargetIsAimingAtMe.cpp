#include "AISensorTargetIsAimingAtMe.h"
#include "AIWorldState.h"
#include "AIWeaponTools.h"
#include "GObjects/ICharacter.h"

























TAISensorTargetIsAimingAtMe::TAISensorTargetIsAimingAtMe() : m_fTimeAtLastCheck(0.0f), m_hTarget(0) // FUNCTION: SHH 0x10695a60
{

}

TAISensorTargetIsAimingAtMe::~TAISensorTargetIsAimingAtMe() // FUNCTION: SHH 0x10695aa0
{

}

bool TAISensorTargetIsAimingAtMe::UpdateSensor() // STUB: SHH 0x10695ac0
{
	// Recover the update calls and state transitions.
	return false;









































}

bool TAISensorTargetIsAimingAtMe::TargetIsLookingAtMe(ICharacter* pTargetChar) // STUB: SHH 0x10695d20
{



	// Recover the retail control flow and call sites.

	return false;




















}

bool TAISensorTargetIsAimingAtMe::TargetIsAimingAtMe(ICharacter* pTargetChar) // FUNCTION: SHH 0x10695e50
{
	return TAIWeaponTools::HasRangedWeaponDrawn(pTargetChar->GetAI(), false);

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10695f80 ??_GTAISensorTargetIsAimingAtMe@@UAEPAXI@Z
