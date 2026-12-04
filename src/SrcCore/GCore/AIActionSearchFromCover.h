#ifndef AIACTIONSEARCHFROMCOVER_H
#define AIACTIONSEARCHFROMCOVER_H

#include "AIActionBase.h"

struct TIDString;
struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionSearchFromCover : public TAIActionBase
{
	typedef TAIActionBase Parent;
	static TIDString PASSIVE_ID;
	TAIActionSearchFromCover(); // aiactionsearchfromcover.cpp:38
	virtual ~TAIActionSearchFromCover(); // override, aiactionsearchfromcover.cpp:43
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionsearchfromcover.cpp:56
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionsearchfromcover.cpp:81
	virtual bool ValidateAction(TAI* pAI); // override, aiactionsearchfromcover.cpp:114
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionsearchfromcover.cpp:146
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionsearchfromcover.cpp:159
	virtual void DeactivateAction(TAI* pAI); // override, aiactionsearchfromcover.cpp:183
protected:
	static void SetSearchTarget(TAI* pAI, unsigned int hTarget); // aiactionsearchfromcover.cpp:204
}; // sizeof 0xAC

#endif
