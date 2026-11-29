#ifndef SHV_AIGOALFOLLOW_H
#define SHV_AIGOALFOLLOW_H

#include "../../SrcCore/GCore/AIGoalBase.h"

struct TAI;
struct TAIDB_GoalRecord;
struct TAIWorldState;
struct TAIGoalFollow : public TAIGoalBase /* +0x0 */
{
	typedef TAIGoalBase Parent;
	TAIGoalFollow();
	virtual void InitGoal(TAI* pAI, EAIGoalType eGoalType, TAIDB_GoalRecord* pRecord);
	virtual void CalculateGoalRelevance();
	virtual void ActivateGoal();
	virtual void DeactivateGoal();
	virtual bool ReplanRequired();
	virtual void SetWSSatisfaction(TAIWorldState& worldState);
	virtual void NotifyDatabaseRefreshed();
protected:
	unsigned int m_hFollowPartner; /* +0x028 */
	float m_fFollowDistOuter; /* +0x02C */
	float m_fFollowDistInner; /* +0x030 */
	float m_fFollowDistOuter_NoSight; /* +0x034 */
	float m_fFollowDistInner_NoSight; /* +0x038 */
	float m_fCurrentFollowDistInner; /* +0x03C */
}; // sizeof 0x40

#endif
