#ifndef AISENSORSEECHARACTER_H
#define AISENSORSEECHARACTER_H

#include "AISensorBaseStimulatable.h"
#include "StdMap.h"

struct TAIStimulusRecord;
struct TAIWMFact;
struct TAIDB_StimulusRecord;
struct TVector;
template <class T> struct TArray;

























struct TAISensorSeeCharacter : public TAISensorBaseStimulatable
{
	typedef TAISensorBaseStimulatable Parent;
	TAISensorSeeCharacter(); // aisensorseecharacter.cpp:35
	virtual void Load(); // override, aisensorseecharacter.cpp:57
	virtual void Save(); // override, aisensorseecharacter.cpp:52
protected:
	virtual bool CheckVisibility(const TVector& vMyPos, float fSeeDistSq, unsigned int hObject, bool bHostile); // aisensorseecharacter.cpp:391
	virtual float GetSenseDistSq(float fStimRadius); // override, aisensorseecharacter.cpp:71
	virtual bool DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier); // override, aisensorseecharacter.cpp:204
	virtual TAIWMFact* CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord); // override, aisensorseecharacter.cpp:86
	virtual float IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus); // override, aisensorseecharacter.cpp:116
	virtual float DecreaseStimulation(float fCurrentStim, TAIDB_StimulusRecord* pStimulus); // override, aisensorseecharacter.cpp:161
	virtual void FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList); // override, aisensorseecharacter.cpp:181
public:
	void SetForceNoCacheObject(unsigned int hObject) { m_hForceNoCacheObject = hObject; } // aisensorseecharacter.h:52
	unsigned int GetForceNoCacheObject();
protected:
	bool m_bUseFOV; /* +0x070 */
	unsigned int m_hForceNoCacheObject; /* +0x074 */
	TMap<unsigned int, bool> m_dVisibilityCache; /* +0x078 */
	TMap<unsigned int, float> m_dVisibilityCacheDelay; /* +0x0B8 */
}; // sizeof 0xF8

#endif
