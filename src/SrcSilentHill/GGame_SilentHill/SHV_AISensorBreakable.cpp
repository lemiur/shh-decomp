#include "SHV_AISensorBreakable.h"
#include "AI.h"
#include "GO.h"
#include "IBreakable.h"
#include "SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIWorkingMemory.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "../../SrcCore/GCore/AITools.h"
#include <math.h>
#include "SHV_CharClassNames.h"
















// Sets nothing up beyond the base sensor.
TAISensorBreakables::TAISensorBreakables() // FUNCTION: SHH 0x10df96a0
{

}
// Has nothing to release beyond the members and the base sensor.
TAISensorBreakables::~TAISensorBreakables() // FUNCTION: SHH 0x10df9700
{

}






// Forgets all breakables that the AI remembered, looks for those within its sight radius, and remembers the
// ones that are close enough, unbroken and in a place where it may go.
bool TAISensorBreakables::UpdateSensor() // FUNCTION: SHH 0x10df9760
{
	m_dListTemp.Reserve(8);

	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Knowledge, 1.0f);
	factQuery.SetKnowledgeType(static_cast<EAIMemoryFactKnowledge>(KNOWLEDGE_Breakable), 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);

	TProximity sightProximity(m_pAI->GetPosition(), m_pAI->GetAttributes()->Get_SightRadius());
	TGO::List_GetNearObject(m_dListTemp, sightProximity, IBreakable::GetClassScriptDef(), true, static_cast<unsigned int>(-1), false);
	FilterBreakables(m_dListTemp);

	CreateBreakableMemoryFacts(m_dListTemp);

	m_dListTemp.Clear();

	return true;

}






// Stores each breakable in the AI's memory. The position is less certain the farther away the breakable is,
// down to a confidence of 0 for the farthest one.
void TAISensorBreakables::CreateBreakableMemoryFacts(const TArray<IObject *>& dList) // FUNCTION: SHH 0x10df9910
{
	IBreakable* pBreakable = 0;
	float fMaxDistSq = 0.0f;
	float fDistSq = 0.0f;

	for (int i = 0, maxLength = dList.Length(); i < maxLength; ++i)
	{
		pBreakable = (IBreakable*)dList[i];
		fDistSq = (pBreakable->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();
		if (fDistSq > fMaxDistSq)
		{
			fMaxDistSq = fDistSq;
		}
	}

	for (int i = 0, maxLength = dList.Length(); i < maxLength; ++i)
	{
		pBreakable = (IBreakable*)dList[i];
		fDistSq = (pBreakable->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();

		TAIWMFact* pBreakableFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Knowledge);
		if (pBreakableFact)
		{
			pBreakableFact->SetKnowledgeType(static_cast<EAIMemoryFactKnowledge>(KNOWLEDGE_Breakable), 1.0f);
			pBreakableFact->SetTargetObject(pBreakable->GetID(), 1.0f);
			pBreakableFact->SetPos(pBreakable->Mtx_GetPosition(), (fMaxDistSq - fDistSq) / fMaxDistSq);
			pBreakableFact->SetUpdateTime(TAITools::GetElapsedTime());
		}
	}
}







// Removes breakables that are beyond the distance at which the AI notices hints, already broken, or in a place
// where the AI may not go.
void TAISensorBreakables::FilterBreakables(TArray<IObject *>& dList) // FUNCTION: SHH 0x10df9af0
{
	IBreakable* pBreakable = 0;
	float fSenseDistSq = powf(m_pAI->GetAttributes()->Get_HintSenseDistance_Other(), 2.0f);

	for (int i = dList.Length() - 1; i >= 0; --i)
	{
		pBreakable = (IBreakable*)dList[i];

		if ((pBreakable->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared() > fSenseDistSq)
		{
			dList.Remove(dList.Idx(pBreakable));
			continue;
		}

		if (pBreakable->IsDead() == true)
		{
			dList.Remove(dList.Idx(pBreakable));
			continue;
		}

		if (!TAITools::CanMoveTo(m_pAI, pBreakable->Mtx_GetPosition(), 6.0f))
		{
			dList.Remove(dList.Idx(pBreakable));
			continue;
		}
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10df9de0 ??_ETAISensorBreakables@@UAEPAXI@Z
