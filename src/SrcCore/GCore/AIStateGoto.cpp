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





































TAIStateGoto::TAIStateGoto() // FUNCTION: SHH 0x106d56d0
	: m_hDestHint(0), m_hDestObject(0), m_bStateAllowAttacking(false), m_bActionAllowAttacking(true), m_fNextTacticsCheckTime(0.0f) {

}

TAIStateGoto::~TAIStateGoto() // FUNCTION: SHH 0x106d5730
{
}









bool TAIStateGoto::Initialize(TAI* pAI) // FUNCTION: SHH 0x106d5790
{
	if (!Parent::Initialize(pAI))
		return false;



	m_hDestHint = 0;
	m_hDestObject = 0;

	m_pAI->GetBrain()->Set_DestinationHint(0);

	return true;
}









void TAIStateGoto::Uninitialize() // FUNCTION: SHH 0x106d5820
{
	m_pAI->GetBrain()->Set_NavStatus(NAV_Unset);
	m_pAI->GetBrain()->Set_DestIsDynamic(false);
	m_pAI->GetBrain()->Set_DestinationHint(0);

	Parent::Uninitialize();
}










void TAIStateGoto::Update() // STUB: SHH 0x106d58b0 // Needs the destination/navigation branch or AIBrain inline accessor.
{















































































































}









TAIStateBase* TAIStateGoto::Clone() // FUNCTION: SHH 0x106d5de0
{

	TAIStateGoto* pState = new TAIStateGoto;
	return pState;
}

void TAIStateGoto::SetDestHint(unsigned int hHint) // STUB: SHH 0x106d5e60 // Needs the destination/navigation branch or AIBrain inline accessor.
{






















































}

void TAIStateGoto::SetAllowAttacking(bool bAllow) // FUNCTION: SHH 0x106d60e0
{
	m_bActionAllowAttacking = bAllow;



	IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(m_hDestHint, false));
	m_bStateAllowAttacking = AllowAttackMovement(pHint);
}

void TAIStateGoto::SetDestHintCombat(unsigned int hCover, unsigned int coverFlags, bool bStillInHint) // STUB: SHH 0x106d6120 // Needs the destination/navigation branch or AIBrain inline accessor.
{
































































































}

void TAIStateGoto::SetUrgency(EAIMoveUrgency eUrgency) // FUNCTION: SHH 0x106d64f0
{
	m_pAI->GetBrain()->Set_MovementUrgency(eUrgency);
}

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

void TAIStateGoto::NotifyHintOfArrival() // FUNCTION: SHH 0x106d6750
{


	if (m_hDestHint)
	{
		IAIHint* pHint = static_cast<IAIHint*>(TAITools::GetObject(m_hDestHint));
		if (pHint)

			pHint->HandleArrival(m_pAI);
	}

}













void TAIStateGoto::SetDynamicRepathThreshold(float fThreshold) // FUNCTION: SHH 0x106d67a0
{
	m_pAI->GetBrain()->Set_DynamicRepathThreshold(fThreshold);
}

void TAIStateGoto::SetDistanceThreshold(float fThreshold) // FUNCTION: SHH 0x106d67d0
{
	m_pAI->GetBrain()->Set_DestDistanceThreshold(fThreshold);
}










bool TAIStateGoto::IsAtDest(const TVector& vDest, float fThreshold) // FUNCTION: SHH 0x106d6800
{
	return TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetPosition(), vDest, fThreshold);
}

void TAIStateGoto::NotifyActionComplete() // FUNCTION: SHH 0x106d6840
{

}











bool TAIStateGoto::AllowAttackMovement(IAIHint* pHint) const // STUB: SHH 0x106d6850 // The IAIHint task-flag helper uses a different unsigned-to-bool instruction sequence.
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
