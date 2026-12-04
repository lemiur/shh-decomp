#ifndef SHV_AISENSORSAFEFIREPOSITION_H
#define SHV_AISENSORSAFEFIREPOSITION_H

#include "../../SrcCore/GCore/AISensorBase.h"
#include "StdMathVector.h"

struct TAI;
struct TAISensorSafeFirePosition : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorSafeFirePosition(); // shv_aisensorsafefireposition.cpp:29
	virtual ~TAISensorSafeFirePosition(); // override, shv_aisensorsafefireposition.cpp:34
	virtual void InitSensor(EAISensorType eSensorType, TAI* pAI); // override, shv_aisensorsafefireposition.cpp:39
	virtual bool UpdateSensor(); // override, shv_aisensorsafefireposition.cpp:49
	void ResetPosition(); // shv_aisensorsafefireposition.cpp:44
	bool IsPositionValid() { return m_bPositionValid; }
	const TVector& GetSafeFirePosition() { return m_vSafeFirePosition; }
protected:
	bool IsGoodMovement(TAI* pAI, const TVector& vMoveDir, const float fDist, TVector& vGoodDest); // shv_aisensorsafefireposition.cpp:120
	bool m_bPositionValid; /* +0x020 */
	TVector m_vSafeFirePosition; /* +0x030 */ // check alignment
}; // sizeof 0x40

#endif
