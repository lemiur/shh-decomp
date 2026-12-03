#ifndef AICONDITIONS_COMMON_H
#define AICONDITIONS_COMMON_H

#include "AIConditions.h"

struct TAI;
struct TAIConditionControllerBase;

struct TAICondition_Util_VarTest : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Util_VarTest* s_pInstance;
	static TAICondition_Util_VarTest* GetInstance() { if (!s_pInstance) s_pInstance = new TAICondition_Util_VarTest; return s_pInstance; } // FUNCTION: SHH 0x10622160
	TAICondition_Util_VarTest() { m_conditionName = TIDString("Util_VarTest"); m_eType = AICONDITION_Bool; m_pfnEvaluator = (void*)&Evaluate; } // FUNCTION: SHH 0x10622210
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:29
}; // sizeof 0x14

struct TAIConditionController_Util_VarTest : public TAIConditionController_Var /* +0x0 */, public TControllerItemInterface<TAIConditionController_Util_VarTest> /* +0x44 */ {
	TAIConditionController_Util_VarTest() { m_conditionHash = (int)TIDString("Util_VarTest").ToUlong(); m_szConditionDesc = "Test against an LD variable. (Specify variable name as string)"; } // FUNCTION: SHH 0x10622da0
}; // sizeof 0x44

struct TAICondition_Util_RandPercent : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Util_RandPercent* s_pInstance;
	static TAICondition_Util_RandPercent* GetInstance() { if (!s_pInstance) s_pInstance = new TAICondition_Util_RandPercent; return s_pInstance; } // FUNCTION: SHH 0x10622300
	TAICondition_Util_RandPercent() { m_conditionName = TIDString("Util_RandPercent"); m_eType = AICONDITION_Float; m_pfnEvaluator = (void*)&Evaluate; } // FUNCTION: SHH 0x106223b0
	void Destroy();
	static float Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:41
}; // sizeof 0x14

struct TAIConditionController_Util_RandPercent : public TAIConditionController_Float /* +0x0 */, public TControllerItemInterface<TAIConditionController_Util_RandPercent> /* +0x38 */ {
	TAIConditionController_Util_RandPercent() { m_conditionHash = (int)TIDString("Util_RandPercent").ToUlong(); m_szConditionDesc = "Generates a real number between 0 and 100.0."; } // FUNCTION: SHH 0x10622fa0
}; // sizeof 0x38

struct TAICondition_Inv_ItemInInventory : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Inv_ItemInInventory* s_pInstance;
	static TAICondition_Inv_ItemInInventory* GetInstance() { if (!s_pInstance) s_pInstance = new TAICondition_Inv_ItemInInventory; return s_pInstance; } // FUNCTION: SHH 0x10622480
	TAICondition_Inv_ItemInInventory() { m_conditionName = TIDString("Inv_ItemInInventory"); m_eType = AICONDITION_Bool; m_pfnEvaluator = (void*)&Evaluate; } // FUNCTION: SHH 0x10622530
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:53
}; // sizeof 0x14

struct TAIConditionController_Inv_ItemInInventory : public TAIConditionController_Bool /* +0x0 */, public TControllerItemInterface<TAIConditionController_Inv_ItemInInventory> /* +0x34 */ {
	TAIConditionController_Inv_ItemInInventory() { m_conditionHash = (int)TIDString("Inv_ItemInInventory").ToUlong(); m_szConditionDesc = "Returns TRUE if specified item is in inventory. (Specify item name as string)"; } // FUNCTION: SHH 0x10623110
}; // sizeof 0x34

struct TAICondition_Obj_CheckProximityToObject : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Obj_CheckProximityToObject* s_pInstance;
	static TAICondition_Obj_CheckProximityToObject* GetInstance() { if (!s_pInstance) s_pInstance = new TAICondition_Obj_CheckProximityToObject; return s_pInstance; } // FUNCTION: SHH 0x10622600
	TAICondition_Obj_CheckProximityToObject() { m_conditionName = TIDString("Obj_CheckProximityToObject"); m_eType = AICONDITION_Bool; m_pfnEvaluator = (void*)&Evaluate; } // FUNCTION: SHH 0x106226b0
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:75
}; // sizeof 0x14

struct TAIConditionController_Obj_CheckProximityToObject : public TAIConditionController_Bool /* +0x0 */, public TControllerItemInterface<TAIConditionController_Obj_CheckProximityToObject> /* +0x34 */ {
	TAIConditionController_Obj_CheckProximityToObject() { m_conditionHash = (int)TIDString("Obj_CheckProximityToObject").ToUlong(); m_szConditionDesc = "Returns TRUE if the specified object is in the specified range. (Specify Object, then range as float.)"; } // FUNCTION: SHH 0x10623270
}; // sizeof 0x34

struct TAICondition_Obj_GetProximityToObject : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Obj_GetProximityToObject* s_pInstance;
	static TAICondition_Obj_GetProximityToObject* GetInstance() { if (!s_pInstance) s_pInstance = new TAICondition_Obj_GetProximityToObject; return s_pInstance; } // FUNCTION: SHH 0x10622780
	TAICondition_Obj_GetProximityToObject() { m_conditionName = TIDString("Obj_GetProximityToObject"); m_eType = AICONDITION_Float; m_pfnEvaluator = (void*)&Evaluate; } // FUNCTION: SHH 0x10622830
	void Destroy();
	static float Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_common.cpp:103
}; // sizeof 0x14

struct TAIConditionController_Obj_GetProximityToObject : public TAIConditionController_Float /* +0x0 */, public TControllerItemInterface<TAIConditionController_Obj_GetProximityToObject> /* +0x38 */ {
	TAIConditionController_Obj_GetProximityToObject() { m_conditionHash = (int)TIDString("Obj_GetProximityToObject").ToUlong(); m_szConditionDesc = "Returns the distance between the AI and the specified object.)"; } // FUNCTION: SHH 0x10623340
}; // sizeof 0x38

#endif
