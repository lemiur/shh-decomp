#ifndef HAVOKIKFOOT_H
#define HAVOKIKFOOT_H

#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../../Slayer/Standard/StdMathVector.h"

class hkaFootPlacementIkSolver;

namespace HavokAnimationAPI
{
struct THavokIKFootRaycastInterface;

struct TFootIKData
{
	int m_leftHipBoneId;
	int m_leftKneeBoneId;
	int m_leftAnkleBoneId;
	int m_leftBallBoneId;
	int m_rightHipBoneId;
	int m_rightKneeBoneId;
	int m_rightAnkleBoneId;
	int m_rightBallBoneId;
	float m_toeBoneScalar;
	bool m_KneeTmInvertRtVec;
	float m_minAnkleHeightMS;
	float m_maxAnkleHeightMS;
	float m_footPlantedAnkleHeightMS;
	float m_footRaisedAnkleHeightMS;
	float m_cosineMaxKneeAngle;
	float m_cosineMinKneeAngle;
	float m_raycastDistanceUp;
	float m_raycastDistanceDown;
	float m_groundAscendingGain;
	float m_groundDescendingGain;
	float m_footPlantedGain;
	float m_footRaisedGain;
	float m_onOffGain;
	bool m_footPlacementOn;
};

struct THavokIKFoot : public TAnimationAPI::TAnimationCallback
{
	bool m_isOnGround;
	float m_VerticalOffset;
	TFootIKData m_footIKData;
	hkaFootPlacementIkSolver* m_leftSolver;
	hkaFootPlacementIkSolver* m_rightSolver;
	// The PC build keeps the constructed solvers alongside the backing allocations.
	hkaFootPlacementIkSolver* unk7C;
	hkaFootPlacementIkSolver* unk80;

	THavokIKFoot(void* skelInst);
	virtual ~THavokIKFoot();
	void SetupFootIKSolver();
	void CreateFootPlacementIkSolvers();
	void SolveFootPlacementIK(bool ResetIK);
	virtual void Update(float Elapsed);
	virtual void Teleport();

private:
	static THavokIKFootRaycastInterface* m_pHavokFootIKRaycastInterface;
};

enum SpringDirection
{
	SpringDirection_Horizontal = 0,
	SpringDirection_Vertical
};

struct THavokSpring : public TAnimationAPI::TAnimationCallback
{
private:
	int m_endBoneIndex;
	float m_sineMultiplier;
	float m_totalElapsed;
	float m_springConstant;
	float m_springSpeed;
	float m_maxValue;
	float m_dampening;
	SpringDirection m_eSpringDirection;
	TVector m_lastFrameTranslation;

protected:
	int GetBoneIndexFromName(void* skelInst, TIDString boneName);

public:
	THavokSpring(void* skelInst, TIDString boneName, float springConstant, float springSpeed,
		float maxValue, float dampening, SpringDirection eDirection);
	virtual ~THavokSpring();
	virtual void Update(float Elapsed);
};
}

#endif
