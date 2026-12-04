#ifndef IAMBUSHHINT_H
#define IAMBUSHHINT_H

#include "ICoverHint.h"
#include "AIWorkingMemory.h"
#include "GObjects/IInfoBound.h"
#include "IInstancePtr.hpp"

struct IAmbushHint;




















struct IAmbushBound : public IInfoBound
{
	INSTANCE_DECLARE(IAmbushBound, IInfoBound, true) // FUNCTION: SHH 0x106bc450 // FUNCTION: SHH 0x106bc480 // FUNCTION: SHH 0x106bc520 // FUNCTION: SHH 0x106bc550 // FUNCTION: SHH 0x106bc570

	IAmbushBound();
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Prop_Serialize();
	virtual void XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();

	TArray<IInstancePtr<IAmbushHint> > m_dAmbushHints;
	unsigned int m_eAmbushEventOnBoundEntry;
};









struct IAmbushHint : public ICoverHint
{
	INSTANCE_DECLARE(IAmbushHint, ICoverHint, true) // FUNCTION: SHH 0x106bc680 // FUNCTION: SHH 0x106bc6b0 // FUNCTION: SHH 0x106bc7f0 // FUNCTION: SHH 0x106bc820 // FUNCTION: SHH 0x106bc840

	IAmbushHint();
	virtual ~IAmbushHint();
	virtual bool IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness);
	virtual void Prop_Serialize();
	virtual void HandleDeparture(TAI* pAI);
	virtual const char* SlayEd_QueryDrawSpriteID();
	void NotifyBoundEntered(IObject* pObject, EAIAmbushEventType eEvent);

protected:
	bool m_bNotYetTriggered;
};

#endif
