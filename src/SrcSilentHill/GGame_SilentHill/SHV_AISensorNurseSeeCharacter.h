#ifndef SHV_AISENSORNURSESEECHARACTER_H
#define SHV_AISENSORNURSESEECHARACTER_H

#include "AISensorSeeCharacter.h"

struct TAI;
struct TAIStimulusRecord;
struct TVector;

struct TAISensorNurseSeeCharacter : public TAISensorSeeCharacter
{
	typedef TAISensorSeeCharacter Parent;

	TAISensorNurseSeeCharacter();

	virtual void InitSensor(EAISensorType eSensorType, TAI* pAI);
	virtual void NotifyDatabaseRefreshed();
	virtual bool DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier);
	virtual bool CheckVisibility(const TVector& vMyPos, float fSeeDistSq, unsigned int hObject, bool bHostile);

protected:
	float m_fInstantSeeDistSqNotAttacking; /* +0x0F8 */
	float m_fInstantSeeDistSqAttacking; /* +0x0FC */
	float m_fInstantSeeDistSqInvestigating; /* +0x100 */
	float m_fInstantSeeDistSqAlertIdle; /* +0x104 */
}; // sizeof 0x108

#endif
