#ifndef GATTACKCOLLISION_H
#define GATTACKCOLLISION_H
#include "VariableOperationNames.h"
#include "StdDynArray.h"
#include "StdString.h"
#include "StdMathVector.h"

struct IObject;
struct ICharacter;
struct TReactionGenericTable;
struct TRegisterCapsule;
namespace scripting { struct TSequence; }
// The pair of capsules that touched in a hit: one of the attacker, one of the defender.
struct TAttackCollisionBoneData
{
	TRegisterCapsule* m_pAttackerCapsule;
	TRegisterCapsule* m_pDefenderCapsule;

	TAttackCollisionBoneData()
	{
		m_pDefenderCapsule = 0;
		m_pAttackerCapsule = 0;
	}

	void Set(TRegisterCapsule* pAttacker, TRegisterCapsule* pDefender)
	{
		m_pAttackerCapsule = pAttacker;
		m_pDefenderCapsule = pDefender;
	}
};
// Everything known about one hit: who hit whom, where and how fast, the damage, and the reaction tables to use.
struct TAttackCollision // FUNCTION: SHH 0x1021b920
{
	IObject* m_pAttacker;
	ICharacter* m_pAttackerCharacter;
	ICharacter* m_pDefender;
	TArray<TString> m_dReactionEntryNames;
	TString m_forceReactionName;
	const scripting::TSequence* m_pAttackSequence;
	TReactionGenericTable* m_pSpecialReactionTable;
	TString m_attackerLabel;
	TReactionGenericTable* m_pUseWeaponTable;
	TReactionGenericTable* m_pUseGrappleTable;
	TVector m_attackerWorldPoint;
	TVector m_attackerWorldVelocity;
	TAttackCollisionBoneData m_boneData;
	int m_attackPowerLevel;
	int m_attackRankFlags;
	unsigned int m_damageType;
	float m_damageOverride;
	bool m_haltTargetVelocity;
	unsigned int m_reactionPosition;
	// Starts with no attacker, defender or reaction tables. By default the hit stops the target's movement.
	TAttackCollision() // FUNCTION: SHH 0x1021b7e0
	{
		m_pSpecialReactionTable = 0;
		m_attackPowerLevel = 0;
		m_attackRankFlags = 0;
		m_pAttackerCharacter = 0;
		m_pAttacker = 0;
		m_pUseGrappleTable = 0;
		m_pDefender = 0;
		m_pAttackSequence = 0;
		m_damageOverride = 0.0f;
		m_haltTargetVelocity = true;
		m_pUseWeaponTable = 0;
	}
};

#endif
