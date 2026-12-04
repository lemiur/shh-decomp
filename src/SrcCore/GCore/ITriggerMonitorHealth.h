#ifndef ITRIGGERMONITORHEALTH_H
#define ITRIGGERMONITORHEALTH_H

#include "IEntity.h"

#include "IInstancePtr.hpp"

struct ICharacter;

struct ITriggerMonitorHealth : public IEntity
{





















	INSTANCE_DECLARE(ITriggerMonitorHealth, IEntity, true) // FUNCTION: SHH 0x106d4e40 // FUNCTION: SHH 0x106d4e70 // FUNCTION: SHH 0x106d4f00 // FUNCTION: SHH 0x106d4f30 // FUNCTION: SHH 0x106d4f50
	ITriggerMonitorHealth();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Prop_Serialize();
	static int GetCharacterIDToMonitor() { return s_MonitorCharacterID; }
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
protected:
	IInstancePtr<ICharacter> m_pEnableCharacter;
	static int s_MonitorCharacterID;
};

#endif
