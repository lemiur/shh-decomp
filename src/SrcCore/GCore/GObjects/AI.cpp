#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "GameCharState.h"
#include "AI.h"
#include "ICharacter.h"
#include "../../GScriptCore/Scripting.h"
#include "AITools.h"
#include "AIMgr.h"
// include: c:\slayer\PC\SrcCore\GCore
#include "GO.h"
#include "../AIAttributes.h"
#include "CommandManager.h"
#include "CharScriptImplement.h"
#include "GCharGrappling.h"
#include "IWeapon.h"
#include "../AIPathKnowledgeMgr.h"
#include "../AIAttackMgr.h"
#include "TNavMeshOccupier.h"
#ifdef GetObject
#undef GetObject
#endif
#include "DodgeTable.h"
#include "../AIPathFinder.h"
#include "CharacterInventory.h"
#include "TCinematics.h"
#include "TCinematic.h"
#include "ScriptCharacter.h"
#ifdef GetObject
#undef GetObject
#endif
// include: c:\slayer\PC
#include "Slayer\standard\StdBitField.h"





















































// Starts without a character, with no managers created and with all senses on. Initialize() does the real
// setup.
TAI::TAI() // FUNCTION: SHH 0x105d0890
: m_bHandledDeath(false)
, m_pAttributes(0)
, m_pEvents(0)
, m_pDialogMgr(0)
, m_pPathKnowledgeMgr(0)
, m_pWeaponMgr(0)
, m_pAttackMgr(0)
, m_pTarget(0)
, m_pMovement(0)
, m_pWorkingMemory(0)
, m_pBrain(0)
, m_pSensorMgr(0)
, m_pWorldState(0)
, m_pGoalMgr(0)
, m_pNavigationMgr(0)
, m_nSenseFlags(0xffffffff)
, m_bRegistered(false)
, m_bExecutingGoto(false)
, m_pCharacter(0)
, m_elapsed(0.0f)
, m_bDisabled(false)
, m_pLastSequence(0)
, m_counterCharacterID(0)
, m_pCounterSequence(0)
, m_bCurrentlyCountering(false)
, m_dodgeCharacterID(0)
, m_pEnemySrcSequence(0)
, m_dDefensePending(-1)
, m_controlSecX(0.0f)
, m_controlSecZ(0.0f)
, m_controlX(0.0f)
, m_controlZ(0.0f)
, m_pSpecialLaunchTarget(0)
{
}
// Destroys the managers and lets go of the character.
TAI::~TAI() // FUNCTION: SHH 0x105d0b20
{
	DestroyObjects();
	m_pCharacter = 0;
}




// Connects the AI to its character, creates its managers and sets the facts it plans with to their start
// values. A ghosted character is registered with the AI manager later, in Event_UnGhost(). Always returns true.
bool TAI::Initialize(ICharacter* pCharacter) // FUNCTION: SHH 0x105d0c60
{
	ASSERTMSG(pCharacter, "No Character defined for AI.");
	m_pCharacter = pCharacter;
	Mem_PushCategory("AI", MEMORYGROUP_PROGRAMMING);
	ClearControls();
	CreateObjects();
	m_pWorldState->SetWSProp(WSK_TargetFound, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_AtNode, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_AtNodeType, GetHOBJECT(), WST_EnumNodeType, -1);
	m_pWorldState->SetWSProp(WSK_AtTargetPos, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_CoverStatus, GetHOBJECT(), WST_EnumCoverStatus, 0);
	m_pWorldState->SetWSProp(WSK_DisturbanceExists, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_Idling, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_ReactedToWorldStateEvent, GetHOBJECT(), WST_WorldStateEvent, -1);
	m_pWorldState->SetWSProp(WSK_SurveyedArea, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_TargetIsAimingAtMe, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_TargetIsLookingAtMe, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_TargetIsDead, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_TargetIsSuppressed, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_UsingNode, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_WeaponArmed, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_WeaponLoaded, GetHOBJECT(), WST_Bool, 0);
	m_pWorldState->SetWSProp(WSK_ObjectUsed, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_AtObjectPos, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_ObjectDestroyed, GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(WSK_AmbushedEnemy, GetHOBJECT(), WST_Bool, 0);










	if (!InitObjects())
	{
		ASSERTMSG(0, "Failed to initialize GOAP AI managers.");
	}
	if (!m_pCharacter->Ghosted())
	{
		TAIMgr::RegisterAI(this);
		m_bRegistered = true;
	}
	Mem_PopCategory("AI");
	UpdateOrientationPlane();
	return true;
}
// Returns what blocks this character: the scene, player-only or AI-only blockers and, if asked, objects.
unsigned int TAI::GetCollisionFlags(bool bIncludeObjects) const // FUNCTION: SHH 0x105d10c0
{
	unsigned int flags = 1 << PHYSICS_CLASS_SCENE;
	if (m_pCharacter == TGO::GetPlayer())
		flags |= 1 << PHYSICS_CLASS_PLAYER_ONLY;
	else
		flags |= 1 << PHYSICS_CLASS_AI_ONLY;

	if (bIncludeObjects)
		flags |= 1 << PHYSICS_CLASS_DYNAMIC;

	return flags;
}

































// Updates counters, dodges and the check for a scripted goto task, then lets the AI think. The thinking part is
// left out while a player controls the character, so those characters still get dodges and counters.
void TAI::Tick(float deltaTime) // FUNCTION: SHH 0x105d1120
{
	if (!m_pCharacter)
		return;

	m_elapsed += deltaTime;
	if (m_counterCharacterID)
		UpdateCounterStatus(deltaTime);

	UpdateOrientationPlane();
	TickDodgeScripts();

	m_bExecutingGoto = false;
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetFactFlags(FLAG_Scripted, 1.0f);
	TAIWMFact* pFact = m_pWorkingMemory->FindWMFact(factQuery);
	if (pFact)
		m_bExecutingGoto = true;

	if (m_pCharacter->inputId < 4 && !m_pCharacter->IsAIControlled())
		return;

	if (m_pCharacter->m_script->m_scriptData)
	{
		Mem_PushCategory("AI", MEMORYGROUP_PROGRAMMING);
		TickGoap(m_elapsed);
		Mem_PopCategory("AI");
	}
	m_elapsed = 0.0f;
}
// Turns this character's AI on or off and lets go of all controls.
void TAI::Enable(bool bEnabled) // FUNCTION: SHH 0x105d1310
{
	m_bDisabled = !bEnabled;
	ClearControls();
}



// Returns whether the character can walk to target in a straight line over the navigation mesh. A positive
// clampMax rejects targets farther away than that. pOptionalSource only affects this distance check, and
// bWalkTo is ignored.
bool TAI::IsWalkable(const TVector& target, const TVector* pOptionalSource, bool bWalkTo, float clampMax) // FUNCTION: SHH 0x105d1340
{
	ASSERTMSG((target).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (target).x, (target).y, (target).z, __LINE__, __FILE__));
	TAIDebugMgr::IncrementWalkableCounter(this);
	TVector source = pOptionalSource ? *pOptionalSource : m_pCharacter->Mtx_GetPosition();

	float radius = GetCharacter()->GetPrimaryBoundRadius();
	float height = GetCharacter()->GetPrimaryBoundHeight();
	TVector vDelta = target - source;
	m_orientationPlane.ProjectVector(vDelta, vDelta);
	source += vDelta.Normal() * radius;
	radius *= 0.9f;
	float fDistSq = vDelta.LengthSquared();
	if (clampMax > 0.0f && fDistSq > clampMax * clampMax)
		return false;
	return TAIMgr::GetPathFinder()->StraightPathExists(this, target, 0, 0);
}





















// Gets the attack data of an animation sequence. Returns false if there is no sequence or no data for it.
bool TAI::GetInfo(const scripting::TSequence* pSequence, TAttackInfo& info) // FUNCTION: SHH 0x105d16c0
{
	return m_pCharacter->GetInfo(pSequence, info);
}












// Returns true while the character plays a blocking animation and the AI also means to block.
bool TAI::Blocking() const // FUNCTION: SHH 0x105d16f0
{
	if (m_pCharacter->pState->IsCurCategory(_sqcat_block) && GetBrain()->Get_IsBlocking())
	{
		return true;
	}

	return false;
}

// Returns whether a sequence is on the override list. If so, chance receives its chance of being used.
bool TAI::IsOverriddenSequence(const char* sequence, float* chance) // FUNCTION: SHH 0x105d1750
{
	for (int i = 0; i < overrideSequences.Length(); ++i)
	{
		if (!StrCmp(*overrideSequences[i].sequence, sequence))
		{
			if (chance)
				*chance = overrideSequences[i].chance;
			return true;
		}
	}

	return false;
}





// Returns true if this character should attack pTarget. The character itself is never a target. bIgnoreState
// has no effect.
bool TAI::Targets(const ICharacter* pTarget, bool bIgnoreState) const // FUNCTION: SHH 0x105d17e0
{
	if (!pTarget)
	{
		return false;
	}
	if (pTarget == m_pCharacter)
	{
		return false;
	}
	return TAITools::ShouldAttack(const_cast<TAI*>(this), pTarget->GetID(), true);
}





// Returns true while the character carries out a scripted goto task, no matter which goto point is asked about.
bool TAI::ExecutingGoto(IObject* pGotoPt) const // FUNCTION: SHH 0x105d1830
{
	return m_bExecutingGoto;
}


// Called for an attack that this character may counter: bActivate opens the chance, false closes it again. A
// character under player control always gets the chance. The AI rolls against the override chance or else the
// chance in its counter rule. Returns true if a chance was opened.
bool TAI::OfferCounter(ICharacter* pFromCharacter, const char* key, bool bActivate, int coolDownTicks, float chanceToCounterOverride) // FUNCTION: SHH 0x105d1850
{
	bool bAccepted = false;
	if (!key && !bActivate)
		ClearCounterStatus();

	for (int n = 0; n < m_dCounterRule.Length(); ++n)
	{
		TAICounterRule& rule = m_dCounterRule[n];
		if (StrICmp(*rule.m_key, key) == 0)
		{
			if (bActivate)
			{
				bool bCounter;
				if (!m_pCharacter->IsAIControlled())
				{
					bCounter = true;
				}
				else if (IsOverriddenSequence(key, &chanceToCounterOverride))
				{
					bCounter = chanceToCounterOverride > 0.0f && TGO::Rand(1.0f) <= chanceToCounterOverride;
				}
				else if (chanceToCounterOverride > 0.0f)
				{
					bCounter = TGO::Rand(1.0f) <= chanceToCounterOverride;
				}
				else
				{
					bCounter = rule.m_chanceUse > 0.0f && TGO::Rand(1.0f) <= rule.m_chanceUse;
				}

				if (bCounter)
				{
					m_pCounterSequence = pFromCharacter->pState->GetCurrentSequence();
					m_dCounterRuleIndex.Add(n);
					m_counterCharacterID = pFromCharacter->GetID();
					m_coolDownTicks = coolDownTicks;
					bAccepted = true;
					m_bPlanningCounter = true;
				}
			}
			else
			{
				for (int i = m_dCounterRuleIndex.Length() - 1; i >= 0; --i)
				{
					if (m_dCounterRuleIndex[i] == n)
						m_dCounterRuleIndex.Remove(i);
				}
				if (m_dCounterRuleIndex.Length() == 0)
					ClearCounterStatus();
			}
		}
	}
	return bAccepted;
}











// Closes the chance to counter once the attacker is gone, or has left the attack animation and the cooldown has
// run out.
void TAI::UpdateCounterStatus(float deltaTime) // FUNCTION: SHH 0x105d1ad0
{
	if (m_counterCharacterID)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_counterCharacterID, false));
		if (pCharacter && (pCharacter->pState->GetCurrentSequence() == m_pCounterSequence || m_coolDownTicks > 0))
		{
			if (m_coolDownTicks > 0)
				m_coolDownTicks--;
		}
		else
		{
			ClearCounterStatus();
		}
	}
}













// Forgets the attacker and all open chances to counter.
void TAI::ClearCounterStatus() // FUNCTION: SHH 0x105d1b60
{
	m_counterCharacterID = 0;
	m_dCounterRuleIndex.Clear();
	m_bPlanningCounter = false;
}


// Called for an attack that this character may dodge: opens (bActivate) or closes one stage of the dodge
// window. The first stage collects the matching entries of the dodge tables. Offers from a second attacker are
// ignored. Always returns false.
bool TAI::OfferDodge(ICharacter* pFromCharacter, const char* key, bool bActivate, int index) // FUNCTION: SHH 0x105d1ba0
{
	ASSERT(pFromCharacter);
	ASSERT(key);

	if (m_dodgeCharacterID && m_dodgeCharacterID != pFromCharacter->GetID())
		return false;

	if (bActivate)
	{



		ASSERTMSG(index > m_dDefensePending, "Attempting to activate a defense that has already been activated!");
		if (index > m_dDefensePending)
		{
			if (m_dEntries.Length() == 0)
			{
				m_dodgeKey = TIDStringLiteral(key);
				m_dodgeCharacterID = pFromCharacter->GetID();
				m_pEnemySrcSequence = pFromCharacter->pState->GetCurrentSequence();
				GenerateDodgeList(m_dEntries, m_dodgeKey);
			}
			m_dDefensePending++;
		}
	}
	else
	{
		if (m_dDefensePending != -1)
		{





			ASSERTMSG(index == m_dDefensePending, "Attempting to deactivate a defense that has already been deactivated!");
			m_dDefensePending--;
		}
	}

	if (m_dDefensePending < 0)
		ClearDodgeStatus();
	return false;
}
// Forgets the attacker, the open stages and the possible dodges.
void TAI::ClearDodgeStatus() // FUNCTION: SHH 0x105d1e60
{
	m_dodgeCharacterID = 0;
	m_dDefensePending = -1;
	m_pEnemySrcSequence = 0;
	m_pCurrentDodge = 0;
	m_dEntries.Clear();
}



// Lets an AI character try the possible dodges for this stage, each with its own chance. A chosen entry runs
// its script or plays its dodge animation. Later entries are still tried after a success, and a chance of 0
// still succeeds one time in 100. Fully committed characters don't dodge.
void TAI::AttemptAIDodge(int index) // FUNCTION: SHH 0x105d1eb0
{
	ASSERTMSG(index > -1, "Somehow we're dodging off an invalid index. See Graeme.");
	if (m_pCharacter->IsAIControlled() && !m_pCharacter->m_script->m_scriptData->pState->IsCurCategory(_sqcat_fullycommitted))
	{
		for (int i = 0; i < m_dEntries.Length(); ++i)
		{
			TDodgeEntry* pEntry = m_dEntries[i];
			if (ValidateDodgeEntry(pEntry))
			{
				if (TGO::RandInt(100) <= pEntry->aiDefenseEntries[index].aiDefensePercent)
				{
					if (!m_dEntries[i]->commandScript.IsEmpty())
					{
						m_pCurrentDodge = m_dEntries[i];
						m_pCharacter->ExecuteScript(m_dEntries[i]->commandScript, 0.0f, 0);
					}
					else
					{
						scripting::TSequence* dodge = m_pCharacter->m_script->FindSequence(pEntry->aiDefenseEntries[index].dodgeSequence);






						ASSERTMSG(dodge != NULL, TErrorString("Cannot find dodge sequence %s", pEntry->aiDefenseEntries[index].dodgeSequence.ToCharPtr()));
						if (dodge)
							m_pCharacter->m_script->ExecuteTransition(dodge, pEntry->aiDefenseEntries[index].blend, pEntry->aiDefenseEntries[index].skip, 0, 6, pEntry->aiDefenseEntries[index].blendWeight, false, false);
					}
				}
			}
		}
	}
}




// Collects the entries for an attack type from all dodge tables of the character, highest priority first.
void TAI::GenerateDodgeList(TArray<TDodgeEntry*>& dEntries, const TIDString& key) // FUNCTION: SHH 0x105d21b0
{
	for (int t = 0; t < m_pCharacter->m_script->m_dodgeTable.Length(); ++t)
	{
		TDodgeTable* pTable = m_pCharacter->m_script->m_dodgeTable[t];

		ASSERTMSG(pTable, "Dodge table resource must not have loaded correctly. Run AssetScan and try again.");
		for (int e = 0; e < pTable->dodgeEntries.Length(); ++e)
		{
			TDodgeEntry* pEntry = pTable->dodgeEntries[e];
			if (pEntry->attackType == key)
				dEntries.Add(pEntry);
		}
	}

	for (int i = 0; i < dEntries.Length(); ++i)
	{
		for (int j = i + 1; j < dEntries.Length(); ++j)
		{
			if (dEntries[i]->priority < dEntries[j]->priority)
			{
				TDodgeEntry* pTemp = dEntries[i];
				dEntries[i] = dEntries[j];
				dEntries[j] = pTemp;
			}
		}
	}
}





// Checks whether a dodge entry fits the situation: the attacker's distance, the angle at which it stands, its
// script name and the item this character holds. The weapon "!" fits any item. Without a held item, the weapon
// is not checked.
bool TAI::ValidateDodgeEntry(TDodgeEntry* pEntry) // FUNCTION: SHH 0x105d2450
{
	ASSERT(pEntry);
	ICharacter* pEnemy = rtti_cast<ICharacter>(TGO::GetObject(m_dodgeCharacterID, false));
	if (!pEnemy)
		return false;

	float dist = (pEnemy->Mtx_GetPosition() - m_pCharacter->Mtx_GetPosition()).Length();
	if (dist < pEntry->minRange || dist > pEntry->maxRange)
		return false;

	float targetAngle = (float)((pEntry->targetAngle * 360) / 256);
	float arcLength = (float)pEntry->arcLength;
	TVector vToEnemy = (pEnemy->Mtx_GetPosition() - m_pCharacter->Mtx_GetPosition()).Normal();
	float myAngle = MATan(m_pCharacter->Mtx_GetWorld().rz.x, m_pCharacter->Mtx_GetWorld().rz.z);
	float enemyAngle = MATan(vToEnemy.x, vToEnemy.z);
	float diffAngle = (myAngle - enemyAngle) * 57.29578f;
	float minAngle = targetAngle - arcLength * 0.5f;
	float maxAngle = targetAngle + arcLength * 0.5f;
	while (diffAngle > maxAngle)
		diffAngle -= 360.0f;
	while (diffAngle < minAngle)
		diffAngle += 360.0f;
	if (minAngle > diffAngle || maxAngle < diffAngle)
		return false;

	if (!pEntry->attacker.IsEmpty() && pEntry->attacker != TIDStringLiteral(pEnemy->m_script->GetScriptName()))
		return false;

	if (pEntry->weapon != TIDStringLiteral("!"))
	{
		IPickup* pWeapon = m_pCharacter->Inventory()->HeldItem();
		if (pWeapon)
		{
			if (pEntry->weapon.IsEmpty())
				return false;
			if (pEntry->weapon != TIDStringLiteral(pWeapon->GetName()))
				return false;
		}
	}

	return true;
}


























// Ends the dodge window once the attacker's animation has changed. While it is open, AI characters try to dodge
// on their own. For a character under player control, the scripts of all entries that fit are run.
void TAI::TickDodgeScripts() // FUNCTION: SHH 0x105d2d50
{
	if (m_pEnemySrcSequence)
	{
		ICharacter* pEnemy = rtti_cast<ICharacter>(TGO::GetObject(m_dodgeCharacterID, false));
		if (pEnemy && m_pEnemySrcSequence != pEnemy->pState->GetCurrentSequence())
			ClearDodgeStatus();
	}

	if (m_pCharacter->IsAIControlled())
	{
		if (m_dDefensePending >= 0)
			AttemptAIDodge(m_dDefensePending);
		return;
	}

	for (int i = 0; i < m_dEntries.Length(); ++i)
	{
		if (ValidateDodgeEntry(m_dEntries[i]) && !m_dEntries[i]->commandScript.IsEmpty())
		{
			m_pCurrentDodge = m_dEntries[i];
			m_pCharacter->ExecuteScript(m_dEntries[i]->commandScript, 0.0f, 0);
		}
	}
}
















// Plays the dodge animation of the entry whose script is running, and the attacker's matching animation if the
// entry names one. Uses up the open dodge window.
void TAI::AcceptCurrentDodge() // FUNCTION: SHH 0x105d2ef0
{
	ASSERTMSG(m_dDefensePending > -1, "Somehow we're dodging off an invalid index. See Graeme.");
	if (m_pCurrentDodge)
	{
		scripting::TSequence* dodge = m_pCharacter->m_script->FindSequence(m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].dodgeSequence);
		ICharacter* attacker;

		ASSERTMSG(dodge != NULL, TErrorString("Cannot find dodge sequence %s", m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].dodgeSequence.ToCharPtr()));
		if (dodge)
		{
			unsigned char blend = m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].blend;
			unsigned char skip = m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].skip;
			float blendWeight = m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].blendWeight;
			m_pCharacter->m_script->ExecuteTransition(dodge, blend, skip, 0, 6, blendWeight, false, false);

			attacker = rtti_cast<ICharacter>(TGO::GetObject(m_dodgeCharacterID, false));
			if (attacker)
			{
				TIDString attackerSequence = m_pCurrentDodge->aiDefenseEntries[m_dDefensePending].attackerSequence;
				if (!attackerSequence.IsEmpty())
				{
					scripting::TSequence* atkSeq = attacker->m_script->FindSequence(attackerSequence);





					ASSERTMSG(atkSeq != NULL, TErrorString("Cannot find attacker sequence %s", attackerSequence.ToCharPtr()));
					attacker->m_script->ExecuteTransition(atkSeq, blend, skip, 0, 6, blendWeight, false, false);
				}
			}

			m_dEntries.Clear();
			m_pCurrentDodge = 0;
		}
	}
}
// Scales an accuracy value by the accuracy attribute of this character's AI.
void TAI::ModifyAccuracy(float& accuracy) // FUNCTION: SHH 0x105d3240
{
	accuracy *= m_pCharacter->GetAI()->GetAttributes()->Get_Accuracy();
}













// Returns whether the AI is holding down a command button.
bool TAI::IsButton(int button) const // FUNCTION: SHH 0x105d32a0
{
	ASSERTMSG(button >= 0 && button < COMMAND_COUNT, "Bad button");
	return m_buttonState[button];
}

// Makes the AI hold down a command button. Ignored while this AI or all AI is switched off.
void TAI::PressButton(int button) // FUNCTION: SHH 0x105d3350
{
	if (m_bDisabled || TGO::AIDisabled())
		return;

	GetBrain()->Set_LastStickPressTime(TAITools::GetElapsedTime());

	ASSERTMSG(button >= 0 && button < COMMAND_COUNT, "Bad button.");

	// A place for a breakpoint when the AI presses command 7 (COMMAND_STALK in the bind strings).
	if (button == 7)
	{
		int breakHere = 1;
	}

	m_buttonState[button] = true;
}
// Same as below, with the direction given as a vector.
void TAI::PressMovementSecondary(const TVector& v, float speed) // FUNCTION: SHH 0x105d3450
{
	PressMovementSecondary(v.x, v.z, speed);
}
// Points the AI's second stick in a world direction. The speed is ignored.
void TAI::PressMovementSecondary(float x, float z, float speed) // FUNCTION: SHH 0x105d3480
{
	TVector v;
	v.x = x;
	v.y = 0.0f;
	v.z = z;

	TVector out;
	Matrix3Transform(&out, &m_pCharacter->pScriptData->inverse_charMatrix, &v);

	out.x = MClamp(out.x, -1.0f, 1.0f);
	out.z = MClamp(out.z, -1.0f, 1.0f);

	m_controlSecX = out.x;
	m_controlSecZ = out.z;
}
// Sets the AI's second stick directly, relative to the character. Values are limited to -1 to 1.
void TAI::PressStickSecondary(float x, float z) // FUNCTION: SHH 0x105d35e0
{
	x = MClamp(x, -1.0f, 1.0f);
	z = MClamp(z, -1.0f, 1.0f);

	m_controlSecX = x;
	m_controlSecZ = z;
}



// Same as below, with the direction given as a vector. Its height is ignored.
void TAI::PressMovement(const TVector& v, float speed) // FUNCTION: SHH 0x105d36e0
{
	PressMovement(v.x, v.z, speed);
}



// Makes the AI walk in a world direction, with speed as the stick deflection. Also presses the closest of the
// forward, backward, left and right buttons, but none for a zero direction.
void TAI::PressMovement(float x, float z, float speed) // FUNCTION: SHH 0x105d3710
{
	TVector v;
	v.x = x;
	v.y = 0.0f;
	v.z = z;

	if (x != 0.0f || z != 0.0f)
	{
		v.Normalize();
		v *= speed;
	}

	TVector out;
	Matrix3Transform(&out, &m_pCharacter->pScriptData->inverse_charMatrix, &v);

	if (out.LengthSquared() > 0.0f)
	{
		if (MAbs(out.x) > MAbs(out.z))
		{
			if (out.x > 0.0f)
				PressButton(3);
			else
				PressButton(2);
		}
		else
		{
			if (out.z > 0.0f)
				PressButton(0);
			else
				PressButton(1);
		}
	}

	out.x = MClamp(out.x, -1.0f, 1.0f);
	out.z = MClamp(out.z, -1.0f, 1.0f);

	m_controlX = out.x;
	m_controlZ = out.z;
}














// Sets the AI's movement stick directly, relative to the character, and presses the closest direction button. A
// centered stick also presses backward, so don't pass 0, 0.
void TAI::PressStick(float x, float z) // FUNCTION: SHH 0x105d39a0
{
	x = MClamp(x, -1.0f, 1.0f);
	z = MClamp(z, -1.0f, 1.0f);

	if (MAbs(x) > MAbs(z))
	{
		if (x > 0.0f)
			PressButton(3);
		else
			PressButton(2);
	}
	else
	{
		if (z > 0.0f)
			PressButton(0);
		else
			PressButton(1);
	}

	m_controlX = x;
	m_controlZ = z;
}
// Lets go of all buttons and sticks and makes the character's current facing the intended one.
void TAI::ClearControls() // FUNCTION: SHH 0x105d3b60
{
	for (int i = 0; i < COMMAND_COUNT; ++i)
		m_buttonState[i] = false;

	m_controlX = 0.0f;
	m_controlZ = 0.0f;
	m_controlSecX = 0.0f;
	m_controlSecZ = 0.0f;

	if (m_pCharacter)
		m_pCharacter->m_intendedFacingDir = m_pCharacter->Mtx_GetWorld().rz;
}
// Registers a living character with the AI manager when it stops being ghosted, if it isn't yet.
void TAI::Event_UnGhost() // FUNCTION: SHH 0x105d3c30
{
	if (!m_bRegistered && !TAITools::CharacterIsDead(m_pCharacter))
	{
		TAIMgr::RegisterAI(this);
		m_bRegistered = true;
	}
}









// Cleans up after a deleted character as for a dead one and takes it out of the AI manager.
void TAI::Event_Delete() // FUNCTION: SHH 0x105d3c80
{
	TAITools::HandleDeadAI(this, false);
	if (m_bRegistered)
	{
		TAIMgr::UnregisterAI(this);
		m_bRegistered = false;
	}
}
// The base AI has no settings to expose.
inline void TAI::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105d64d0
{
}
// Forgets known paths and all tasks after a teleport, and has path, plan and target chosen again.
void TAI::Event_Teleport() // FUNCTION: SHH 0x105d3cc0
{
	if (GetPathKnowledgeMgr())
		GetPathKnowledgeMgr()->ClearPathKnowledge();

	if (m_pWorkingMemory)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		m_pWorkingMemory->ClearWMFacts(factQuery);

		GetBrain()->Set_InvalidatePath(true);
		GetBrain()->Set_InvalidatePlan(true);
		GetBrain()->Set_InvalidateTarget(true);

		if (m_pCharacter->m_pNavMeshBlocker)
			m_pCharacter->m_pNavMeshBlocker->Tick(m_pCharacter);

		UpdateNavMeshPoly();
	}
}
// Reports damage from an attacker as an AI stimulus and makes the next sense update happen at once.
void TAI::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x105d3e20
{
	IObject* pAttacker = params.m_pAttacker;
	if (!pAttacker)
		return;

	TAIStimulusRecordCreateStruct damageDesc(STIMTYPE_DamageBullet, GetPosition(), m_pCharacter->id);
	damageDesc.m_eDamageType = DAMAGETYPE_Character;
	damageDesc.m_fDamageAmount = 0.0f;
	if (params.m_pDamage)
		damageDesc.m_fDamageAmount = params.m_pDamage->damage;

	if (pAttacker)
	{
		int nAttackerID = pAttacker->GetID();
		IWeapon* pWeapon = rtti_cast<IWeapon>(pAttacker);
		if (pWeapon)
			nAttackerID = pWeapon->GetOwnerID();

		damageDesc.m_vDamageDir = pAttacker->Mtx_GetPosition() - m_pCharacter->Mtx_GetPosition();
		damageDesc.m_hStimulusTarget = nAttackerID;
		damageDesc.m_hStimulusSource = TAITools::GetAIObjectID(this);
	}

	TAIMgr::GetStimulusMgr()->RegisterStimulus(damageDesc);
	m_fNextSenseUpdate = 0.0f;
}
// Drops the queued transition and the planned attack when a fully committed animation begins.
void TAI::InformEnteringSequence(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x105d3fc0
{
	bool bWasCommitted = m_pLastSequence ? m_pLastSequence->IsDefaultSequenceCategory(_sqcat_fullycommitted) : 0;
	bool bIsCommitted = pSequence ? pSequence->IsDefaultSequenceCategory(_sqcat_fullycommitted) : 0;
	m_pLastSequence = pSequence;

	if (GetAttackMgr() && m_pCharacter && m_pCharacter->pState && !bWasCommitted && bIsCommitted)
	{
		m_pCharacter->pState->ClearBufferedTrans();
		GetAttackMgr()->ClearAttack();
	}
}
// Lists the AI's state for the debug display: enemy, cinematic lock, stick values and pressed buttons.
void TAI::DebugGetInfo(TArray<TString>& dList) // FUNCTION: SHH 0x105d40a0
{
	if (m_bDisabled)
		dList.Add("AI Disabled For This Character");
	dList.Add(TString("Enemy visible: %s", Enemy() ? "TRUE" : "FALSE"));
	if (m_pCharacter->IsAICinematicDisabled())
	{
		if (m_pCharacter->m_pCinematics)
		{
			if (m_pCharacter->IsAIGotoAllowed())
				dList.Add(TString("While cinematic plays(%.1f/%.1f) AI is disabled, except gotos.", m_pCharacter->m_pCinematics->GetTime(), m_pCharacter->m_pCinematics->GetCurrentCinematic()->GetLastEventTime()));
			else
				dList.Add(TString("While cinematic plays(%.1f/%.1f) AI is disabled, including gotos.", m_pCharacter->m_pCinematics->GetTime(), m_pCharacter->m_pCinematics->GetCurrentCinematic()->GetLastEventTime()));
		}
		else
		{
			if (m_pCharacter->IsAIGotoAllowed())
				dList.Add(TString("While cinematic plays AI is disabled, except gotos."));
			else
				dList.Add(TString("While cinematic plays AI is disabled, including gotos."));
		}
	}
	dList.Add("");
	dList.Add(TString("Control ( X %.2f ) ( Z %.2f )", m_controlX, m_controlZ));
	dList.Add(TString("Control Angle %.2f", m_pCharacter->pState->pLocals->replicatedControls.ctrlAngle));
	for (int i = 0; i < COMMAND_COUNT; ++i)
	{
		if (m_buttonState[i])
		{
			switch (i)
			{
			case 7: dList.Add(TString("Button: %s", "STALK")); break;
			case 6: dList.Add(TString("Button: %s", "JUMP")); break;
			case 4: dList.Add(TString("Button: %s", "PUNCH")); break;
			case 0: dList.Add(TString("Button: %s", "FORWARD")); break;
			case 1: dList.Add(TString("Button: %s", "BACKWARD")); break;
			case 2: dList.Add(TString("Button: %s", "LEFT")); break;
			case 3: dList.Add(TString("Button: %s", "RIGHT")); break;
			case 5: dList.Add(TString("Button: %s", "KICK")); break;
			case 9: dList.Add(TString("Button: %s", "USE")); break;
			default: dList.Add(TString("Button: Unknown index %i", i)); break;
			}
		}
	}
	dList.Add("");
}
// Returns true if the enemy is dead, knocked down, grappled by another or reeling from another's hit.
bool TAI::IsEnemyDown() const // FUNCTION: SHH 0x105d4870
{
	ICharacter* pEnemy = Enemy();
	if (!pEnemy)
		return false;

	if (pEnemy->m_health.isDead)
		return true;

	if (Enemy()->pScriptData->m_grappleManager->IsFollower())
		return !Enemy()->pScriptData->m_grappleManager->IsPartner(m_pCharacter->GetID());

	if (IsEnemySequenceCat(_sqcat_reaction) && Enemy()->DLG.m_lastHitBy != m_pCharacter->GetID())
		return true;

	return IsEnemySequenceCat(_sqcat_knockdown, _sqcat_knockedfacedown);
}
// Returns the character that the AI is targeting, or null.
ICharacter* TAI::Enemy() const // FUNCTION: SHH 0x105d49a0
{
	return TAITools::FastCharacterCast(GetBrain()->Get_TargetObject());
}
// Returns the character that the AI targeted before the current one, or null.
ICharacter* TAI::LastEnemy() const // FUNCTION: SHH 0x105d49d0
{
	return TAITools::FastCharacterCast(GetBrain()->Get_PreviousTargetObject());
}





























































// Returns whether no scenery, blocker or dynamic object is in the straight way to target; characters don't
// count. With bCheckGround, there must also be ground within reach below it, so that nobody steps off a ledge.
bool TAI::IsMoveSafe(const TVector& target, bool bCheckGround, float radiusOfCheck) const // FUNCTION: SHH 0x105d4a00
{
	TVector start = m_pCharacter->Mtx_GetPosition();
	TVector finish = target;
	m_orientationPlane.ProjectPoint(finish);
	TVector vUp = TVector(m_orientationPlane.n * (radiusOfCheck + 16.0f));
	start += vUp;
	finish += vUp;
	TCollision coll;





	ASSERTMSG((start).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (start).x, (start).y, (start).z, __LINE__, __FILE__));
	ASSERTMSG((finish).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (finish).x, (finish).y, (finish).z, __LINE__, __FILE__));
	if (TGO::TestCollision_LineTrace(coll, start, finish, radiusOfCheck, GetCollisionFlags(true), 0, 0))
		return false;
	if (bCheckGround)
	{
		coll.Reset();
		if (!TGO::TestCollision_LineTrace(coll, finish, finish - TVector(m_orientationPlane.n * 72.0f), 0.0f, GetCollisionFlags(true), 0, 0))
			return false;
	}
	return true;
}


















// Returns whether the enemy's current animation belongs to one of the categories in the set.
bool TAI::IsEnemySequenceCat(const TBitField<96>& seq) const // FUNCTION: SHH 0x105d5070
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq))
		return true;
	return false;
}
// Returns whether the enemy's current animation belongs to a category.
bool TAI::IsEnemySequenceCat(unsigned int seq) const // FUNCTION: SHH 0x105d50f0
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq))
		return true;
	return false;
}
// Returns whether the enemy's current animation belongs to either of two categories.
bool TAI::IsEnemySequenceCat(unsigned int seq, unsigned int seq2) const // FUNCTION: SHH 0x105d5140
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq, seq2))
		return true;
	return false;
}
// Returns whether the enemy's current animation belongs to any of three categories.
bool TAI::IsEnemySequenceCat(unsigned int seq, unsigned int seq2, unsigned int seq3) const // FUNCTION: SHH 0x105d51c0
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq, seq2, seq3))
		return true;
	return false;
}
// Returns whether the enemy's current animation belongs to any of four categories.
bool TAI::IsEnemySequenceCat(unsigned int seq, unsigned int seq2, unsigned int seq3, unsigned int seq4) const // FUNCTION: SHH 0x105d5210
{
	ICharacter* pEnemy = Enemy();
	if (pEnemy && pEnemy->pState->IsCurCategory(seq, seq2, seq3, seq4))
		return true;
	return false;
}
















































struct TAIStateBase;
struct TDodgeEntry;

// FUNCTION: SHH 0x105d6590 ??0?$TArray@PAUTAIStateBase@@@@QAE@XZ




// FUNCTION: SHH 0x105d6610 ??1?$TArray@PAUTAIStateBase@@@@UAE@XZ
// FUNCTION: SHH 0x105d6700 ?OnHeapSwitch@?$TArray@PAUTAIStateBase@@@@UAEXXZ
// FUNCTION: SHH 0x105d6740 ?OnHeapReset@?$TArray@PAUTAIStateBase@@@@UAEXXZ
// FUNCTION: SHH 0x105d6d20 ??0?$TArray@PAUTDodgeEntry@@@@QAE@XZ
// FUNCTION: SHH 0x105d6da0 ??1?$TArray@PAUTDodgeEntry@@@@UAE@XZ
// FUNCTION: SHH 0x105d6e90 ?Clear@?$TArray@PAUTDodgeEntry@@@@QAEXXZ
// FUNCTION: SHH 0x105d6f10 ?OnHeapSwitch@?$TArray@PAUTDodgeEntry@@@@UAEXXZ
// FUNCTION: SHH 0x105d6f50 ?OnHeapReset@?$TArray@PAUTDodgeEntry@@@@UAEXXZ
// FUNCTION: SHH 0x105d7010 ?Add@?$TArray@PAUTDodgeEntry@@@@QAEHABQAUTDodgeEntry@@@Z
// FUNCTION: SHH 0x105d7170 ??_G?$TArray@PAUTAIStateBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105d7230 ??_E?$TArray@PAUTDodgeEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105d73c0 ?At@?$TArray@PAUTDodgeEntry@@@@QAEAAPAUTDodgeEntry@@H@Z
// FUNCTION: SHH 0x105d74b0 ?Expand@?$TArray@PAUTDodgeEntry@@@@AAEXH@Z
// FUNCTION: SHH 0x105d7550 ?MoveToNewBuffer@?$TArray@PAUTDodgeEntry@@@@AAEXXZ
// FUNCTION: SHH 0x105d7600 ?SetAllocLength@?$TArray@PAUTDodgeEntry@@@@QAEXH@Z
// FUNCTION: SHH 0x105d77b0 ?Allocate@?$TArray@PAUTDodgeEntry@@@@CAPAPAUTDodgeEntry@@H@Z
// FUNCTION: SHH 0x105d7800 ?Erase@?$TArray@PAUTDodgeEntry@@@@QAEXPAPAUTDodgeEntry@@0@Z


















// FUNCTION: SHH 0x105d6a90 ??0?$TArray@UTAICounterRule@@@@QAE@XZ

// FUNCTION: SHH 0x105d6b10 ??1?$TArray@UTAICounterRule@@@@UAE@XZ

// FUNCTION: SHH 0x105d6c10 ?OnHeapSwitch@?$TArray@UTAICounterRule@@@@UAEXXZ

// FUNCTION: SHH 0x105d6c50 ?OnHeapReset@?$TArray@UTAICounterRule@@@@UAEXXZ

// FUNCTION: SHH 0x105d71f0 ??_G?$TArray@UTAICounterRule@@@@UAEPAXI@Z

// FUNCTION: SHH 0x105d6800 ??0?$TArray@USequenceWithChance@TAI@@@@QAE@XZ

// FUNCTION: SHH 0x105d6880 ??1?$TArray@USequenceWithChance@TAI@@@@UAE@XZ

// FUNCTION: SHH 0x105d6980 ?OnHeapSwitch@?$TArray@USequenceWithChance@TAI@@@@UAEXXZ

// FUNCTION: SHH 0x105d69c0 ?OnHeapReset@?$TArray@USequenceWithChance@TAI@@@@UAEXXZ

// FUNCTION: SHH 0x105d71b0 ??_G?$TArray@USequenceWithChance@TAI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105d7270 ?At@?$TArray@USequenceWithChance@TAI@@@@QAEAAUSequenceWithChance@TAI@@H@Z

// FUNCTION: SHH 0x105d7360 ??$Destroy@PAUSequenceWithChance@TAI@@@opt@@YAXPAUSequenceWithChance@TAI@@0@Z

// FUNCTION: SHH 0x105d64e0 ?IsCurCategory@TCharState@@QBE_NIIII@Z
