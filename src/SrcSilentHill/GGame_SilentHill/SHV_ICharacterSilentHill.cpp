#include "RenderAPI.h"
#include "SHV_ICharacterSilentHill.h"
#include "SHV_TLookAtTargetTracker.h"
#include "SHV_CharacterInventorySilentHill.h"
#include "SHV_DialogueTreeSystem.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.h"
#include "SHV_ISilentHillTextMessageBound.h"
#include "IWeapon.h"
#undef GetObject
#include "SHV_Swarm.h"
#include "TInstRenderData.h"
#include "SHV_Main.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "TWeaponManager.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "ICharacterPhysics.h"
#include "ICharacterCapsules.h"
#include "../../SrcCore/GHavokPhysics/HavokCollisionSystem.h"
#include "HavokCharacterPhysics.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include <math.h>
#include "SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/GObjects/GCharGrappling.h"
#include "../../SrcCore/GCore/GObjects/CharScriptImplement.h"
#include "../../SrcCore/GCore/GObjects/GameCharState.h"

































// Starts with no arm bone names; XML_Serialize fills them in.
TCharacterBoneInfoSilentHill::TCharacterBoneInfoSilentHill() // FUNCTION: SHH 0x10cd2360
{
}
// Nothing to release beyond the members.
TCharacterBoneInfoSilentHill::~TCharacterBoneInfoSilentHill() // FUNCTION: SHH 0x10cd2430
{
}
// Reads the base bone names plus the shoulder, elbow, hand and IK target bones of both arms.
void TCharacterBoneInfoSilentHill::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10cd2500
{
	TCharacterBoneInfo::XML_Serialize(f);

	f.XML_ChildValue("LeftShoulderJoint", m_leftShoulderJoint);
	f.XML_ChildValue("LeftElbowJoint", m_leftElbowJoint);
	f.XML_ChildValue("LeftHand", m_leftHandBone);
	f.XML_ChildValue("LeftArmIK", m_leftArmIKBone);

	f.XML_ChildValue("RightShoulderJoint", m_rightShoulderJoint);
	f.XML_ChildValue("RightElbowJoint", m_rightElbowJoint);
	f.XML_ChildValue("RightHand", m_rightHandBone);
	f.XML_ChildValue("RightArmIK", m_rightArmIKBone);
}


INSTANCE_IMPLEMENT(ICharacterSilentHill, ICharacter) // FUNCTION: SHH 0x10cd25d0 // FUNCTION: SHH 0x10cd25e0 // FUNCTION: SHH 0x10cd25f0 // FUNCTION: SHH 0x10cd2600 // FUNCTION: SHH 0x10cd2610














// Attaches the character's own AI and starts with no health, full accuracy, dialogue enabled and all IK off.
// Hits count as front or back within about 45 degrees.
ICharacterSilentHill::ICharacterSilentHill() // FUNCTION: SHH 0x10cd2650
	: m_weaponTargetHeadFollow(0.0f, 0.0f, 0.0f),
	  m_weaponTargetBodyFollow(0.0f, 0.0f, 0.0f),
	  m_indirectTargetPos(0.0f, 0.0f, 0.0f),
	  m_hitAngleFront(0.707f),
	  m_hitAngleBack(0.707f),
	  m_bScriptStartWeaponArmed(false),
	  m_pHeldItemIK(0),
	  m_pFootIK(0),
	  m_pSwarmAttachmentManager(0)
{
	ai = &m_AI;
	m_AI.m_pCharacter = this;
	m_health.max = 0.0f;
	m_health.current = 0.0f;
	m_accuracy = 1.0f;
	m_rangedTranslationVec.Set(0.0f, 0.0f, 0.0f);
	m_bTwoHandWeaponIKEnabled = false;
	m_bDialogue_ConversationEnabled = true;
}



// Deletes the swarm attachment manager, if the character has one.
ICharacterSilentHill::~ICharacterSilentHill() // FUNCTION: SHH 0x10cd28a0
{
	if (m_pSwarmAttachmentManager)
	{
		delete m_pSwarmAttachmentManager;
		m_pSwarmAttachmentManager = 0;
	}
}


// Checks that the head and chest bones exist and adds the look-at tracker to the head tracking.
bool ICharacterSilentHill::Init() // FUNCTION: SHH 0x10cd29b0
{
	if (!ICharacter::Init())
		return false;

	ASSERTMSG(m_headtrackmgr.HeadBoneIndex() != -1, TString("Cannot find head bone for %s. It's not called %s", pBaseInformation->m_ScriptName, m_pBoneInfo ? m_pBoneInfo->m_headBoneName.ToCharPtr() : "(null)"));
	ASSERTMSG(m_chestBoneIndex != -1, TString("Cannot find chest bone for %s. It's not called %s", pBaseInformation->m_ScriptName, m_pBoneInfo ? m_pBoneInfo->m_chestBoneName.ToCharPtr() : "(null)"));
	m_headtrackmgr.GetTargetSelector().InsertBeforeLastCondition(&m_LookAtTracker);
	return true; }
// Switches the Havok character proxy off in the levels that count as cinematic levels.
void ICharacterSilentHill::InitInLevel() // FUNCTION: SHH 0x10cd2bf0
{
	ICharacter::InitInLevel();
	if (m_physicsRep && m_physicsRep->GetCharacterProxy() && TManager_SilentHill::IsCinematicLevel())
		m_physicsRep->GetCharacterProxy()->SetEnabled(false);
}
// Also makes Asphyxia pick a new state, unless a cinematic plays. Cinematic levels keep the Havok proxy off.
void ICharacterSilentHill::UnGhost() // FUNCTION: SHH 0x10cd2c60
{
	ICharacter::UnGhost();
	if (GetAI() && GetAI()->GetAttributes()->Get_CharClass() == static_cast<EAICharClass>(CHARCLASS_Asphyxia) && !m_pInteractiveMesh && !IStandard->base.pIF->pRes->IsGameReinitializing() && m_script && m_script->GetCurrentState() && !Cine_IsPlaying())
	{
		m_script->Script_ExecuteScript(TIDStringLiteral("CallBlendFromCommittedState"), 0);
	}
	if (m_physicsRep && m_physicsRep->GetCharacterProxy() && TManager_SilentHill::IsCinematicLevel())
		m_physicsRep->GetCharacterProxy()->SetEnabled(false);
}
// Uses the base character physics unchanged.
void ICharacterSilentHill::InitPhysics() // FUNCTION: SHH 0x10cd2e20
{
	ICharacter::InitPhysics();
}


// Returns the point that others should aim at: the indirect target position when one is set, otherwise the
// targeting bone.
TVector ICharacterSilentHill::GetAimAtPosition() // FUNCTION: SHH 0x10cd2e40
{
	if (m_indirectTargetPos.IsNonZero())
	{
		return m_indirectTargetPos;
	}

	return ICharacter::GetAimAtPosition();
}

// Sets the indirect target to the point nearest to the object on the endless line through two bones. If the
// bones are the same or one has no matrix, it clears the target and returns false.
bool ICharacterSilentHill::CalcIndirectTargetPos(IObject* relative, short bone1, short bone2) // FUNCTION: SHH 0x10cd2f00
{
	TMatrix4 m1;
	TMatrix4 m2;
	if (bone1 != bone2 && GetBoneWorldMatrixByIndex(bone1, m1) && GetBoneWorldMatrixByIndex(bone2, m2))
	{
		TVector v1 = relative->Mtx_GetPosition() - m1.rl;
		TVector v2 = (m2.rl - m1.rl).Normal();
		m_indirectTargetPos = m1.rl + v2 * (v1 ^ v2);
		return true;
	}
	else
	{
		m_indirectTargetPos = TVector::ZERO;
	}
	return false;
}





// Also remembers how many ticks the new sequence tweens and how many ticks of it are skipped.
void ICharacterSilentHill::InformEnteringSequence(const scripting::TSequence* pSequence, int tweenTicks, int skipTicks, int slot) // FUNCTION: SHH 0x10cd3060
{
	ICharacter::InformEnteringSequence(pSequence, tweenTicks, skipTicks, slot);
	m_lastTweenTicks = (short)tweenTicks;
	m_lastSkipTicks = (short)skipTicks;
}

// Draws the held weapon's axes (x red, y green, z blue) when aim debugging is on, and the physics controller
// when nav drawing is on.
void ICharacterSilentHill::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x10cd30b0
{
	ICharacter::Render_Debug(options);
	if (IStandard->base.pIF->pDynamicParams->dhAimDebug)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(Inventory()->HeldItem());
		if (pWeapon)
		{
			TMatrix4 weapon = pWeapon->Mtx_GetWorld();
			TRnd3DPrim::Line(weapon, weapon.rl, weapon.rl + weapon.rx * 10.0f, 1.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false, -1);
			TRnd3DPrim::Line(weapon, weapon.rl, weapon.rl + weapon.ry * 10.0f, 1.0f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
			TRnd3DPrim::Line(weapon, weapon.rl, weapon.rl + weapon.rz * 10.0f, 1.0f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);
		}
	}
	if (IStandard->base.pIF->pDynamicParams->drawDebug.drawNav && m_pPhysicsControl)
		m_pPhysicsControl->Render_Debug(options);
}

























































// Adds nothing to the watch text of the base character.
bool ICharacterSilentHill::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10cd3370
{
	if (!ICharacter::GetDebugWatchInfo(dList, mode, worldOrigin))
		return false;
	return true;
}



// In the ranged, run-and-gun and precision aiming states, replaces the animation's movement with the
// translation that a script set, and then clears that translation.
void ICharacterSilentHill::ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t) // FUNCTION: SHH 0x10cd33a0
{
	if (IsCurrentState("player_ranged") || IsCurrentState("ranged") || IsCurrentState("player_runandgun") || IsCurrentState("harry_precision"))
	{
		translation = m_rangedTranslationVec;
		m_rangedTranslationVec.Set(0.0f, 0.0f, 0.0f);
	}
	ICharacter::ApplyAnimationDelta(translation, rotationAngle, t);
}









// Returns false while the character has a living enemy, or while the dialogue tree linked to it is the active
// one.
bool ICharacterSilentHill::CanPlayAmbientDialogue() // FUNCTION: SHH 0x10cd3480
{
	if (!ICharacter::CanPlayAmbientDialogue())
		return false;
	if (((IDialogueTreeManager*)IDialogueTreeManager::GetSingleton())->GetActiveTree())
	{
		IDialogueTree* pActiveTree = ((IDialogueTreeManager*)IDialogueTreeManager::GetSingleton())->GetActiveTree();
		if (m_pDialogue_LinkedTree == pActiveTree)
			return false;
	}
	return true;
}


// Shows the death screen for a player who has fallen below y = -6000 and kills any other character there. Then
// updates the accuracy and the head and body aim points. Both points snap to the weapon target when they are
// more than 0.1 units behind, so the smoothing has almost no effect.
void ICharacterSilentHill::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10cd34f0
{
	const TVector& pos = Mtx_GetPosition();
	if (pos.y < -6000.0)
	{
		if (this == TGO::GetPlayer())
		{
			m_worldCollisionRep->Disable();
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->Death_TriggerScreen();
		}
		else
		{
			InstantKill(0);
		}
	}
	ICharacter::Tick(params);
	UpdateAccuracy();
	CalcWeaponTargetHomeIn(m_weaponTargetHeadFollow, 1.0f, 100.0f, 100.0f);
	float fMaxDist = 0.1f;
	TVector vDiff = m_weaponTargetHeadFollow - m_weaponTarget;
	if (vDiff.LengthSquared() > fMaxDist * fMaxDist)
	{
		vDiff.Normalize();
		m_weaponTargetHeadFollow = m_weaponTarget;
	}
	TVector vDiff2 = m_weaponTargetBodyFollow - m_weaponTargetHeadFollow;
	if (vDiff2.LengthSquared() > fMaxDist * fMaxDist)
	{
		vDiff2.Normalize();
		m_weaponTargetBodyFollow = m_weaponTargetHeadFollow;
	}
}












































// Moves the output point towards the weapon target by one step per call. The step grows from minSpeed to
// maxSpeed with the distance and is at its largest from maxSpeedAtDist on.
void ICharacterSilentHill::CalcWeaponTargetHomeIn(TVector& output, float minSpeed, float maxSpeed, float maxSpeedAtDist) // FUNCTION: SHH 0x10cd36a0
{
	TVector diff = m_weaponTarget - output;
	if (diff.LengthSquared() < minSpeed * minSpeed)
	{
		output = m_weaponTarget;
		return;
	}
	float t = diff.LengthSquared() / (maxSpeedAtDist * maxSpeedAtDist);
	if (t > 1.0)
		t = 1.0f;
	float speed = sinf(t * 1.5707963705062866f);
	if (speed * speed > diff.LengthSquared())
	{
		output = m_weaponTarget;
		return;
	}
	if (speed * maxSpeed < minSpeed)
		speed = minSpeed / maxSpeed;
	TVector dir(diff);
	dir.Normalize();
	output += dir * (speed * maxSpeed);
}







// Takes over the accuracy of the held weapon. Only the player's is updated.
void ICharacterSilentHill::UpdateAccuracy() // FUNCTION: SHH 0x10cd3840
{
	if (TGO::GetPlayer() == this)
	{

		IWeapon* pWeapon = rtti_cast<IWeapon>(Inventory()->HeldItem());
		if (pWeapon)
			SetAccuracy(pWeapon->Weapon_GetAccuracy(0, 0, 0.0f));
	}

}

// Asks for the character's variation on its first editor mesh, but that call is empty, so the mesh looks the
// same.
void ICharacterSilentHill::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10cd38c0
{
	ICharacter::SlayEd_QueryDrawInfo(dList);

	for (int i = 0, nItems = dList.Length(); i < nItems; i++)
	{
		TInstRenderDataMesh* pMesh = rtti_cast<TInstRenderDataMesh>(dList[i]);
		if (pMesh)
		{
			static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->SlayEd_SetVariation(this, pMesh, m_idsVariationName);
			i = nItems;
		}
	}
}



// Respawns exactly like the base character.
void ICharacterSilentHill::Respawn(TEventParams_Die& params) // FUNCTION: SHH 0x10cd3960
{
	ICharacter::Respawn(params);
}



// Returns true only in a multiplayer session, as server or client.
bool ICharacterSilentHill::DestroyDeadInstances() // FUNCTION: SHH 0x10cd3980
{
	return TGO::MPServerOrClient();
}





// Exposes the "start with weapon armed" switch, the linked dialogue tree and the AI settings to the editor.
void ICharacterSilentHill::Prop_Serialize() // FUNCTION: SHH 0x10cd3990
{
	ICharacter::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Script Start Weapon Armed", m_bScriptStartWeaponArmed, 0)->SetHelpText("If TRUE, the character will spawn with his primary weapon armed.");
	GetClassScriptDef()->Prop_AddInstPtr("Linked Dialogue Tree", m_pDialogue_LinkedTree, 0);
	m_AI.Prop_Serialize(GetClassScriptDef());
}





// Creates the Silent Hill inventory; the caller owns it.
TCharacterInventory* ICharacterSilentHill::SpawnInventory() // FUNCTION: SHH 0x10cd3a10
{
	return new TCharacterInventorySilentHill(this);
}

// Gives the character a weapon: state 0 packs it, 1 wears it, 2 equips it. Returns null if he already carries
// the maximum. Crashes when isWeapon is false, because no item is created.
IPickup* ICharacterSilentHill::LoadInventoryItem(int EntityId, unsigned int state, bool bDrop, bool isWeapon) // FUNCTION: SHH 0x10cd3a90
{
	IPickup* pItem = 0;
	if (!isWeapon)
	{
		// Original empty branch (PDB lines 518-522 have no code).
	}
	else
	{
		pItem = TWeaponManager::GetInstance()->GetWeaponClone(EntityId);
		if (!pItem)
		{
			Warning(WARNING_Programming, TString("You are trying to load a weapon which is not an IPickup."));
			return 0;
		}
	}
	if (pItem->ExceedsMaximum(this))
	{
		IPickup* pFound = Inventory()->Find(pItem->GetTypeInfo());
		if (pFound)
		{
			if (state == 2)
				Inventory()->Equip(pFound, false, false);
			TGO::Object_Delete(pItem);
			return 0;
		}
	}
	pItem->SetDroppable(bDrop);
	switch (state)
	{
	case 2:
		Inventory()->Equip(pItem, false, false);
		break;
	case 0:
		Inventory()->Pack(pItem);
		break;
	case 1:
		Inventory()->Wear(pItem, false);
		break;
	}
	return pItem;
}





// Attaches a carried upgrade to a carried weapon. Returns false if the character lacks one of them.
bool ICharacterSilentHill::LinkWeaponUpgrade(int sourceID, int upgradeID) // FUNCTION: SHH 0x10cd3cc0
{
	return Inventory()->AddUpgrade(sourceID, upgradeID);
}



// Reacts to a hit like the base character and also closes the text message that is currently open.
bool ICharacterSilentHill::Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence) // FUNCTION: SHH 0x10cd3cf0
{

	bool bResult = ICharacter::Reaction_Call(params, data, ppSequence);

	if (ISilentHillTextMessageBound::GetCurrentBound())
		ISilentHillTextMessageBound::GetCurrentBound()->UnTrigger();















	return bResult;
}

// Returns the hit location bits for the height zone, the side, blocking and being hit in the air.
unsigned int ICharacterSilentHill::Reaction_QueryHitLocation(ICharacter* attacker, const TVector& defenderLocalHitPos, const TVector& defenderLocalHitVelocity, const TRegisterCapsule* pCapsule) // FUNCTION: SHH 0x10cd3d40
{
	TVector normDefenderLocalHitPos(defenderLocalHitPos);
	normDefenderLocalHitPos.Normalize();
	TVector incomingVector = defenderLocalHitVelocity - normDefenderLocalHitPos;

	unsigned int zoneInfo = (pCapsule && pCapsule->m_scriptDef) ? pCapsule->m_scriptDef->m_zone : 0x10;
	unsigned int hitLocation = zoneInfo;

	if (zoneInfo & 1)
	{
		hitLocation &= ~1;
		if (defenderLocalHitPos.y < GetPrimaryBoundHeight() * m_dynamicHeightData.p1)
		{
			m_dynamicHeightData.debugHitCount[0] = 60;
			hitLocation |= 0x20;
		}
		else if (defenderLocalHitPos.y < GetPrimaryBoundHeight() * m_dynamicHeightData.p2)
		{
			m_dynamicHeightData.debugHitCount[1] = 60;
			hitLocation |= 0x10;
		}
		else
		{
			m_dynamicHeightData.debugHitCount[2] = 60;
			hitLocation |= 0x40;
		}
	}

	TVector n = TVector(incomingVector.x, 0.0f, incomingVector.z).Normal();
	hitLocation |= DetermineHitOrientation(n);

	if (Blocking())
		hitLocation |= 2;

	if (pState->IsCurCategory(9, 10))
	{
		hitLocation |= 4;
		if (defenderLocalHitVelocity.z < 0.0)
			hitLocation |= 0x80100;
		else
			hitLocation |= 0x800800;
	}

	return hitLocation;
}













// Turns the horizontal hit direction into one side bit (front, back, left or right) plus one bit that only
// tells whether z is negative.
int ICharacterSilentHill::DetermineHitOrientation(const TVector& n) // FUNCTION: SHH 0x10cd3fb0
{
	unsigned int side = 0;
	if (n.z < -m_hitAngleFront) side |= 0x100;
	else if (n.z > m_hitAngleBack) side |= 0x800;
	else if (n.x > 0.0f) side |= 0x200;
	else side |= 0x400;

	if (n.z < 0.0f) side |= 0x80000;
	else side |= 0x800000;

	return side;
}

// Changes the hit points, except when the character itself is the attacker.
void ICharacterSilentHill::Health_Change(float delta, bool overrideGodMode, IObject* pAttacker) // FUNCTION: SHH 0x10cd4080
{
	if (pAttacker == this)
		return;
	ICharacter::Health_Change(delta, overrideGodMode, pAttacker);
}

// Raises the player's maximum by 10% for each health increase found and starts him at full health.
void ICharacterSilentHill::Health_InitialSetup(float health, float Max) // FUNCTION: SHH 0x10cd40b0
{
	if (TGO::GetPlayer() != this)
	{
		ICharacter::Health_InitialSetup(health, Max);
		return;
	}
	TVariableDefinition variableDef;
	if (!TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("MaxHealthIncreasesFound"), variableDef))
	{
		ICharacter::Health_InitialSetup(health, Max);
		return;
	}
	int nIncreases = variableDef.m_nValue;
	float fIncrease = Max / 10.0;
	Max += fIncrease * (float)nIncreases;
	health = Max;
	m_health.current = 0.0f;
	ICharacter::Health_InitialSetup(health, Max);
}







// Puts the held item away and turns foot IK off for the length of the cinematic.
void ICharacterSilentHill::Event_CineStart(IStreamedCinematicManager* cine) // FUNCTION: SHH 0x10cd4250
{
	ICharacter::Event_CineStart(cine);
	if (Inventory() && Inventory()->HeldItem())
		Inventory()->ToggleHeld(true);
	EnableFootIK(false);
}



// Takes the last held item out again if the hands are empty, and turns foot IK back on.
void ICharacterSilentHill::Event_CineEnd() // FUNCTION: SHH 0x10cd42e0
{
	ICharacter::Event_CineEnd();

	if (Inventory() && Inventory()->GetLastHeld() && !Inventory()->HeldItem())
		Inventory()->ToggleHeld(true);

	EnableFootIK(true);
}

// Adds nothing to the base character's start of an interactive mesh.
void ICharacterSilentHill::Event_IMSBegin(IInteractiveMesh* pInteractiveMesh) // FUNCTION: SHH 0x10cd4390
{
	ICharacter::Event_IMSBegin(pInteractiveMesh);
}




// Adds nothing to the base character's end of an interactive mesh.
void ICharacterSilentHill::Event_IMSEnd() // FUNCTION: SHH 0x10cd43b0
{
	ICharacter::Event_IMSEnd();
}


// Plays the kill line and runs the "KilledEnemy" script. The base call gets this character instead of the
// enemy.
void ICharacterSilentHill::Event_KilledEnemy(ICharacter* pEnemy) // FUNCTION: SHH 0x10cd43d0
{
	ICharacter::Event_KilledEnemy(this);
	ExecuteScript(TIDStringLiteral("KilledEnemy"), 0.0f, 0);
}

// When the player struck the last blow, also runs the "EnemyDeathAchievements" script on the dying character.
void ICharacterSilentHill::Event_InitiateDeath(TEventParams_InitiateDeath& params) // FUNCTION: SHH 0x10cd4450
{
	ICharacter::Event_InitiateDeath(params);
	ICharacterSilentHill* pKiller = rtti_cast<ICharacterSilentHill>(TGO::GetObject(DLG.m_lastHitBy, false));
	if (pKiller && pKiller->m_bIsPlayer)
		ExecuteScript(TIDStringLiteral("EnemyDeathAchievements"), 0.0f, 0);
}








// Does nothing.
void ICharacterSilentHill::Script_Setup() // FUNCTION: SHH 0x10cd4510
{
}













// Returns the manager of the swarm creatures attached to this character, or null if it has none.
TSwarmAttachmentManager* ICharacterSilentHill::GetSwarmAttachmentManager() // FUNCTION: SHH 0x10cd4520
{
	return m_pSwarmAttachmentManager;
}










// Finds the surface below the character, or above it during a ceiling sequence. Outputs the height correction
// that puts it on that surface; an object found there becomes its parent. Returns false if it has no surface to
// stick to.
bool ICharacterSilentHill::Movement_DropForCeilingCharacters(TVector& Movement) // FUNCTION: SHH 0x10cd4540
{
	Movement.Set(0.0f, 0.0f, 0.0f);
	const TMatrix4& CharacterMatrix = Mtx_GetWorld();
	float TraceDistance = 420.0f;
	TVector Start;
	if (pState->IsCurCategory(0x29))
	{
		TraceDistance = GetPrimaryBoundRadius() - 4.0 - 400.0;
		Start = CharacterMatrix.rl + CharacterMatrix.ry * (float)-(GetPrimaryBoundRadius() - 4.0);
	}
	else
	{
		Start = CharacterMatrix.rl + CharacterMatrix.ry * 20.0f;
	}
	TVector End = CharacterMatrix.rl + CharacterMatrix.ry * -TraceDistance;
	TCollision CollisionInfo;
	IObject* pHitObject = 0;
	m_onSceneGeometryLastFrame = false;
	pScriptData->flags &= ~1;
	float radius = MClamp((float)(GetPrimaryBoundRadius() - 4.0), 0.0f, 15.0f);
	unsigned int testAgainstClass = 0xc;
	if (!pScriptData->m_grappleManager->IsGrappling())
		testAgainstClass |= 0x20000;
	if (TGO::TestCollision_LineTrace(CollisionInfo, Start, End, radius, testAgainstClass, &pHitObject, 0))
	{
		if (pState->IsCurCategory(0x29))
			m_DistanceToGround = TraceDistance * CollisionInfo.t;
		else
			m_DistanceToGround = TraceDistance * CollisionInfo.t - 20.0;
		m_DistanceToGround = MClamp(m_DistanceToGround, 0.0f, 1.0e38f);
		m_floorNormal = CollisionInfo.normal;
		m_lastGroundContactPoint = CollisionInfo.contactPoint;
		if (Phys_GetStickToGround())
		{
			if (pHitObject && pHitObject != this && !pHitObject->Ghosted())
			{
				if (pHitObject != TGO::Hier_GetParent(this))
					TGO::Hier_SetParent(pHitObject, this);
			}
			else
			{
				m_onSceneGeometryLastFrame = true;
				if (TGO::Hier_GetParent(this))
					TGO::Hier_SetParent(0, this);
			}
			m_DistanceToGround = 0.0f;
			pScriptData->flags |= 1;
			if (m_applyGravity || pScriptData->m_grappleManager->IsDriver())
			{
				if (MAbs(CollisionInfo.contactPoint.y - CharacterMatrix.rl.y) > 0.0)
					Movement.Set(0.0f, CollisionInfo.contactPoint.y - CharacterMatrix.rl.y, 0.0f);
			}
			return true;
		}
	}
	else
	{
		m_DistanceToGround = 1.0e38f;
		if (TGO::Hier_GetParent(this))
			TGO::Hier_SetParent(0, this);
	}
	return false;
}






































































































































// Turns foot placement on or off for a character that has foot IK.
void ICharacterSilentHill::EnableFootIK(bool bEnable) // FUNCTION: SHH 0x10cd4c30
{
	if (m_pFootIK)
		m_pFootIK->m_footIKData.m_footPlacementOn = bEnable;
}

// Teleports like the base character and also resets the foot IK for the new place.
void ICharacterSilentHill::Teleport(const TMatrix4& matrix, bool affectRotation, bool affectCamera, bool bClearSequence, bool onGround, bool removeController, bool bNotifyAI) // FUNCTION: SHH 0x10cd4c60
{
	ICharacter::Teleport(matrix, affectRotation, affectCamera, bClearSequence, onGround, removeController, bNotifyAI);
	if (m_pFootIK)
		m_pFootIK->Teleport();
}



















// Sets up the arm IK that keeps both hands on a two-handed weapon.
THeldItemIK::THeldItemIK(void* skelInst, ICharacterSilentHill* pCharacter) // FUNCTION: SHH 0x10cd4cc0
	: HavokAnimationAPI::THavokIKTwoJoint(skelInst), m_pCharacter(pCharacter), m_LeftArmEnabled(false), m_RightArmEnabled(false), m_idLeftArmIK(-1), m_idRightArmIK(-1)
{
	Init();
}



// Looks up the arm bones and sets the elbow hinge axes and limits. An arm with a missing bone gets no IK.
void THeldItemIK::Init() // FUNCTION: SHH 0x10cd4d50
{
	const TCharacterBoneInfoSilentHill* pBoneInfo = (const TCharacterBoneInfoSilentHill*)m_pCharacter->GetBoneInfo();
	if (!pBoneInfo)
		return;

	m_TwoJointIKData.m_firstJointIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_leftShoulderJoint);
	m_TwoJointIKData.m_secondJointIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_leftElbowJoint);
	m_TwoJointIKData.m_endBoneIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_leftHandBone);
	m_idLeftArmIK = (short)TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_leftArmIKBone);

	m_TwoJointIKData.m_hingeAxisLS.Set(1.0f, 0.0f, 0.0f);
	m_TwoJointIKData.m_cosineMinHingeAngle = 1.0f;
	m_TwoJointIKData.m_cosineMaxHingeAngle = -1.0f;
	m_TwoJointIKData.m_firstJointIkGain = 1.0f;
	m_TwoJointIKData.m_secondJointIkGain = 1.0f;

	m_LeftArmEnabled = true;
	if (m_TwoJointIKData.m_firstJointIdx < 0 || m_TwoJointIKData.m_secondJointIdx < 0 || m_TwoJointIKData.m_endBoneIdx < 0 || m_idLeftArmIK < 0)
	{
		m_LeftArmEnabled = false;
		Log("Unable to find Left-Arm IK bones.  Left-Arm IK will be disabled!");
	}

	m_RightArmTwoJointIKData.m_firstJointIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_rightShoulderJoint);
	m_RightArmTwoJointIKData.m_secondJointIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_rightElbowJoint);
	m_RightArmTwoJointIKData.m_endBoneIdx = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_rightHandBone);
	m_idRightArmIK = (short)TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, pBoneInfo->m_rightArmIKBone);

	m_RightArmTwoJointIKData.m_hingeAxisLS.Set(-1.0f, 0.0f, 0.0f);
	m_RightArmTwoJointIKData.m_cosineMinHingeAngle = 1.0f;
	m_RightArmTwoJointIKData.m_cosineMaxHingeAngle = -1.0f;
	m_RightArmTwoJointIKData.m_firstJointIkGain = 1.0f;
	m_RightArmTwoJointIKData.m_secondJointIkGain = 1.0f;

	m_RightArmEnabled = true;
	if (m_RightArmTwoJointIKData.m_firstJointIdx < 0 || m_RightArmTwoJointIKData.m_secondJointIdx < 0 || m_RightArmTwoJointIKData.m_endBoneIdx < 0 || m_idRightArmIK < 0)
	{
		m_RightArmEnabled = false;
		Log("Unable to find Right-Arm IK bones.  Right-Arm IK will be disabled!");
	}
}





































// Pulls the free hand to its IK target bone while the character holds an item and two-handed weapon IK is on.
void THeldItemIK::Update(float Elapsed) // FUNCTION: SHH 0x10cd5090
{
	if (!m_LeftArmEnabled && !m_RightArmEnabled)
		return;
	if (m_pCharacter->m_bTwoHandWeaponIKEnabled)
	{
		if (m_pCharacter->Inventory()->HeldItem())
		{
			int hand = m_pCharacter->Inventory()->HeldHand();
			if (m_LeftArmEnabled && hand == 1)
			{
				TMatrix4 m4AttachBone;
				TAnimationAPI::Skel_GetBoneTransformInModelSpace(m_SkelInst, m_idLeftArmIK, m4AttachBone);
				m_TwoJointIKData.m_endTargetMS = m4AttachBone.rl;
				SolveTwoJointIK(m_TwoJointIKData);
			}
			if (m_RightArmEnabled && hand == 0)
			{
				TMatrix4 m4AttachBone;
				TAnimationAPI::Skel_GetBoneTransformInModelSpace(m_SkelInst, m_idRightArmIK, m4AttachBone);
				m_RightArmTwoJointIKData.m_endTargetMS = m4AttachBone.rl;
				SolveTwoJointIK(m_RightArmTwoJointIKData);
			}
		}
	}
}





































// Sets up the IK that places the character's feet on the ground.
TFootIK::TFootIK(void* skelInst, ICharacterSilentHill* pCharacter) // FUNCTION: SHH 0x10cd5260
	: HavokAnimationAPI::THavokIKFoot(skelInst), m_pCharacter(pCharacter)
{
	Init();
}


// Looks up the leg bones and takes over the character's IK tuning values. Foot IK stays off if a leg bone is
// missing.
void TFootIK::Init() // FUNCTION: SHH 0x10cd52d0
{
	TIDString charname(m_pCharacter->pBaseInformation->m_ScriptName);
	ICharacterVariationManager* pMgr = (ICharacterVariationManager*)ICharacterVariationManager::GetSingleton();
	TIDString idsBoneName;

	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("leftthigh"));
	m_footIKData.m_leftHipBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("leftknee"));
	m_footIKData.m_leftKneeBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("leftankle"));
	m_footIKData.m_leftAnkleBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("leftball"));
	m_footIKData.m_leftBallBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("rightthigh"));
	m_footIKData.m_rightHipBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("rightknee"));
	m_footIKData.m_rightKneeBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("rightankle"));
	m_footIKData.m_rightAnkleBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);
	pMgr->GetMappedBoneName(idsBoneName, charname, TIDString("rightball"));
	m_footIKData.m_rightBallBoneId = TAnimationAPI::Skel_GetBoneIndex(m_SkelInst, idsBoneName);

	ICharacterVariationManager::TXML::TIKTuningParameters tuningParams;
	pMgr->GetIKTuningParameters(tuningParams, charname);

	m_footIKData.m_toeBoneScalar = tuningParams.m_toeBoneScalar;
	m_footIKData.m_KneeTmInvertRtVec = tuningParams.m_KneeTmInvertRtVec;
	m_footIKData.m_cosineMaxKneeAngle = cosf(tuningParams.m_MaxKneeAngle * 0.017453292f);
	m_footIKData.m_cosineMinKneeAngle = cosf(tuningParams.m_MinKneeAngle * 0.017453292f);
	m_footIKData.m_footPlacementOn = tuningParams.m_footPlacementOn;
	m_footIKData.m_footPlantedAnkleHeightMS = tuningParams.m_footPlantedAnkleHeightMS;
	m_footIKData.m_footRaisedAnkleHeightMS = tuningParams.m_footRaisedAnkleHeightMS;
	m_footIKData.m_footPlantedGain = tuningParams.m_footPlantedGain;
	m_footIKData.m_footRaisedGain = tuningParams.m_footRaisedGain;
	m_footIKData.m_groundAscendingGain = tuningParams.m_groundAscendingGain;
	m_footIKData.m_groundDescendingGain = tuningParams.m_groundDescendingGain;
	m_footIKData.m_maxAnkleHeightMS = tuningParams.m_maxAnkleHeightMS;
	m_footIKData.m_minAnkleHeightMS = tuningParams.m_minAnkleHeightMS;
	m_footIKData.m_raycastDistanceDown = tuningParams.m_raycastDistanceDown;
	m_footIKData.m_raycastDistanceUp = tuningParams.m_raycastDistanceUp;
	m_footIKData.m_onOffGain = tuningParams.m_onOffGain;

	if (m_footIKData.m_leftHipBoneId < 0 || m_footIKData.m_leftKneeBoneId < 0 || m_footIKData.m_leftAnkleBoneId < 0 || m_footIKData.m_leftBallBoneId < 0 ||
		m_footIKData.m_rightHipBoneId < 0 || m_footIKData.m_rightKneeBoneId < 0 || m_footIKData.m_rightAnkleBoneId < 0 || m_footIKData.m_rightBallBoneId < 0)
	{
		m_footIKData.m_footPlacementOn = false;
		Log("Unable to find Foot IK bones.  Foot IK will be disabled!");
	}
}



// When the map unloads, deletes the swarm attachment manager unless it lives in the global heap.
void ICharacterSilentHill::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10cd5a00
{
	if (eEvent == MAPEVENT_Unload)
	{
		if (!Mem_DataIsInGlobalHeap(m_pSwarmAttachmentManager))
		{
			delete m_pSwarmAttachmentManager;
			m_pSwarmAttachmentManager = 0;
		}
	}

	ICharacter::Singleton_OnMapEvent(szMapName, eEvent, flags);
}



// Header-owned and compiler-generated in this object:

// FUNCTION: SHH 0x10cd6870 ??_GTCharacterBoneInfoSilentHill@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd68b0 ??1TAISilentHill@@QAE@XZ
// FUNCTION: SHH 0x10cd69f0 ??1TAIBrainSHV@@UAE@XZ
// FUNCTION: SHH 0x10cd6a10 ??1TAIAttributesSHV@@UAE@XZ
// FUNCTION: SHH 0x10cd6a30 ?GetTypeInfo@ICharacterSilentHill@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10cd6a60 ?GetParentTypeInfo@ICharacterSilentHill@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10cd6a90 ?GetTypeName@ICharacterSilentHill@@UAEPBDXZ
// FUNCTION: SHH 0x10cd6ab0 ?IsEditorType@ICharacterSilentHill@@UBE_NXZ
// FUNCTION: SHH 0x10cd6ac0 ??_GICharacterSilentHill@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd6b00 ??1TLookAtTargetTracker@@UAE@XZ
// FUNCTION: SHH 0x10cd6b70 ??1TTargetConditionBase@@UAE@XZ
// FUNCTION: SHH 0x10cd6b90 ??1TObjectTrackingInfo@@QAE@XZ
// FUNCTION: SHH 0x10cd6ba0 ??_ETHeldItemIK@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd6be0 ??_ETFootIK@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd6c20 ??1?$TArray@UTObjectTrackingInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10cd6d50 ?OnHeapSwitch@?$TArray@UTObjectTrackingInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10cd6d90 ?OnHeapReset@?$TArray@UTObjectTrackingInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10cd6e90 ??1?$IInstancePtr@UIDialogueTree@@@@QAE@XZ
// FUNCTION: SHH 0x10cd6ea0 ??$Prop_AddInstPtr@UIDialogueTree@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIDialogueTree@@@@G@Z
// FUNCTION: SHH 0x10cd6f60 ??$rtti_cast@UICharacterSilentHill@@@@YAPAUICharacterSilentHill@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10cd6fd0 ??_E?$TArray@UTObjectTrackingInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd7010 ?CreateInstance@?$TScriptDefTemplate@UICharacterSilentHill@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10cd7190 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterSilentHill@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10cd71c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterSilentHill@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10cd7360 ??_G?$TScriptDefTemplate@UICharacterSilentHill@@@@UAEPAXI@Z
