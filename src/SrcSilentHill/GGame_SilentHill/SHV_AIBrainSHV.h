#ifndef SHV_AIBRAINSHV_H
#define SHV_AIBRAINSHV_H
#include "SHV_CharClassNames.h"
#include "AIBrain.h"
#include "StdMathVector.h"

struct TAIBrainSHV : public TAIBrain
{
	TAIBrainSHV() {}
	const TVector& Get_RetreatPosition() const { return m_vRetreatPos; }
	void Set_RetreatPosition(const TVector& vPos) { m_vRetreatPos = vPos; }
	bool Get_IsRetreatPositionValid() const { return m_vRetreatPos.IsNonZero(); }
	TVector m_vRetreatPos;
	static void Script_Setup();
};

#endif
