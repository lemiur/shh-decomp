#ifndef AISENSORHEARDISTURBANCE_H
#define AISENSORHEARDISTURBANCE_H

#include "AISensorBaseStimulatable.h"

struct TAIStimulusRecord;
struct TAIWMFact;
struct TAIDB_StimulusRecord;
template <class T> struct TArray;
struct TAISensorHearDisturbance : public TAISensorBaseStimulatable
{
	typedef TAISensorBaseStimulatable Parent;
	TAISensorHearDisturbance(); // aisensorheardisturbance.cpp:37
protected:
	virtual float GetSenseDistSq(float fStimRadius); // override, aisensorheardisturbance.cpp:51
	virtual bool DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier); // override, aisensorheardisturbance.cpp:188
	virtual TAIWMFact* CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord); // override, aisensorheardisturbance.cpp:65
	virtual float IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus); // override, aisensorheardisturbance.cpp:117
	virtual void FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList); // override, aisensorheardisturbance.cpp:165
}; // sizeof 0x70

#endif
