#ifndef SHV_ITRIGGERAIGOALENABLED_H
#define SHV_ITRIGGERAIGOALENABLED_H

#include "IEntity.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "StdRTTI.h"

struct TScriptDef;
struct ICharacter;
struct TInstRenderData;

struct ITriggerAIGoalEnabled : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ITriggerAIGoalEnabled, IEntity, true) // shv_itriggeraigoalenabled.h:28
	ITriggerAIGoalEnabled(); // shv_itriggeraigoalenabled.cpp:25
	virtual ~ITriggerAIGoalEnabled(); // override, shv_itriggeraigoalenabled.cpp:30
	virtual void Trigger(); // override, shv_itriggeraigoalenabled.cpp:52
	virtual void Prop_Serialize(); // override, shv_itriggeraigoalenabled.cpp:35
	void SlayEd_Init(); // shv_itriggeraigoalenabled.cpp:76
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // shv_itriggeraigoalenabled.cpp:83
protected:
	void CheckGoalNamesLoaded(); // shv_itriggeraigoalenabled.cpp:107
public:
	TArray<IInstancePtr<ICharacter> > m_dCharacters; /* +0x220 (PC; X360 PDB +0x210) */
	struct TGoalSwitch {
		unsigned int m_eGoalType; /* +0x000 */
		bool m_bEnable; /* +0x004 */
		static TArray<char const *> s_dGoalNames;
		void Prop_Serialize(TScriptDef* pScriptDef); // shv_itriggeraigoalenabled.cpp:99
	}; // sizeof 0x8
	TArray<ITriggerAIGoalEnabled::TGoalSwitch> m_dGoalSwitches; /* +0x240 (PC; X360 PDB +0x230) */
}; // sizeof 0x260 (PC; X360 PDB 0x250, IEntity 0x210 there)

#endif
