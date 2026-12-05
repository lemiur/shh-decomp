#include "AIStateStalk.h"
#include "AITools.h"
#include "AI.h"
#include "StdMem_Track.h"
#include <float.h>
#include "AIAttackMgr.h"
#include "GObjects/ICharacter.h"
#include "GObjects/GO.h"
#include "AIAttributes.h"


































TAIStateStalk::TAIStateStalk() // FUNCTION: SHH 0x106d84c0
	: m_fNextMotionChangeTime(0.0f), m_fApproachAggression(1.0f), m_fInnerRadius(0.0f), m_fOuterRadius(FLT_MAX) {

}

TAIStateStalk::~TAIStateStalk() // FUNCTION: SHH 0x106d8520
{
}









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









void TAIStateStalk::Update() // FUNCTION: SHH 0x106d8700
{
	if (m_pAI->GetBrain()->Get_TargetType() == TARGET_Character)
		UpdateQuadrantStalk();
	else
		UpdateNormal();


}











TAIStateBase* TAIStateStalk::Clone() // FUNCTION: SHH 0x106d8740
{

	TAIStateStalk* pState = new TAIStateStalk;
	return pState;
}









void TAIStateStalk::UpdateNormal() // FUNCTION: SHH 0x106d87c0
{
	if (m_eStateStatus != STATESTATUS_Complete)
		StalkObject();
}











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










TVector TAIStateStalk::GetStalkModeDirection(EAIStalkMode dir) // STUB: SHH 0x106d8d30 // Retail calls TVector::Normal; this unit expands it inline (frame 0xf0 against 0x110).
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









void TAIStateStalk::StalkToQuadrant() // FUNCTION: SHH 0x106d9570
{







	EAIStalkMode eStalkMode = m_pAI->GetBrain()->Get_StalkMode();

	if (!SelectDir_QuadrantStalk(eStalkMode) && !SelectDir_Attacking(eStalkMode) && !SelectDir_RadiusLimits(eStalkMode))
	{
		SelectDir_IdleMovement(eStalkMode);
	}





	StalkAttemptMove(eStalkMode, 24.0f, 18.0f);
}










void TAIStateStalk::StalkObject() // FUNCTION: SHH 0x106d9600
{





	EAIStalkMode eStalkMode = m_pAI->GetBrain()->Get_StalkMode();

	if (!SelectDir_Attacking(eStalkMode) && !SelectDir_RadiusLimits(eStalkMode))
	{
		SelectDir_IdleMovement(eStalkMode);
	}


	StalkAttemptMove(eStalkMode, 24.0f, 18.0f);
}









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
