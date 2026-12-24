#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "AISensorBaseStimulatable.h"
#include "AIWorkingMemory.h"
#include "AIDatabase.h"
#include "AIMgr.h"
#include "AITools.h"
#include "AI.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "StdString.h"
#include "IContainmentRegion.h"
#include "AIBrain.h"
#include "ICharacter.h"
#include "GO.h"























// Sets the maximum confidence to 1. The threshold only controls the AI's alarm level, which nothing reads.
TAISensorBaseStimulatable::TAISensorBaseStimulatable() // FUNCTION: SHH 0x1068cc60
	: m_fLastSensorUpdate(0.0f), m_fStimulationThreshold(1.0f), m_fStimulationMax(1.0f)
{

}
// Has nothing to release beyond the members.
TAISensorBaseStimulatable::~TAISensorBaseStimulatable() // FUNCTION: SHH 0x1068cd00
{

}








// Does nothing: pending stimuli and reaction delays are not saved.
void TAISensorBaseStimulatable::Save() // FUNCTION: SHH 0x1068cd70
{

}
// Does nothing: pending stimuli and reaction delays are not loaded.
void TAISensorBaseStimulatable::Load() // FUNCTION: SHH 0x1068cd80
{

}









// Tells the brain to choose a new action and target when a reaction delay has run out, and sends off the
// stimuli that this sensor queued. Returns false if there was neither.
bool TAISensorBaseStimulatable::UpdateSensor() // FUNCTION: SHH 0x1068cd90
{


	if (!Parent::UpdateSensor())
	{
		return false;
	}

	m_fLastSensorUpdate = TAITools::GetElapsedTime();




	if (m_dReactionDelays.Length() == 0 && m_dStimuli.Length() == 0)
	{
		return false;
	}

	float fTime = TAITools::GetElapsedTime();





	TAIWMFact* pFact = 0;
	TAIWMFact** itFact = m_dReactionDelays.Begin();
	while (itFact != m_dReactionDelays.End())
	{
		pFact = *itFact;
		if (fTime >= pFact->GetUpdateTime())
		{
			m_dReactionDelays.Erase(itFact, itFact + 1);
			itFact = m_dReactionDelays.Begin();
			m_pAI->GetBrain()->Set_SelectAction(true);
			m_pAI->GetBrain()->Set_SelectTarget(true);
		}
		else
		{
			++itFact;
		}
	}




	TAIStimulusRecordCreateStruct* pStimulus;

	for (TAIStimulusRecordCreateStruct* itStim = m_dStimuli.Begin(); itStim != m_dStimuli.End(); ++itStim)
	{
		pStimulus = itStim;
		TAIMgr::GetStimulusMgr()->RegisterStimulus(*pStimulus);
	}

	m_dStimuli.Clear();

	return true;
}





// Decides whether the AI notices a stimulus, and returns true if so. The stimulus must be of a type this sensor
// senses, close enough, inside the AI's containment region if that limits its senses, and pass the subclass's
// own check. It is then kept in working memory, and its confidence grows with every call. A random reaction
// delay may apply.
bool TAISensorBaseStimulatable::StimulateSensor(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x1068cf00
{
	if (!m_pAI)
	{
		return false;
	}

	if (!m_pSensorRecord)
	{
		return false;
	}

	if (!pStimulusRecord)
	{
		return false;
	}

	if (!(m_pSensorRecord->dwStimulusTypes & pStimulusRecord->m_eStimulusType))
	{
		return false;
	}

	float fDistSq = (pStimulusRecord->m_vStimulusPos - m_pAI->GetPosition()).LengthSquared();
	if (fDistSq > GetSenseDistSq(pStimulusRecord->m_fDistance))
	{
		return false;
	}

	IContainmentRegion* pRegion = m_pAI->GetBrain()->Get_ContainmentRegion();
	if (pRegion && pRegion->ContainsSenses())
	{
		if (!pRegion->PointInRegion(pStimulusRecord->m_vStimulusPos, m_pAI->m_pCharacter->GetPrimaryBoundHeight() * 0.5))
		{
			return false;
		}
	}

	float fRateModifier = 1.0f;
	if (!DoComplexCheck(pStimulusRecord, fRateModifier))
	{
		return false;
	}

	TAIWMFact* pFact = CreateWorkingMemoryFact(pStimulusRecord);
	if (!pFact)
	{
		return false;
	}

	TAIDB_StimulusRecord* pStimulusDB = GetStimulusDBRecord(pStimulusRecord);

	pFact->SetFactFlags(0, 1.0f);

	SetFactTargetObject(pFact, pStimulusRecord);

	{
		float fConfidence = 0.0f;
		if (pFact->IsSet(TAIWMFact::FACTMASK_Stimulus))
		{
			fConfidence = pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus);
		}
		fConfidence = IncreaseStimulation(fConfidence, fRateModifier, pStimulusRecord, pStimulusDB);
		if (fConfidence > 1.0)
		{
			fConfidence = 1.0f;
		}
		SetFactStimulus(pFact, pStimulusRecord, fConfidence);
		SetFactStimulusPos(pFact, pStimulusRecord, fConfidence);
	}

	pFact->SetDir(pStimulusRecord->m_vStimulusDir, 1.0f);
	pFact->SetRadius(pStimulusRecord->m_fDistance, 1.0f);

	if (pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) >= m_fStimulationThreshold)
	{
		m_pAI->GetBrain()->Set_AlarmLevel(pStimulusRecord->m_nStimulusAlarmLevel);
	}

	if (pStimulusRecord->m_pAIDB_Stimulus->v2ReactionDelay.y > 0.0)
	{
		float fUpdateTime = TGO::RandInRange(pStimulusRecord->m_pAIDB_Stimulus->v2ReactionDelay.x, pStimulusRecord->m_pAIDB_Stimulus->v2ReactionDelay.y) + pStimulusRecord->m_fTimeStamp;
		pFact->SetUpdateTime(fUpdateTime);
		m_dReactionDelays.Add(pFact);
		if (ReactionDelayexists(pFact))
		{
			return true;
		}
	}

	pFact->SetUpdateTime(pStimulusRecord->m_fTimeStamp);
	return true;
}

















































// Returns true if the AI is still waiting to react to this fact.
bool TAISensorBaseStimulatable::ReactionDelayexists(TAIWMFact* pFact) // FUNCTION: SHH 0x1068d2c0
{


	if (!pFact)
	{
		return false;
	}






	TAIWMFact* pCurFact = 0;
	for (TAIWMFact** itFact = m_dReactionDelays.Begin(); itFact != m_dReactionDelays.End(); ++itFact)
	{
		pCurFact = *itFact;
		if (pCurFact == pFact)
		{
			return true;
		}
	}

	return false;
}








// Queues a stimulus that is registered for all AIs at this sensor's next update.
void TAISensorBaseStimulatable::DispatchStimulus(const TAIStimulusRecordCreateStruct& createStruct) // FUNCTION: SHH 0x1068d330
{
	m_dStimuli.Add(createStruct);
}









// Stores the type and ID of the stimulus in the fact, with the given confidence.
void TAISensorBaseStimulatable::SetFactStimulus(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord, float fConfidence) // FUNCTION: SHH 0x1068d350
{


	if (!pFact || !pStimRecord)
		return;

	pFact->SetStimulus(pStimRecord->m_eStimulusType, pStimRecord->m_stimulusID, fConfidence);


}









// Stores the place where the stimulus happened in the fact, with the given confidence.
void TAISensorBaseStimulatable::SetFactStimulusPos(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord, float fConfidence) // FUNCTION: SHH 0x1068d390
{


	if (!pFact || !pStimRecord)
		return;

	pFact->SetPos(pStimRecord->m_vStimulusPos, fConfidence);

}









// Stores the source of the stimulus as the object the fact is about.
void TAISensorBaseStimulatable::SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x1068d3d0
{


	if (!pFact || !pStimRecord)
		return;

	pFact->SetTargetObject(pStimRecord->m_hStimulusSource, 1.0f);

}








// Lets the AI slowly forget what it no longer senses: lowers the confidence of those facts and removes a fact
// when its confidence reaches 0.
void TAISensorBaseStimulatable::DestimulateSensor() // FUNCTION: SHH 0x1068d400
{




	if (!m_pAI)
	{
		ASSERTMSG(0, "TAISensorBaseStimulatable::DestimulateSensor(): Invalid AI ptr.");
		return;
	}







	EAIStimulusType eStimType;
	TAIDB_StimulusRecord* pStimulus = 0;
	static TArray<TAIWMFact*> s_UnstimulatedFacts;
	s_UnstimulatedFacts.Clear();

	FindUnstimulatedWorkingMemoryFacts(&s_UnstimulatedFacts);






	TAIWMFact* pFact = 0;
	for (TAIWMFact** itFact = s_UnstimulatedFacts.Begin(); itFact != s_UnstimulatedFacts.End(); ++itFact)
	{
		pFact = *itFact;
		if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Stimulus))
		{

			pFact->GetStimulus(&eStimType, 0);
			pStimulus = TAIDatabaseMgr::GetInstance()->GetStimulusRecord(eStimType);
			float fStimulation = DecreaseStimulation(pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus), pStimulus);


			if (fStimulation > 0.0f)
			{
				pFact->SetConfidence(TAIWMFact::FACTMASK_Stimulus, fStimulation);
				pFact->SetConfidence(TAIWMFact::FACTMASK_Position, fStimulation);
				pFact->SetStimulationDecreaseTime(TAITools::GetElapsedTime());
			}
			else
			{
				m_pAI->GetWorkingMemory()->ClearWMFact(pFact);
			}
		}
	}
}








// Returns the database settings for the type of this stimulus, or NULL if there is no stimulus.
TAIDB_StimulusRecord* TAISensorBaseStimulatable::GetStimulusDBRecord(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x1068d620
{



	if (!pStimulusRecord)
	{
		return 0;
	}
	return pStimulusRecord->m_pAIDB_Stimulus;

}










// Returns the confidence after another moment of sensing the stimulus. It grows at a rate that depends on how
// alert the AI is, up to the sensor's maximum. Also makes the brain choose its target again.
float TAISensorBaseStimulatable::IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x1068d640
{
	if (!pStimulus)
	{
		return 0.0f;
	}





	float fRate = 0.0f;
	EAIAwareness eAwareness = m_pAI->GetBrain()->Get_Awareness();
	if (eAwareness == AWARE_Alert)
		fRate = pStimulus->fStimulationIncreaseRateAlert;
	else if (eAwareness == AWARE_Suspicious)
		fRate = pStimulus->fStimulationIncreaseRateSuspicious;
	else
		fRate = pStimulus->fStimulationIncreaseRateUnalert;









	float fTimeDelta = TAITools::GetElapsedTime() - m_fLastSensorUpdate;
	fCurrentStim = (MathMin(m_fStimulationMax, fCurrentStim + MathMax(fTimeDelta, m_pAI->GetSenseUpdateRate()) * fRate * fRateModifier));








	AI_DEBUG_MSG(32, m_pAI, "Senses", TString("%s + to %.2f in \"%s\", src=%d, tgt=%d.", TAITools::StimulusNameFromEnum(pStimulus->eStimulusType), fCurrentStim, TAITools::SensorTypeNameFromEnum(m_eSensorType), pStimRecord->m_hStimulusSource, pStimRecord->m_hStimulusTarget));

	m_pAI->GetBrain()->Set_SelectTarget(true);

	return fCurrentStim;

}







// Returns the confidence after a moment without the stimulus. It falls at a rate that depends on how alert the
// AI is, but not below 0.
float TAISensorBaseStimulatable::DecreaseStimulation(float fCurrentStim, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x1068d850
{


	if (!pStimulus)
	{
		return 0.0f;
	}





	float fRate = 0.0f;
	EAIAwareness eAwareness = m_pAI->GetBrain()->Get_Awareness();
	if (eAwareness == AWARE_Alert)
		fRate = pStimulus->fStimulationDecreaseRateAlert;
	else if (eAwareness == AWARE_Suspicious)
		fRate = pStimulus->fStimulationDecreaseRateSuspicious;
	else
		fRate = pStimulus->fStimulationDecreaseRateUnalert;









	if (fRate > 0.0f && fCurrentStim > 0.0f)
	{
		float fTimeDelta = TAITools::GetElapsedTime() - m_fLastSensorUpdate;
		fCurrentStim = MMax(0.0f, fCurrentStim - MMax(fTimeDelta, m_pAI->GetSenseUpdateRate()) * fRate);






		AI_DEBUG_MSG(32, m_pAI, "Senses", TString("Stim- to %.2f for \"%s\" (stim:%s).", fCurrentStim, TAITools::SensorTypeNameFromEnum(m_eSensorType), TAITools::StimulusNameFromEnum(pStimulus->eStimulusType)));
	}
	return fCurrentStim;
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1068ddf0 ??_GTAISensorBaseStimulatable@@UAEPAXI@Z
// FUNCTION: SHH 0x1068e410 ??0TAIStimulusRecordCreateStruct@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1068eb80 ??4TAIStimulusRecordCreateStruct@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1068de30 ??0?$TArray@UTAIStimulusRecordCreateStruct@@@@QAE@XZ

// FUNCTION: SHH 0x1068deb0 ??1?$TArray@UTAIStimulusRecordCreateStruct@@@@UAE@XZ

// FUNCTION: SHH 0x1068dfc0 ?Clear@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAEXXZ

// FUNCTION: SHH 0x1068e060 ?OnHeapSwitch@?$TArray@UTAIStimulusRecordCreateStruct@@@@UAEXXZ

// FUNCTION: SHH 0x1068e0a0 ?OnHeapReset@?$TArray@UTAIStimulusRecordCreateStruct@@@@UAEXXZ

// FUNCTION: SHH 0x1068e180 ?Add@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAEHABUTAIStimulusRecordCreateStruct@@@Z

// FUNCTION: SHH 0x1068e5f0 ?Expand@?$TArray@UTAIStimulusRecordCreateStruct@@@@AAEXH@Z

// FUNCTION: SHH 0x1068e690 ?MoveToNewBuffer@?$TArray@UTAIStimulusRecordCreateStruct@@@@AAEXXZ

// FUNCTION: SHH 0x1068e710 ?SetAllocLength@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAEXH@Z

// FUNCTION: SHH 0x1068e880 ?Allocate@?$TArray@UTAIStimulusRecordCreateStruct@@@@CAPAUTAIStimulusRecordCreateStruct@@H@Z

// FUNCTION: SHH 0x1068e8d0 ??$UninitializedCopy@PAUTAIStimulusRecordCreateStruct@@PAU1@@opt@@YAXPAUTAIStimulusRecordCreateStruct@@00@Z

// FUNCTION: SHH 0x1068e9a0 ?Erase@?$TArray@UTAIStimulusRecordCreateStruct@@@@QAEXPAUTAIStimulusRecordCreateStruct@@0@Z

// FUNCTION: SHH 0x1068eab0 ??$Move@PAUTAIStimulusRecordCreateStruct@@PAU1@@opt@@YAXPAUTAIStimulusRecordCreateStruct@@00@Z

// FUNCTION: SHH 0x1068e3d0 ??_G?$TArray@UTAIStimulusRecordCreateStruct@@@@UAEPAXI@Z
