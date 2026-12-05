#ifndef AIACTIONMGR_H
#define AIACTIONMGR_H

#include "AIEnumValues.h"
#include "AITools.h"
#include "StdDynArray.h"

struct TAI;
struct TAIActionBase;

struct TAIActionMgr
{
protected: friend struct TAIMgr;
	TAIActionMgr();
	virtual ~TAIActionMgr();

public:
	void InitAIActionMgr();
	void TermAIActionMgr();
	TAIActionBase* GetAIAction(EAIActionType eAction);
	int GetNumAIActions() const { return TAITools::GetNumActions(); }
	bool IsActionInAIActionSet(TAI* pAI, EAIActionType eAction, bool bCheckRequired);
	bool IsActionInAIActionSet(unsigned int actionSetID, EAIActionType eAction);
	static TAIActionBase* AllocateAction(EAIActionType eAction);

protected:
	TArray<TAIActionBase*> m_dAIActions; /* +0x004 */
	static TAIActionMgr* s_pActionMgr;
}; // sizeof 0x24

#endif
