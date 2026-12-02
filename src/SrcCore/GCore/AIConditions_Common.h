#ifndef AICONDITIONS_COMMON_H
#define AICONDITIONS_COMMON_H

#include "AIConditions.h"

struct TAI;
struct TAIConditionControllerBase;

struct TAICondition_Util_VarTest : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Util_VarTest* s_pInstance;
	static TAICondition_Util_VarTest* GetInstance(); // aiconditions_common.h:27
	TAICondition_Util_VarTest(); // aiconditions_common.h:27
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:29
}; // sizeof 0x14

struct TAICondition_Util_RandPercent : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Util_RandPercent* s_pInstance;
	static TAICondition_Util_RandPercent* GetInstance(); // aiconditions_common.h:28
	TAICondition_Util_RandPercent(); // aiconditions_common.h:28
	void Destroy();
	static float Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:41
}; // sizeof 0x14

struct TAICondition_Inv_ItemInInventory : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Inv_ItemInInventory* s_pInstance;
	static TAICondition_Inv_ItemInInventory* GetInstance(); // aiconditions_common.h:29
	TAICondition_Inv_ItemInInventory(); // aiconditions_common.h:29
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:53
}; // sizeof 0x14

struct TAICondition_Obj_CheckProximityToObject : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Obj_CheckProximityToObject* s_pInstance;
	static TAICondition_Obj_CheckProximityToObject* GetInstance(); // aiconditions_common.h:30
	TAICondition_Obj_CheckProximityToObject(); // aiconditions_common.h:30
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:75
}; // sizeof 0x14

struct TAICondition_Obj_GetProximityToObject : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Obj_GetProximityToObject* s_pInstance;
	static TAICondition_Obj_GetProximityToObject* GetInstance(); // aiconditions_common.h:31
	TAICondition_Obj_GetProximityToObject(); // aiconditions_common.h:31
	void Destroy();
	static float Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:103
}; // sizeof 0x14

#endif
