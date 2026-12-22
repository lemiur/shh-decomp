// flags: /D GCORE_IMPORT
#include "SHV_LurkerCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "GO.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../GGame_SilentHill/SHV_AIEnumValues.h"
#include "SHV_SequenceCategories.h"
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
#include "../../Slayer/Standard/StdDynArray.hpp"

// FUNCTION: SHH 0x109b0810 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Lurker@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Lurker>::Construct();
static scripting::TScriptCharacterDefImpl<char_script_Lurker> tmp_cs_Lurker_("Lurker");
bool char_script_Lurker::m_unDeadStripped;

SCRIPT_CHARACTER_CLASS_INFO(char_script_Lurker) // FUNCTION: SHH 0x109aa9b0 // FUNCTION: SHH 0x109aaa30
	m_classInfo->m_attackTable.Add("a_Lurker");
	m_classInfo->m_reactionTable.Add("r_Lurker");
	m_classInfo->m_bodyTable = "b_Lurker";
	m_classInfo->m_soundTable = "s_Lurker";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Lurker";
	m_classInfo->m_categories.Add("Lurker");
}



void char_script_Lurker::AddStates() // FUNCTION: SHH 0x109aaae0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	TScriptState_lurker_idle<char_script_Lurker>* new_state_lurker_idle = new TScriptState_lurker_idle<char_script_Lurker>(this); AddState(new_state_lurker_idle);
	TScriptState_lurker_navigation<char_script_Lurker>* new_state_lurker_navigation = new TScriptState_lurker_navigation<char_script_Lurker>(this); AddState(new_state_lurker_navigation);
	TScriptState_nightmare_death<char_script_Lurker>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Lurker>(this); AddState(new_state_nightmare_death);
}
void char_script_Lurker::InitCollision() // FUNCTION: SHH 0x109aacb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	m_capsule_Dbind_head = DefineCollisionCapsule("Dbind_head", 0x80);
	m_capsule_Dbind_spine3 = DefineCollisionCapsule("Dbind_spine3", 0x1000);
	m_capsule_Dbind_hips = DefineCollisionCapsule("Dbind_hips", 0x8000);
	m_capsule_DcenterUpLeg = DefineCollisionCapsule("DcenterUpLeg", 0x110000);
	m_capsule_DcenterLeg = DefineCollisionCapsule("DcenterLeg", 0x220000);
	m_capsule_DcenterFoot = DefineCollisionCapsule("DcenterFoot", 0x440000);
	m_capsule_Dbind_leftArm = DefineCollisionCapsule("Dbind_leftArm", 0x20000000);
	m_capsule_Dbind_leftForearm = DefineCollisionCapsule("Dbind_leftForearm", 0x10000000);
	m_capsule_Dbind_leftHand = DefineCollisionCapsule("Dbind_leftHand", 0x40000000);
	m_capsule_Dbind_rightArm = DefineCollisionCapsule("Dbind_rightArm", 0x2000000);
	m_capsule_Dbind_rightForearm = DefineCollisionCapsule("Dbind_rightForearm", 0x1000000);
	m_capsule_Dbind_rightHand = DefineCollisionCapsule("Dbind_rightHand", 0x4000000);
}
void char_script_Lurker::PreCache() // FUNCTION: SHH 0x109aae10
{
	parent::PreCache();
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	c.SoundPreCache("BLT_hit_water");
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERBUBBLES"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERRISE"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERSCRATCHLEFT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERSWIPELEFT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERSWIPERIGHT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERLEAP"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERLAND"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERBUBBLES_BLOOD"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERRISE_BLOOD"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERSCRATCHLEFT_BLOOD"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERSWIPELEFT_BLOOD"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERSWIPERIGHT_BLOOD"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERLEAP_BLOOD"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERLAND_BLOOD"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERGROUNDIMPACT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERSPARKS"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERMOUTHDROOL"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_LURKERSWIPELEFT"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_WATER_BUBBLES01"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_WATER_BUBBLES02"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_SPRAY03"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_BLOOD_DECAP02"));
	c.SoundPreCache("lurker");
}
void char_script_Lurker::InitScript() // FUNCTION: SHH 0x109ab4f0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	c.SoundCache("lurker", -1);
	c.sfxWaterSplash = c.SoundCache("BLT_hit_water", -1);
	c.sfxLurkerVocal02 = c.SoundCache("Lurker_Vocal02", -1);
	c.sfxLurkerVocal04 = c.SoundCache("Lurker_Vocal04", -1);
	c.sfxLurkerVocal07 = c.SoundCache("Lurker_Vocal07", -1);
	c.sfxLurkerAttack3 = c.SoundCache("Lurker_Attack3", -1);
	if (c.GetCurrentDifficulty() == 1)
	{
		c.Health_InitialSetup(60.0f, 60.0f);
		c.Health_SetCritical(15.0f);
	}
	else
	{
		c.Health_InitialSetup(40.0f, 40.0f);
		c.Health_SetCritical(15.0f);
	}
	c.RemoveCharacterBoundFromWorld();
	m_onGroundLurkerWorld = c.CreateBoundToOffsetCharacterProxyBoundCapsule(true, 12.0f, TVector(0.0f, 12.0f, -10.0f), TVector(0.0f, 12.0f, 42.0f), TVector::ZERO);
	m_onGroundLurker = c.CreateBoundToOffsetCharacterProxyBoundCapsule(false, 12.0f, TVector(0.0f, 12.0f, -10.0f), TVector(0.0f, 12.0f, 42.0f), TVector::ZERO);
	c.AddBoundToWorld(m_onGroundLurkerWorld);
	c.AddBoundToWorld(m_onGroundLurker);
	c.OverrideCharacterBoundRadius(10.0f);
	m_lurkerLeapBoundSmall = c.CreateBoundToOffsetCharacterProxyBoundCapsule(false, 14.0f, TVector(0.0f, 14.0f, -12.0f), TVector(0.0f, 14.0f, 48.0f), TVector::ZERO);
	m_lurkerLeapBoundMedium = c.CreateBoundToOffsetCharacterProxyBoundCapsule(false, 20.0f, TVector(0.0f, 20.0f, -16.0f), TVector(0.0f, 20.0f, 52.0f), TVector::ZERO);
	m_lurkerLeapBoundLarge = c.CreateBoundToOffsetCharacterProxyBoundCapsule(false, 32.0f, TVector(0.0f, 32.0f, -20.0f), TVector(0.0f, 32.0f, 60.0f), TVector::ZERO);
	c.iCurrentWatch = 5;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, iTicksSinceLastHealthDrop, "iTicksSinceLastHealthDrop", m_watchList);
	c.iWatchSeparator = c.iCurrentWatch;
	c.bLastWatchWasSeparator = false;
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
void char_script_Lurker::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x109abaf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	parent::ExecuteCommonMoves(elapsed);
	if (c.tAttackTimer.time >= 0.85 || (c.bLurkerHeadless && c.tAttackTimer.time > 0.05))
	{
		c.AI_Blend(true, sq_idx_Lurker_Scratch_Left, 0, 10, false, 24);
		c.AI_Blend(true, sq_idx_Lurker_Scratch_Right, 0, 10, false, 24);
		c.AI_Blend(true, sq_idx_Lurker_Swipe_Left, 0, 10, false, 24);
		if (c.tLeapTimer.time >= 15.0 && !c.bLurkerHeadless)
			c.AI_Blend(true, sq_idx_Lurker_Leap, 0, 10, false, 24);
	}
}
bool char_script_Lurker::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x109abbe0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}

void char_script_Lurker::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109abc10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	if (damageType == TIDStringLiteral("Undetermined"))
	{
		if (!bHandled && attackerCharacterClass == CHARCLASS_INVALID)
		{
			bool bAttackerIsPlayerAndClose = (c.AI_GetTargetCharClass() == CHARCLASS_Alex && c.AI_GetBrain().Get_DistanceToEnemy() <= 170.0f);
			if (!bHandled && (hitLocation & 0x80))
			{
				if (!bHandled && weaponName == TIDStringLiteral("Shotgun_Shell"))
				{
					if (bAttackerIsPlayerAndClose)
						damageType = TIDStringLiteral("LRK_ProjectileDecapPlayer");
					else
						damageType = TIDStringLiteral("LRK_ProjectileDecap");
					c.bLurkerHeadless = true;
				}
				if (!bHandled && weaponName == TIDStringLiteral("Rifle_Bullet"))
				{
					if (bAttackerIsPlayerAndClose)
						damageType = TIDStringLiteral("LRK_ProjectileDecapPlayer");
					else
						damageType = TIDStringLiteral("LRK_ProjectileDecap");
					c.bLurkerHeadless = true;
				}
				if (!bHandled && weaponName == TIDStringLiteral("Laser_Blast"))
				{
					if (bAttackerIsPlayerAndClose)
						damageType = TIDStringLiteral("LRK_ProjectileDecapPlayer");
					else
						damageType = TIDStringLiteral("LRK_ProjectileDecap");
					c.bLurkerHeadless = true;
				}
				if (!bHandled && weaponName == TIDStringLiteral("Pistol_Bullet"))
				{
					bool bChanceDecap = (c.giRandom(1, 6) == 1);
					if (bChanceDecap)
					{
						if (bAttackerIsPlayerAndClose)
							damageType = TIDStringLiteral("LRK_ProjectileDecapPlayer");
						else
							damageType = TIDStringLiteral("LRK_ProjectileDecap");
						c.bLurkerHeadless = true;
					}
					c.Health_SetAmount(-1.0f);
				}
			}
		}

		if (damageType == TIDStringLiteral("Undetermined"))
		{
			if (!weaponName.IsEmpty())
			{
				if (!bHandled && weaponName == TIDStringLiteral("largeknife"))
				{
					if (!bHandled && (hitLocation & 0x80))
					{
						if (!bHandled && powerLevel == 2)
						{
							bool bCritHealth = c.Health_Critical();
							bool bStanding = (!c.IsSqCat(_sqcat_low, -1) && !c.IsSqCat(_sqcat_knockedfacedown, -1));
							bool bChanceSlice = (c.giRandom(bHit_1, 6) == 1);
							if (bStanding && (bCritHealth || bChanceSlice))
							{
								damageType = TIDStringLiteral("LRK_ThroatSlice");
								c.Blend(sq_idx_Lurker_Throat_Slice, 0, 10, false);
								c.bLurkerHeadless = true;
							}
						}
					}
				}
				if (damageType == TIDStringLiteral("Undetermined"))
				{
					if (!bHandled && weaponName == TIDStringLiteral("Pipe"))
					{
						if (!bHandled && powerLevel == 4)
						{
							if (c.Target_IsSqCat(_sqcat_groundAttack, -1))
							{
								if (c.Health_Critical())
								{
									if (!bHandled && (hitLocation & 0x80))
									{
										if (c.AI_GetTargetCharClass() == CHARCLASS_Alex)
											damageType = TIDStringLiteral("LRK_SmashDecapPlayer");
										else
											damageType = TIDStringLiteral("LRK_SmashDecap");
										c.bLurkerHeadless = true;
									}
								}
							}
						}
					}
				}
				if (damageType == TIDStringLiteral("Undetermined"))
				{
					if (!bHandled && weaponName == TIDStringLiteral("Axe"))
					{
						if (!bHandled && (hitLocation & 0x80))
						{
							if (c.AI_GetTargetCharClass() == CHARCLASS_Alex)
								damageType = TIDStringLiteral("LRK_DecapPlayer");
							else
								damageType = TIDStringLiteral("LRK_Decap");
							c.bLurkerHeadless = true;
							bool bChanceLive = (c.giRandom(1, 3) == 1);
							if (bChanceLive)
								c.tHeadlessTimer.time = 5.0f;
						}
					}
				}
				if (damageType == TIDStringLiteral("Undetermined"))
				{
					if (!bHandled && weaponName == TIDStringLiteral("Saw"))
					{
						if (!c.Target_IsSqCat(_sqcat_grab, -1))
						{
							if (!bHandled && (hitLocation & 0x80))
							{
								if (c.AI_GetTargetCharClass() == CHARCLASS_Alex)
									damageType = TIDStringLiteral("LRK_DecapPlayer");
								else
									damageType = TIDStringLiteral("LRK_Decap");
								c.bLurkerHeadless = true;
								bool bChanceLive = (c.giRandom(1, 3) == 1);
								if (bChanceLive)
									c.tHeadlessTimer.time = 5.0f;
							}
						}
					}
				}
			}
		}
	}

	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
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




void char_script_Lurker::UpdateVariables(float elapsed) // FUNCTION: SHH 0x109ad2b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	parent::UpdateVariables(elapsed);
	c.tAttackTimer++;
	c.tLeapTimer++;
	if (c.tBoundIncreaseTimer > 0)
	{
		c.tBoundIncreaseTimer--;
		if (c.tBoundIncreaseTimer < 15)
		{
			c.RemoveBoundFromWorld(c.m_lurkerLeapBoundLarge);
			c.RemoveBoundFromWorld(c.m_lurkerLeapBoundMedium);
			c.RemoveBoundFromWorld(c.m_lurkerLeapBoundSmall);
		}
		else if (c.tBoundDelayTimer < 50)
		{
			c.AddBoundToWorld(c.m_lurkerLeapBoundLarge);
			c.RemoveBoundFromWorld(c.m_lurkerLeapBoundMedium);
		}
		else if (c.tBoundIncreaseTimer < 100)
		{
			c.AddBoundToWorld(c.m_lurkerLeapBoundMedium);
			c.RemoveBoundFromWorld(c.m_lurkerLeapBoundSmall);
		}
		else if (c.tBoundIncreaseTimer < 150)
		{
			c.AddBoundToWorld(c.m_lurkerLeapBoundSmall);
		}
	}
	if (c.IsSqCat(_sqcat_knockedfacedown, -1) || c.IsSqCat(_sqcat_low, -1))
	{
		c.sDeath = sq_idx_Lurker_Death_Low;
		c.sFakeDeath = sq_idx_Lurker_FakeDeath_Low;
		c.SetTargetingBone("bind_head", -1);
	}
	else
	{
		c.sDeath = sq_idx_Lurker_Death_Raised;
		c.sFakeDeath = sq_idx_Lurker_FakeDeath_Raised;
		c.SetTargetingBone("bind_spine1", -1);
	}
	int iCurrHealth = (int)c.Health_GetPoints();
	if (c.iPrevHealthLevel < 0)
		c.iPrevHealthLevel = iCurrHealth;
	if (c.iPrevHealthLevel > iCurrHealth)
	{
		if (c.iTicksSinceLastHealthDrop < 0)
			c.iTicksSinceLastHealthDrop = 0;
		if (c.iLongestHealthRun < c.iTicksSinceLastHealthDrop)
			c.iLongestHealthRun = c.iTicksSinceLastHealthDrop;
		c.iTicksSinceLastHealthDrop = 0;
		c.iPrevHealthLevel = iCurrHealth;
	}
	else
	{
		if (c.iTicksSinceLastHealthDrop >= 0)
			c.iTicksSinceLastHealthDrop++;
	}
	if (!c.bDeathFaked && c.iLongestHealthRun <= 240 && c.Health_Critical())
		c.bCanFakeDeath = true;
}




void char_script_Lurker::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x109ad5a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);


	parent::ExecuteFirstScriptTick(elapsed);
	c.vLastKnownPosition = c.GetCharacterPosition(-1);
}




void char_script_Lurker::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x109ad5f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	parent::ExecuteConditionalScripts(elapsed);
	float timeElapsed = TGO::GetTotalElapsedGameTime();
	int iTicksElapsed = TTickTime::TimeToTicks(timeElapsed);
	if (c.Health_GetPoints() > 0.0f)
	{
		if (c.bLurkerHeadless)
		{
			if (c.tHeadlessTimer.ticks % 120 == 0)
			{
				c.FX_SpawnTransient(c.fxDecapFount, TIDStringLiteral("IDS_FX_BLOOD_DECAP02"));
				c.FX_AttachBone(c.fxDecapFount, TIDStringLiteral("bind_neck2"), false, 0);
				c.FX_SendEvent(c.fxDecapFount, PEM_TRIGGER);
			}
			if (c.tHeadlessTimer.time <= 0.0)
			{
				c.Health_SetAmount(-1.0f);
				c.FX_SpawnTransient(c.fxDecapFount, TIDStringLiteral("IDS_FX_BLOOD_DECAP02"));
				c.FX_AttachBone(c.fxDecapFount, TIDStringLiteral("bind_neck2"), false, 0);
				c.FX_SendEvent(c.fxDecapFount, PEM_TRIGGER);
			}
			c.tHeadlessTimer--;
		}
		TVector vCurrPos = c.GetCharacterPosition(-1);
		float fDistTraveled = (vCurrPos - c.vLastKnownPosition).LengthHoriz();
		if (fDistTraveled >= 12.0)
		{
			c.FX_CreateDecal("SlimeDecal01", TAttachmentInfo(c.GetMyID(), TIDString("centerLeg"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);
			c.vLastKnownPosition = vCurrPos;
		}
		if (iTicksElapsed % 47 == 0 && !c.bLurkerHeadless)
		{
			c.FX_SpawnTransient(c.fxDrool, TIDStringLiteral("IDS_FX_LURKERMOUTHDROOL"));
			c.FX_SetOffset(c.fxDrool, 0.0f, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f, 1);
			c.FX_AttachBone(c.fxDrool, TIDStringLiteral("leftJaw"), false, 0);
			c.FX_SendEvent(c.fxDrool, PEM_TRIGGER);
		}
	}
	else
	{
		c.iTicksDead++;
		c.FX_SendEvent(c.fxWaterSplash, PEM_UNTRIGGER);
	}
	if (c.bLurkerHeadless)
	{
		if (iTicksElapsed % 11 == 0 && c.iTicksDead <= 100)
		{
			c.FX_CreateDecal(c.RandomBloodDecalStringID(), TAttachmentInfo(c.GetMyID(), 0.0f, 10.0f, 60.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);
			c.FX_CreateDecal(c.RandomBloodDecalStringID(), TAttachmentInfo(c.GetMyID(), TIDString("bind_neck2"), 0.0f, 0.0f, 0.0f), TXYZ(0.0f, -1.0f, 0.0f), 300.0f);
		}
		c.Coll_EnableDefensive(c.m_capsule_Dbind_head, false);
		c.FX_SendEvent(c.fxDrool, PEM_UNTRIGGER);
	}
}
void char_script_Lurker::UpdateLurkerFacing(float fDegsToFacing) // FUNCTION: SHH 0x109ae110
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	short sTargetSequence = c.CurSequence_GetIndex();
	if (!c.bLurkerTurning)
	{
		if (MAbs(fDegsToFacing) > 135.0 && !c.IsSqCat(_sqcat_fullycommitted, -1))
		{
			if (fDegsToFacing < 0.0)
				sTargetSequence = c.InShallowLiquid() ? c.sTurnL180Down : c.sTurnL180;
			else
				sTargetSequence = c.InShallowLiquid() ? c.sTurnR180Down : c.sTurnR180;
		}
		else if (MAbs(fDegsToFacing) > 45.0 && !c.IsSqCat(_sqcat_fullycommitted, -1))
		{
			if (fDegsToFacing < 0.0)
				sTargetSequence = c.InShallowLiquid() ? c.sTurnLDown : c.sTurnL;
			else
				sTargetSequence = c.InShallowLiquid() ? c.sTurnRDown : c.sTurnR;
		}
		else
			return;
		c.Blend(sTargetSequence, 0, 15, false);
	}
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

bool char_script_Lurker::LurkerSplashEffect(TString boneName, TString FXName, bool bGroundEffect) // FUNCTION: SHH 0x109ae3f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	TIDString fxID(FXName);
	TIDString boneID(boneName);
	if (c.bInBlood_WalkBound)
		fxID = TIDString(FXName + "_BLOOD");
	else if (!c.bInWater_WalkBound && !bGroundEffect)
		return false;
	c.SoundPlay(c.sfxWaterSplash, 1.0f);
	c.FX_SpawnTransient(c.fxWaterSplash, fxID);
	c.FX_AttachBone(c.fxWaterSplash, boneID, false, 0);
	c.FX_SendEvent(c.fxWaterSplash, PEM_TRIGGER);
	return true;
}

void char_script_Lurker::LurkerPlayNavSound() // FUNCTION: SHH 0x109ae5c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Lurker);
	int iRandomSound = c.giRandom(0, 4);
	switch (iRandomSound)
	{
	case 0:
		c.SoundPlay(c.sfxLurkerVocal02, 1.0f);
		break;
	case 1:
		c.SoundPlay(c.sfxLurkerVocal04, 1.0f);
		break;
	case 2:
		c.SoundPlay(c.sfxLurkerVocal07, 1.0f);
		break;
	case 3:
		c.SoundPlay(c.sfxLurkerAttack3, 1.0f);
		break;
	}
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
// FUNCTION: SHH 0x109af750 ?SetAnim@?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEXXZ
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
inline void char_script_Lurker::InitLocals() // FUNCTION: SHH 0x109b0b40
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
// FUNCTION: SHH 0x109af830 ?ExecuteNavigation@?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEXM@Z
template void TScriptState_lurker_idle<char_script_Lurker>::ExecuteNavigation(float);
// FUNCTION: SHH 0x109afd40 ?ScoreControl@?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAE_NXZ
template bool TScriptState_lurker_navigation<char_script_Lurker>::ScoreControl();
// FUNCTION: SHH 0x109b00e0 ?ExecuteNavigation@?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAEXM@Z
template void TScriptState_lurker_navigation<char_script_Lurker>::ExecuteNavigation(float);
