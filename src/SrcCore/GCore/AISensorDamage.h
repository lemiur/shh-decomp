#ifndef AISENSORDAMAGE_H
#define AISENSORDAMAGE_H

#include "AISensorBaseStimulatable.h"

struct TAIStimulusRecord;
struct TAIWMFact;
template <class T> struct TArray;
struct TAISensorDamage : public TAISensorBaseStimulatable
{
	typedef TAISensorBaseStimulatable Parent;
	TAISensorDamage(); // aisensordamage.cpp:36
	virtual ~TAISensorDamage(); // override, aisensordamage.cpp:42
	virtual void Save(); // override, aisensordamage.cpp:55
	virtual void Load(); // override, aisensordamage.cpp:60
	virtual bool StimulateSensor(TAIStimulusRecord* pStimulusRecord); // override, aisensordamage.cpp:86
protected:
	virtual bool IsDamagerMyTarget(unsigned int hDamager); // vtbl slot 20, aisensordamage.cpp:124
	virtual float GetSenseDistSq(float fStimRadius); // override, aisensordamage.cpp:73
	virtual bool DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier); // override, aisensordamage.cpp:261
	virtual TAIWMFact* CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord); // override, aisensordamage.cpp:142
	virtual void SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord); // override, aisensordamage.cpp:221
	virtual void FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList); // override, aisensordamage.cpp:242
}; // sizeof 0x70

#endif
