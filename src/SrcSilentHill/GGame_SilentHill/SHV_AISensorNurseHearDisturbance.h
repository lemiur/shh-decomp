#ifndef SHV_AISENSORNURSEHEARDISTURBANCE_H
#define SHV_AISENSORNURSEHEARDISTURBANCE_H

#include "AISensorHearDisturbance.h"

struct TAI;
struct TAIStimulusRecord;
struct TAIDB_StimulusRecord;

struct TAISensorNurseHearDisturbance : public TAISensorHearDisturbance
{
	typedef TAISensorHearDisturbance Parent;

	TAISensorNurseHearDisturbance();

	virtual void InitSensor(EAISensorType eSensorType, TAI* pAI);
	virtual float IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus);
	virtual float DecreaseStimulation(float fCurrentStim, TAIDB_StimulusRecord* pStimulus);
	virtual void NotifyDatabaseRefreshed();

protected:
	float m_fSuspiciousSetConf; /* +0x070 */
	float m_fSuspiciousDecreaseRate; /* +0x074 */
	float m_fAlertSetConf; /* +0x078 */
	float m_fAlertDecreaseRate; /* +0x07C */
	float m_fRelaxedSetConf; /* +0x080 */
	float m_fLastTimeHeard; /* +0x084 */
}; // sizeof 0x88

#endif
