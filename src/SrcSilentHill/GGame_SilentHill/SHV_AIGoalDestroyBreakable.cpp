#include "SHV_AIGoalDestroyBreakable.h"
#include "AI.h"
#include "GO.h"
#include "IBreakable.h"
#include "SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "AIDatabase.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/AIWorldState.h"
#include "ICharacter.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"
#undef GetObject













// Starts without a breakable. Unless the database says otherwise, a breakable counts as being in the way up to
// 360 units off and up to 45 degrees from the line to the target.
TAIGoalDestroyBreakable::TAIGoalDestroyBreakable() // FUNCTION: SHH 0x10e02e00
	: m_hBestBreakable(0), m_distanceThreshold(0.0f), m_maxAcceptableAngle(45.0f), m_maxAcceptableDistance(360.0f)
{
}
// Has nothing to release beyond the base goal.
TAIGoalDestroyBreakable::~TAIGoalDestroyBreakable() // FUNCTION: SHH 0x10e02e60
{

}
// Binds the goal to its AI and reads the distance and angle limits from the database record.
void TAIGoalDestroyBreakable::InitGoal(TAI* pAI, EAIGoalType eGoalType, TAIDB_GoalRecord* pRecord) // FUNCTION: SHH 0x10e02e80
{
	Parent::InitGoal(pAI, eGoalType, pRecord);
	GetCustomXMLData();
}
// Reads the distance and angle limits again after the AI database has been reloaded.
void TAIGoalDestroyBreakable::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10e02eb0
{
	Parent::NotifyDatabaseRefreshed();
	GetCustomXMLData();
}
// Reads the arrival distance and the limits for angle and distance. Missing fields keep the present values.
void TAIGoalDestroyBreakable::GetCustomXMLData() // FUNCTION: SHH 0x10e02ed0
{
	const TXMLCustomField* pFieldDistanceThreshold = m_pGoalRecord->GetCustomField(TIDStringLiteral("DistanceThreshold"));
	const TXMLCustomField* pFieldMaxAcceptableAngle = m_pGoalRecord->GetCustomField(TIDStringLiteral("MaxAcceptableAngle"));
	const TXMLCustomField* pFieldMaxAcceptableDistance = m_pGoalRecord->GetCustomField(TIDStringLiteral("MaxAcceptableDistance"));

	if (pFieldDistanceThreshold)
	{
		m_distanceThreshold = pFieldDistanceThreshold->GetAsFloat();
	}

	if (pFieldMaxAcceptableAngle)
	{
		m_maxAcceptableAngle = pFieldMaxAcceptableAngle->GetAsFloat();
	}

	if (pFieldMaxAcceptableDistance)
	{
		m_maxAcceptableDistance = pFieldMaxAcceptableDistance->GetAsFloat();
	}
}
// Makes the breakable the AI's scripted target, has it drop its old target and run there.
void TAIGoalDestroyBreakable::ActivateGoal() // FUNCTION: SHH 0x10e03100
{
	Parent::ActivateGoal();

	m_pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_Run);
	m_pAI->GetBrain()->Set_ScriptedTargetObject(m_hBestBreakable);
	m_pAI->GetBrain()->Set_DestDistanceThreshold(m_distanceThreshold);
	m_pAI->GetBrain()->Set_InvalidateTarget(true);
}
// Takes the breakable away as the scripted target and has the AI choose a target again.
void TAIGoalDestroyBreakable::DeactivateGoal() // FUNCTION: SHH 0x10e03190
{
	Parent::DeactivateGoal();

	m_pAI->GetBrain()->Set_MovementUrgency(MOVEURGENCY_None);
	m_pAI->GetBrain()->Set_ScriptedTargetObject(0);
	m_pAI->GetBrain()->Set_InvalidateTarget(true);
}
// Makes the goal relevant while a known breakable stands in the way of the target, and remembers which one.
void TAIGoalDestroyBreakable::CalculateGoalRelevance() // FUNCTION: SHH 0x10e031f0
{
	IBreakable* pBreakable = GetBestBlockingBreakable();


	if (!pBreakable)
	{
		m_fGoalRelevance = 0.0f;
	}
	else
	{
		m_hBestBreakable = pBreakable->GetID();
		m_fGoalRelevance = m_pAI->GetAttributes()->Get_GoalRelevance(m_eGoalType);
	}
}
// States what the plan must achieve: the chosen breakable is destroyed.
void TAIGoalDestroyBreakable::SetWSSatisfaction(TAIWorldState& worldState) // FUNCTION: SHH 0x10e03270
{
	worldState.SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed), 0, WST_HObject, m_hBestBreakable);
}
// Returns true once the breakable is gone, destroyed or no longer in the way.
bool TAIGoalDestroyBreakable::ReplanRequired() // FUNCTION: SHH 0x10e032a0
{



	if (Parent::ReplanRequired())
		return true;

	if (!m_hBestBreakable)
		return true;
	IBreakable* pBreakable = rtti_cast<IBreakable>(TGO::GetObject(m_hBestBreakable, false));
	if (!pBreakable)
		return true;
	if (pBreakable->IsDead())
		return true;

	if (!IsBreakableBlockingTarget(pBreakable))
		return true;

	return false;
}
// Adds all facts about breakables in the AI's memory to the list.
void TAIGoalDestroyBreakable::GetBreakableFactList(TArray<TAIWMFact *>& dBreakableFactList) // FUNCTION: SHH 0x10e03320
{
	const TArray<TAIWMFact *>& dFacts = m_pAI->GetWorkingMemory()->GetFactList();

	for (int i = 0, nFacts = dFacts.Length(); i < nFacts; ++i)
	{
		if (dFacts[i]->IsSet(TAIWMFact::FACTMASK_KnowledgeType) && dFacts[i]->GetKnowledgeType() == KNOWLEDGE_Breakable)
		{
			dBreakableFactList.Add(dFacts.At(i));
		}
	}
}
// Adds every breakable that the AI knows of and that stands in the way of its target to the list.
void TAIGoalDestroyBreakable::GetBlockingBreakableList(TArray<IBreakable *>& dBlockingBreakableList) // FUNCTION: SHH 0x10e033d0
{

	TArray<TAIWMFact *> dBreakableFactList;
	GetBreakableFactList(dBreakableFactList);


	if (dBreakableFactList.Length() == 0)
		return;

	for (int i = 0, nFacts = dBreakableFactList.Length(); i < nFacts; ++i)
	{
		IBreakable* pBreakable = GetBreakableFromFact(dBreakableFactList[i]);
		if (pBreakable && IsBreakableBlockingTarget(pBreakable))
		{
			dBlockingBreakableList.Add(pBreakable);
		}
	}
}
IBreakable* TAIGoalDestroyBreakable::GetBestBlockingBreakable() // FUNCTION: SHH 0x10e034b0
{

	if (!m_pAI->GetBrain()->Get_TargetObject())
		return NULL;

	TArray<IBreakable *> dBlockingBreakableList;
	GetBlockingBreakableList(dBlockingBreakableList);


	if (dBlockingBreakableList.Length() == 0)
		return NULL;

	float bestScore = INT_MAX;
	int bestIndex = 0;

	for (int i = 0, nBreakables = dBlockingBreakableList.Length(); i < nBreakables; ++i)
	{
		int breakableScore = GetBreakableScore(dBlockingBreakableList[i]);

		if (breakableScore < bestScore)
		{
			bestScore = breakableScore;
			bestIndex = i;
		}
	}

	return dBlockingBreakableList.At(bestIndex);
}
// Returns the breakable that a remembered fact is about, or null if it is gone or something else.
IBreakable* TAIGoalDestroyBreakable::GetBreakableFromFact(TAIWMFact* pFact) // FUNCTION: SHH 0x10e03600
{
	unsigned int hObject = pFact->GetTargetObject();

	if (!hObject)
		return NULL;

	return rtti_cast<IBreakable>(TGO::GetObject(hObject, false));
}
// Returns true if the breakable is between the AI and its target, within an angle that shrinks with distance.
bool TAIGoalDestroyBreakable::IsBreakableBlockingTarget(IBreakable* pBreakable) // FUNCTION: SHH 0x10e03640
{
	ASSERT(pBreakable);

	TVector vPos = m_pAI->GetCharacter()->Mtx_GetWorld().rl;
	TVector vTargetPos = m_pAI->GetBrain()->Get_TargetPosition();
	TVector vBreakablePos = pBreakable->Mtx_GetWorld().rl;

	TVector vToTarget = vPos - vTargetPos;




	TVector vToBreakable = vPos - vBreakablePos;


	float targetDistance = vToTarget.Length();
	float breakableDistance = vToBreakable.Length();


	float maxDistance = m_maxAcceptableDistance;
	if (targetDistance < breakableDistance)
		return false;
	if (breakableDistance > maxDistance)
		return false;

	vToTarget.Normalize();
	vToBreakable.Normalize();

	float angle = MACos((vToTarget ^ vToBreakable) / (vToTarget.Length() * vToBreakable.Length())) * 57.29578f;
	float maxAngle = (maxDistance - breakableDistance) / maxDistance * m_maxAcceptableAngle;


	if (angle > 180.0)
		angle = 360.0 - angle;

	if (angle > maxAngle)
		return false;
	return true;
}
float TAIGoalDestroyBreakable::GetBreakableScore(IBreakable* pBreakable) // FUNCTION: SHH 0x10e03900
{
	TVector vPos = m_pAI->GetCharacter()->Mtx_GetWorld().rl;
	TVector vBreakablePos = pBreakable->Mtx_GetWorld().rl;

	TVector vToBreakable = vPos - vBreakablePos;

	return vToBreakable.Length();
}


// FUNCTION: SHH 0x10e03cb0 ??_GTAIGoalDestroyBreakable@@UAEPAXI@Z


// FUNCTION: SHH 0x10e03cf0 ??0?$TArray@PAUIBreakable@@@@QAE@XZ
// FUNCTION: SHH 0x10e03d70 ??1?$TArray@PAUIBreakable@@@@UAE@XZ
// FUNCTION: SHH 0x10e03e60 ?OnHeapSwitch@?$TArray@PAUIBreakable@@@@UAEXXZ
// FUNCTION: SHH 0x10e03ea0 ?OnHeapReset@?$TArray@PAUIBreakable@@@@UAEXXZ
// FUNCTION: SHH 0x10e03f60 ?Add@?$TArray@PAUIBreakable@@@@QAEHABQAUIBreakable@@@Z
// FUNCTION: SHH 0x10e040c0 ??_E?$TArray@PAUIBreakable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e04100 ?At@?$TArray@PAUIBreakable@@@@QAEAAPAUIBreakable@@H@Z
// FUNCTION: SHH 0x10e041f0 ?Expand@?$TArray@PAUIBreakable@@@@AAEXH@Z
// FUNCTION: SHH 0x10e04290 ?MoveToNewBuffer@?$TArray@PAUIBreakable@@@@AAEXXZ
// FUNCTION: SHH 0x10e04340 ?SetAllocLength@?$TArray@PAUIBreakable@@@@QAEXH@Z
// FUNCTION: SHH 0x10e044f0 ?Allocate@?$TArray@PAUIBreakable@@@@CAPAPAUIBreakable@@H@Z
// FUNCTION: SHH 0x10e04540 ?Erase@?$TArray@PAUIBreakable@@@@QAEXPAPAUIBreakable@@0@Z












