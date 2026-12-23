#include "AISensorTargetIsAimingAtMe.h"
#include "AIWorldState.h"
#include "AIWeaponTools.h"
#include "ICharacter.h"
#include "AI.h"
#include "AIBrain.h"
#include "AITools.h"
#include "GObjects/GO.h"
#include "StdMathTrig.h"
#include "AIWorldState.h"
#include "StdRtti.h"
#include "VariableOperationNames.h"
















// Starts with no target and a last check time of 0.
TAISensorTargetIsAimingAtMe::TAISensorTargetIsAimingAtMe() : m_fTimeAtLastCheck(0.0f), m_hTarget(0) // FUNCTION: SHH 0x10695a60
{

}
// Has nothing to release beyond the members.
TAISensorTargetIsAimingAtMe::~TAISensorTargetIsAimingAtMe() // FUNCTION: SHH 0x10695aa0
{

}
// Records whether the target looks and aims at the AI, and for how long it has been aiming.
bool TAISensorTargetIsAimingAtMe::UpdateSensor() // FUNCTION: SHH 0x10695ac0
{
	float fTimeDelta = TAITools::GetElapsedTime() - m_fTimeAtLastCheck;
	m_fTimeAtLastCheck = TAITools::GetElapsedTime();

	// A new target restarts the aiming timer.

	if (m_pAI->GetBrain()->Get_TargetObject() != m_hTarget)
	{
		m_pAI->GetBrain()->Set_ElapsedTargetAimingAtMe(0.0f);
	}

	unsigned int hTarget = m_pAI->GetBrain()->Get_TargetObject();
	ICharacter* pTargetChar = rtti_cast<ICharacter>(TGO::GetObject(hTarget, false));



	if (pTargetChar && m_pAI->GetBrain()->Get_TargetVisibleFromEye() && TargetIsLookingAtMe(pTargetChar))
	{
		m_pAI->GetWorldState()->SetWSProp(WSK_TargetIsLookingAtMe, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);

		if (TargetIsAimingAtMe(pTargetChar))
		{
			m_pAI->GetWorldState()->SetWSProp(WSK_TargetIsAimingAtMe, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);
			m_pAI->GetBrain()->Set_ElapsedTargetAimingAtMe(m_pAI->GetBrain()->Get_ElapsedTargetAimingAtMe() + fTimeDelta);
		}
		else
		{
			m_pAI->GetWorldState()->SetWSProp(WSK_TargetIsAimingAtMe, TAITools::GetAIObjectID(m_pAI), WST_Int, 0);
			m_pAI->GetBrain()->Set_ElapsedTargetAimingAtMe(0.0f);
		}
	}
	else
	{
		m_pAI->GetWorldState()->SetWSProp(WSK_TargetIsLookingAtMe, TAITools::GetAIObjectID(m_pAI), WST_Int, 0);
		m_pAI->GetWorldState()->SetWSProp(WSK_TargetIsAimingAtMe, TAITools::GetAIObjectID(m_pAI), WST_Int, 0);

		m_pAI->GetBrain()->Set_ElapsedTargetAimingAtMe(0.0f);
	}


	m_hTarget = m_pAI->GetBrain()->Get_TargetObject();


	return false;
}
// Returns true if the target sees this AI as its own target, or looks within 20 degrees of the way to this AI.
bool TAISensorTargetIsAimingAtMe::TargetIsLookingAtMe(ICharacter* pTargetChar) // FUNCTION: SHH 0x10695d20
{
	// A target already looking at me as its own visible target counts at once.


	if (pTargetChar->GetAI()->GetBrain()->Get_TargetObject() == TAITools::GetAIObjectID(m_pAI) && pTargetChar->GetAI()->GetBrain()->Get_TargetVisibleFromEye())
	{
		return true;
	}

	// Otherwise compare its eye direction with the direction to me.

	const TVector& vTargetPos = pTargetChar->Mtx_GetWorld().rl;
	const TVector& vEyeDir = TGO::GetEyeDirection(pTargetChar);

	const TVector& vMyPos = m_pAI->GetPosition();
	TVector vToMe = (vMyPos - vTargetPos).Normal();

	float fDot = vToMe ^ vEyeDir;
	float fAngle = MACos(fDot) * float(180.0 / 3.14159265358979323846);


	if (fAngle < 20.0)
	{
		return true;
	}

	return false;
}
// Returns true if the target has a ranged weapon in hand; the direction it points in is not checked here.
bool TAISensorTargetIsAimingAtMe::TargetIsAimingAtMe(ICharacter* pTargetChar) // FUNCTION: SHH 0x10695e50
{
	return TAIWeaponTools::HasRangedWeaponDrawn(pTargetChar->GetAI(), false);

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10695f80 ??_GTAISensorTargetIsAimingAtMe@@UAEPAXI@Z
