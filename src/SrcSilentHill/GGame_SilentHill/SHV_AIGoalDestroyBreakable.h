#ifndef SHV_AIGOALDESTROYBREAKABLE_H
#define SHV_AIGOALDESTROYBREAKABLE_H

#include "../../SrcCore/GCore/AIGoalBase.h"

struct TAI;
struct TAIDB_GoalRecord;
struct TAIWorldState;
template <class T> struct TArray;
struct TAIWMFact;
struct IBreakable;
struct TAIGoalDestroyBreakable : public TAIGoalBase /* +0x0 */
{
	typedef TAIGoalBase Parent;
	TAIGoalDestroyBreakable();
	virtual ~TAIGoalDestroyBreakable();
	virtual void InitGoal(TAI* pAI, EAIGoalType eGoalType, TAIDB_GoalRecord* pRecord);
	virtual void CalculateGoalRelevance();
	virtual void SetWSSatisfaction(TAIWorldState& worldState);
	virtual void ActivateGoal();
	virtual void DeactivateGoal();
	virtual void NotifyDatabaseRefreshed();
	virtual bool ReplanRequired();
protected:
	void GetCustomXMLData();
	void GetBreakableFactList(TArray<TAIWMFact *>& dBreakableFactList);
	void GetBlockingBreakableList(TArray<IBreakable *>& dBlockingBreakableList);
	IBreakable* GetBestBlockingBreakable();
	IBreakable* GetBreakableFromFact(TAIWMFact* pFact);
	bool IsBreakableBlockingTarget(IBreakable* pBreakable);
	float GetBreakableScore(IBreakable* pBreakable);
	unsigned int m_hBestBreakable; /* +0x028 */
	float m_distanceThreshold; /* +0x02C */
	float m_maxAcceptableAngle; /* +0x030 */
	float m_maxAcceptableDistance; /* +0x034 */
}; // sizeof 0x38

#endif
