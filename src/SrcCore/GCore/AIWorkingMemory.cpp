// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "Slayer/standard/StdPool.h"
#include "Slayer/standard/StdBitField.h"
#include "AIWorkingMemory.h"
#include "AITools.h"
#include "StdAssert.h"
#include "StdMemory.h"












































TAIWMFact::TAIWMFact() // FUNCTION: SHH 0x10619cd0
	: m_eFactType(FACT_INVALID), m_factFlags(0), m_hSourceObject(0), m_hTargetObject(0),
	  m_eNodeType(NODETYPE_INVALID), m_eHintType(HINTTYPE_INVALID), m_eDesireType(DESIRE_INVALID),
	  m_eTaskType(TASK_INVALID), m_eKnowledgeType(KNOWLEDGE_INVALID), m_index(-1),
	  m_bitsFactMask(), m_updateTime(0.0), m_isDeleted(false)
{
	m_factStimulus.m_eStimulusType = STIMTYPE_INVALID;
	m_factStimulus.m_stimulationDecreaseTime = 0.0f;
	m_factStimulus.m_stimulusID = (unsigned int)-1;
	m_factDamage.m_eDamageType = DAMAGETYPE_INVALID;
	m_factDamage.m_damageDir.Set(0.0f, 0.0f, 0.0f);
	m_factDamage.m_damageAmount = 0.0f;
	m_bitsFactMask.Clear();
}




TAIWMFact::~TAIWMFact() // FUNCTION: SHH 0x10619e50
{
}













void TAIWMFact::Save() // FUNCTION: SHH 0x10619e70
{
}

void TAIWMFact::Load() // FUNCTION: SHH 0x10619e80
{
}









void TAIWMFact::MarkForDeletion() // FUNCTION: SHH 0x10619e90
{
	m_isDeleted = true;
}

















































































































































































































































float TAIWMFact::GetConfidence(TAIWMFact::EAIFactMask eFactMask) const // FUNCTION: SHH 0x1061a3f0
{
	if (eFactMask < 0 || eFactMask >= FACTMASK_Count)
	{
		ASSERTMSG(0, "TAIWMFact::GetConfidence: Invalid FactMask!");
		return 0.0f;
	}

	ASSERTMSG(m_bitsFactMask.IsSet( eFactMask ), "TAIWMFact::GetConfidence: FactMask not set!");
	return m_confidences[eFactMask];
}









void TAIWMFact::SetConfidence(TAIWMFact::EAIFactMask eFactMask, float confidence) // FUNCTION: SHH 0x1061a530
{
	if (eFactMask < 0 || eFactMask >= FACTMASK_Count)
	{
		ASSERTMSG(0, "TAIWMFact::GetConfidence: Invalid FactMask!");
		return;
	}

	ASSERTMSG(m_bitsFactMask.IsSet( eFactMask ), "TAIWMFact::GetConfidence: FactMask not set!");
	m_confidences[eFactMask] = confidence;
}










void TAIWMFact::SetFactType(EAIMemoryFactType eFactType, float confidence) // FUNCTION: SHH 0x1061a670
{
	m_eFactType = eFactType;
	m_confidences[FACTMASK_FactType] = confidence;
	m_bitsFactMask.Set(FACTMASK_FactType);
}



void TAIWMFact::SetFactID(unsigned int eFactID, float confidence) // FUNCTION: SHH 0x1061a6b0
{
	m_factID = eFactID;
	m_confidences[FACTMASK_FactID] = confidence;
	m_bitsFactMask.Set(FACTMASK_FactID);
}



void TAIWMFact::SetFactFlags(unsigned int factFlags, float confidence) // FUNCTION: SHH 0x1061a6f0
{
	m_factFlags = factFlags;
	m_confidences[FACTMASK_FactFlags] = confidence;
	m_bitsFactMask.Set(FACTMASK_FactFlags);
}



void TAIWMFact::SetSourceObject(unsigned int hSourceObject, float confidence) // FUNCTION: SHH 0x1061a730
{
	m_hSourceObject = hSourceObject;
	m_confidences[FACTMASK_SourceObject] = confidence;
	m_bitsFactMask.Set(FACTMASK_SourceObject);
}



void TAIWMFact::SetTargetObject(unsigned int hTargetObject, float confidence) // FUNCTION: SHH 0x1061a770
{
	m_hTargetObject = hTargetObject;
	m_confidences[FACTMASK_TargetObject] = confidence;
	m_bitsFactMask.Set(FACTMASK_TargetObject);
}



void TAIWMFact::SetHintType(EAIHintType eHintType, float confidence) // FUNCTION: SHH 0x1061a7b0
{
	m_eHintType = eHintType;
	m_confidences[FACTMASK_HintType] = confidence;
	m_bitsFactMask.Set(FACTMASK_HintType);
}



void TAIWMFact::SetNodeType(EAINodeType eNodeType, float confidence) // FUNCTION: SHH 0x1061a7f0
{
	m_eNodeType = eNodeType;
	m_confidences[FACTMASK_NodeType] = confidence;
	m_bitsFactMask.Set(FACTMASK_NodeType);
}



void TAIWMFact::SetDesireType(EAIMemoryFactDesire eDesireType, float confidence) // FUNCTION: SHH 0x1061a830
{
	m_eDesireType = eDesireType;
	m_confidences[FACTMASK_DesireType] = confidence;
	m_bitsFactMask.Set(FACTMASK_DesireType);
}



void TAIWMFact::SetTaskType(EAIMemoryFactTask eTaskType, float confidence) // FUNCTION: SHH 0x1061a870
{
	m_eTaskType = eTaskType;
	m_confidences[FACTMASK_TaskType] = confidence;
	m_bitsFactMask.Set(FACTMASK_TaskType);
}



void TAIWMFact::SetKnowledgeType(EAIMemoryFactKnowledge eKnowledgeType, float confidence) // FUNCTION: SHH 0x1061a8b0
{
	m_eKnowledgeType = eKnowledgeType;
	m_confidences[FACTMASK_KnowledgeType] = confidence;
	m_bitsFactMask.Set(FACTMASK_KnowledgeType);
}



void TAIWMFact::SetDangerType(EAIDangerType eDangerType, float confidence) // FUNCTION: SHH 0x1061a8f0
{
	m_eDangerType = eDangerType;
	m_confidences[FACTMASK_DangerType] = confidence;
	m_bitsFactMask.Set(FACTMASK_DangerType);
}



void TAIWMFact::SetAmbushEventType(EAIAmbushEventType eAmbushType, float confidence) // FUNCTION: SHH 0x1061a930
{
	m_eAmbushEventType = eAmbushType;
	m_confidences[FACTMASK_AmbushEventType] = confidence;
	m_bitsFactMask.Set(FACTMASK_AmbushEventType);
}



void TAIWMFact::SetStimulus(EAIStimulusType eStimulusType, unsigned int stimulusID, float confidence) // FUNCTION: SHH 0x1061a970
{
	m_factStimulus.m_eStimulusType = eStimulusType;
	m_factStimulus.m_stimulusID = stimulusID;
	m_confidences[FACTMASK_Stimulus] = confidence;
	m_bitsFactMask.Set(FACTMASK_Stimulus);
}




void TAIWMFact::SetDamage(EAIDamageType eDamageType, float fDamageAmount, const TVector& vDamageDir, float confidence) // FUNCTION: SHH 0x1061a9b0
{
	m_factDamage.m_eDamageType = eDamageType;
	m_factDamage.m_damageAmount = fDamageAmount;
	m_factDamage.m_damageDir = vDamageDir;
	m_confidences[FACTMASK_Damage] = confidence;
	m_bitsFactMask.Set(FACTMASK_Damage);
}




void TAIWMFact::SetIndex(int index, float confidence) // FUNCTION: SHH 0x1061aa20
{
	m_index = index;
	m_confidences[FACTMASK_Index] = confidence;
	m_bitsFactMask.Set(FACTMASK_Index);
}



void TAIWMFact::SetPos(const TVector& pos, float confidence) // FUNCTION: SHH 0x1061aa60
{
	m_pos = pos;
	m_confidences[FACTMASK_Position] = confidence;
	m_bitsFactMask.Set(FACTMASK_Position);
}



void TAIWMFact::SetDir(const TVector& dir, float confidence) // FUNCTION: SHH 0x1061aab0
{
	m_dir = dir;
	m_confidences[FACTMASK_Direction] = confidence;
	m_bitsFactMask.Set(FACTMASK_Direction);
}



void TAIWMFact::SetRadius(float radius, float confidence) // FUNCTION: SHH 0x1061ab00
{
	m_radius = radius;
	m_confidences[FACTMASK_Radius] = confidence;
	m_bitsFactMask.Set(FACTMASK_Radius);
}



void TAIWMFact::SetTime(double time, float confidence) // FUNCTION: SHH 0x1061ab40
{
	m_time = time;
	m_confidences[FACTMASK_Time] = confidence;
	m_bitsFactMask.Set(FACTMASK_Time);
}



void TAIWMFact::SetStimulationDecreaseTime(double time) // FUNCTION: SHH 0x1061ab80
{
	m_factStimulus.m_stimulationDecreaseTime = (float)time;
}










EAIMemoryFactType TAIWMFact::GetFactType() const // FUNCTION: SHH 0x1061aba0
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_FactType ), "TAIWMFact::GetFactType: Type not set!");
	return m_eFactType;
}



unsigned int TAIWMFact::GetFactID() const // FUNCTION: SHH 0x1061ac50
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_FactID ), "TAIWMFact::GetFactID: ID not set!");
	return m_factID;
}



unsigned int TAIWMFact::GetFactFlags() const // FUNCTION: SHH 0x1061ad00
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_FactFlags ), "TAIWMFact::GetFactFlags: FactFlags not set!");
	return m_factFlags;
}



unsigned int TAIWMFact::GetSourceObject() const // FUNCTION: SHH 0x1061adb0
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_SourceObject ), "TAIWMFact::GetSourceObject: Source Object not set!");
	return m_hSourceObject;
}



unsigned int TAIWMFact::GetTargetObject() const // FUNCTION: SHH 0x1061ae60
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_TargetObject ), "TAIWMFact::GetTargetObject: Target Object not set!");
	return m_hTargetObject;
}



EAIHintType TAIWMFact::GetHintType() const // FUNCTION: SHH 0x1061af10
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_HintType ), "TAIWMFact::GetHintType: HintType not set!");
	return m_eHintType;
}



EAINodeType TAIWMFact::GetNodeType() const // FUNCTION: SHH 0x1061afc0
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_NodeType ), "TAIWMFact::GetNodeType: NodeType not set!");
	return m_eNodeType;
}



EAIMemoryFactDesire TAIWMFact::GetDesireType() const // FUNCTION: SHH 0x1061b070
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_DesireType ), "TAIWMFact::GetDesireType: DesireType not set!");
	return m_eDesireType;
}



EAIMemoryFactTask TAIWMFact::GetTaskType() const // FUNCTION: SHH 0x1061b120
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_TaskType ), "TAIWMFact::GetTaskType: TaskType not set!");
	return m_eTaskType;
}



EAIMemoryFactKnowledge TAIWMFact::GetKnowledgeType() const // FUNCTION: SHH 0x1061b1d0
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_KnowledgeType ), "TAIWMFact::GetKnowledgeType: KnowledgeType not set!");
	return m_eKnowledgeType;
}

EAIDangerType TAIWMFact::GetDangerType() const // FUNCTION: SHH 0x1061b280
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_DangerType ), "TAIWMFact::GetDangerType: DangerType not set!");
	return m_eDangerType;
}

EAIAmbushEventType TAIWMFact::GetAmbushEventType() const // FUNCTION: SHH 0x1061b330
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_AmbushEventType ), "TAIWMFact::GetAmbushEventType: AmbushEventType not set!");
	return m_eAmbushEventType;
}



void TAIWMFact::GetStimulus(EAIStimulusType* pStimulusType, unsigned int* pStimulusID) const // FUNCTION: SHH 0x1061b3e0
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Stimulus ), "TAIWMFact::GetStimulus: Stimulus not set!");
	if (pStimulusType)
	{
		*pStimulusType = m_factStimulus.m_eStimulusType;
	}
	if (pStimulusID)
	{
		*pStimulusID = m_factStimulus.m_stimulusID;
	}
}





void TAIWMFact::GetDamage(EAIDamageType* pDamageType, float* pDamageAmount, TVector* pDamageDir) const // FUNCTION: SHH 0x1061b4b0
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Damage ), "TAIWMFact::GetDamage: Damage not set!");
	if (pDamageType)
	{
		*pDamageType = m_factDamage.m_eDamageType;
	}
	if (pDamageAmount)
	{
		*pDamageAmount = m_factDamage.m_damageAmount;
	}
	if (pDamageDir)
	{
		*pDamageDir = m_factDamage.m_damageDir;
	}
}






int TAIWMFact::GetIndex() const // FUNCTION: SHH 0x1061b5b0
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Index ), "TAIWMFact::GetIndex: Index not set!");
	return m_index;
}



const TVector& TAIWMFact::GetPos() const // FUNCTION: SHH 0x1061b660
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Position ), "TAIWMFact::GetPos: Position not set!");
	return m_pos;
}



const TVector& TAIWMFact::GetDir() const // FUNCTION: SHH 0x1061b710
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Direction ), "TAIWMFact::GetDir: Direction not set!");
	return m_dir;
}



float TAIWMFact::GetRadius() const // FUNCTION: SHH 0x1061b7d0
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Radius ), "TAIWMFact::GetRadius: Radius not set!");
	return m_radius;
}



double TAIWMFact::GetTime() const // FUNCTION: SHH 0x1061b890
{
	ASSERTMSG(m_bitsFactMask.IsSet( FACTMASK_Time ), "TAIWMFact::GetTime: Time not set!");
	return m_time;
}



















TAIWorkingMemory::TAIWorkingMemory() // FUNCTION: SHH 0x1061b950
	: m_nextUnusedFactID(0), m_bGarbageExists(false), m_bCharFactsDirty(false)
{
	m_pdWMFacts = &m_dWMFacts;
}

TAIWorkingMemory::~TAIWorkingMemory() // FUNCTION: SHH 0x1061ba00
{
	ResetWorkingMemory();
}












void TAIWorkingMemory::ResetWorkingMemory() // FUNCTION: SHH 0x1061bac0
{
	TAIWMFact* pFact;
	TAIWMFact** itFact;
	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		m_factPool.Free(pFact);
	}
	m_dWMFacts.Reset();
	m_bGarbageExists = false;
	m_dCachedEnemies.Reset();
	m_dCachedFriendlies.Reset();
	m_nextUnusedFactID = 0;
}












void TAIWorkingMemory::Save() // FUNCTION: SHH 0x1061bb50
{
}

void TAIWorkingMemory::Load() // FUNCTION: SHH 0x1061bb60
{
}












TAIWMFact* TAIWorkingMemory::CreateWMFact(EAIMemoryFactType eFactType) // FUNCTION: SHH 0x1061bb70
{
	Mem_PushCategory("AI_AI_MEMCAT_WORKINGMEMORY", MEMORYGROUP_PROGRAMMING);
	TAIWMFact* pFact = m_factPool.Alloc();
	if (pFact)
	{
		pFact->SetFactType(eFactType, 1.0f);
		pFact->SetFactID(m_nextUnusedFactID, 1.0f);
		++m_nextUnusedFactID;
		m_dWMFacts.Add(pFact);
		EventFactCreated(pFact);
	}
	Mem_PopCategory("AI_AI_MEMCAT_WORKINGMEMORY");
	return pFact;
}















void TAIWorkingMemory::ClearWMFact(const TAIWMFact& factQuery) // FUNCTION: SHH 0x1061bc10
{
	TAIWMFact* pFact;
	TAIWMFact** itFact;
	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->MatchesQuery(factQuery))
		{
			EventFactDeleted(pFact);
			pFact->MarkForDeletion();
			m_bGarbageExists = true;
			break;
		}
	}
}












void TAIWorkingMemory::ClearWMFact(TAIWMFact* pFactRemove) // FUNCTION: SHH 0x1061bc90
{
	EventFactDeleted(pFactRemove);
	pFactRemove->MarkForDeletion();
	m_bGarbageExists = true;
}









void TAIWorkingMemory::ClearWMFacts(const TAIWMFact& factQuery) // FUNCTION: SHH 0x1061bcc0
{
	TAIWMFact* pFact;
	TAIWMFact** itFact;
	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->MatchesQuery(factQuery))
		{
			EventFactDeleted(pFact);
			pFact->MarkForDeletion();
			m_bGarbageExists = true;
		}
	}
}










void TAIWorkingMemory::CollectGarbage() // FUNCTION: SHH 0x1061bd40
{
	if (!m_bGarbageExists)
	{
		return;
	}
	TAIWMFact* pFact;
	TAIWMFact** itFact = m_dWMFacts.Begin();
	while (itFact != m_dWMFacts.End())
	{
		pFact = *itFact;
		if (pFact->IsDeleted())
		{
			m_factPool.Free(pFact);
			m_dWMFacts.Erase(itFact, itFact + 1);
			itFact = m_dWMFacts.Begin();
		}
		else
		{
			++itFact;
		}
	}
	m_bGarbageExists = false;
}

















TAIWMFact* TAIWorkingMemory::FindWMFact(const TAIWMFact& factQuery) // FUNCTION: SHH 0x1061bdf0
{
	TAIWMFact* pFact;
	for (TAIWMFact* const* itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->MatchesQuery(factQuery))
		{
			return pFact;
		}
	}
	return 0;
}














int TAIWorkingMemory::CountMatches(const TAIWMFact& factQuery) const // FUNCTION: SHH 0x1061be60
{
	TAIWMFact* pFact;
	int MatchCount = 0;
	for (TAIWMFact* const* itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->IsSet(TAIWMFact::FACTMASK_SourceObject) && pFact->GetSourceObject() != 0 && TAITools::ObjectIsDead(pFact->GetSourceObject()))
		{
			pFact->MarkForDeletion();
			continue;
		}
		if (pFact->IsSet(TAIWMFact::FACTMASK_TargetObject) && pFact->GetTargetObject() != 0 && TAITools::ObjectIsDead(pFact->GetTargetObject()))
		{
			pFact->MarkForDeletion();
			continue;
		}
		if (pFact->MatchesQuery(factQuery))
		{
			++MatchCount;
		}
	}
	return MatchCount;
}

































































































































































































































































































void TAIWorkingMemory::FindWMFacts(const TAIWMFact& factQuery, TArray<TAIWMFact *>& dList) // FUNCTION: SHH 0x1061c860
{
	TAIWMFact* pFact;
	TAIWMFact** itFact;
	for (itFact = m_dWMFacts.Begin(); itFact != m_dWMFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact->MatchesQuery(factQuery))
		{
			dList.Add(pFact);
		}
	}
}







































































































































































































































































































































void TAIWorkingMemory::CollectFactsUnupdated(EAIMemoryFactType eFactType, TArray<TAIWMFact*>* pOutFactList, double fComparisonTime) // FUNCTION: SHH 0x1061d1f0
{

	TAIWMFact* pFact;
	for (TAIWMFact** ppFact = m_dWMFacts.Begin(); ppFact != m_dWMFacts.End(); ++ppFact)
	{


		pFact = *ppFact;
		if (pFact->IsDeleted())
		{
			continue;
		}



		if (pFact->GetFactType() != eFactType)
		{
			continue;
		}



		if (pFact->GetUpdateTime() >= fComparisonTime)
		{
			continue;
		}



		if (pFact->GetStimulationDecreaseTime() >= fComparisonTime)
		{
			continue;
		}

		pOutFactList->Add(pFact);
	}
}

void TAIWorkingMemory::EventFactCreated(TAIWMFact* pFact) // FUNCTION: SHH 0x1061d2b0
{
	if (!pFact)
	{
		return;
	}
	switch (pFact->GetFactType())
	{
	case FACT_Character:
		m_bCharFactsDirty = true;
		break;
	}
}

void TAIWorkingMemory::EventFactDeleted(TAIWMFact* pFact) // FUNCTION: SHH 0x1061d2f0
{
	if (!pFact)
	{
		return;
	}
	switch (pFact->GetFactType())
	{
	case FACT_Character:
		m_bCharFactsDirty = true;
		break;
	}
}

const TArray<unsigned int>& TAIWorkingMemory::GetCachedEnemies(TAI* pAI) // FUNCTION: SHH 0x1061d330
{
	m_bCharFactsDirty = true;
	if (m_bCharFactsDirty)
	{
		UpdateCachedCharacters(pAI);
	}
	return m_dCachedEnemies;
}

const TArray<unsigned int>& TAIWorkingMemory::GetCachedFriendlies(TAI* pAI) // FUNCTION: SHH 0x1061d370
{
	if (m_bCharFactsDirty)
	{
		UpdateCachedCharacters(pAI);
	}
	return m_dCachedFriendlies;
}

void TAIWorkingMemory::DirtyCachedCharacters() // FUNCTION: SHH 0x1061d3a0
{
	m_bCharFactsDirty = true;
}























// FUNCTION: SHH 0x1061e2d0 ??_ETAIWMFact@@UAEPAXI@Z
// FUNCTION: SHH 0x1061e310 ??_ETAIWorkingMemory@@UAEPAXI@Z
// FUNCTION: SHH 0x1061e350 ?Set@?$TBitField@$0BD@@@QAEXI@Z

// FUNCTION: SHH 0x1061e3d0 ??0?$TArray@PAUTAIWMFact@@@@QAE@XZ
// FUNCTION: SHH 0x1061e450 ??1?$TArray@PAUTAIWMFact@@@@UAE@XZ
// FUNCTION: SHH 0x1061e540 ?Clear@?$TArray@PAUTAIWMFact@@@@QAEXXZ
// FUNCTION: SHH 0x1061e5c0 ?Reset@?$TArray@PAUTAIWMFact@@@@QAEXXZ
// FUNCTION: SHH 0x1061e670 ?OnHeapSwitch@?$TArray@PAUTAIWMFact@@@@UAEXXZ
// FUNCTION: SHH 0x1061e6b0 ?OnHeapReset@?$TArray@PAUTAIWMFact@@@@UAEXXZ
// FUNCTION: SHH 0x1061e770 ?Add@?$TArray@PAUTAIWMFact@@@@QAEHABQAUTAIWMFact@@@Z
// FUNCTION: SHH 0x1061e8d0 ?Sort@?$TArray@PAUTAIWMFact@@@@QAEXP6AHPBQAUTAIWMFact@@0@Z@Z
// FUNCTION: SHH 0x1061ec80 ??_E?$TArray@PAUTAIWMFact@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1061ed60 ?At@?$TArray@PAUTAIWMFact@@@@QAEAAPAUTAIWMFact@@H@Z
// FUNCTION: SHH 0x1061ee50 ?Erase@?$TArray@PAUTAIWMFact@@@@QAEXPAPAUTAIWMFact@@0@Z
// FUNCTION: SHH 0x1061ef30 ?Sort@?$TArray@PAUTAIWMFact@@@@QAEXHHP6AHPBQAUTAIWMFact@@0@Z@Z
// FUNCTION: SHH 0x1061f040 ?Expand@?$TArray@PAUTAIWMFact@@@@AAEXH@Z
// FUNCTION: SHH 0x1061f0e0 ?MoveToNewBuffer@?$TArray@PAUTAIWMFact@@@@AAEXXZ
// FUNCTION: SHH 0x1061f3f0 ?SetAllocLength@?$TArray@PAUTAIWMFact@@@@QAEXH@Z
// FUNCTION: SHH 0x1061f5a0 ?Allocate@?$TArray@PAUTAIWMFact@@@@CAPAPAUTAIWMFact@@H@Z

template TArray<TAIWMFact*>::TArray();
template TArray<TAIWMFact*>::~TArray();
template void TArray<TAIWMFact*>::Clear();
template void TArray<TAIWMFact*>::Reset();
template void TArray<TAIWMFact*>::OnHeapSwitch();
template void TArray<TAIWMFact*>::OnHeapReset();
template int TArray<TAIWMFact*>::Add(TAIWMFact* const&);
template void TArray<TAIWMFact*>::Sort(int (__cdecl*)(TAIWMFact* const*, TAIWMFact* const*));
template TAIWMFact*& TArray<TAIWMFact*>::At(int);
template void TArray<TAIWMFact*>::Erase(TAIWMFact**, TAIWMFact**);
template void TArray<TAIWMFact*>::Sort(int, int, int (__cdecl*)(TAIWMFact* const*, TAIWMFact* const*));
template void TArray<TAIWMFact*>::Expand(int);
template void TArray<TAIWMFact*>::MoveToNewBuffer();
template void TArray<TAIWMFact*>::SetAllocLength(int);
template TAIWMFact** TArray<TAIWMFact*>::Allocate(int);

// FUNCTION: SHH 0x1061e900 ?OnHeapSwitch@?$TSimplePool@UTAIWMFact@@@@UAEXXZ
template void TSimplePool<TAIWMFact>::OnHeapSwitch();
// FUNCTION: SHH 0x1061e930 ?OnHeapReset@?$TSimplePool@UTAIWMFact@@@@UAEXXZ
template void TSimplePool<TAIWMFact>::OnHeapReset();
// FUNCTION: SHH 0x1061e980 ??0?$TSimplePool@UTAIWMFact@@@@QAE@XZ
template TSimplePool<TAIWMFact>::TSimplePool();
// FUNCTION: SHH 0x1061ea40 ??1?$TSimplePool@UTAIWMFact@@@@UAE@XZ
template TSimplePool<TAIWMFact>::~TSimplePool();
// FUNCTION: SHH 0x1061eac0 ?Alloc@?$TSimplePool@UTAIWMFact@@@@QAEPAUTAIWMFact@@XZ
template TAIWMFact* TSimplePool<TAIWMFact>::Alloc();
// FUNCTION: SHH 0x1061eb90 ?Free@?$TSimplePool@UTAIWMFact@@@@QAEXPAUTAIWMFact@@@Z
template void TSimplePool<TAIWMFact>::Free(TAIWMFact*);
// FUNCTION: SHH 0x1061ecc0 ??_G?$TSimplePool@UTAIWMFact@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1061f190 ?GetMemory@?$TSimplePool@UTAIWMFact@@@@AAEPAUSimplePoolNode@1@XZ
template TSimplePool<TAIWMFact>::SimplePoolNode* TSimplePool<TAIWMFact>::GetMemory();
// FUNCTION: SHH 0x1061f290 ?Reset@?$TSimplePool@UTAIWMFact@@@@QAEXXZ
template void TSimplePool<TAIWMFact>::Reset();
