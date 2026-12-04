#ifndef AIACTIVITYCOVERNOW_H
#define AIACTIVITYCOVERNOW_H

#include "AIActivity.h"

struct TAIWMFact;

struct TAIActivityCoverNow : public TAIActivity
{
	typedef TAIActivity Parent;
	TAIActivityCoverNow();
	virtual ~TAIActivityCoverNow();
	virtual bool InitializeSquad();
	virtual bool FindActivityParticipants();
	virtual bool Activate();
	virtual void Deactivate();
	virtual bool Update();
	virtual void ClearDeadMembers();
	virtual void IgnoreMember(TAI* pAI);
protected:
	void SetAllMembersAlert();
	bool ValidParticipantsRemain();
	unsigned int SendCoverOrders();
	unsigned int ClearCompleted();
	bool DestinationsStillValid();
	static unsigned int GetCurrentCoverNode(TAI* pAI, bool bMustHaveArrived);
	static bool IsCoverValid(TAI* pAI, unsigned int hNode, unsigned int hTarget);
	static TAIWMFact* FindValidCoverFact(TAI* pAI, unsigned int hTarget);
	static unsigned int EnRouteToCover(TAI* pAI);
	static void ClearCoverTasks(TAI* pAI);
	unsigned int m_hKillTarget;
	unsigned int m_hSuppressTarget;
	TArray<TAI *> m_dCoveringAI;
	bool m_bOnlyCoverIfShotAt;
};

#endif
