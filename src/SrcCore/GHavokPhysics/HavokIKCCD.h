#ifndef HAVOKIKCCD_H
#define HAVOKIKCCD_H

#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../Slayer/Standard/StdMathVector.h"

namespace HavokAnimationAPI
{
struct TCcdIKData
{
	int m_startBoneId;
	int m_endEffectorBoneId;
	float m_gain;
	TVector m_goalPosition;
};

struct THavokIKCCD : public TAnimationAPI::TAnimationCallback
{
	TCcdIKData m_CcdIKData;

	THavokIKCCD(void* skelInst);
	virtual ~THavokIKCCD();
	void SolveCcdIK();
	virtual void Update(float Elapsed);
};
}

#endif
