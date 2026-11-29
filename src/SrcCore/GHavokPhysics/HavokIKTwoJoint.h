#ifndef HAVOKIKTWOJOINT_H
#define HAVOKIKTWOJOINT_H

#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../Slayer/Standard/StdMathVector.h"

namespace HavokAnimationAPI
{
struct TTwoJointIKData
{
	int m_firstJointIdx;
	int m_secondJointIdx;
	int m_endBoneIdx;
	TVector m_hingeAxisLS;
	float m_cosineMaxHingeAngle;
	float m_cosineMinHingeAngle;
	float m_firstJointIkGain;
	float m_secondJointIkGain;
	TVector m_endTargetMS;
};

struct THavokIKTwoJoint : public TAnimationAPI::TAnimationCallback
{
	TTwoJointIKData m_TwoJointIKData;

	THavokIKTwoJoint(void* skelInst);
	virtual ~THavokIKTwoJoint();
	void SolveTwoJointIK(const TTwoJointIKData& TwoJointIKData);
	virtual void Update(float Elapsed);
};
}

#endif
