#ifndef SHV_AISENSORLIGHTS_H
#define SHV_AISENSORLIGHTS_H

#include "../../SrcCore/GCore/AISensorBase.h"

struct TAI;
template <class T> struct TArray;
struct IObject;
struct TAISensorLights : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorLights(); // shv_aisensorlights.cpp:42
	virtual ~TAISensorLights(); // override, shv_aisensorlights.cpp:47
	virtual bool UpdateSensor(); // override, shv_aisensorlights.cpp:88
	virtual void InitSensor(EAISensorType eSensorType, TAI* pAI); // override, shv_aisensorlights.cpp:61
protected:
	void CreateLightMemoryFacts(const TArray<IObject *>& dList); // shv_aisensorlights.cpp:245
	void FilterLights(TArray<IObject *>& dList); // shv_aisensorlights.cpp:209
	float m_fAllLightsInterval; /* +0x020 */
	float m_fLastUpdateTime; /* +0x024 */
	float m_fTimeFlashlightOff; /* +0x028 */
	float m_fFlashlightKnowledgeDecayTime; /* +0x02C */
}; // sizeof 0x30

#endif
