#ifndef AISENSORHEARCHARACTER_H
#define AISENSORHEARCHARACTER_H

#include "AISensorBaseStimulatable.h"

struct TAIStimulusRecord;
struct TAIWMFact;
struct TAIDB_StimulusRecord;
template <class T> struct TArray;
struct TAISensorHearCharacter : public TAISensorBaseStimulatable
{
	typedef TAISensorBaseStimulatable Parent;
	TAISensorHearCharacter(); // aisensorhearcharacter.cpp:37
	virtual void Load(); // override, aisensorhearcharacter.cpp:55
	virtual void Save(); // override, aisensorhearcharacter.cpp:50
protected:
	virtual float GetSenseDistSq(float fStimRadius); // override, aisensorhearcharacter.cpp:69
	virtual bool DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier); // override, aisensorhearcharacter.cpp:211
	virtual TAIWMFact* CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord); // override, aisensorhearcharacter.cpp:83
	virtual float IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus); // override, aisensorhearcharacter.cpp:144
	virtual void FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList); // override, aisensorhearcharacter.cpp:188
}; // sizeof 0x70

#endif
