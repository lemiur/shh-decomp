#ifndef SHV_ISILENTHILLQUICKINVENTORYBOUND_H
#define SHV_ISILENTHILLQUICKINVENTORYBOUND_H
#include "CameraPriorityNames.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdString.h"
#include "CameraDebugModes.h"
struct TScriptDef;
struct IObject;
struct TQuickInventoryBoundData {
	TQuickInventoryBoundData(); // shv_isilenthillquickinventorybound.cpp:26
	~TQuickInventoryBoundData(); // shv_isilenthillquickinventorybound.cpp:31
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthillquickinventorybound.cpp:36
	IInstancePtr<IObject> m_pTriggerOnUse; /* +0x000 */
	TString m_usablePickupName; /* +0x004 */
}; // sizeof 0x8

#include "SHV_IBound.h"
#include "StdDynArray.h"

struct IWeapon;

struct ISilentHillQuickInventoryBound : public IBound
{
	INSTANCE_DECLARE(ISilentHillQuickInventoryBound, IBound, true) // FUNCTION: SHH 0x10d582a0 // FUNCTION: SHH 0x10d582d0 // FUNCTION: SHH 0x10d58400 // FUNCTION: SHH 0x10d58430 // FUNCTION: SHH 0x10d58450
	ISilentHillQuickInventoryBound();
	virtual bool Init();
	virtual void Object_Remove();
	virtual void Prop_Serialize();
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	static bool UseItem(IWeapon* pWeapon);
	static bool CanUseItemNow();
private:
	TArray<TQuickInventoryBoundData> m_dBoundData;
	IInstancePtr<IObject> m_pTriggerOnSuccess;
	TArray<TString> m_dUsablePickupList;
	TString m_usablePickup;
	static ISilentHillQuickInventoryBound* s_pActiveBound;
};

#endif
