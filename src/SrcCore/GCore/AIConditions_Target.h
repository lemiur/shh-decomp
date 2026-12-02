#ifndef AICONDITIONS_TARGET_H
#define AICONDITIONS_TARGET_H

#include "AIConditions.h"

struct TAI;
struct TAIConditionControllerBase;

struct TAICondition_Tgt_IsCharacter : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Tgt_IsCharacter* s_pInstance;
	static TAICondition_Tgt_IsCharacter* GetInstance(); // aiconditions_target.h:27
	TAICondition_Tgt_IsCharacter(); // aiconditions_target.h:27
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_target.cpp:25
}; // sizeof 0x14

struct TAICondition_Tgt_Distance : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Tgt_Distance* s_pInstance;
	static TAICondition_Tgt_Distance* GetInstance(); // aiconditions_target.h:28
	TAICondition_Tgt_Distance(); // aiconditions_target.h:28
	void Destroy();
	static float Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_target.cpp:42
}; // sizeof 0x14

struct TAICondition_Tgt_IsVisible : public TAIConditionBase /* +0x0 */ {
	static TAICondition_Tgt_IsVisible* s_pInstance;
	static TAICondition_Tgt_IsVisible* GetInstance(); // aiconditions_target.h:29
	TAICondition_Tgt_IsVisible(); // aiconditions_target.h:29
	void Destroy();
	static bool Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition); // aiconditions_target.cpp:54
}; // sizeof 0x14

#endif
