#ifndef SHV_IINVESTIGATIONPUZCTLRDIGITLOCK_H
#define SHV_IINVESTIGATIONPUZCTLRDIGITLOCK_H

#include "SHV_IInvestigationPuzzleController.h"
// Combination lock: solved when all of its dials are right and, for a master, all linked locks are solved.
struct IInvestigationPuzzle_DigitLock : public IInvestigationPuzzleController
{
	INSTANCE_DECLARE(IInvestigationPuzzle_DigitLock, IInvestigationPuzzleController, true) // FUNCTION: SHH 0x10e829a0 // FUNCTION: SHH 0x10e829d0 // FUNCTION: SHH 0x10e82a70 // FUNCTION: SHH 0x10e82aa0 // FUNCTION: SHH 0x10e82ac0
	// Starts as a master without linked locks, and ticks all the time.
	IInvestigationPuzzle_DigitLock() // FUNCTION: SHH 0x10e828e0 // Open. The current body emits different instructions or relocation targets.
		: m_bIsMasterPuzzle(true), m_bTestingForSolution(false), m_bIsMasterPuzzleFocusPointSolved(false)
	{
		m_bTickAlways = true;
	}
	virtual bool Init();
	virtual void Tick();
	virtual void Tick(const TGTickParams& params);
	virtual bool ProcessState(TInvestigationInputEnum input, float elapsed);
	virtual bool ProcessInterrupt();
	virtual void Prop_Serialize();
	virtual bool TestForSolution();
	virtual void PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage);
	virtual bool IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint);

	bool IsMasterPuzzle() { return m_bIsMasterPuzzle; }
	void SetAllSolved();
	void AddMasterPuzzle(IInvestigationPuzzle_DigitLock* pMasterPuzzle);
	void RequestSolutionTest();

	TArray<IInstancePtr<IInvestigationPuzzle_DigitLock> > m_dDigitPuzzles;
	bool m_bIsMasterPuzzle;
	TArray<bool> m_dSolutionTrackers;
	bool m_bTestingForSolution;
	bool m_bIsMasterPuzzleFocusPointSolved;
};

#endif
