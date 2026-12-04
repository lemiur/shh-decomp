#include "SHV_AIMovementControllerMelee.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIActionBase.h"
#include "../../SrcCore/GCore/AIGoalBase.h"


















TAIMovementControllerMelee::TAIMovementControllerMelee() // FUNCTION: SHH 0x10e0d060
{
	m_bWaitForStragglers = false;
}


TAIMovementControllerMelee::~TAIMovementControllerMelee() // FUNCTION: SHH 0x10e0d090
{

}









bool TAIMovementControllerMelee::Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement) // FUNCTION: SHH 0x10e0d0b0
{
	if (!Parent::Initialize(pAI, xmlData, pMovement))
		return false;

	return true;
}











// STUB: SHH 0x10e0d0e0 // Evaluate. Recover the brain predicates and formation-leader checks.





































// STUB: SHH 0x10e0d1f0 // VerifyBestLeader. Recover the squad eligibility and leader selection conditions.























































































// STUB: SHH 0x10e0d3a0 // IsValidParticipant. Recover the participant validity and destination tests.










































// STUB: SHH 0x10e0d4a0 // DefineFormation. Recover the melee formation sector selection and flags.
































































bool TAIMovementControllerMelee::InValidAction(TAI* pAI) // FUNCTION: SHH 0x10e0d9d0
{
	// The original checks the controller's AI regardless of the argument.
	TAIGoalBase* pGoal = m_pAI->GetBrain()->Get_CurrentGoal();
	if (pGoal)
	{
		TAIActionBase* pAction = pGoal->GetCurrentAction();
		if (pAction)
		{
			switch (pAction->m_eActionType)
			{
			case ACTIONTYPE_AttackMelee:
			case ACTIONTYPE_AttackMeleeWait:
				return true;
			}
		}
	}
	return false;
}













// STUB: SHH 0x10e0da30 // UpdateFormationMatrix. Recover the direction selection and matrix interpolation.




















































// STUB: SHH 0x10e0dea0 // RenderDebug. Recover the formation debug text and renderer calls.










// Compiler-generated in this object:
// FUNCTION: SHH 0x10e0e300 ??_ETAIMovementControllerMelee@@UAEPAXI@Z
