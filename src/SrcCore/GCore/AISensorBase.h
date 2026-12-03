#ifndef AISENSORBASE_H
#define AISENSORBASE_H

#include "AIDebug.h"
#include "AIEnumValues.h"

struct TAI;
struct TAIStimulusRecord;
struct ICharacter;
struct TAIDB_SensorRecord;

struct TAISensorBase : public TAIObjectBase
{
	TAISensorBase();
	virtual ~TAISensorBase();
	virtual void Save();
	virtual void Load();
	virtual void InitSensor(EAISensorType eSensorType, TAI* pAI);
	float GetSensorUpdateRate() const;
	double GetNextSensorUpdateTime() const { return m_fNextSensorUpdateTime; }
	void SetNextSensorUpdateTime(double time) { m_fNextSensorUpdateTime = time; }
	virtual bool UpdateSensor();
	virtual bool StimulateSensor(TAIStimulusRecord* pStimulusRecord);
	virtual void DestimulateSensor() {}
	void IncrementSensorRefCount() { ++m_nSensorRefCount; }
	void DecrementSensorRefCount() { --m_nSensorRefCount; }
	int GetSensorRefCount() { return m_nSensorRefCount; }
	EAISensorType GetSensorType() const { return m_eSensorType; }
	virtual void NotifyDatabaseRefreshed();
	EAISensorType m_eSensorType; /* +0x004 */
protected:
	static bool IsCharacterFullyCommitted(ICharacter* pCharacter);
	static bool IsCharacterDoingHelplessAttack(ICharacter* pCharacter);
	TAIDB_SensorRecord* m_pSensorRecord; /* +0x008 */
	double m_fNextSensorUpdateTime; /* +0x010 */
	int m_nSensorRefCount; /* +0x018 */
	TAI* m_pAI; /* +0x01C */
}; // sizeof 0x20

#endif
