#include "AISensorBase.h"
#include "AIDatabase.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "../GScriptCore/Scripting.h"
#include "AIAttackMgr.h"


































TAISensorBase::TAISensorBase() : m_eSensorType(SENSORTYPE_INVALID), m_pSensorRecord(0), m_fNextSensorUpdateTime(0.0), m_nSensorRefCount(0), m_pAI(0) // FUNCTION: SHH 0x1068c6f0
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}


TAISensorBase::~TAISensorBase() // FUNCTION: SHH 0x1068c790
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}









void TAISensorBase::Save() // FUNCTION: SHH 0x1068c7f0
{

}

void TAISensorBase::Load() // FUNCTION: SHH 0x1068c800
{

}









void TAISensorBase::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x1068c810
{
	m_pAI = pAI;
	m_eSensorType = eSensorType;
	m_pSensorRecord = TAIDatabaseMgr::GetInstance()->GetSensorRecord(m_eSensorType);
	ASSERTMSG(m_pSensorRecord, "TAISensorBase::InitSensor. Could not find template.");
	m_nSensorRefCount = 1;
	static double s_fStagger = 0.0;
	m_fNextSensorUpdateTime = TAITools::GetElapsedTime() + s_fStagger;
	s_fStagger += 0.02f;
	if (s_fStagger > 1.0)
		s_fStagger = 0.0;
}











float TAISensorBase::GetSensorUpdateRate() const // FUNCTION: SHH 0x1068c930
{
	if (m_pSensorRecord)
		return m_pSensorRecord->fSensorUpdateRate;
	return 0.0f;



}










bool TAISensorBase::UpdateSensor() // FUNCTION: SHH 0x1068c960
{
	if (!m_pAI)
	{




		ASSERTMSG(0, "TAISensorBase::UpdateSensor: AI Is NULL.");
		return false;
	}
	if (!m_pSensorRecord)
	{

		ASSERTMSG(0, "TAISensorBase::UpdateSensor: SensorRecord Is NULL.");
		return false;
	}
	return true;
}









bool TAISensorBase::StimulateSensor(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x1068ca80
{


	return false;
}









bool TAISensorBase::IsCharacterFullyCommitted(ICharacter* pCharacter) // FUNCTION: SHH 0x1068ca90
{
	return pCharacter->pState->IsCurCategory(_sqcat_fullycommitted);
}










bool TAISensorBase::IsCharacterDoingHelplessAttack(ICharacter* pCharacter) // FUNCTION: SHH 0x1068cac0
{
	return pCharacter->GetAI()->GetAttackMgr()->IsDoingHelplessAttack();
}

void TAISensorBase::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x1068caf0
{
	m_pSensorRecord = TAIDatabaseMgr::GetInstance()->GetSensorRecord(m_eSensorType);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068cc20 ??_GTAISensorBase@@UAEPAXI@Z
