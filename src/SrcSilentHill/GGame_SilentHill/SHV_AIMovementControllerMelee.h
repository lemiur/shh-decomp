#ifndef SHV_AIMOVEMENTCONTROLLERMELEE_H
#define SHV_AIMOVEMENTCONTROLLERMELEE_H

#include "SHV_AIMovementControllerFormationBase.h"

struct TAIMovementControllerMelee : public TAIMovementControllerFormationBase
{
	typedef TAIMovementControllerFormationBase Parent;

	TAIMovementControllerMelee();
	virtual ~TAIMovementControllerMelee();
	virtual bool Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement);
	virtual unsigned int Evaluate(bool bControllersBypassed);
	virtual bool IsValidParticipant(TAI* pAI, const TVector& vLeaderDest);
	virtual bool VerifyBestLeader(TAI* pAI);
	virtual void DefineFormation();
	virtual void UpdateFormationMatrix(unsigned int hRelativeTo, bool bInterp);
	virtual void RenderDebug(TAI* pAI) const;

protected:
	bool InValidAction(TAI* pAI);
};

#endif
