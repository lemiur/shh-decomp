#ifndef IPARTNERCHECKPOINT_H
#define IPARTNERCHECKPOINT_H

#include "IContainmentRegion.h"
#include "GObjects/GOTypes.h"


















struct IPartnerCheckpoint : public IContainmentRegion
{
	INSTANCE_DECLARE(IPartnerCheckpoint, IContainmentRegion, true) // FUNCTION: SHH 0x106c91a0 // FUNCTION: SHH 0x106c91d0 // FUNCTION: SHH 0x106c9270 // FUNCTION: SHH 0x106c92a0 // FUNCTION: SHH 0x106c92c0

	IPartnerCheckpoint();
	virtual bool Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void Prop_Serialize();
	virtual IAIHint* SelectDelegateHint(TAI* pAI, const TVector* pAttractPos, const TVector* pRepelPos, bool bClaimAutomatically);





	bool SelectClosestHint() const { return m_bSelectClosestHint; }


	friend struct IPartnerManager;
	bool AllowRetreat() const { return m_bAllowRetreat; }
	bool ForcesContainment() const { return m_bForceContainment; }

protected:
	void SortHintsByClosestDistance(TAI* pAI, const TVector& location);
	TCollisionBound m_collBound;
	bool m_bForceContainment;
	bool m_bAllowRetreat;
	bool m_bSelectClosestHint;
};

#endif
