#ifndef SHV_IINVESTIGATIONPUZCTLROBJPLACE_H
#define SHV_IINVESTIGATIONPUZCTLROBJPLACE_H

#include "SHV_IInvestigationPuzzleController.h"

struct IInvestigationPuzzle_ObjPlacement : public IInvestigationPuzzleController
{
	INSTANCE_DECLARE(IInvestigationPuzzle_ObjPlacement, IInvestigationPuzzleController, true) // FUNCTION: SHH 0x10e8bd20 // FUNCTION: SHH 0x10e8bd50 // FUNCTION: SHH 0x10e8bdf0 // FUNCTION: SHH 0x10e8be20 // FUNCTION: SHH 0x10e8be40
	IInvestigationPuzzle_ObjPlacement() {}
	virtual void Tick() {} // FUNCTION: SHH 0x10e8be50
	virtual bool ProcessInterrupt() { return true; } // FUNCTION: SHH 0x10e8be60
	virtual void Prop_Serialize();
	virtual bool TestForSolution() { return false; } // FUNCTION: SHH 0x10e8be70
};

#endif
