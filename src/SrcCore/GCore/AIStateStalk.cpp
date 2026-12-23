#include "RenderAPI.h"
#include "AIStateStalk.h"
#include "AITools.h"
#include "AI.h"
#include "StdMem_Track.h"
#include <float.h>
#include "AIAttackMgr.h"
#include "ICharacter.h"
#include "GObjects/GO.h"
#include "AIAttributes.h"































// Starts without limits on the stalking distance; the action that uses the state sets the inner and outer
// radius.
TAIStateStalk::TAIStateStalk() // FUNCTION: SHH 0x106d84c0
	: m_fNextMotionChangeTime(0.0f), m_fApproachAggression(1.0f), m_fInnerRadius(0.0f), m_fOuterRadius(FLT_MAX) {

}
// Has nothing to release beyond the members.
TAIStateStalk::~TAIStateStalk() // FUNCTION: SHH 0x106d8520
{
}








// Attaches the state to an AI, resets the stalking distances and makes the AI leave the hint it is using.
bool TAIStateStalk::Initialize(TAI* pAI) // FUNCTION: SHH 0x106d8580
{
	if (!Parent::Initialize(pAI))
		return false;



	m_fApproachAggression = 1.0f;
	m_fInnerRadius = 0.0f;
	m_fOuterRadius = FLT_MAX;
	m_fNextMotionChangeTime = 0.0f;

	m_vRelativeStalkPos = TVector(10000.0f, 10000.0f, 10000.0f);

	NotifyHintOfDeparture();

	return true;
}








// Ends the stalking and frees the attack zone that the AI held around its target.
void TAIStateStalk::Uninitialize() // FUNCTION: SHH 0x106d8650
{
	m_pAI->GetBrain()->Set_StalkMode(STALK_None);

	EAIAttackQuadrant occupiedQuadrant = TAITools::GetOccupiedQuadrant(TAITools::GetAIObjectID(m_pAI), m_pAI->GetBrain()->Get_TargetObject());


	TAI* pTargetAI = TAITools::GetCharacterAI(m_pAI->GetBrain()->Get_TargetObject());

	if (occupiedQuadrant != QUADRANT_INVALID)
	{
		pTargetAI->GetBrain()->Set_AttackZoneTarget(occupiedQuadrant, 0);
	}
	Parent::Uninitialize();
}








// Stalks a character by attack zones, and any other target by distance alone.
void TAIStateStalk::Update() // FUNCTION: SHH 0x106d8700
{
	if (m_pAI->GetBrain()->Get_TargetType() == TARGET_Character)
		UpdateQuadrantStalk();
	else
		UpdateNormal();


}










// Creates a new stalk state; the radii of this one are not copied.
TAIStateBase* TAIStateStalk::Clone() // FUNCTION: SHH 0x106d8740
{

	TAIStateStalk* pState = new TAIStateStalk;
	return pState;
}








// Moves the AI around its target without regard to attack zones, until the state is complete.
void TAIStateStalk::UpdateNormal() // FUNCTION: SHH 0x106d87c0
{
	if (m_eStateStatus != STATESTATUS_Complete)
		StalkObject();
}









// Makes sure the AI holds an attack zone around its target and moves it towards that zone. Does nothing if the
// target has no AI.
void TAIStateStalk::UpdateQuadrantStalk() // FUNCTION: SHH 0x106d87e0
{
	TAI* pTargetAI = TAITools::GetCharacterAI(m_pAI->GetBrain()->Get_TargetObject());
	if (!pTargetAI)
		return;



	if (m_eStateStatus != STATESTATUS_Complete)
	{
		EvaluateStalkZone(m_pAI);
		StalkToQuadrant();
	}
}








// Looks for an attack zone if the AI doesn't already hold the one it is nearest to. Zones are the sectors
// around a target that attackers share out among themselves, one AI each.
void TAIStateStalk::EvaluateStalkZone(TAI* pAI) // FUNCTION: SHH 0x106d8840
{
	TAI* pTargetAI = TAITools::GetCharacterAI(pAI->GetBrain()->Get_TargetObject());

	if (pTargetAI)
	{
		float fRadius = pAI->GetAttributes()->Get_OuterAttackZoneRadius();
		TVector vMyPos = pAI->m_pCharacter->Mtx_GetPosition();
		TVector vTargetPos = pAI->GetBrain()->Get_TargetPosition();

		int nMyID = TAITools::GetAIObjectID(pAI);
		EAIAttackQuadrant quadrant = TAITools::GetNearestQuadrant(nMyID, pAI->GetBrain()->Get_TargetObject());

		// Every target has a nearest quadrant.
		ASSERT(quadrant != QUADRANT_INVALID);

		// Claim a new zone unless this AI already holds the nearest one.

		if (pTargetAI->GetBrain()->Get_AttackZoneTarget(quadrant) != nMyID)
		{
			SelectStalkZone(pAI, pTargetAI, quadrant);
		}
	}
}







// Claims the zone set as preferred in the AI's brain, if it is free and the AI can walk straight to it. Returns
// false if it got no zone, which is always the case because nothing sets a preferred zone.
bool TAIStateStalk::SelectUserPreferredStalkZone(TAI* pAI, TAI* pTargetAI) // FUNCTION: SHH 0x106d89e0
{
	EAIAttackQuadrant ePreferredQuadrant = pAI->GetBrain()->Get_PreferredStalkQuadrant();

	if (ePreferredQuadrant != QUADRANT_INVALID)
	{
		if (pTargetAI->GetBrain()->Get_AttackZoneTarget(ePreferredQuadrant) == 0)
		{
			int nTargetID = TAITools::GetAIObjectID(pTargetAI);

			const TVector& vTargetPos = pTargetAI->m_pCharacter->Mtx_GetPosition();

			if (IsStalkDirectionValid(vTargetPos, TAITools::GetQuadrantFacing(nTargetID, ePreferredQuadrant), 18.0f, m_fOuterRadius))
			{
				pTargetAI->GetBrain()->Set_AttackZoneTarget(ePreferredQuadrant, TAITools::GetAIObjectID(pAI));

				return true;
			}
		}
	}

	return false;
}






// Claims an attack zone around the target for the AI. A preferred zone in its brain would come first. Next, it
// takes the nearest zone from an AI that now stands closer to a different one. Otherwise it goes through the
// zones in order and keeps its own, or takes the first free one it can walk to.
void TAIStateStalk::SelectStalkZone(TAI* pAI, TAI* pTargetAI, EAIAttackQuadrant preferredQuadrant) // FUNCTION: SHH 0x106d8ae0
{
	int nMyID = TAITools::GetAIObjectID(pAI);
	int nOccupant = pTargetAI->GetBrain()->Get_AttackZoneTarget(preferredQuadrant);

	EAIAttackQuadrant nearestQuadrant = TAITools::GetNearestQuadrant(nOccupant, pAI->GetBrain()->Get_TargetObject());
	EAIAttackQuadrant occupiedQuadrant = TAITools::GetOccupiedQuadrant(nMyID, TAITools::GetAIObjectID(pTargetAI));

	// A zone the script asked for wins over every other choice.
	if (!SelectUserPreferredStalkZone(pAI, pTargetAI))
	{
		// The preferred zone is taken over when its holder is nearer another one.
		if (preferredQuadrant != nearestQuadrant && nOccupant != 0 && nearestQuadrant != QUADRANT_INVALID)
		{
			if (occupiedQuadrant != QUADRANT_INVALID)
			{
				pTargetAI->GetBrain()->Set_AttackZoneTarget(occupiedQuadrant, 0);
			}
			pTargetAI->GetBrain()->Set_AttackZoneTarget(preferredQuadrant, nMyID);
		}
		else
		{
			// Otherwise take the first free zone that has room to stalk in.
			for (int i = 0; i < QUADRANT_Count; i++)
			{
				EAIAttackQuadrant quadrant = (EAIAttackQuadrant)i;
				nOccupant = pTargetAI->GetBrain()->Get_AttackZoneTarget(quadrant);
				if (nOccupant == nMyID)
				{
					return;
				}
				else if (nOccupant == 0 || TAITools::ObjectIsDead(nOccupant))
				{
					int nTargetID = TAITools::GetAIObjectID(pTargetAI);
					const TVector& vTargetPos = pTargetAI->m_pCharacter->Mtx_GetPosition();
					if (IsStalkDirectionValid(vTargetPos, TAITools::GetQuadrantFacing(nTargetID, quadrant), 18.0f, m_fOuterRadius))
					{
						if (occupiedQuadrant != QUADRANT_INVALID)
						{
							pTargetAI->GetBrain()->Set_AttackZoneTarget(occupiedQuadrant, 0);
						}
						pTargetAI->GetBrain()->Set_AttackZoneTarget(quadrant, nMyID);
						return;
					}
					else
					{
						pTargetAI->GetBrain()->Set_AttackZoneTarget(quadrant, 0);
					}
				}
			}
		}
	}


}







// Returns the world direction for a stalking move: towards or away from the target, or to the AI's own right or
// left. Without a target, "approach" and "retreat" mean the AI's own forward and backward. Asserts for the idle
// modes.
TVector TAIStateStalk::GetStalkModeDirection(EAIStalkMode dir) // FUNCTION: SHH 0x106d8d30
{
	unsigned int hTarget = m_pAI->GetBrain()->Get_TargetObject();
	TVector vTargetPos;
	bool bHasTarget = TAITools::GetObjectPosition(hTarget, vTargetPos);

	switch (dir)
	{
	case STALK_Approach:
		return bHasTarget ? (vTargetPos - m_pAI->GetPosition()).Normal() : m_pAI->m_pCharacter->Mtx_GetWorld().rz;

	case STALK_Retreat:
		return bHasTarget ? (m_pAI->GetPosition() - vTargetPos).Normal() : -m_pAI->m_pCharacter->Mtx_GetWorld().rz;

	case STALK_Right:
		return m_pAI->m_pCharacter->Mtx_GetWorld().rx;

	case STALK_Left:
		return -m_pAI->m_pCharacter->Mtx_GetWorld().rx;

	default:
		ASSERTMSG(0, "Invalid stalk mode!");
	}
	return TVector(0.0f, 0.0f, 0.0f);
}








// Sets the AI's stalk mode to the wanted direction if the way is clear for fDistance. If it is blocked, a
// sideways move switches to the other side and a retreat to a sideways move; otherwise the AI stands idle.
void TAIStateStalk::StalkAttemptMove(EAIStalkMode dir, float fDistance, float fVertOffset) // FUNCTION: SHH 0x106d9260
{

	// A blocked move falls back to the opposite side, then to standing still.
	EAIStalkMode eNewMode = dir;
	if (dir != STALK_Idle && dir != STALK_None)
	{
		ICharacter* pCharacter = m_pAI->m_pCharacter;
		TVector direction = GetStalkModeDirection(dir);
		if (!IsStalkDirectionValid(m_pAI->m_pCharacter->Mtx_GetPosition(), direction, fVertOffset, fDistance))
		{
			if (dir == STALK_Right || dir == STALK_Left)
			{
				if (!IsStalkDirectionValid(m_pAI->m_pCharacter->Mtx_GetPosition(), -direction, fVertOffset, fDistance))
				{
					eNewMode = STALK_Idle;
				}
				else
				{
					eNewMode = (dir == STALK_Right) ? STALK_Left : STALK_Right;
				}
			}
			else if (dir == STALK_Retreat)
			{
				TVector right = GetStalkModeDirection(STALK_Right);
				if (!IsStalkDirectionValid(m_pAI->m_pCharacter->Mtx_GetPosition(), right, fVertOffset, fDistance))
				{
					if (!IsStalkDirectionValid(m_pAI->m_pCharacter->Mtx_GetPosition(), -right, fVertOffset, fDistance))
					{
						eNewMode = STALK_Idle;
					}
					else
					{
						eNewMode = STALK_Left;
					}
				}
				else
				{
					eNewMode = STALK_Right;
				}
			}
			else
			{
				eNewMode = STALK_Idle;
			}
		}
	}



	m_pAI->GetBrain()->Set_StalkMode(eNewMode);
}







// Chooses the next move while attack zones matter. The order is: circle to the AI's own zone, get into range
// for the attack it has in mind, stay between the inner and outer radius, or else a random move.
void TAIStateStalk::StalkToQuadrant() // FUNCTION: SHH 0x106d9570
{







	EAIStalkMode eStalkMode = m_pAI->GetBrain()->Get_StalkMode();

	if (!SelectDir_QuadrantStalk(eStalkMode) && !SelectDir_Attacking(eStalkMode) && !SelectDir_RadiusLimits(eStalkMode))
	{
		SelectDir_IdleMovement(eStalkMode);
	}





	StalkAttemptMove(eStalkMode, 24.0f, 18.0f);
}








// Chooses the next move without attack zones: get into range for the attack the AI has in mind, stay between
// the inner and outer radius, or else a random move.
void TAIStateStalk::StalkObject() // FUNCTION: SHH 0x106d9600
{





	EAIStalkMode eStalkMode = m_pAI->GetBrain()->Get_StalkMode();

	if (!SelectDir_Attacking(eStalkMode) && !SelectDir_RadiusLimits(eStalkMode))
	{
		SelectDir_IdleMovement(eStalkMode);
	}


	StalkAttemptMove(eStalkMode, 24.0f, 18.0f);
}







// Chooses to circle left or right until the AI stands in the attack zone it holds. Returns false if it is
// already there, holds no zone, ignores zones or is outside the stalking distances.
bool TAIStateStalk::SelectDir_QuadrantStalk(EAIStalkMode& eStalkMode) // FUNCTION: SHH 0x106d9680
{
	if (m_pAI->GetBrain()->Get_IgnoreQuadrantToAttack())
	{
		return false;
	}

	EAIAttackQuadrant quadrant = TAITools::GetOccupiedQuadrant(TAITools::GetAIObjectID(m_pAI), m_pAI->GetBrain()->Get_TargetObject());

	if (quadrant != QUADRANT_INVALID)
	{
		IObject* pTarget = TGO::GetObject(m_pAI->GetBrain()->Get_TargetObject(), false);
		ASSERT(pTarget);

		TVector quadrantFacing = TAITools::GetQuadrantFacing(m_pAI->GetBrain()->Get_TargetObject(), quadrant);
		TVector delta = m_pAI->GetPosition() - pTarget->Mtx_GetPosition();
		TVector vStalkPos = quadrantFacing * m_fOuterRadius + m_pAI->GetPosition();

		m_pAI->GetOrientationPlane().ProjectVector(delta, delta);
		delta.Normalize();
		// Circle toward the held quadrant until this AI stands in it, inside the stalk ring.
		if ((quadrantFacing ^ delta) < 0.95f && m_pAI->GetBrain()->Get_DistanceToEnemy() > m_fInnerRadius && m_pAI->GetBrain()->Get_DistanceToEnemy() < m_fOuterRadius)
		{
			TVector cross = quadrantFacing % delta;

			// The side of the turn follows the sign of the cross product along the up axis.



			if ((cross ^ TVector(m_pAI->GetOrientationPlane().n)) > 0.0f)
			{
				eStalkMode = STALK_Right;
				return true;
			}
			else
			{
				eStalkMode = STALK_Left;
				return true;
			}
		}
	}


	return false;
}







// Chooses to retreat when the AI is inside the inner radius and to approach when it is outside the outer one.
// Returns false if the distance is fine.
bool TAIStateStalk::SelectDir_RadiusLimits(EAIStalkMode& eStalkMode) // FUNCTION: SHH 0x106d99c0
{


	if (m_pAI->GetBrain()->Get_DistanceToEnemy() < m_fInnerRadius)
	{
		eStalkMode = STALK_Retreat;
		return true;
	}
	else if (m_pAI->GetBrain()->Get_DistanceToEnemy() > m_fOuterRadius)
	{
		eStalkMode = STALK_Approach;
		return true;
	}

	return false;
}






// Picks a random new move every few seconds: stand idle, approach or retreat, with chances from the AI's
// attributes. An AI that ignores attack zones may also circle instead of retreating. Returns false if it isn't
// time yet, which keeps the current move.
bool TAIStateStalk::SelectDir_IdleMovement(EAIStalkMode& eStalkMode) // FUNCTION: SHH 0x106d9a50
{
	// Every few seconds the stalker picks a new motion.

	if (TAITools::GetElapsedTime() >= m_fNextMotionChangeTime)
	{
		float fMinTime = m_pAI->GetAttributes()->Get_StalkMotionChangeTimeMin();
		float fMaxTime = m_pAI->GetAttributes()->Get_StalkMotionChangeTimeMax();
		m_fNextMotionChangeTime = TAITools::GetElapsedTime() + TGO::RandInRange(fMinTime, fMaxTime);

		// A stalker that can attack in melee uses its own idle chance.

		float fIdleChance;

		if (m_pAI->GetBrain()->Get_CanAttackMelee())
		{
			fIdleChance = m_pAI->GetAttributes()->Get_StalkAttackIdlePercentage();
		}
		else
		{
			fIdleChance = m_pAI->GetAttributes()->Get_StalkIdlePercentage();
		}

		if (fIdleChance > TGO::Rand(1.0f))
		{
			eStalkMode = STALK_Idle;
			return true;
		}
		else if (m_pAI->GetAttributes()->Get_EncroachmentAggression() > TGO::Rand(1.0f))
		{
			eStalkMode = STALK_Approach;
			return true;
		}
		else
		{
			// Otherwise back off, or circle when the attack quadrant does not matter.

			eStalkMode = STALK_Retreat;

			if (m_pAI->GetBrain()->Get_IgnoreQuadrantToAttack())
			{
				EAIStalkMode aModes[3] = { STALK_Left, STALK_Right, STALK_Retreat };
				eStalkMode = aModes[TGO::RandInt(3)];
			}

			return true;
		}
	}

	return false;
}








// Chooses to approach or retreat to get into range for the planned or selected attack. Returns false if there
// is no such attack, it has no range limits or the AI is already in range.
bool TAIStateStalk::SelectDir_Attacking(EAIStalkMode& eStalkMode) // FUNCTION: SHH 0x106d9c00
{


	// Only an attack in hand gives a range to keep.

	if (m_pAI->GetAttackMgr()->GetPlannedAttack() || m_pAI->GetAttackMgr()->GetSelectedAttack())
	{

		float fRangeMin = m_pAI->GetAttackMgr()->GetAttackRangeMin();
		float fRangeMax = m_pAI->GetAttackMgr()->GetAttackRangeMax();

		if (fRangeMin == 0.0 && fRangeMax == 0.0)
		{
			return false;
		}
		float fDistance = m_pAI->GetBrain()->Get_DistanceToEnemy();

		if (fDistance < fRangeMin)
		{
			eStalkMode = STALK_Retreat;
			return true;
		}
		else if (fDistance > fRangeMax)
		{
			eStalkMode = STALK_Approach;
			return true;
		}
	}
	return false;
}







// Returns true if the AI can walk straight to the point that lies length units from origin in direction dir.
// The test starts at the AI's own position, not at origin.
bool TAIStateStalk::IsStalkDirectionValid(const TVector& origin, const TVector& dir, float height, float length) // FUNCTION: SHH 0x106d9d00
{

	TVector dest = origin + dir * length;

	dest += TVector(m_pAI->GetOrientationPlane().n * height);

	if (!m_pAI->IsWalkable(dest, 0, true, 0.0f))
		return false;
	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106da430 ??_GTAIStateStalk@@UAEPAXI@Z
