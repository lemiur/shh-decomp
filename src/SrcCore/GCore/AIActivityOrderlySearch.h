#ifndef AIACTIVITYORDERLYSEARCH_H
#define AIACTIVITYORDERLYSEARCH_H

#include "AIActivity.h"
#include "StdMathVector.h"

struct TAIWMFact;

struct TAIActivityOrderlySearch : public TAIActivity
{
	typedef TAIActivity Parent;
	virtual bool InitializeSquad();
	virtual bool FindActivityParticipants();
	virtual bool Activate();
	virtual void Deactivate();
	virtual bool Update();
	virtual void IgnoreMember(TAI* pAI);
protected:
	unsigned int SendSearchOrders();
	unsigned int SendRegroupOrders();
	bool AllCharactersReachedPoint();
	void SetScriptedTarget(unsigned int hTarget);
	void ClearScriptedTarget();
	void SetAllMembersAlert();
	bool ValidParticipantsRemain();
	unsigned int ClearCompleted();
	static void ClearSearchTasks(TAI* pAI);
	unsigned int m_hSearchTarget;
	TVector m_vSearchDest;
	TAI* m_pPointAI;
	TArray<TAI *> m_dSearchingAI;
	bool m_bWaitingForRegroup;
	TAIWMFact* m_pNullTask;
};

#endif
