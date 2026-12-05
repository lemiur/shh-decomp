#include "SHV_AIActionEvadeBackpedal.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIWeaponTools.h"
#include "../../SrcCore/GCore/AIMgr.h"
#include "../../SrcCore/GCore/AIPathFinder.h"
#include "../../SrcCore/GCore/AIStateGoto.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIStimulusMgr.h"


















void TAIActionEvadeBackpedal::InitAction(TAIDB_ActionRecord* pActionRecord) // FUNCTION: SHH 0x10e011c0
{
	Parent::InitAction(pActionRecord);
	m_worldStateEffects.SetWSProp(WSK_DisturbanceExists, 0, WST_Bool, 0);



}









bool TAIActionEvadeBackpedal::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10e011f0
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (!TAIWeaponTools::CanShoot(pAI))
		return false;

	if (pAI->GetBrain()->Get_DestinationHint() || pAI->GetCurrentHint(false))
		return false;

	if (!pAI->GetBrain()->Get_TargetObject())
		return false;

	if (!GetValidDangerFact(pAI))
		return false;

	if (!pAI->GetBrain()->Get_TargetObject() ||
		pAI->GetBrain()->Get_TargetType() != TARGET_Character ||
		!pAI->GetBrain()->Get_TargetVisibleRecently())
		return false;

	TVector vBehindPos;
	GetBackpedalPosition(pAI, vBehindPos);
	if (!TAIMgr::GetPathFinder()->StraightPathExists(pAI, vBehindPos, 0, 0))
		return false;

	return true;




























}









void TAIActionEvadeBackpedal::ActivateAction(TAI* pAI, TAIWorldState& worldState) // FUNCTION: SHH 0x10e01360
{
	TAIStateBase* pState = pAI->GetActiveState(STATE_Goto);
	if (!pState || pState->GetStatus() != STATESTATUS_Ready)
	{
		pAI->LayerState(STATE_Goto);
		TAIStateGoto* pStateGoto = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
		if (pStateGoto)
		{
			TVector vBackpedalPos;
			GetBackpedalPosition(pAI, vBackpedalPos);

			pStateGoto->SetDestPosition(vBackpedalPos, TVector::ZERO, false);
			pStateGoto->SetDistanceThreshold(10.0f);

			pAI->GetBrain()->Set_FaceType(FACETYPE_Object);
			pAI->GetBrain()->Set_FaceObject(pAI->GetBrain()->Get_TargetObject());

			pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
		}
	}
	else
	{
		pAI->GetBrain()->Set_NavStatus(NAV_Unset);
	}
	Parent::ActivateAction(pAI, worldState);







}









void TAIActionEvadeBackpedal::DeactivateAction(TAI* pAI) // FUNCTION: SHH 0x10e01490
{
	Parent::DeactivateAction(pAI);

	pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_None);
	pAI->GetBrain()->Set_FaceType(FACETYPE_None);
}









bool TAIActionEvadeBackpedal::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10e014e0
{
	if (StateFailed(pAI, STATE_Goto))
		return false;


	if (!pAI->GetBrain()->Get_TargetObject())
		return false;







	if (!GetValidDangerFact(pAI))
		return false;








	return true;
}

bool TAIActionEvadeBackpedal::UpdateAction(TAI* pAI, float fElapsed) // FUNCTION: SHH 0x10e01540
{
	TVector vBackpedalPos;
	GetBackpedalPosition(pAI, vBackpedalPos);

	if (!TAIMgr::GetPathFinder()->StraightPathExists(pAI, vBackpedalPos, 0, 0))
		return false;

	TAIStateGoto* pStateGoto = (TAIStateGoto*)pAI->GetActiveState(STATE_Goto);
	if (pStateGoto)
	{
		pStateGoto->SetDestPosition(vBackpedalPos, TVector::ZERO, false);
		pStateGoto->SetDistanceThreshold(10.0f);
		return true;
	}

	return false;
}










bool TAIActionEvadeBackpedal::IsActionComplete(TAI* pAI) // FUNCTION: SHH 0x10e015e0
{
	return false;



}









void TAIActionEvadeBackpedal::GetBackpedalPosition(TAI* pAI, TVector& vBehindPos) // STUB: SHH 0x10e015f0 // Retail calls TVector::Set out of line inside inline Normal(const TVector&) in shared StdMathVector.h.
{
	TVector vToTargetDir = (pAI->GetBrain()->Get_TargetPosition() - pAI->GetPosition()).Normal();
	vBehindPos = pAI->GetPosition() + vToTargetDir * -72.0f;
	vBehindPos += pAI->GetOrientationPlane().n * 6.0f;
}










void TAIActionEvadeBackpedal::ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) // FUNCTION: SHH 0x10e01730
{
	ApplyWSEffect(pAI, pWorldStateCur, pWorldStateGoal);

}











TAIWMFact* TAIActionEvadeBackpedal::GetValidDangerFact(TAI* pAI) // FUNCTION: SHH 0x10e01760
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Danger, 1.0f);
	factQuery.SetDangerType(DANGERTYPE_EnemyCharacter, 1.0f);
	TAIWMFact* pFactDanger = pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (!pFactDanger ||
		pAI->GetBrain()->Get_TargetObject() != pFactDanger->GetTargetObject() ||
		TAITools::ObjectIsDead(pFactDanger->GetTargetObject()))
	{
		if (pFactDanger)
			pAI->GetWorkingMemory()->ClearWMFact(pFactDanger);
		pFactDanger = 0;
	}

	return pFactDanger;



}
