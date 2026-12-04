#ifndef AISTATESTALK_H
#define AISTATESTALK_H

#include "AIStateBase.h"
#include "StdMathVector.h"
#include "AIBrain.h"

struct TAIStateStalk : public TAIStateBase
{
	typedef TAIStateBase Parent;

	TAIStateStalk();
	virtual ~TAIStateStalk();
	virtual bool Initialize(TAI* pAI);
	virtual void Uninitialize();
	virtual void Update();
	virtual TAIStateBase* Clone();
	void SetApproachAggression(float fAggression) { m_fApproachAggression = fAggression; }
	void SetInnerRadius(float fRadius) { m_fInnerRadius = fRadius; }
	void SetOuterRadius(float fRadius) { m_fOuterRadius = fRadius; }
	float GetApproachAggression();
	float GetInnerRadius();
	float GetOuterRadius();

protected:
	void StalkToQuadrant();
	void StalkObject();
	void EvaluateStalkZone(TAI* pAI);
	void SelectStalkZone(TAI* pAI, TAI* pTargetAI, EAIAttackQuadrant preferredQuadrant);
	bool SelectUserPreferredStalkZone(TAI* pAI, TAI* pTargetAI);
	void UpdateNormal();
	void UpdateQuadrantStalk();
	void UpdateStalkRelative();
	bool GetClosestInfoBound();
	void StalkAttemptMove(EAIStalkMode dir, float fDistance, float fVertOffset);
	TVector GetStalkModeDirection(EAIStalkMode dir);
	virtual bool IsStalkDirectionValid(const TVector& origin, const TVector& dir, float height, float length);
	bool SelectDir_RadiusLimits(EAIStalkMode& eStalkMode);
	bool SelectDir_QuadrantStalk(EAIStalkMode& eStalkMode);
	bool SelectDir_Attacking(EAIStalkMode& eStalkMode);
	bool SelectDir_IdleMovement(EAIStalkMode& eStalkMode);

	float m_fNextMotionChangeTime;
	float m_fApproachAggression;
	float m_fInnerRadius;
	float m_fOuterRadius;
	TVector m_vRelativeStalkPos;
};

#endif
