#ifndef AIMOVEMENTCONTROLLERIMSINTERACT_H
#define AIMOVEMENTCONTROLLERIMSINTERACT_H

#include "AIMovementControllerBase.h"

struct TAIMovementControllerIMSInteract : public TAIMovementControllerBase
{
	typedef TAIMovementControllerBase Parent;
	TAIMovementControllerIMSInteract();
	virtual ~TAIMovementControllerIMSInteract();
	virtual bool Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement);
	virtual unsigned int Evaluate(bool bControllersBypassed);
	virtual void NotifyDatabaseRefreshed();
	virtual void DebugText(TArray<TString>& text, TAI* pAI) const;

protected:
	bool TestForIMSInteract();
	float m_fIMSInteractAngle;
};

#endif
