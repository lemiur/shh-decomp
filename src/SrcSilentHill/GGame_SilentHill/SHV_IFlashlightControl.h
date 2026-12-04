#ifndef SHV_IFLASHLIGHTCONTROL_H
#define SHV_IFLASHLIGHTCONTROL_H

#include "IEntity.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct IFlashlightControl : public IEntity
{
	INSTANCE_DECLARE(IFlashlightControl, IEntity, true) // FUNCTION: SHH 0x10e28d40 // FUNCTION: SHH 0x10e28d70 // FUNCTION: SHH 0x10e28e00 // FUNCTION: SHH 0x10e28e30 // FUNCTION: SHH 0x10e28e50
	enum E_ACTION {
		No_Action = 0,
		Blocking_On = 1,
		Blocking_Off = 2,
		Turn_On = 3,
		Turn_Off = 4,
		Turn_Off_And_Block = 5,
		Turn_On_And_Block = 6,
		Turn_On_And_Save = 7,
		Turn_Off_And_Save = 8,
		Restore = 9,
	}; // sizeof 0x4
protected:
	IFlashlightControl::E_ACTION m_triggerAction; /* +0x210 */
	IFlashlightControl::E_ACTION m_untriggerAction; /* +0x214 */
	static bool m_bSave;
public:
	IFlashlightControl(); // shv_iflashlightcontrol.cpp:12
	virtual void Prop_Serialize(); // override, shv_iflashlightcontrol.cpp:16
	virtual void Trigger(); // override, shv_iflashlightcontrol.cpp:47
	virtual void UnTrigger(); // override, shv_iflashlightcontrol.cpp:53
private:
	void HandleAction(IFlashlightControl::E_ACTION eAction); // shv_iflashlightcontrol.cpp:60
}; // sizeof 0x220

#endif
