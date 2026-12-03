#ifndef AISENSORMGR_H
#define AISENSORMGR_H

#include "AIDebug.h"
#include "AIEnumValues.h"
#include "StdDynArray.h"

struct TAI;
struct TAISensorBase;
struct TAIStimulusRecord;

struct TAISensorMgr : public TAIObjectBase
{
	TAISensorMgr();
	virtual ~TAISensorMgr();
	void Save();
	void Load();
	void Initialize(TAI* pAI);
	void Terminate();
	TAISensorBase* AddAISensor(EAISensorType eSensorType);
	void RemoveAISensor(EAISensorType eSensorType);
	bool DeleteAISensor(EAISensorType eSensorType);
	TAISensorBase* FindSensor(EAISensorType eSensorType);
	bool UpdateSensors(bool bUpdateDistributedSensors);
	bool StimulateSensors(TAIStimulusRecord* pStimulusRecord);
	double GetStimulusListNewIterationTime() const { return m_fStimulusListNewIterationTime; }
	bool GetDoneProcessingStimuli() { return m_bDoneProcessingStimuli; }
	void SetDoneProcessingStimuli(bool bDone) { m_bDoneProcessingStimuli = bDone; }
	void ClearProcessedStimuli();
	bool ProcessStimulus(TAIStimulusRecord* pRecord);
	int GetRayCastCount() const;
	void ClearRayCastCount();
	void IncrementRayCastCount();
	void HandlesSense(unsigned int nCycle);
	static const char* SenseToString(EAISenseType);
	static EAISenseType SenseFromString(char*);
protected:
	TAISensorBase* AllocateSensor(EAISensorType eSensorType);
	TAI* m_pAI; /* +0x004 */
	TArray<TAISensorBase*> m_dAISensors; /* +0x008 */
	int m_iSensorToUpdate; /* +0x028 */
	bool m_bSensorDeleted; /* +0x02C */
	double m_fStimulusListNewIterationTime; /* +0x030 */
	bool m_bDoneProcessingStimuli; /* +0x038 */
	TArray<unsigned int> m_dProcessedStimuli; /* +0x03C */
	int m_nRayCastCount; /* +0x05C */
}; // sizeof 0x60

#endif
