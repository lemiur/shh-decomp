#ifndef AISQUAD_H
#define AISQUAD_H

#include "AIDebug.h"
#include "AIBrain.h"
#include "StdDynArray.h"
#include "StdMathBound.h"

struct TAI;
struct TAIActivity;












































struct TAISquad : public TAIObjectBase
{
	TAISquad();
	virtual ~TAISquad();
	bool Initialize(unsigned int squadID, EAICharClass eCharClass);
	void SetSquadID(unsigned int squadID);
	void SetCharClass(EAICharClass eCharClass);
	void InitActivities();
	void AddSquadMember(TAI* pAI, TBoundBox& bbox);
	void MergeSquad(TAISquad* pSquad);
	void HandleDeath(TAI* pAI);
	bool Update();
	void ClearMembers();
	void Reset();
	void MonitorStanceChanges();
	bool ClearDeadMembers();
	bool HasTarget(EAITargetType eTargetType);












	unsigned int GetSquadID() const { return m_squadID; }
	EAICharClass GetCharClass() const { return m_eCharClass; }
	const TArray<TAI*>& GetSquadMembers() const { return m_dSquadMembers; }
	unsigned int GetNumSquadMembers() const { return m_dSquadMembers.Length(); }
	bool IsSquadMember(TAI* pAI) { return m_dSquadMembers.Contains(pAI); }
	bool SquadCompletedUpdate() const { return m_bTestedAllActivities; }
	TAIActivity* GetCurrentActivity() const { return m_pCurrentActivity; }
	TBoundBox& GetSquadBound() { return m_squadBound; }
	TAI* GetSquadLeader() { return m_pSquadLeader; }

	void ClearSquadLeader() { m_pSquadLeader = 0; }
	void UpdateSquadLeader();
	bool SquadCanSeeTarget(EAITargetType eTargetType, unsigned int hTarget);
	bool SquadRecentlySawTarget(EAITargetType eTargetType, unsigned int hTarget);
	bool IsSquadEngaged();
	bool OverlapsSquad(TBoundBox& boundBox);
	static TAISquad* AllocateSquad() { Mem_PushCategory("AI_\"AISquad\"", MEMORYGROUP_PROGRAMMING); TAISquad* pSquad = new TAISquad; Mem_PopCategory("AI_\"AISquad\""); return pSquad; } // FUNCTION: SHH 0x106e4c20
	static int CompareActivities(const TAIActivity** ppActivity1, const TAIActivity** ppActivity2);

protected:
	TAIActivity* m_pCurrentActivity;
	unsigned int m_squadID;
	EAICharClass m_eCharClass;
	TArray<TAI*> m_dSquadMembers;
	TArray<TAIActivity*> m_dActivityList;
	TAI* m_pSquadLeader;
	bool m_bTestedAllActivities;
	int m_iNextActivityToTest;
	TBoundBox m_squadBound;
};

#endif
