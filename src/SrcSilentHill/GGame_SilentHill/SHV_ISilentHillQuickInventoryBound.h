#ifndef SHV_ISILENTHILLQUICKINVENTORYBOUND_H
#define SHV_ISILENTHILLQUICKINVENTORYBOUND_H

#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdString.h"

struct TScriptDef;
struct IObject;
struct TQuickInventoryBoundData {
	TQuickInventoryBoundData(); // shv_isilenthillquickinventorybound.cpp:26
	~TQuickInventoryBoundData(); // shv_isilenthillquickinventorybound.cpp:31
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthillquickinventorybound.cpp:36
	IInstancePtr<IObject> m_pTriggerOnUse; /* +0x000 */
	TString m_usablePickupName; /* +0x004 */
}; // sizeof 0x8

#endif
