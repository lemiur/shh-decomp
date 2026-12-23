// include: c:\slayer\pc\srccore\gcore
#include <AIBrain.h>
#include "AITools.h"
#include "IAIHint.h"
#include "AI.h"
#include "GO.h"
#include "StdMem_Track.h"
#include "AIAttributes.h"
#include "AIStateGoto.h"
#include "AIMovement.h"
#include "AIWorldState.h"
#include "AIDatabase.h"
#include "HintBoundTypeNames.h"


































// Starts without a destination; the action allows attacks on the way, the state itself doesn't yet.
TAIStateGoto::TAIStateGoto() // FUNCTION: SHH 0x106d56d0
	: m_hDestHint(0), m_hDestObject(0), m_bStateAllowAttacking(false), m_bActionAllowAttacking(true), m_fNextTacticsCheckTime(0.0f) {

}
// Has nothing to release beyond the members.
TAIStateGoto::~TAIStateGoto() // FUNCTION: SHH 0x106d5730
{
}








// Attaches the state to an AI and clears any old destination.
bool TAIStateGoto::Initialize(TAI* pAI) // FUNCTION: SHH 0x106d5790
{
	if (!Parent::Initialize(pAI))
		return false;



	m_hDestHint = 0;
	m_hDestObject = 0;

	m_pAI->GetBrain()->Set_DestinationHint(0);

	return true;
}








// Cancels the move and clears the AI's destination hint.
void TAIStateGoto::Uninitialize() // FUNCTION: SHH 0x106d5820
{
	m_pAI->GetBrain()->Set_NavStatus(NAV_Unset);
	m_pAI->GetBrain()->Set_DestIsDynamic(false);
	m_pAI->GetBrain()->Set_DestinationHint(0);

	Parent::Uninitialize();
}







// Follows the progress of the move. On arrival the state is complete and the destination hint is told; if the
// move fails or is cancelled, the state fails. On the way it keeps up with a destination object or hint that
// moves, and fails if the hint no longer makes tactical sense, which is checked every 2 seconds.
void TAIStateGoto::Update() // FUNCTION: SHH 0x106d58b0
{




	if (m_eStateStatus == STATESTATUS_Complete || m_eStateStatus == STATESTATUS_Failed)
	{
		m_pAI->GetBrain()->Set_DestinationHint(0);

		return;
	}

	if (m_eStateStatus != STATESTATUS_Complete)
	{
		TVector vDynDestPos;
		switch (m_pAI->GetBrain()->Get_NavStatus())
		{
		case NAV_Complete:
			m_eStateStatus = STATESTATUS_Complete;


			m_pAI->GetBrain()->Set_NavStatus(NAV_Unset);

			if (m_hDestHint)
			{

				NotifyHintOfArrival();
			}
			break;




		case NAV_Failed:
			m_eStateStatus = STATESTATUS_Failed;
			m_pAI->GetBrain()->Set_NavStatus(NAV_Unset);

			break;






		case NAV_Set:
			if (m_hDestObject && m_pAI->GetBrain()->Get_DestIsDynamic())
			{


				TAITools::GetObjectPosition(m_hDestObject, m_vDestPos);
				TAITools::ApplyVerticalDisregardToPoint(m_pAI, m_vDestPos);

				if (!IsAtDest(m_vDestPos, m_pAI->GetBrain()->Get_DestDistanceThreshold()))
				{
					m_pAI->GetBrain()->Set_DestPos(m_vDestPos);
				}
			}



			else if (m_hDestHint)
			{
				IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(m_hDestHint, false));
				if (pHint)
				{




					if (pHint->CanHintMove())
					{
						vDynDestPos = pHint->GetHintUsePosition(m_pAI);
						if ((vDynDestPos - m_pAI->GetBrain()->Get_DestPos()).LengthSquared() > 4.0)
						{
							m_pAI->GetBrain()->Set_DestPos(vDynDestPos);
						}
					}




					if (TAITools::GetElapsedTime() > m_fNextTacticsCheckTime)
					{
						if (!pHint->IsTacticallyValid(m_pAI, 0, 0, TACTICS_Standard))
						{
							m_eStateStatus = STATESTATUS_Failed;
							m_pAI->GetBrain()->Set_NavStatus(NAV_Unset);
							return;
						}

						m_fNextTacticsCheckTime = TAITools::GetElapsedTime() + 2.0;
					}
				}
			}
			break;

		case NAV_Unset:
			m_eStateStatus = STATESTATUS_Failed;
			break;






		default:
			ASSERTMSG(0, "TAIStateGoto::Update(): Invalid nav status.");
			break;
		}
	}
}








// Creates a new goto state; the destination of this one is not copied.
TAIStateBase* TAIStateGoto::Clone() // FUNCTION: SHH 0x106d5de0
{

	TAIStateGoto* pState = new TAIStateGoto;
	return pState;
}
// Sends the AI to a hint and claims it. Complete at once if already there; fails if the hint is refused.
void TAIStateGoto::SetDestHint(unsigned int hHint) // FUNCTION: SHH 0x106d5e60
{




	TAIWorldStateProperty* pPropAtNode = m_pAI->GetWorldState()->GetWSProp(WSK_AtNode);

	if (pPropAtNode && pPropAtNode->m_hWSValue == hHint)
	{
		m_eStateStatus = STATESTATUS_Complete;
		return;
	}




	NotifyHintOfDeparture();

	IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(hHint));
	if (pHint)
	{



		if (TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetPosition(), pHint->GetHintUsePosition(m_pAI), pHint->GetOffset()))
		{
			pHint->HandleArrival(m_pAI);
			m_eStateStatus = STATESTATUS_Complete;
			return;
		}

		THintUsageRequest request;
		THintUsageResponse response;


		if (pHint->GetUsageParams(m_pAI, request, response) && pHint->ClaimHint(m_pAI))
		{
			m_hDestHint = pHint->GetID();

			SetDestPosition(response.m_vPosition, TVector::ZERO, false);
			SetDistanceThreshold(response.m_fOffset);
			SetUrgency(pHint->GetMoveUrgency());


			m_pAI->GetBrain()->Set_HintUsageInfo(response);
			m_pAI->GetBrain()->Set_DestinationHint(pHint);

			m_bStateAllowAttacking = AllowAttackMovement(pHint);
		}
		else
		{



			m_eStateStatus = STATESTATUS_Failed;
		}
	} }
// Lets the action allow or forbid attacks on the way; the state's own rules are checked again too.
void TAIStateGoto::SetAllowAttacking(bool bAllow) // FUNCTION: SHH 0x106d60e0
{
	m_bActionAllowAttacking = bAllow;



	IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(m_hDestHint, false));
	m_bStateAllowAttacking = AllowAttackMovement(pHint);
}
// Like SetDestHint(), but asks for a place that fits the cover flags and the AI's current target.
void TAIStateGoto::SetDestHintCombat(unsigned int hCover, unsigned int coverFlags, bool bStillInHint) // FUNCTION: SHH 0x106d6120
{

	TAIWorldStateProperty* pPropAtHint = m_pAI->GetWorldState()->GetWSProp(WSK_AtNode);




	if (pPropAtHint && pPropAtHint->m_hWSValue != hCover)
	{
		IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(pPropAtHint->m_hWSValue));
		if (pHint)
		{
			pHint->HandleDeparture(m_pAI);
		}
	}



	IAIHint* pCover = static_cast<IAIHint*>(TAITools::GetObject(hCover));
	if (pCover)
	{




		THintUsageRequest request;
		THintUsageResponse response;

		request.m_coverFlags = coverFlags;
		request.m_hTarget = m_pAI->GetBrain()->Get_TargetObject();

		if (!pCover->GetUsageParams(m_pAI, request, response))
		{



			m_eStateStatus = STATESTATUS_Failed;
			return;
		}






		if (pCover->GetHintType() == HINTTYPE_CoverRegion && pPropAtHint && pPropAtHint->m_hWSValue == hCover)
		{
		}
		else
		{




			if (TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetPosition(), pCover->Mtx_GetPosition(), pCover->GetOffset()))
			{
				m_pAI->GetBrain()->Set_HintUsageInfo(response);
				pCover->HandleArrival(m_pAI);
				m_eStateStatus = STATESTATUS_Complete;
				return;
			}
		}





		if (pCover->ClaimHint(m_pAI))
		{
			m_hDestHint = pCover->GetID();



			SetDestPosition(response.m_vPosition, TVector::ZERO, bStillInHint);






			if ((coverFlags & COVERFLAG_MoveLeft) > 0 || (coverFlags & COVERFLAG_MoveRight) > 0)
			{
				SetDistanceThreshold(TAIDatabaseMgr::GetInstance()->GetConstantsRecord()->fMoveInCoverArrivalThreshold);
			}
			else
			{
				SetDistanceThreshold(pCover->GetOffset());
			}


			SetUrgency(pCover->GetMoveUrgency());


			m_pAI->GetBrain()->Set_HintUsageInfo(response);
			m_pAI->GetBrain()->Set_DestinationHint(pCover);

			m_bStateAllowAttacking = AllowAttackMovement(pCover);
		}
		else
		{



			m_eStateStatus = STATESTATUS_Failed;
		}
	} }
// Sets how fast the AI should move on its way.
void TAIStateGoto::SetUrgency(EAIMoveUrgency eUrgency) // FUNCTION: SHH 0x106d64f0
{
	m_pAI->GetBrain()->Set_MovementUrgency(eUrgency);
}
// Makes the AI face in the direction set by its destination hint, or in no special direction.
void TAIStateGoto::SetEnforceFacing(bool bEnforceFacing) // FUNCTION: SHH 0x106d6520
{
	if (bEnforceFacing)
	{
		m_pAI->GetBrain()->Set_FaceType(FACETYPE_HintFacing);
		m_pAI->GetBrain()->Set_FaceObject(m_hDestHint);
	}

	else
	{
		m_pAI->GetBrain()->Set_FaceType(FACETYPE_None);
		m_pAI->GetBrain()->Set_FaceObject(0);
	}
}
// Starts the move to vDest plus vOffset. The AI leaves its current hint, unless bStillInHint is set.
void TAIStateGoto::SetDestPosition(const TVector& vDest, const TVector& vOffset, bool bStillInHint) // FUNCTION: SHH 0x106d65b0
{


	if (!bStillInHint)
	{
		NotifyHintOfDeparture();
	}

	SetEnforceFacing(false);

	m_vDestPos = vDest;
	TAITools::ApplyVerticalDisregardToPoint(m_pAI, m_vDestPos);
	m_vDestPos += vOffset;



	m_eStateStatus = STATESTATUS_Ready;
	m_pAI->GetBrain()->Set_DestPos(m_vDestPos);


	m_pAI->GetBrain()->Set_NavStatus(NAV_Set);


	m_pAI->GetMovement()->ClearMovement();

	m_bStateAllowAttacking = AllowAttackMovement(0);
}
// Starts the move to an object, leaving the hint the AI stands at. Does nothing if the object is gone.
void TAIStateGoto::SetDestObject(unsigned int hObject, const TVector& vOffset) // FUNCTION: SHH 0x106d6680
{

	if (TAITools::GetObjectPosition(hObject, m_vDestPos))
	{
		TAIWorldStateProperty* pProp = m_pAI->GetWorldState()->GetWSProp(WSK_AtNode);



		if (pProp)
		{
			IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(pProp->m_hWSValue));
			if (pHint)
			{
				pHint->HandleDeparture(m_pAI);
			}
		}



		SetEnforceFacing(false);

		m_hDestObject = hObject;
		m_eStateStatus = STATESTATUS_Ready;
		m_vObjectOffset = vOffset;
		SetDestPosition(m_vDestPos, vOffset, false);
	}
}
// Tells the destination hint, if there is one, that the AI has arrived.
void TAIStateGoto::NotifyHintOfArrival() // FUNCTION: SHH 0x106d6750
{


	if (m_hDestHint)
	{
		IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(m_hDestHint));
		if (pHint)

			pHint->HandleArrival(m_pAI);
	}

}












// Sets how far a moving destination may move before the path is calculated again.
void TAIStateGoto::SetDynamicRepathThreshold(float fThreshold) // FUNCTION: SHH 0x106d67a0
{
	m_pAI->GetBrain()->Set_DynamicRepathThreshold(fThreshold);
}
// Sets how close the AI must get for the move to count as finished.
void TAIStateGoto::SetDistanceThreshold(float fThreshold) // FUNCTION: SHH 0x106d67d0
{
	m_pAI->GetBrain()->Set_DestDistanceThreshold(fThreshold);
}









// Returns true if the AI is within fThreshold of the position.
bool TAIStateGoto::IsAtDest(const TVector& vDest, float fThreshold) // FUNCTION: SHH 0x106d6800
{
	return TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetPosition(), vDest, fThreshold);
}
// Does nothing: a move ends when the AI arrives or fails, not when a script says so.
void TAIStateGoto::NotifyActionComplete() // FUNCTION: SHH 0x106d6840
{

}









// Returns false if the enemy is too close for ranged attacks, or if a script sent the AI to this hint and the
// hint forbids attacks on the way there.
bool TAIStateGoto::AllowAttackMovement(IAIHint* pHint) const // FUNCTION: SHH 0x106d6850
{




	if (m_pAI->GetBrain()->Get_DistanceToEnemy() < m_pAI->GetAttributes()->Get_MinDistForRangedAttacks())
	{
		return false;
	}




	if (pHint && m_pAI->GetBrain()->Get_ScriptedHint() == pHint->GetID() && !pHint->CanAttackDuringTask())

	{


		return false;
	}


	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106d6d90 ??_ETAIStateGoto@@UAEPAXI@Z
