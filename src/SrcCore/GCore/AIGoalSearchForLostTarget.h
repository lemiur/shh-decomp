#ifndef AIGOALSEARCHFORLOSTTARGET_H
#define AIGOALSEARCHFORLOSTTARGET_H

#include "AIGoalUseHint.h"
#include "StdDynArray.h"
#include "IInstancePtr.hpp"

struct IAIHint;
template <class T> struct IInstancePtr;
struct TAIGoalSearchForLostTarget : public TAIGoalUseHint
{
	typedef TAIGoalUseHint Parent;
	TAIGoalSearchForLostTarget(); // aigoalsearchforlosttarget.cpp:39
	virtual ~TAIGoalSearchForLostTarget(); // override, aigoalsearchforlosttarget.cpp:44
	virtual void ActivateGoal(); // override, aigoalsearchforlosttarget.cpp:120
	virtual void DeactivateGoal(); // override, aigoalsearchforlosttarget.cpp:133
	virtual bool ReplanRequired(); // override, aigoalsearchforlosttarget.cpp:214
	virtual void CalculateGoalRelevance(); // override, aigoalsearchforlosttarget.cpp:57
protected:
	IAIHint* FindBestSearchHint(); // aigoalsearchforlosttarget.cpp:146
	TArray<IInstancePtr<IAIHint> > m_dHints; /* +0x038 */
}; // sizeof 0x58

#endif
