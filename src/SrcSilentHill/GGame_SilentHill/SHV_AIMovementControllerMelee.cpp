// include: c:\slayer\pc\srccore\gcore
#include "RenderAPI.h"
#include "SHV_AIMovementControllerMelee.h"
#include "AI.h"
#include "AIActionBase.h"
#include "AIGoalBase.h"
#include "AIMovement.h"
#include "AISquad.h"
#include "AITools.h"
#include "AIXML.h"
#include "ICharacter.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "StdDynArray.hpp"
#include <float.h>









// Turns off waiting for stragglers, so a melee formation never stops for members that lag behind.
TAIMovementControllerMelee::TAIMovementControllerMelee() // FUNCTION: SHH 0x10e0d060
{
	m_bWaitForStragglers = false;
}

// Has nothing to release beyond the formation base.
TAIMovementControllerMelee::~TAIMovementControllerMelee() // FUNCTION: SHH 0x10e0d090
{

}








// Adds nothing to the setup of the base formation.
bool TAIMovementControllerMelee::Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement) // FUNCTION: SHH 0x10e0d0b0
{
	if (!Parent::Initialize(pAI, xmlData, pMovement))
		return false;

	return true;
}








// Runs the melee formation while the AI has a target and either attacks in melee itself or belongs to a squad
// with an active formation. A leader that may no longer attack gives up the lead if another member would be
// better.
unsigned int TAIMovementControllerMelee::Evaluate(bool bControllersBypassed) // FUNCTION: SHH 0x10e0d0e0
{


	if ((m_pAI->GetBrain()->Get_TargetType() == TARGET_None) == true)
	{
		return CONTROLLERBEHAVIOR_Bypass;
	}




	TAIMovementControllerFormationBase* pController = GetActiveControllerForSquad(m_eController, m_pAI->GetCurrentSquad(), 0);
	if (pController || InValidAction(m_pAI))
	{



		if (pController == this && m_hFormationLeader == m_pAI->GetHOBJECT() && !m_pAI->GetBrain()->Get_CanAttackMelee())
		{
			if (!VerifyBestLeader(m_pAI))
			{
				m_bIsActive = false;
			}
		}

		return Parent::Evaluate(bControllersBypassed);
	}

	return CONTROLLERBEHAVIOR_Bypass;
}






// Makes this AI the leader if it is the first valid squad member that may attack in melee, or, if none may, the
// one closest to its enemy. Returns true if it leads. Fails as long as a squad member has not been set up
// completely.
bool TAIMovementControllerMelee::VerifyBestLeader(TAI* pAI) // FUNCTION: SHH 0x10e0d1f0
{
	TAISquad* pSquad = pAI->GetCurrentSquad();
	if (!pSquad)
	{
		return false;
	}


	const TArray<TAI*>& dSquadMembers = pSquad->GetSquadMembers();

	const TVector& vDest = pAI->GetBrain()->Get_DestPos();

	float fBestDist = FLT_MAX;
	TAI* pClosestMemberToTarget = 0;
	TAI* const* itMember;
	for (itMember = dSquadMembers.Begin(); itMember != dSquadMembers.End(); itMember++)
	{
		TAI* pMember = *itMember;





		if (!pMember->GetCharacter()->m_hackInitialized)
		{
			return false;
		}




		if (!IsValidParticipant(pMember, vDest))
		{
			continue;
		}




		if ((m_dFormationSectors[0].m_flags & 0x20) > 0 && pMember != pSquad->GetSquadLeader())
		{
			continue;
		}





		if (pMember->GetBrain()->Get_CanAttackMelee())
		{
			if (pMember != pAI)
			{
				return false;
			}
			else
			{
				m_hFormationLeader = TAITools::GetAIObjectID(pAI);
				return true;
			}
		}





		float fDist = pMember->GetBrain()->Get_DistanceToEnemy();
		if (fDist < fBestDist)
		{
			fBestDist = fDist;
			pClosestMemberToTarget = pMember;
		}
	}

	if (pClosestMemberToTarget != pAI)
	{
		return false;
	}




	m_hFormationLeader = TAITools::GetAIObjectID(pAI);
	return true;
}







// Returns true if the AI has a target and stands still or can join the leader. While the leader stands still, a
// moving AI must be headed to within 48 units of the leader's target.
bool TAIMovementControllerMelee::IsValidParticipant(TAI* pAI, const TVector& vLeaderDest) // FUNCTION: SHH 0x10e0d3a0
{


	if (!pAI->GetBrain()->Get_TargetObject())
	{
		return false;
	}




	if (pAI->GetMovement()->IsMoving())
	{




		if (!m_hFormationLeader)
		{
			return false;
		}





		ICharacter* pLeader = TAITools::FastCharacterCast(m_hFormationLeader);
		if (pLeader && !pLeader->GetAI()->GetMovement()->IsMoving() && !TAITools::DistanceWithinThreshold(pAI, pLeader->GetAI()->GetBrain()->Get_TargetPosition(), pAI->GetBrain()->Get_DestPos(), 48.0f))
		{
			return false;
		}
	}

	return true;
}







// Asks the character's setup script for the position and size of each slot; flags from the script are ignored.
// Without a script, defines two slots of 36 by 36 units, to either side of the target and beyond it.
void TAIMovementControllerMelee::DefineFormation() // FUNCTION: SHH 0x10e0d4a0
{
	TMovementControllerEntry& xmlData = m_xmlData;



	const TXMLCustomField* pFieldScript = xmlData.GetCustomField(TIDStringLiteral("SetupScript"));
	const TXMLCustomField* pFieldFormationName = xmlData.GetCustomField(TIDStringLiteral("FormationName"));
	if (pFieldScript && pFieldFormationName)
	{
		TIDString scriptFunc(pFieldScript->GetAsString());
		TIDString formationName(pFieldFormationName->GetAsString());
		if (!scriptFunc.ToUlong() || !formationName.ToUlong())
			return;


		TScriptData_FormationSector sectorInfo;


		sectorInfo.m_formationName = formationName;
		sectorInfo.m_nPositionID = 1;
		sectorInfo.m_flags = 3;
		sectorInfo.m_continue = false;

		while (m_pAI->GetCharacter()->m_script->Script_ExecuteScript(scriptFunc, &sectorInfo) && sectorInfo.m_continue)
		{
			TFormationSector newSector;
			newSector.m_vCenter = sectorInfo.m_vCenter;
			newSector.m_fSectorWidth = sectorInfo.m_fWidth;
			newSector.m_fSectorLength = sectorInfo.m_fLength;

			m_dFormationSectors.Add(newSector);
			sectorInfo.m_nPositionID++;
			sectorInfo.m_flags = 3;
			sectorInfo.m_continue = false;
		}
	}
	else
	{
		TFormationSector leftFlank;
		leftFlank.m_vCenter.Set(-36.0f, 0.0f, -36.0f);
		leftFlank.m_fSectorWidth = 36.0f;
		leftFlank.m_fSectorLength = 36.0f;

		TFormationSector rightFlank;
		rightFlank.m_vCenter.Set(36.0f, 0.0f, -36.0f);
		rightFlank.m_fSectorWidth = 36.0f;
		rightFlank.m_fSectorLength = 36.0f;

		m_dFormationSectors.Add(leftFlank);
		m_dFormationSectors.Add(rightFlank);
	}
}








// Returns true if the AI is attacking in melee or waiting for its turn. Always checks the controller's own AI
// and ignores the argument.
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











// Puts the formation's origin at the leader's target, facing the leader. With bInterp set, a turn of more than
// about 25 degrees is made in steps of a tenth. Does nothing without a leader or a target character.
void TAIMovementControllerMelee::UpdateFormationMatrix(unsigned int hRelativeTo, bool bInterp) // FUNCTION: SHH 0x10e0da30
{
	ICharacter* pLeader = TAITools::FastCharacterCast(m_hFormationLeader);
	if (!pLeader)
		return;


	ICharacter* pTarget = TAITools::FastCharacterCast(pLeader->GetAI()->GetBrain()->Get_TargetObject());
	if (!pTarget)
		return;



	TVector vTargetPos = pTarget->Mtx_GetPosition();
	pLeader->GetAI()->GetOrientationPlane().ProjectPoint(vTargetPos);
	TMatrix4 mNewMtx;
	mNewMtx.rz = (pLeader->Mtx_GetPosition() - vTargetPos).Normal();
	mNewMtx.rx = TVector::UNITY % mNewMtx.rz;
	mNewMtx.ry = mNewMtx.rz % mNewMtx.rx;
	mNewMtx.rl = vTargetPos;


	if (!bInterp || (m_formationMtx.rl.x == 0.0 && m_formationMtx.rl.y == 0.0 && m_formationMtx.rl.z == 0.0))
	{
		m_formationMtx = mNewMtx;
		return;
	}




	if ((m_formationMtx.rz ^ mNewMtx.rz) < 0.9f)
	{
		TRotator prevRotation(m_formationMtx);
		TRotator nextRotation(mNewMtx);
		TRotator adjusted = prevRotation.Interpolate(nextRotation, 0.1f);
		m_formationMtx.Set(adjusted.ToMatrix4(1, 2, 3));
		m_formationMtx.rl = mNewMtx.rl;
	}
	else
	{
		m_formationMtx = mNewMtx;
	}
}








// Draws the formation, and a red sphere at the first slot if this AI's controller is the active one.
void TAIMovementControllerMelee::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x10e0dea0
{
	Parent::RenderDebug(pAI);
	if (m_bIsActive)
	{

		TRnd3DPrim::Sphere(GetSectorWorldPosition(m_hFormationLeader, 0, Center), 3.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 5, 5, false, false, -1);
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e0e300 ??_ETAIMovementControllerMelee@@UAEPAXI@Z
