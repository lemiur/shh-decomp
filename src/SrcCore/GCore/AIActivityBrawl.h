#ifndef AIACTIVITYBRAWL_H
#define AIACTIVITYBRAWL_H

#include "AIActivity.h"

struct IObject;

struct TBrawlTargetInfo
{
	unsigned int hTarget;
	TAI* pOwner;
};

struct TAIActivityBrawl : public TAIActivity
{
	typedef TAIActivity Parent;
	TAIActivityBrawl();
	virtual ~TAIActivityBrawl();
	virtual bool InitializeSquad();
	virtual bool FindActivityParticipants();
	virtual bool Activate();
	virtual void Deactivate();
	virtual bool Update();
	virtual void ClearDeadMembers();
	virtual bool ForceFightOwner(TAI* pOwner, IObject* pTarget);
	virtual bool InvalidateFightOwner(IObject* pTarget);
	virtual void IgnoreMember(TAI* pAI);
protected:
	void SetAllMembersAlert();
	bool ValidParticipantsRemain();
	unsigned int ClearInvalidMembers();
	void NotifyFightOwners();
	bool VerifyFightOwners();
	bool ValidateOwnership(TAI* pAI, IObject* pTarget);
	bool FindNewFightOwner(unsigned int iTargetIndex);
	void ResetBrawlInfo();
	TAI* GetOwner(unsigned int hTarget);
	bool IsBrawlTarget(unsigned int hObject);
	unsigned int IsOwner(TAI* pAI);
	void ClearOwner(TAI* pAI);
	TArray<TAI *> m_dBrawlingAIs;
	TBrawlTargetInfo m_aBrawlTargets[4];
	unsigned int m_nBrawlTargets;
	float m_fNewFightOwnerTime;
};

#endif
