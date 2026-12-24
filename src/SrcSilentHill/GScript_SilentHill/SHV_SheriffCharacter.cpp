// flags: /DGCORE_IMPORT
#include "SHV_SheriffCharacter.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/GObjects/GO.h"

static scripting::TScriptCharacterDefImpl<char_script_Sheriff> tmp_cs_Sheriff_("Sheriff");
bool char_script_Sheriff::m_unDeadStripped;
#include "SHV_HumanState_Wade.h"
#include "SHV_HumanState_Precision.h"
// Names the sheriff's attack, reaction, dodge and sound tables, his bone groups and his face meshes.
SCRIPT_CHARACTER_CLASS_INFO(char_script_Sheriff) // FUNCTION: SHH 0x109144a0 // FUNCTION: SHH 0x10914520

	m_classInfo->m_attackTable.Add("a_Human");
	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_dodgeTable.Add("d_Human");
	m_classInfo->m_bodyTable = "b_Human";
	m_classInfo->m_soundTable = "s_Human";

	m_classInfo->m_charType2 = "Sheriff";

	m_classInfo->m_categories.Add("HumanMale");






	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(14, "face_head");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(7, "fullBody");




	RegisterBoneGroup(10, "face_eyeballs");
	RegisterBoneGroup(11, "face_brows");
	RegisterBoneGroup(12, "face_eyelids");
	RegisterBoneGroup(13, "face_mouth");

	FacialAnimation_Setup("wheeler_MeshAnim_EyeBalls", "wheeler_MeshAnim_EyeBrows", "wheeler_MeshAnim_Eyes", "wheeler_MeshAnim_Mouth", "wheeler_MeshAnim_Head");
	FacialAnimation_SetupHeadTracking("bind_spine3", "bind_head", "", "");

}
// Adds the sheriff's own states, wading and aiming, to those that every human character has.
void char_script_Sheriff::AddStates() // FUNCTION: SHH 0x109146e0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff); parent::AddStates();

	TScriptState_wade_nav<char_script_Sheriff>* new_state_wade_nav = new TScriptState_wade_nav<char_script_Sheriff>(this); AddState(new_state_wade_nav);
	TScriptState_precision<char_script_Sheriff>* new_state_precision = new TScriptState_precision<char_script_Sheriff>(this); AddState(new_state_precision);

}
// Preloads nothing beyond what the Human class needs.
void char_script_Sheriff::PreCache() // FUNCTION: SHH 0x10914830
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff); }
void char_script_Sheriff::InitScript() // FUNCTION: SHH 0x10914850
{



	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	c.Health_InitialSetup(150.0f, 150.0f);








	c.Health_SetCritical(10.0f);







	c.iCurrentWatch = 5;
}
// Does nothing beyond the Human setup when the level starts.
void char_script_Sheriff::InitInLevel() // FUNCTION: SHH 0x109148b0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff); }
void char_script_Sheriff::StartFX() // FUNCTION: SHH 0x109148d0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff); }
void char_script_Sheriff::StopFX() // FUNCTION: SHH 0x109148f0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff); }

// Does nothing beyond the parent's tick.
void char_script_Sheriff::TickScript(float elapsed) // FUNCTION: SHH 0x10914910
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff); }
bool char_script_Sheriff::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10914940
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	return pass;
}
void char_script_Sheriff::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10914990
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	parent::ExecuteCommonMoves(elapsed);

}


// Adds no conditions of its own; the Human class decides about every action.
bool char_script_Sheriff::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109149c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	switch (action)
	{
	default:
		return parent::CheckActionPreconditions(action, Brain);
	}



}
// Turns to his partner when idle. In the last 120 units, a move order speeds him up; following may slow him.
void char_script_Sheriff::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x109149f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event) { default: break; }
		break;
	case ACTIONTYPE_Idle:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionTick:
		{
			int iTarget = Brain.Get_PrimaryPartner();
			if (iTarget == 0 && c.m_bFacePlayerWithoutTarget)
				iTarget = TGO::GetPlayer()->GetID();
			if (iTarget != 0)
			{
				TVector vFacing;
				c.AI_GetFacingToObjectByID(iTarget, vFacing);
				float fAngle = c.AI_GetAngleToFacing(vFacing);
				if (MAbs(fAngle) > 15.0f)
				{
					if (fAngle > 0.0f)
						c.AI_PressMovementLocal(TVector(1.0f, 0.0f, 0.0f), 0.25f, false);
					else
						c.AI_PressMovementLocal(TVector(-1.0f, 0.0f, 0.0f), 0.25f, false);
				}
			}
			break;
		}
		}
		break;
	case ACTIONTYPE_ObeyMoveOrder:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionTick:
			if (Brain.Get_DistanceToDest() < 120.0f)
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 1.0f, false);
			else
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 0.6f, false);
			break;
		}
		break;
	case ACTIONTYPE_Follow:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionStart:
			c.m_bFacePlayerWithoutTarget = true;
			break;
		case SE_ActionTick:
		{
			float fSpeed = Brain.Get_MoveUrgency();
			if (Brain.Get_DistanceToDest() < 120.0f)
			{
				fSpeed = fSpeed - 0.05f;
				if (fSpeed < 0.7f)
					fSpeed = 0.7f;
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), fSpeed, false);
			}
			else
				c.AI_PressMovementWorld(Brain.Get_MovementDir(), 1.0f, false);
			break;
		}
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
// Adds no scripts of its own; every name goes to the Human class.
bool char_script_Sheriff::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10914db0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
void char_script_Sheriff::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10914de0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
void char_script_Sheriff::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10914e30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}






// Updates the variables, ticks the states and runs the conditional scripts. On the first tick it also runs the
// one-time script that arms the sheriff.
void char_script_Sheriff::TickStateManager(float elapsed) // FUNCTION: SHH 0x10914e80
{

	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);

}



// Updates the Human variables and adds none of its own.
void char_script_Sheriff::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10914f00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	parent::UpdateVariables(elapsed);
}




// Arms the sheriff on the first tick: the "PistolWheeler" variation draws the pistol, "ShotgunWheeler" the
// shotgun. Any other variation draws nothing and only has weapon ID 2 noted as its ranged weapon. The ammo
// never runs out.
void char_script_Sheriff::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10914f30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);
	int iMeleeWeaponID = -1;
	int iRangedWeaponID = 2;
	int iStartingSlot = 1;
	TIDString sVariantName = c.GetCharacterVariationName(-1);
	if (sVariantName == TIDStringLiteral("PistolWheeler"))
	{
		iRangedWeaponID = c.IV.Pistol_ID;
		c.Inventory_EquipID(c.IV.Pistol_ID, true, 0, false);
	}
	else if (sVariantName == TIDStringLiteral("ShotgunWheeler"))
	{
		iRangedWeaponID = c.IV.Shotgun_ID;
		c.Inventory_EquipID(c.IV.Shotgun_ID, true, 0, false);
	}
	c.IV.SetLoadout(iMeleeWeaponID, iRangedWeaponID, -1, iStartingSlot, true);
	c.SetUnlimitedAmmo(true);
	parent::ExecuteFirstScriptTick(elapsed);











}



// Runs the parent's per-tick script and adds nothing.
void char_script_Sheriff::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10915150
{


	SCRIPT_CHARACTER_CONTEXT(char_script_Sheriff);





	parent::ExecuteConditionalScripts(elapsed);

	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }




















}


// Compiler-generated in this object:



// FUNCTION: SHH 0x10916640 ??_Echar_script_Sheriff@@UAEPAXI@Z
// FUNCTION: SHH 0x109163b0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Sheriff@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// Returns the type of the object itself, for type checks at run time.
inline TTypeInfoPrim char_script_Sheriff::GetTypeInfo() const // FUNCTION: SHH 0x10916470
{
	return GetRTTI();
}
// Returns true if the given type is the sheriff's class or one of its parent classes.
inline bool char_script_Sheriff::IsTypeOf(TTypeInfoPrim aTypeInfo) const // FUNCTION: SHH 0x109164a0
{
	return GetRTTI() == aTypeInfo || Parent::IsTypeOf(aTypeInfo);
}
// Returns the type of the Human class.
inline TTypeInfoPrim char_script_Sheriff::GetParentTypeInfo() const // FUNCTION: SHH 0x10916520
{
	return Parent::GetRTTI();
}
// Returns the class name as text.
inline const char* char_script_Sheriff::GetRTTIName()
{
	return "char_script_Sheriff";
}
// Returns the class name as text, for any object of this class.
inline const char* char_script_Sheriff::GetTypeName() // FUNCTION: SHH 0x10916550
{
	return GetRTTIName();
}


// Returns "Sheriff", the name of the script that drives this character.
inline const char* char_script_Sheriff::GetScriptName() const // FUNCTION: SHH 0x10916570
{
	return "Sheriff";
}
// Appends the names of the scripts the sheriff inherits from to the list, starting with his own.
inline void char_script_Sheriff::GetHierarchyNames(TArray<const char*>& names) // FUNCTION: SHH 0x10916590
{
	names.Add("Sheriff");
	names.Add("Human");
	names.Add("BaseCharacter");
	names.Add("base");
}
// Starts with him not turning to the player when idle without a partner; following someone changes that.
inline void char_script_Sheriff::InitLocals() // FUNCTION: SHH 0x10916610
{
	parent::InitLocals();
	m_bFacePlayerWithoutTarget = false;
}

// FUNCTION: SHH 0x109154c0 ?Init@?$TScriptState_wade_nav@Uchar_script_Sheriff@@@@UAEXXZ

// FUNCTION: SHH 0x109154e0 ?Enter@?$TScriptState_wade_nav@Uchar_script_Sheriff@@@@UAEXXZ

// FUNCTION: SHH 0x10915530 ?Exit@?$TScriptState_wade_nav@Uchar_script_Sheriff@@@@UAEXXZ

// FUNCTION: SHH 0x10915560 ?SetAnim@?$TScriptState_wade_nav@Uchar_script_Sheriff@@@@UAEXXZ

// FUNCTION: SHH 0x109155a0 ?ScoreControl@?$TScriptState_wade_nav@Uchar_script_Sheriff@@@@UAE_NXZ

// FUNCTION: SHH 0x109155e0 ?ExecuteNavigation@?$TScriptState_wade_nav@Uchar_script_Sheriff@@@@UAEXM@Z // retail keeps c at [ebp-4] and the short at [ebp-8]

// FUNCTION: SHH 0x10915660 ?ExecuteMoves@?$TScriptState_wade_nav@Uchar_script_Sheriff@@@@UAEXM@Z

// FUNCTION: SHH 0x10915680 ?DuringCommitted@?$TScriptState_wade_nav@Uchar_script_Sheriff@@@@UAEXM@Z

// FUNCTION: SHH 0x109162f0 ??_G?$TScriptState_wade_nav@Uchar_script_Sheriff@@@@UAEPAXI@Z

// FUNCTION: SHH 0x109156a0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Sheriff@@@scripting@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x109156d0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Sheriff@@@scripting@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x10915750 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Sheriff@@@scripting@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10915780 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Sheriff@@@scripting@@UAEPBDXZ

// FUNCTION: SHH 0x10916370 ??_G?$TScriptStateImpl@Uchar_script_Sheriff@@@scripting@@UAEPAXI@Z

// FUNCTION: SHH 0x109157a0 ?Init@?$TScriptState_precision@Uchar_script_Sheriff@@@@UAEXXZ

// FUNCTION: SHH 0x109157c0 ?Enter@?$TScriptState_precision@Uchar_script_Sheriff@@@@UAEXXZ

// FUNCTION: SHH 0x10915930 ?Exit@?$TScriptState_precision@Uchar_script_Sheriff@@@@UAEXXZ

// FUNCTION: SHH 0x10915a80 ?SetAnim@?$TScriptState_precision@Uchar_script_Sheriff@@@@UAEXXZ

// FUNCTION: SHH 0x10915ac0 ?ScoreControl@?$TScriptState_precision@Uchar_script_Sheriff@@@@UAE_NXZ

// FUNCTION: SHH 0x10915ea0 ?ExecuteNavigation@?$TScriptState_precision@Uchar_script_Sheriff@@@@UAEXM@Z

// FUNCTION: SHH 0x10916220 ?ExecuteMoves@?$TScriptState_precision@Uchar_script_Sheriff@@@@UAEXM@Z

// FUNCTION: SHH 0x10916240 ?DuringCommitted@?$TScriptState_precision@Uchar_script_Sheriff@@@@UAEXM@Z

// FUNCTION: SHH 0x10916330 ??_G?$TScriptState_precision@Uchar_script_Sheriff@@@@UAEPAXI@Z

