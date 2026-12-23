#include "AISensorBase.h"
#include "AIDatabase.h"
#include "AI.h"
#include "ICharacter.h"
#include "../GScriptCore/Scripting.h"
#include "AIAttackMgr.h"

































// Starts without a type or an AI and registers for AI database refreshes; InitSensor() does the rest.
TAISensorBase::TAISensorBase() : m_eSensorType(SENSORTYPE_INVALID), m_pSensorRecord(0), m_fNextSensorUpdateTime(0.0), m_nSensorRefCount(0), m_pAI(0) // FUNCTION: SHH 0x1068c6f0
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}

// Stops listening for AI database refreshes.
TAISensorBase::~TAISensorBase() // FUNCTION: SHH 0x1068c790
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}








// Does nothing: sensors are not saved.
void TAISensorBase::Save() // FUNCTION: SHH 0x1068c7f0
{

}
// Does nothing: sensors are not loaded.
void TAISensorBase::Load() // FUNCTION: SHH 0x1068c800
{

}







// Attaches the sensor to an AI and loads its settings from the AI database. The first updates of new sensors
// are spread over about one second, 0.02 seconds apart, so that they don't all run in the same frame.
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










// Returns the time between two updates in seconds. 0 means every frame, or that the sensor has no settings.
float TAISensorBase::GetSensorUpdateRate() const // FUNCTION: SHH 0x1068c930
{
	if (m_pSensorRecord)
		return m_pSensorRecord->fSensorUpdateRate;
	return 0.0f;



}








// Returns true if the sensor has an AI and settings and can be updated; asserts if not. Some subclasses call
// this first.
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








// Ignores the stimulus and returns false; sensors that react to stimuli override this.
bool TAISensorBase::StimulateSensor(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x1068ca80
{


	return false;
}








// Returns true while the character plays an animation of the "fully committed" category.
bool TAISensorBase::IsCharacterFullyCommitted(ICharacter* pCharacter) // FUNCTION: SHH 0x1068ca90
{
	return pCharacter->pState->IsCurCategory(_sqcat_fullycommitted);
}









// Returns true while the character carries out an attack that is meant for a helpless victim.
bool TAISensorBase::IsCharacterDoingHelplessAttack(ICharacter* pCharacter) // FUNCTION: SHH 0x1068cac0
{
	return pCharacter->GetAI()->GetAttackMgr()->IsDoingHelplessAttack();
}
// Fetches the sensor's settings again after the AI database was reloaded.
void TAISensorBase::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x1068caf0
{
	m_pSensorRecord = TAIDatabaseMgr::GetInstance()->GetSensorRecord(m_eSensorType);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068cc20 ??_GTAISensorBase@@UAEPAXI@Z
