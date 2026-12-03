#ifndef TTARGETSELECTOR_H
#define TTARGETSELECTOR_H

#include "StdDynArray.h"

struct TTargetConditionBase;
struct ICharacter;
struct IObject;
struct TTypeInfoPrim;

struct TTargetSelector {
	TTargetSelector(); // ttargetselector.cpp:9
	void Reset(); // ttargetselector.cpp:16
	void AddCondition(TTargetConditionBase* pCondition); // ttargetselector.cpp:30
	void InsertBeforeLastCondition(TTargetConditionBase* pCondition); // ttargetselector.cpp:40
	void RunConditions(ICharacter* pChar, float elapsed); // ttargetselector.cpp:57
	IObject* GetTarget(); // ttargetselector.cpp:89
	bool IsCurrentCondition(TTargetConditionBase* pCondition) { return m_lastValidCondition == pCondition; } // ttargetselector.h:22
	void RenderDebug(int nDebugLine); // ttargetselector.cpp:95
	TTargetConditionBase* GetConditionOfType(TTypeInfoPrim); // ttargetselector.cpp:121
	TTargetConditionBase* GetConditionWithName(const char* name); // ttargetselector.cpp:136
	TTargetConditionBase* CurrentCondition();
private:
	TArray<TTargetConditionBase *> m_dConditions;
	TTargetConditionBase* m_lastValidCondition;
	int m_targetID;
	void InformAllConditionsOfChange(TTargetConditionBase* pCondition); // ttargetselector.cpp:110
};

#endif
