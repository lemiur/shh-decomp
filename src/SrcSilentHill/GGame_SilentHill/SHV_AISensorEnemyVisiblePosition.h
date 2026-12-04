#ifndef SHV_AISENSORENEMYVISIBLEPOSITION_H
#define SHV_AISENSORENEMYVISIBLEPOSITION_H

#include "../../SrcCore/GCore/AISensorBase.h"
#include "StdMathVector.h"

struct TAI;
struct TAISensorEnemyVisiblePosition : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorEnemyVisiblePosition(); // shv_aisensorenemyvisibleposition.cpp:29
	virtual ~TAISensorEnemyVisiblePosition(); // override, shv_aisensorenemyvisibleposition.cpp:34
	virtual void InitSensor(EAISensorType eSensorType, TAI* pAI); // override, shv_aisensorenemyvisibleposition.cpp:39
	virtual bool UpdateSensor(); // override, shv_aisensorenemyvisibleposition.cpp:49
	void ResetPosition(); // shv_aisensorenemyvisibleposition.cpp:44
	bool IsPositionValid() { return m_bVisiblePositionValid; }
	const TVector& GetEnemyVisibleFromPosition() { return m_vEnemyVisibleFrom; }
protected:
	bool m_bVisiblePositionValid; /* +0x020 */
	TVector m_vEnemyVisibleFrom; /* +0x030 */ // check alignment
}; // sizeof 0x40

#endif
