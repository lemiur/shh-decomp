#ifndef AIGOALCOVER_H
#define AIGOALCOVER_H

#include "AIGoalUseHint.h"

struct TAIGoalCover : public TAIGoalUseHint
{
	typedef TAIGoalUseHint Parent;
	virtual void CalculateGoalRelevance(); // override, aigoalcover.cpp:30
	virtual void UpdateTaskStatus(); // override, aigoalcover.cpp:139
protected:
	unsigned int FindValidCoverHint(); // aigoalcover.cpp:159
	void ClearCoverDesire(); // aigoalcover.cpp:151
}; // sizeof 0x38

#endif
