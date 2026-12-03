#ifndef AICONDITIONS_TARGET_H
#define AICONDITIONS_TARGET_H

#include "AIConditions.h"

struct TAI;
struct TAIConditionControllerBase;

struct TAICondition_Tgt_IsCharacter : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Tgt_IsCharacter* s_pInstance;
	static TAICondition_Tgt_IsCharacter* GetInstance() { if (!s_pInstance) s_pInstance = new TAICondition_Tgt_IsCharacter; return s_pInstance; } // FUNCTION: SHH 0x10622900
	TAICondition_Tgt_IsCharacter() { m_conditionName = TIDString("Tgt_IsCharacter"); m_eType = AICONDITION_Bool; m_pfnEvaluator = (void*)&Evaluate; } // FUNCTION: SHH 0x106229b0
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_target.cpp:25
}; // sizeof 0x14

struct TAIConditionController_Tgt_IsCharacter : public TAIConditionController_Bool /* +0x0 */, public TControllerItemInterface<TAIConditionController_Tgt_IsCharacter> /* +0x34 */ {
	TAIConditionController_Tgt_IsCharacter() { m_conditionHash = (int)TIDString("Tgt_IsCharacter").ToUlong(); m_szConditionDesc = "Returns True if the current target is a character."; } // FUNCTION: SHH 0x10623410
}; // sizeof 0x34

struct TAICondition_Tgt_Distance : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Tgt_Distance* s_pInstance;
	static TAICondition_Tgt_Distance* GetInstance() { if (!s_pInstance) s_pInstance = new TAICondition_Tgt_Distance; return s_pInstance; } // FUNCTION: SHH 0x10622a80
	TAICondition_Tgt_Distance() { m_conditionName = TIDString("Tgt_Distance"); m_eType = AICONDITION_Float; m_pfnEvaluator = (void*)&Evaluate; } // FUNCTION: SHH 0x10622b30
	void Destroy();
	static float Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_target.cpp:42
}; // sizeof 0x14

struct TAIConditionController_Tgt_Distance : public TAIConditionController_Float /* +0x0 */, public TControllerItemInterface<TAIConditionController_Tgt_Distance> /* +0x38 */ {
	TAIConditionController_Tgt_Distance() { m_conditionHash = (int)TIDString("Tgt_Distance").ToUlong(); m_szConditionDesc = "Returns the distance to the target in inches."; } // FUNCTION: SHH 0x106234e0
}; // sizeof 0x38

struct TAICondition_Tgt_IsVisible : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Tgt_IsVisible* s_pInstance;
	static TAICondition_Tgt_IsVisible* GetInstance() { if (!s_pInstance) s_pInstance = new TAICondition_Tgt_IsVisible; return s_pInstance; } // FUNCTION: SHH 0x10622c00
	TAICondition_Tgt_IsVisible() { m_conditionName = TIDString("Tgt_IsVisible"); m_eType = AICONDITION_Bool; m_pfnEvaluator = (void*)&Evaluate; } // FUNCTION: SHH 0x10622cb0
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_target.cpp:54
}; // sizeof 0x14

struct TAIConditionController_Tgt_IsVisible : public TAIConditionController_Bool /* +0x0 */, public TControllerItemInterface<TAIConditionController_Tgt_IsVisible> /* +0x34 */ {
	TAIConditionController_Tgt_IsVisible() { m_conditionHash = (int)TIDString("Tgt_IsVisible").ToUlong(); m_szConditionDesc = "Returns True if the target is currently visible."; } // FUNCTION: SHH 0x106235b0
}; // sizeof 0x34

#endif
