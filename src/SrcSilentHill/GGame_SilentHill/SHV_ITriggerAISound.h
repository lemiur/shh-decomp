#ifndef SHV_ITRIGGERAISOUND_H
#define SHV_ITRIGGERAISOUND_H

#include "IEntity.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GCore/AIEnumValues.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
template <class T> struct TArray;
struct TInstRenderData;
struct IObject;
struct ITriggerAISound : public IEntity
{
	INSTANCE_DECLARE(ITriggerAISound, IEntity, true) // FUNCTION: SHH 0x10e38280 // FUNCTION: SHH 0x10e382b0 // FUNCTION: SHH 0x10e38340 // FUNCTION: SHH 0x10e38370 // FUNCTION: SHH 0x10e38390
	ITriggerAISound(); // shv_itriggeraisound.cpp:26
	virtual void InitInLevel(); // override, shv_itriggeraisound.cpp:30
	virtual void Trigger(); // override, shv_itriggeraisound.cpp:40
	virtual void Prop_Serialize(); // override, shv_itriggeraisound.cpp:67
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // shv_itriggeraisound.cpp:83
	virtual void SlayEd_Select(bool bSelected); // shv_itriggeraisound.cpp:93
protected:
	EAIStimulusType GetStimType(); // shv_itriggeraisound.cpp:55
	void LoadStimulusTypes(); // shv_itriggeraisound.cpp:100
	IInstancePtr<IObject> m_pNoiseMaker; /* +0x210 */
	float m_fVolume; /* +0x214 */
	unsigned int m_iStimType; /* +0x218 */
	static TArray<char const *> sm_dStimTypeNames;
}; // sizeof 0x220

#endif
