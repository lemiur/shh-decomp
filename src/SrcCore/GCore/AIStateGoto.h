#ifndef AISTATEGOTO_H
#define AISTATEGOTO_H

#include "AIStateBase.h"
#include "StdMathVector.h"

struct IAIHint;

struct TAIStateGoto : public TAIStateBase
{
	typedef TAIStateBase Parent;

	TAIStateGoto();
	virtual ~TAIStateGoto();
	virtual bool Initialize(TAI* pAI);
	virtual void Uninitialize();
	virtual void Update();
	virtual TAIStateBase* Clone();
	void SetDestHint(unsigned int hHint);
	void SetDestHintCombat(unsigned int hCover, unsigned int coverFlags, bool bStillInHint);
	void SetDestPosition(const TVector& vDest, const TVector& vOffset, bool bStillInHint);
	void SetDestObject(unsigned int hObject, const TVector& vOffset);
	void SetUrgency(EAIMoveUrgency eUrgency);
	void SetEnforceFacing(bool bEnforceFacing);
	void SetDistanceThreshold(float fThreshold);
	void SetAllowAttacking(bool bAllow);
	bool AllowAttacking() { return m_bActionAllowAttacking && m_bStateAllowAttacking; }
	void SetDynamicRepathThreshold(float fThreshold);
	virtual void NotifyActionComplete();
	const TVector& GetDestPos() const { return m_vDestPos; }
	unsigned int GetDestHint() const { return m_hDestHint; }
	unsigned int GetDestObject() const { return m_hDestObject; }

protected:
	bool AllowAttackMovement(IAIHint* pHint) const;
	void NotifyHintOfArrival();
	bool IsAtDest(const TVector& vDest, float fThreshold);
	TVector m_vDestPos;
	unsigned int m_hDestHint;
	unsigned int m_hDestObject;
	TVector m_vObjectOffset;
	bool m_bStateAllowAttacking;
	bool m_bActionAllowAttacking;
	float m_fNextTacticsCheckTime;
};

#endif
