#include "SHV_LurkerCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_NightmareState_Death.h"
#include "SHV_LurkerState_Idle.h"
#include "SHV_LurkerState_Nav.h"
#include "AutoGenCharSeq.h"
// FUNCTION: SHH 0x109b0560 ?Init@?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Lurker>::Init();
// FUNCTION: SHH 0x109b0580 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Lurker>::Enter();
// FUNCTION: SHH 0x109b05b0 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Lurker>::Exit();
// FUNCTION: SHH 0x109b05e0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Lurker>::SetAnim();
// FUNCTION: SHH 0x109b0610 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAE_NXZ
template bool TScriptState_nightmare_death<char_script_Lurker>::ScoreControl();
// FUNCTION: SHH 0x109b0690 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Lurker>::ExecuteNavigation(float);
// FUNCTION: SHH 0x109b06b0 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Lurker>::ExecuteMoves(float);
// FUNCTION: SHH 0x109b06e0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Lurker>::DuringCommitted(float);


// FUNCTION: SHH 0x109b0810 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Lurker@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Lurker>::Construct();



SCRIPT_CHARACTER_CLASS_INFO(char_script_Lurker) // FUNCTION: SHH 0x109aa9b0 // FUNCTION: SHH 0x109aaa30
	m_classInfo->m_attackTable.Add("a_Lurker");
	m_classInfo->m_reactionTable.Add("r_Lurker");
	m_classInfo->m_bodyTable = "b_Lurker";
	m_classInfo->m_soundTable = "s_Lurker";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Lurker";
	m_classInfo->m_categories.Add("Lurker");
}



void char_script_Lurker::AddStates() // STUB: SHH 0x109aaae0
{


	// statement
	// statement
	// statement

}
void char_script_Lurker::InitCollision() // STUB: SHH 0x109aacb0
{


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
void char_script_Lurker::PreCache() // STUB: SHH 0x109aae10
{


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
void char_script_Lurker::InitScript() // STUB: SHH 0x109ab4f0
{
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
void char_script_Lurker::InitInLevel() // FUNCTION: SHH 0x109aba10
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); }

void char_script_Lurker::StartFX() // FUNCTION: SHH 0x109aba30
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); }

void char_script_Lurker::StopFX() // FUNCTION: SHH 0x109aba50
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); }

void char_script_Lurker::TickScript(float elapsed) // FUNCTION: SHH 0x109aba70
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); }


bool char_script_Lurker::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109abaa0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_Lurker::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x109abaf0
{

	// statement

	// statement

	// statement
	// statement
	// statement
	// statement
	// statement


}
bool char_script_Lurker::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x109abbe0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}

void char_script_Lurker::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x109abc10
{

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

void char_script_Lurker::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109ad1e0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }





void char_script_Lurker::TickStateManager(float elapsed) // FUNCTION: SHH 0x109ad230
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);

}




void char_script_Lurker::UpdateVariables(float elapsed) // STUB: SHH 0x109ad2b0
{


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




void char_script_Lurker::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x109ad5a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);


	parent::ExecuteFirstScriptTick(elapsed);
	c.vLastKnownPosition = c.GetCharacterPosition(-1);
}




void char_script_Lurker::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x109ad5f0
{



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
void char_script_Lurker::UpdateLurkerFacing(float fDegsToFacing) // STUB: SHH 0x109ae110
{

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

short char_script_Lurker::SelectLurkerAmbientSequence() // FUNCTION: SHH 0x109ae320
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	short sAmbientSequence;
	int iRand = giRandom(0, 1);
	switch (iRand)
	{
	case 0:
		sAmbientSequence = sq_idx_Lurker_Roar;
		break;
	case 1:
		sAmbientSequence = sq_idx_Lurker_Roar;
		break;
	default:
		sAmbientSequence = sq_idx_Lurker_Roar;
		break;
	}



	return sAmbientSequence;
}


short char_script_Lurker::RandomLurkerCrawlSequence() // FUNCTION: SHH 0x109ae380
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	short sCrawlSequence;
	int iRandom = giRandom(0, 1);
	switch (iRandom)
	{
	case 0:
		sCrawlSequence = c.sCrawl;
		break;
	case 1:
		sCrawlSequence = c.sCrawl_V2;
		break;
	default:
		sCrawlSequence = c.sCrawl;
		break;
	}



	return sCrawlSequence;
}

bool char_script_Lurker::LurkerSplashEffect(TString, TString, bool) // STUB: SHH 0x109ae3f0
{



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
	return false; // STUB placeholder: the body is not reconstructed yet
}

void char_script_Lurker::LurkerPlayNavSound() // STUB: SHH 0x109ae5c0
{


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

bool char_script_Lurker::LurkerFakeDeath() // FUNCTION: SHH 0x109ae670
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	int iRandom = c.giRandom(1, 4);
	if (c.bCanFakeDeath && !c.bLurkerHeadless && iRandom == 1)
	{
		c.bCanFakeDeath = false;
		c.bDeathFaked = true;
		c.Blend(c.sFakeDeath, 0, 10, false);
		return true;
	}
	else

		return false;
}

void char_script_Lurker::LurkerTauntAttempt() // FUNCTION: SHH 0x109ae6f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	short sTauntSequence = sq_idx_Lurker_Roar;
	if (!c.Health_Critical() && !c.bLurkerHeadless)
		c.Blend(sTauntSequence, 0, 10, false);
	else



		c.BlendFromCommittedState(-1, -1);
}


// FUNCTION: SHH 0x109afb20 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Lurker@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Lurker>::GetTypeInfo() const;
// FUNCTION: SHH 0x109afb50 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Lurker@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Lurker>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x109afbd0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Lurker@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Lurker>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x109afc00 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Lurker@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Lurker>::GetTypeName();

// Compiler-generated in this object:
// FUNCTION: SHH 0x109af6c0 ?Init@?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_lurker_idle<char_script_Lurker>::Init();
// FUNCTION: SHH 0x109af6e0 ?Enter@?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_lurker_idle<char_script_Lurker>::Enter();
// FUNCTION: SHH 0x109af720 ?Exit@?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_lurker_idle<char_script_Lurker>::Exit();
// STUB: SHH 0x109af750 ?SetAnim@?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEXXZ // retail reserves 0xc per declined IsCurSequence, ours 8
template void TScriptState_lurker_idle<char_script_Lurker>::SetAnim();
// FUNCTION: SHH 0x109af810 ?ScoreControl@?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAE_NXZ
template bool TScriptState_lurker_idle<char_script_Lurker>::ScoreControl();
// FUNCTION: SHH 0x109afae0 ?ExecuteMoves@?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEXM@Z
template void TScriptState_lurker_idle<char_script_Lurker>::ExecuteMoves(float);
// FUNCTION: SHH 0x109afb00 ?DuringCommitted@?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEXM@Z
template void TScriptState_lurker_idle<char_script_Lurker>::DuringCommitted(float);
// FUNCTION: SHH 0x109b0710 ??_G?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEPAXI@Z
template TScriptState_lurker_idle<char_script_Lurker>::TScriptState_lurker_idle(char_script_Lurker*);
// FUNCTION: SHH 0x109afc20 ?Init@?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_lurker_navigation<char_script_Lurker>::Init();
// FUNCTION: SHH 0x109afc40 ?Enter@?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_lurker_navigation<char_script_Lurker>::Enter();
// FUNCTION: SHH 0x109afc70 ?Exit@?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_lurker_navigation<char_script_Lurker>::Exit();
// FUNCTION: SHH 0x109afcb0 ?SetAnim@?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAEXXZ
template void TScriptState_lurker_navigation<char_script_Lurker>::SetAnim();
// FUNCTION: SHH 0x109b0520 ?ExecuteMoves@?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAEXM@Z
template void TScriptState_lurker_navigation<char_script_Lurker>::ExecuteMoves(float);
// FUNCTION: SHH 0x109b0540 ?DuringCommitted@?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAEXM@Z
template void TScriptState_lurker_navigation<char_script_Lurker>::DuringCommitted(float);
// FUNCTION: SHH 0x109b0750 ??_G?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAEPAXI@Z
template TScriptState_lurker_navigation<char_script_Lurker>::TScriptState_lurker_navigation(char_script_Lurker*);
// FUNCTION: SHH 0x109b0790 ??_E?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109b07d0 ??_E?$TScriptStateImpl@Uchar_script_Lurker@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Lurker>::TScriptStateImpl(char_script_Lurker*, const char*, unsigned int, int);
void char_script_Lurker::InitLocals() // FUNCTION: SHH 0x109b0b40
{
	parent::InitLocals();
	sfxWaterSplash = 0;
	sfxLurkerVocal02 = 0;
	sfxLurkerVocal04 = 0;
	sfxLurkerVocal07 = 0;
	sfxLurkerAttack3 = 0;
	fxDrool = 0; // The generated script clears fxDrool where fxWaterSplash is expected.
	fxDecapFount = 0;
	fxDustCloud = 0;
	fxDrool = 0;
	tAttackTimer = 0;
	tLeapTimer = 0x7fffffff;
	tHeadlessTimer = 0;
	tBoundIncreaseTimer = 0;
	sDeath = sq_idx_Lurker_Death_Raised;
	sFakeDeath = sq_idx_Lurker_FakeDeath_Raised;
	sCrawl = sq_idx_Lurker_Crawl;
	sCrawl_V2 = sq_idx_Lurker_Crawl_V2;
	sScurry = sq_idx_Lurker_Scurry;
	sSlither = sq_idx_Lurker_Slither;
	sIdle = sq_idx_Lurker_Idle_Raised;
	sIdleDown = sq_idx_Lurker_Idle_Down;
	sTurnL = sq_idx_Lurker_Turn_L90_Raised;
	sTurnR = sq_idx_Lurker_Turn_R90_Raised;
	sTurnLDown = sq_idx_Lurker_Turn_L90_Down;
	sTurnRDown = sq_idx_Lurker_Turn_R90_Down;
	sTurnL180 = sq_idx_Lurker_Turn_L180_Raised;
	sTurnR180 = sq_idx_Lurker_Turn_R180_Raised;
	sTurnL180Down = sq_idx_Lurker_Turn_L180_Down;
	sTurnR180Down = sq_idx_Lurker_Turn_R180_Down;
	rBrainDistToEnemy = 0.0f;
	bEnemyReached = false;
	bLurkerTurning = false;
	bLurkerAmbient = false;
	bLurkerMidCrawlCycle = false;
	bLurkerStealthing = true;
	bLurkerHeadless = false;
	bNeedToBeRunning = false;
	bShouldTaunt = false;
	bCanFakeDeath = false;
	bDeathFaked = false;
	iTicksSinceLastEmerge = 0;
	iTicksSpentTargetMoving = 0;
	iTicksSpentTargetStopped = 0;
	iTicksDead = 0;
	iLongestHealthRun = -2147483646;
	iPrevHealthLevel = -2147483646;
	iTicksSinceLastHealthDrop = -1;
}
// FUNCTION: SHH 0x109b0eb0 ??_Echar_script_Lurker@@UAEPAXI@Z
template TScriptState_nightmare_death<char_script_Lurker>::TScriptState_nightmare_death(char_script_Lurker*);
