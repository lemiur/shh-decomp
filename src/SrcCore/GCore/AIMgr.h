#ifndef AIMGR_H
#define AIMGR_H
#include "StdAssert.h"
#include "StdDynArray.h"

struct TAI;
struct TAISquadMgr;
struct TAIPlanner;
struct TAIStimulusMgr;
struct TAIWorkingMemory;
struct TAITimeMgr;
struct TAIActionMgr;
struct TAIPathFinder;
struct TNavMeshRenderer;
// Holds the managers that all AIs share, and the list of active AIs.
struct TAIMgr
{
	static void InitializeAI();
	static void TerminateAI();
	static void WorldPreStart();
	static void WorldPostStart();
	static void OnMapUnload();
	static void Save();
	static void Load();
	static void CollectGarbage();
	static bool RegisterAI(TAI* pAI);
	static bool UnregisterAI(TAI* pAI);
	static void Tick(float fElapsed);
	static void UpdateAISensors();
	static void UpdateAICharacterStimuli();
	static void UpdateDebugLevel();
	static TAISquadMgr* GetSquadMgr() { return s_pSquadMgr; }
	static TAIPlanner* GetPlanner() { return s_pPlanner; }
	static TAIStimulusMgr* GetStimulusMgr() { return s_pStimulusMgr; }
	static TAIWorkingMemory* GetWorkingMemoryCentral() { return s_pWorkingMemoryCentral; }
	static TAITimeMgr* GetTimeMgr() { return s_pTimeMgr; }
	static TAIActionMgr* GetActionMgr() { return s_pActionMgr; }
	static TAIPathFinder* GetPathFinder() { return s_pPathFinder; }
	static TNavMeshRenderer* GetNavMeshRenderer() { return s_pNavMeshRenderer; }
	static float GetElapsedTime();
	static float GetLastDelta();
	static TArray<TAI*>* GetRegisteredAIList() { return s_pdRegisteredAIs; }
protected:
	static TAISquadMgr* s_pSquadMgr;
	static TAIPlanner* s_pPlanner;
	static TAIStimulusMgr* s_pStimulusMgr;
	static TAIWorkingMemory* s_pWorkingMemoryCentral;
	static TAITimeMgr* s_pTimeMgr;
	static TAIActionMgr* s_pActionMgr;
	static TAIPathFinder* s_pPathFinder;
	static TNavMeshRenderer* s_pNavMeshRenderer;
	static TArray<TAI*>* s_pdRegisteredAIs;
	static int s_iNextAIToProcess;
};
// The clock of the AI. It only advances when the AI manager is updated.
struct TAITimeMgr
{
protected: friend struct TAIMgr;
	TAITimeMgr();
	~TAITimeMgr();

public:
	void Tick(float fElapsed);
	float GetLastDelta() const { return m_fAILastDelta; }
	float GetElapsedTime() const { return m_fAIElapsed; }

protected:
	float m_fAILastDelta;
	float m_fAIElapsed;
};


































































// GetElapsedTime and GetLastDelta keep their asserts on lines 139 and 140, as retail's __LINE__ shows.
// Returns the time on the AI clock, in seconds. The AI manager must have been initialized.
inline float TAIMgr::GetElapsedTime() { ASSERT(s_pTimeMgr); return s_pTimeMgr->GetElapsedTime(); } // FUNCTION: SHH 0x105f6a70
inline float TAIMgr::GetLastDelta() { ASSERT(s_pTimeMgr); return s_pTimeMgr->GetLastDelta(); } // FUNCTION: SHH 0x105ed3b0


#endif
