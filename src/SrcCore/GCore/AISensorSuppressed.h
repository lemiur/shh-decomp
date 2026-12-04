#ifndef AISENSORSUPPRESSED_H
#define AISENSORSUPPRESSED_H

#include "AISensorBaseStimulatable.h"
#include "StdMathVector.h"

struct TAIStimulusRecord;
struct TAIWMFact;
template <class T> struct TArray;
struct TAISensorSuppressed : public TAISensorBaseStimulatable
{
	typedef TAISensorBaseStimulatable Parent;
	TAISensorSuppressed(); // aisensorsuppressed.cpp:37
	virtual ~TAISensorSuppressed(); // override, aisensorsuppressed.cpp:43
	virtual void Save(); // override, aisensorsuppressed.cpp:56
	virtual void Load(); // override, aisensorsuppressed.cpp:61
	virtual bool StimulateSensor(TAIStimulusRecord* pStimulusRecord); // override, aisensorsuppressed.cpp:87
protected:
	virtual bool IsSuppressorMyTarget(unsigned int hSuppressor); // vtbl slot 20, aisensorsuppressed.cpp:132
	virtual bool IsSuppressorMyAlly(unsigned int hSuppressor); // vtbl slot 21, aisensorsuppressed.cpp:142
	virtual float GetSenseDistSq(float fStimRadius); // override, aisensorsuppressed.cpp:74
	virtual bool DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier); // override, aisensorsuppressed.cpp:307
	virtual TAIWMFact* CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord); // override, aisensorsuppressed.cpp:161
	virtual void SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord); // override, aisensorsuppressed.cpp:256
	virtual void FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList); // override, aisensorsuppressed.cpp:277
	TVector m_bulletNearbyPos; /* +0x070 */
}; // sizeof 0x80

#endif
