// include: c:\slayer\pc\srccore\gcore
#include "SHV_AISensorNurseHearDisturbance.h"
#include "AI.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "AIDebug.h"
#include "AIStimulusMgr.h"
#include "AITools.h"


























TAISensorNurseHearDisturbance::TAISensorNurseHearDisturbance() // FUNCTION: SHH 0x10dfd640
{
	m_fSuspiciousSetConf = 1.0f;
	m_fSuspiciousDecreaseRate = 0.5f;
	m_fAlertSetConf = 1.0f;
	m_fAlertDecreaseRate = 0.2f;
	m_fRelaxedSetConf = 0.2f;
}







void TAISensorNurseHearDisturbance::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10dfd6c0
{
	Parent::InitSensor(eSensorType, pAI);

	NotifyDatabaseRefreshed();
}

void TAISensorNurseHearDisturbance::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10dfd6f0
{
	Parent::NotifyDatabaseRefreshed();

	TAIDB_SensorRecord* pSensorDB = m_pSensorRecord;
	const TXMLCustomField* pField_RelaxedSet = pSensorDB->GetCustomField(TIDStringLiteral("Relaxed_SetConfidence"));
	const TXMLCustomField* pField_SuspiciousSet = pSensorDB->GetCustomField(TIDStringLiteral("Suspicious_SetConfidence"));
	const TXMLCustomField* pField_AlertSet = pSensorDB->GetCustomField(TIDStringLiteral("Alert_SetConfidence"));

	const TXMLCustomField* pField_SuspiciousDecrease = pSensorDB->GetCustomField(TIDStringLiteral("Suspicious_DecreaseRate"));
	const TXMLCustomField* pField_AlertDecrease = pSensorDB->GetCustomField(TIDStringLiteral("Alert_DecreaseRate"));

	if (pField_RelaxedSet)
		m_fRelaxedSetConf = pField_RelaxedSet->GetAsFloat();
	if (pField_SuspiciousSet)
		m_fSuspiciousSetConf = pField_SuspiciousSet->GetAsFloat();
	if (pField_AlertSet)
		m_fAlertSetConf = pField_AlertSet->GetAsFloat();

	if (pField_SuspiciousDecrease)
		m_fSuspiciousDecreaseRate = pField_SuspiciousDecrease->GetAsFloat();
	if (pField_AlertDecrease)
		m_fAlertDecreaseRate = pField_AlertDecrease->GetAsFloat();
}










float TAISensorNurseHearDisturbance::IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus) // STUB: SHH 0x10dfda70 // 10 bytes: retail stores MathMin return into temp [ebp-0x40] before fCurrentStim
{



	if (pStimRecord->m_eStimulusType != STIMTYPE_FootstepSoundRun && pStimRecord->m_eStimulusType != STIMTYPE_FootstepSoundWalk)
	{
		return Parent::IncreaseStimulation(fCurrentStim, fRateModifier, pStimRecord, pStimulus);
	}

	float fIncreaseRate = 0.0f;



	switch (m_pAI->GetBrain()->Get_Awareness())
	{
	case AWARE_Relaxed:
		{
			fIncreaseRate = m_fRelaxedSetConf;
		}
		break;

	case AWARE_Suspicious:
	case AWARE_Alert:
		{
			if (m_pAI->GetBrain()->Get_TargetObject() != pStimRecord->m_hStimulusSource && TAITools::ShouldAttack(m_pAI, pStimRecord->m_hStimulusSource, true))
			{
				m_pAI->GetBrain()->Set_InvalidateTarget(true);
			}

			fIncreaseRate = (m_pAI->GetBrain()->Get_Awareness() == AWARE_Suspicious) ? m_fSuspiciousSetConf : m_fAlertSetConf;
		}
		break;
	}

	float fTimeSinceUpdate = TAITools::GetElapsedTime() - m_fLastSensorUpdate;

	fCurrentStim = MathMin(m_fStimulationMax, fCurrentStim + MathMax(fTimeSinceUpdate, m_pAI->GetSenseUpdateRate()) * fIncreaseRate * fRateModifier);




	AI_DEBUG_MSG(32, m_pAI, "Senses", TString("%s + to %.2f in \"%s\", src=%d, tgt=%d.", TAITools::StimulusNameFromEnum(pStimulus->eStimulusType), fCurrentStim, TAITools::SensorTypeNameFromEnum(m_eSensorType), pStimRecord->m_hStimulusSource, pStimRecord->m_hStimulusTarget));

	return fCurrentStim;
}











float TAISensorNurseHearDisturbance::DecreaseStimulation(float fCurrentStim, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x10dfdd20
{




	if (pStimulus && pStimulus->eStimulusType != STIMTYPE_FootstepSoundRun && pStimulus->eStimulusType != STIMTYPE_FootstepSoundWalk)
	{
		return Parent::DecreaseStimulation(fCurrentStim, pStimulus);
	}



	float fDecreaseRate = 0.0f;

	switch (m_pAI->GetBrain()->Get_Awareness())
	{
	case AWARE_Relaxed:
		{
			fDecreaseRate = 10.0f;
		}
		break;
	case AWARE_Suspicious:
		{
			fDecreaseRate = m_fSuspiciousDecreaseRate;
		}
		break;
	case AWARE_Alert:
		{
			fDecreaseRate = m_fAlertDecreaseRate;
		}
		break;
	}

	float fTimeDelta = TAITools::GetElapsedTime() - m_fLastSensorUpdate;

	fCurrentStim = MathMax(0.0f, fCurrentStim - MathMax(fTimeDelta, m_pAI->GetSenseUpdateRate()) * fDecreaseRate);



	AI_DEBUG_MSG(32, m_pAI, "Senses", TString("Stim- to %.2f for \"%s\" (stim:%s).", fCurrentStim, TAITools::SensorTypeNameFromEnum(m_eSensorType), pStimulus ? TAITools::StimulusNameFromEnum(pStimulus->eStimulusType) : "N/A"));

	return fCurrentStim;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dfe160 ??_ETAISensorNurseHearDisturbance@@UAEPAXI@Z
