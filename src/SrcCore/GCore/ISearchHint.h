#ifndef ISEARCHHINT_H
#define ISEARCHHINT_H

#include "IAIHint.h"

struct ISearchHint : public IAIHint
{



























	INSTANCE_DECLARE(ISearchHint, IAIHint, true) // FUNCTION: SHH 0x106d3530 // FUNCTION: SHH 0x106d3560 // FUNCTION: SHH 0x106d3600 // FUNCTION: SHH 0x106d3630 // FUNCTION: SHH 0x106d3650
	ISearchHint();
	virtual ~ISearchHint();
	virtual bool Init();
	virtual void HandleArrival(TAI* pAI);
	virtual void HandleUseComplete(TAI* pAI);
	virtual bool IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness);
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	float m_fLostTargetFOV;
	float m_fLostTargetFOVDot;
	float m_fTargetLostTimeCovered;
	float m_fTargetLostTimeExposed;
	float m_fMinTravelDistance;
	float m_fMinDistanceFromTarget;
	float m_fMaxDistanceFromTarget;
};

#endif
