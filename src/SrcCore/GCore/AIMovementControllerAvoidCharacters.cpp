#include "AIMovementControllerAvoidCharacters.h"
#include "AIDatabase.h"
#include "StdDynArray.hpp"
#include "AIAttributes.h"
#include "AI.h"
#include "AIMovement.h"
#include "AIBrain.h"
#include "AIStateGoto.h"
#include "AITools.h"
#include "GObjects/GO.h"
#include "ICharacter.h"
#include "ScriptCharacter.h"
#include "StdCollision.h"
#include "StdMathPlane.h"



















// Starts with nobody to avoid and registers for AI database refreshes, which can change the avoidance angle.
TAIMovementControllerAvoidCharacters::TAIMovementControllerAvoidCharacters() : m_fAvoidanceDot(0.0f), m_bControllerActive(false), m_bQueueing(false) // FUNCTION: SHH 0x1069b8c0
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
	m_dCharacters.Reserve(5);
	m_dIgnoreList.SetLength(1, 0);
}
// Stops listening for AI database refreshes.
TAIMovementControllerAvoidCharacters::~TAIMovementControllerAvoidCharacters() // FUNCTION: SHH 0x1069b9b0
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}

// Attaches to the AI and its movement, then reads the avoidance angle from the AI's attributes.
bool TAIMovementControllerAvoidCharacters::Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement) // FUNCTION: SHH 0x1069ba30
{
	if (!Parent::Initialize(pAI, xmlData, pMovement))
		return false;

	NotifyDatabaseRefreshed();
	return true;
}








// Reloads the cone (as a dot product) in which a character ahead counts as being in the way.
void TAIMovementControllerAvoidCharacters::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x1069ba70
{

	m_fAvoidanceDot = m_pAI->GetAttributes()->Get_Nav_CharAvoidanceDotCompare();
}









// Steers around characters in the way; returns BypassAll while it does so, otherwise Pass.
unsigned int TAIMovementControllerAvoidCharacters::Evaluate(bool bControllersBypassed) // FUNCTION: SHH 0x1069bab0
{
	return TestForCharacterAvoidance(bControllersBypassed);
}







// Looks for touching characters between the AI and its destination, and twice a second picks a way around them.
// It tries one side, then the other; if both are blocked it queues, which means it stops the AI unless another
// controller has already taken over. Characters that are dead, ghosted, moving the same way or the goal itself
// are ignored.
unsigned int TAIMovementControllerAvoidCharacters::TestForCharacterAvoidance(bool bControllersBypassed) // FUNCTION: SHH 0x1069bad0
{
	ICharacter* pCharacter = NULL;



	if (m_pMovement->IsUnset())
	{
		return CONTROLLERFLAG_Pass;
	}

	bool bControllerActive = false;



	unsigned int hDestCharacter = 0;
	if (TAIStateGoto* pStateGoto = static_cast<TAIStateGoto*>(m_pAI->GetActiveState(STATE_Goto)))
	{
		if (pStateGoto->GetStatus() == STATESTATUS_Ready)
			hDestCharacter = pStateGoto->GetDestObject();
	}



	const TVector& vDest = m_pMovement->GetMovementDest();
	TVector vToDest = vDest - m_pAI->GetPosition();
	TVector vMoveDir = vToDest.Normal();
	m_pAI->GetOrientationPlane().ProjectVector(vMoveDir, vMoveDir);



	TArray<TOverlapData>& dTouching = m_pAI->m_pCharacter->m_dTouching;



	m_dCharacters.Clear();
	for (unsigned int iTouching = 0; iTouching < dTouching.Length(); iTouching++)
	{
		IObject* pObject = TGO::GetObject(dTouching[iTouching].objectId);
		if (pObject && (pObject->managerFlags & MANAGERFLAG_UNK100))
		{
			if (pObject->GetID() == hDestCharacter)
				continue;

			if (pObject->Ghosted())
				continue;

			if (TAITools::ObjectIsDead(pObject->GetID()))
				continue;




			if ((vDest - pObject->Mtx_GetPosition()).LengthSquared() < 2304.0f && m_pAI->GetBrain()->Get_TargetObject() == pObject->GetID())
				continue;

			pCharacter = static_cast<ICharacter*>(pObject);
			if (!m_dCharacters.Contains(pCharacter))
			{
				TVector vToCharacter = pCharacter->Mtx_GetPosition() - m_pAI->GetPosition();





				if (pCharacter->GetAI()->GetMovement()->IsMoving() && pCharacter->GetAI()->GetBrain()->Get_MoveDir().IsNonZero() && pCharacter->GetAI()->GetActiveState(STATE_Goto))
				{
					if ((pCharacter->GetAI()->GetBrain()->Get_MoveDir().Normal() ^ vMoveDir) > 0.4f)
					{
						continue;
					}
				}

				float fDot = vMoveDir ^ vToCharacter.Normal();
				if (fDot > m_fAvoidanceDot)
				{


					float fDistToDestSq = vToDest.LengthSquared();
					float fOurRadius = m_pAI->GetCharacter()->GetPrimaryBoundRadius();
					float fOtherRadius = pCharacter->GetPrimaryBoundRadius();



					float fDistToCharacterAdjustedSq = vToCharacter.Length() - fOurRadius - fOtherRadius;
					if (fDistToCharacterAdjustedSq < 0.0f) fDistToCharacterAdjustedSq = 0.0f;
					fDistToCharacterAdjustedSq *= fDistToCharacterAdjustedSq;

					float fDistToCharacterSq = vToCharacter.LengthSquared();
					if (fDistToDestSq > fDistToCharacterAdjustedSq)
					{
						m_dCharacters.Add(pCharacter);
					}
				}
			}
		}
	}



	if (m_dCharacters.Length() == 0)
	{
		m_bControllerActive = false;
		return CONTROLLERFLAG_Pass;
	}



	if (TAITools::GetElapsedTime() > m_fNextAvoidanceCalcTime)
	{


		m_bQueueing = false;
		m_fNextAvoidanceCalcTime = TAITools::GetElapsedTime() + 0.5f;

		TCollision coll;
		float fMyHeight = m_pAI->m_pCharacter->GetPrimaryBoundHeight();
		float fMyRadius = MMax(m_pAI->m_pCharacter->GetPrimaryBoundRadius(), m_pAI->m_pCharacter->GetCombatBoundRadius());



		TVector vMyPosition = m_pAI->GetPosition();
		vMyPosition += m_pAI->GetOrientationPlane().n * fMyRadius * 2.0f;
		TVector vToDest = vDest - vMyPosition;
		float fDistToDest = vToDest.Length();



		for (unsigned int iObstacle = 0; iObstacle < m_dCharacters.Length(); iObstacle++)
		{
			pCharacter = m_dCharacters[iObstacle];




			float fOtherCharRadius = pCharacter->GetPrimaryBoundRadius();
			TVector vCharPos = TGO::GetChestLocation(pCharacter);
			m_pAI->GetOrientationPlane().ProjectPoint(vCharPos);
			vCharPos += m_pAI->GetOrientationPlane().n * fOtherCharRadius * 2.0f;

			TVector vToCharacter = vCharPos - vMyPosition;
			float fDistToCharacter = vToCharacter.Length();
			float fDistToCharacterSq = fDistToCharacter * fDistToCharacter;

			TVector vFinalPos = vDest;
			if (fDistToCharacter * 2.0f < fDistToDest)
				vFinalPos = vMyPosition + vToDest.Normal() * (fDistToCharacter + fOtherCharRadius + m_pAI->GetCharacter()->GetPrimaryBoundRadius() * 2.0f);
			vFinalPos += m_pAI->GetOrientationPlane().n * pCharacter->GetPrimaryBoundRadius() * 2.0f;




			TVector vLeftOfMovement = (vToCharacter.Normal() % m_pAI->GetOrientationPlane().n).Normal();
			TVector vTestToLeft = vCharPos + vLeftOfMovement * fOtherCharRadius * 4.0f;
			TVector vTestToRight = vCharPos + vLeftOfMovement * fOtherCharRadius * -4.0f;
			IObject* pHitObject = NULL;




			TVector vCross = vToCharacter.Normal() % vMoveDir;
			bool bToRight = (vCross ^ m_pAI->GetOrientationPlane().n) < 0.0f;
			TVector* pvTestFirst = NULL;
			TVector* pvTestSecond = NULL;
			TVector* pvTestFromFirst = NULL;
			TVector* pvTestFromSecond = NULL;

			TVector vTestFromLeft = vMyPosition + vLeftOfMovement * fOtherCharRadius * 2.0f;
			TVector vTestFromRight = vMyPosition + vLeftOfMovement * fOtherCharRadius * -2.0f;

			if (bToRight)
			{
				pvTestFirst = &vTestToLeft;
				pvTestSecond = &vTestToRight;
				pvTestFromFirst = &vTestFromLeft;
				pvTestFromSecond = &vTestFromRight;
			}
			else
			{
				pvTestFirst = &vTestToRight;
				pvTestSecond = &vTestToLeft;
				pvTestFromFirst = &vTestFromRight;
				pvTestFromSecond = &vTestFromLeft;
			}



			m_dIgnoreList.Clear();
			m_dIgnoreList.Add(m_pAI->m_pCharacter);




			bool bMustQueue = true;

			if (!TGO::TestCollision_CylinderTrace(coll, *pvTestFromFirst, *pvTestFirst, fOtherCharRadius, pCharacter->GetPrimaryBoundHeight() * 0.5f, 0x107c, &pHitObject, &m_dIgnoreList))
			{
				if (!TGO::TestCollision_LineTrace(coll, *pvTestFirst, vFinalPos, pCharacter->GetPrimaryBoundRadius(), 0x1004, NULL, NULL))
				{
					const TVector& vMoveFrom = m_pAI->GetPosition();
					m_pAI->GetBrain()->Set_MovementDir((*pvTestFirst - vMoveFrom).Normal());
					bControllerActive = true;
					bMustQueue = false;
				}
			}


			if (bMustQueue && !TGO::TestCollision_CylinderTrace(coll, *pvTestFromSecond, *pvTestSecond, fOtherCharRadius, pCharacter->GetPrimaryBoundHeight() * 0.5f, 0x107c, &pHitObject, &m_dIgnoreList))
			{
				if (!TGO::TestCollision_LineTrace(coll, *pvTestSecond, vFinalPos, pCharacter->GetPrimaryBoundRadius(), 0x1004, NULL, NULL))
				{
					const TVector& vMoveFrom = m_pAI->GetPosition();
					m_pAI->GetBrain()->Set_MovementDir((*pvTestSecond - vMoveFrom).Normal());
					bControllerActive = true;
					bMustQueue = false;
				}
			}




			if (bMustQueue)
			{
				if (!bControllersBypassed)
				{
					m_pAI->GetBrain()->Set_MovementDir(TVector::ZERO);
				}

				bControllerActive = true;
				m_bQueueing = true;
			}

			if (bControllerActive && pCharacter->GetID() != m_pAI->m_pCharacter->m_script->stalkTarget)
			{
				m_pAI->m_pCharacter->ExecuteScript(TIDStringLiteral("AvoidCharacters"), 0.0f, 0);
			}
		}



		if (bControllerActive)
		{
			m_bControllerActive = true;
		}
		else if (m_bControllerActive)
		{
			m_bControllerActive = false;
			m_bQueueing = false;
		}
	}



	if (m_bControllerActive)
	{
		return CONTROLLERFLAG_BypassAll;
	}

	return CONTROLLERFLAG_Pass;
}

// Adds a line to the AI debug text while the AI is avoiding someone.
void TAIMovementControllerAvoidCharacters::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x1069dcb0
{
	if (m_bControllerActive)
	{
		text.Add(TString("Avoiding character..."));
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1069e650 ??_GTAIMovementControllerAvoidCharacters@@UAEPAXI@Z
// FUNCTION: SHH 0x1069e640 ?NotifyBypassed@TAIMovementControllerBase@@UAEXXZ

// FUNCTION: SHH 0x1069e690 ?Clear@?$TArray@PAUICharacter@@@@QAEXXZ
// FUNCTION: SHH 0x1069e710 ?Contains@?$TArray@PAUICharacter@@@@QBE_NABQAUICharacter@@@Z



