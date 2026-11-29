#ifndef HAVOKIKLOOKAT_H
#define HAVOKIKLOOKAT_H

#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../Slayer/Standard/StdMathVector.h"

namespace HavokAnimationAPI
{
struct TLookAtIKData
{
	int m_boneId;
	float m_gain;
	TVector m_aimAxis;
	TVector m_targetPoint;
	float m_limitAngle;
};

struct THavokIKLookAt : public TAnimationAPI::TAnimationCallback
{
	TLookAtIKData m_LookAtIKData;

	THavokIKLookAt(void* skelInst);
	virtual ~THavokIKLookAt();
	void SolveLookAtIK();
	virtual void Update(float Elapsed);
};
}

#endif
