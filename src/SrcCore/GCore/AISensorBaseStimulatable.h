#ifndef AISENSORBASESTIMULATABLE_H
#define AISENSORBASESTIMULATABLE_H

#include "AISensorBase.h"
#include "AIStimulusMgr.h"
#include "StdDynArray.h"

struct TAIWMFact;
struct TAIDB_StimulusRecord;

struct TAISensorBaseStimulatable : public TAISensorBase
{
	typedef TAISensorBase Parent;

	TAISensorBaseStimulatable();
	virtual ~TAISensorBaseStimulatable();
protected:
	virtual void Save();
	virtual void Load();
	virtual bool UpdateSensor();
	virtual bool StimulateSensor(TAIStimulusRecord* pStimulusRecord);
	virtual void DestimulateSensor();
	virtual float GetSenseDistSq(float) = 0;
	virtual bool DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) { return true; } // FUNCTION: SHH 0x1068ddc0
	virtual TAIWMFact* CreateWorkingMemoryFact(TAIStimulusRecord*) = 0;
	virtual void SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord);
	virtual void SetFactStimulus(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord, float fConfidence);
	virtual void SetFactStimulusPos(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord, float fConfidence);
	virtual void FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact*>* pFactList) {} // FUNCTION: SHH 0x1068dde0
	bool ReactionDelayexists(TAIWMFact* pFact);
	void DispatchStimulus(const TAIStimulusRecordCreateStruct& createStruct);
	virtual float IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus);
	virtual float DecreaseStimulation(float fCurrentStim, TAIDB_StimulusRecord* pStimulus);
	virtual TAIDB_StimulusRecord* GetStimulusDBRecord(TAIStimulusRecord* pStimulusRecord);

	TArray<TAIWMFact*> m_dReactionDelays; /* +0x020 */
	TArray<TAIStimulusRecordCreateStruct> m_dStimuli; /* +0x040 */
	float m_fLastSensorUpdate; /* +0x060 */
	float m_fStimulationThreshold; /* +0x064 */
	float m_fStimulationMax; /* +0x068 */
}; // sizeof 0x70

#endif
