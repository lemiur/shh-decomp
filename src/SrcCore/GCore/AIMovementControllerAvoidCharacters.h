#ifndef AIMOVEMENTCONTROLLERAVOIDCHARACTERS_H
#define AIMOVEMENTCONTROLLERAVOIDCHARACTERS_H

#include "AIMovementControllerBase.h"

struct ICharacter;
struct IObject;

struct TAIMovementControllerAvoidCharacters : public TAIMovementControllerBase
{
	typedef TAIMovementControllerBase Parent;
	TAIMovementControllerAvoidCharacters();
	virtual ~TAIMovementControllerAvoidCharacters();
	virtual bool Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement);
	virtual unsigned int Evaluate(bool bControllersBypassed);
	virtual void NotifyDatabaseRefreshed();
	virtual void DebugText(TArray<TString>& text, TAI* pAI) const;
	bool IsQueueing() { return m_bQueueing; } // aimovementcontrolleravoidcharacters.h:37

protected:
	unsigned int TestForCharacterAvoidance(bool bControllersBypassed);
	float m_fNextAvoidanceCalcTime; /* +0x08C */
	float m_fAvoidanceDot; /* +0x090 */
	bool m_bControllerActive; /* +0x094 */
	bool m_bQueueing; /* +0x095 */
	TArray<ICharacter *> m_dCharacters; /* +0x098 */
	TArray<IObject *> m_dIgnoreList; /* +0x0B8 */
}; // sizeof 0xD8

#endif
