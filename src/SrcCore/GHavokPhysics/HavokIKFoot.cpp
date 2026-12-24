#include "HavokIKFoot.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Standard/StdMemory.h"
#include "../../Slayer/Standard/StdIDString.hpp"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "../../Slayer/Standard/StdTimer.h"
#include "HavokAnimationAPI.h"
#include "HavokPhysicsManager.h"
#include "HavokWorld.h"
#include "HavokWorldApi.h"
#include "HavokRigidBodyApi.h"
#include "../../Slayer/Tools/HavokTools/BoneGroupFileNames.h"
using namespace HavokAnimationAPI;
static const float INCH_TO_METER = 0.0254f;
// Havok's interface through which the foot solver asks for the ground under a foot.
class hkaRaycastInterface
{
public:
	virtual ~hkaRaycastInterface() {}
	virtual hkBool castRay(const hkVector4& fromWS, const hkVector4& toWS, float& hitFractionOut, hkVector4& normalWSOut) = 0;
};
// Havok's solver that bends one leg so that the foot rests on the ground.
class hkaFootPlacementIkSolver : public hkReferencedObject
{
public:
	static void* operator new(unsigned int, void* p) { return p; }
	static void operator delete(void*, void*) {} // FUNCTION: SHH 0x10f8fca0
	struct Setup
	{
		const hkaSkeleton* m_skeleton;
		short m_hipIndex; short m_kneeIndex; short m_ankleIndex;
		hkVector4 m_kneeAxisLS; hkVector4 m_footEndLS; hkVector4 m_worldUpDirectionWS; hkVector4 m_modelUpDirectionMS;
		float m_originalGroundHeightMS; float m_footPlantedAnkleHeightMS; float m_footRaisedAnkleHeightMS;
		float m_maxAnkleHeightMS; float m_minAnkleHeightMS; float m_cosineMaxKneeAngle; float m_cosineMinKneeAngle;
		float m_raycastDistanceUp; float m_raycastDistanceDown; hkBool m_useFootLocking;
		Setup();
	};
	struct Input
	{
		hkQsTransform m_originalAnkleTransformMS;
		hkQsTransform m_worldFromModel;
		hkBool m_footPlacementOn;
		hkaRaycastInterface* m_raycastInterface;
		float m_onOffGain; float m_groundAscendingGain; float m_groundDescendingGain;
		float m_footPlantedGain; float m_footRaisedGain; float m_footUnlockGain;
		Input();
	};
	struct Output { float m_verticalError; hkBool m_hitSomething; };
	hkaFootPlacementIkSolver(const Setup& setup);
	void doFootPlacement(const Input& input, Output& output, hkaPose& poseInOut);
	Setup m_setup;
private:
	float m_currentWeight; float m_previousGroundHeightWS; hkVector4 m_previousGroundNormalWS;
	float m_previousVerticalDisplacement; hkBool m_isFootLocked;
	hkVector4 m_lockedFootPositionInWS; hkVector4 m_lockedFootEndPositionInWS; hkVector4 m_footUnlockingOffset;
};

namespace HavokAnimationAPI
{
struct THavokIKFootRaycastInterface : public hkaRaycastInterface
{
	THavokIKFootRaycastInterface(hkpWorld* world) : m_world(world), m_ReferenceCounter(0) { AddReference(); }
	void AddReference() { m_ReferenceCounter++; }
	void RemoveReference() { m_ReferenceCounter--; }
	int GetReferenceCounter() { return m_ReferenceCounter; }
	virtual hkBool castRay(const hkVector4& fromWS, const hkVector4& toWS, float& hitFractionOut, hkVector4& normalWSOut);
private:
	hkpWorld* m_world;
	int m_ReferenceCounter;
};
}

THavokIKFootRaycastInterface* THavokIKFoot::m_pHavokFootIKRaycastInterface = NULL;
// Looks for ground along a ray given in inches. Hits the level, objects and character blockers only.
hkBool THavokIKFootRaycastInterface::castRay(const hkVector4& fromWS, const hkVector4& toWS, float& hitFractionOut, hkVector4& normalWSOut) // FUNCTION: SHH 0x10f8d8f0
{
	hkpWorldRayCastInput input;
	input.m_from = fromWS;
	input.m_from(0) *= INCH_TO_METER;
	input.m_from(1) *= INCH_TO_METER;
	input.m_from(2) *= INCH_TO_METER;
	input.m_to = toWS;
	input.m_to(0) *= INCH_TO_METER;
	input.m_to(1) *= INCH_TO_METER;
	input.m_to(2) *= INCH_TO_METER;
	physics::TPhysicsManager::Instance()->GetWorld()->SetWorldCollisionFilter(27, 0x6001c);
	input.m_enableShapeCollectionFilter = true;
	input.m_filterInfo = 27;
	hkpClosestRayHitCollector collector;
	m_world->castRay(input, collector);
	hkBool hit = collector.hasHit();
	if (hit)
	{
		const hkpWorldRayCastOutput& output = collector.getHit();
		normalWSOut = output.m_normal;
		hitFractionOut = output.m_hitFraction;
	}
	return hit;
}



























// Starts without solvers; the first update creates them. The bones and settings in m_footIKData must be filled
// in before that.
THavokIKFoot::THavokIKFoot(void* skelInst) // FUNCTION: SHH 0x10f8dc70
	: TAnimationCallback(skelInst), m_isOnGround(false), m_VerticalOffset(0.0f),
	  m_leftSolver(0), m_rightSolver(0), unk7C(0), unk80(0)
{
}
// Releases both foot solvers, and the shared ray caster once no other foot solver uses it.
THavokIKFoot::~THavokIKFoot() // FUNCTION: SHH 0x10f8dcf0
{
	if (m_leftSolver)
	{
		if (unk7C)
		{
			unk7C->~hkaFootPlacementIkSolver();
			unk7C = NULL;
		}
		delete[] reinterpret_cast<unsigned char*>(m_leftSolver);
		m_leftSolver = NULL;
	}
	if (m_rightSolver)
	{
		if (unk80)
		{
			unk80->~hkaFootPlacementIkSolver();
			unk80 = NULL;
		}
		delete[] reinterpret_cast<unsigned char*>(m_rightSolver);
		m_rightSolver = NULL;
	}
	if (m_pHavokFootIKRaycastInterface)
	{
		m_pHavokFootIKRaycastInterface->RemoveReference();
		if (m_pHavokFootIKRaycastInterface->GetReferenceCounter() == 0)
		{
			delete m_pHavokFootIKRaycastInterface;
			m_pHavokFootIKRaycastInterface = NULL;
		}
	}
}
// Places the feet on the ground for the current pose. The elapsed time is not used.
void THavokIKFoot::Update(float Elapsed) // FUNCTION: SHH 0x10f8de70
{
	SolveFootPlacementIK(false);
}
// Allocates the two foot solvers and shares or creates the ray caster that finds the ground for them.
void THavokIKFoot::SetupFootIKSolver() // FUNCTION: SHH 0x10f8de90
{
	if (m_pHavokFootIKRaycastInterface)
	{
		m_pHavokFootIKRaycastInterface->AddReference();
	}
	else
	{
		m_pHavokFootIKRaycastInterface = new THavokIKFootRaycastInterface(
			physics::TPhysicsManager::Instance()->GetWorld()->GetHavokWorld());
	}
	if (!m_leftSolver)
	{
		m_leftSolver = reinterpret_cast<hkaFootPlacementIkSolver*>(new unsigned char[sizeof(hkaFootPlacementIkSolver)]);
	}
	if (!m_rightSolver)
	{
		m_rightSolver = reinterpret_cast<hkaFootPlacementIkSolver*>(new unsigned char[sizeof(hkaFootPlacementIkSolver)]);
	}
	CreateFootPlacementIkSolvers();
}












// Builds the solvers for the left and right leg from m_footIKData and the current skeleton. Old solvers are
// replaced, which also clears their memory of the last ground height. A m_toeBoneScalar below 1 shortens only
// the right foot, not the left.
void THavokIKFoot::CreateFootPlacementIkSolvers() // FUNCTION: SHH 0x10f8e010
{
	THavokSkeletonInst* pInst = static_cast<THavokSkeletonInst*>(m_SkelInst);
	ASSERT(pInst != NULL);

	hkaFootPlacementIkSolver::Setup setup[2];
	for (int i = 0; i < 2; i++)
	{
		setup[i].m_skeleton = pInst->GetSkeletonData()->GetHKSkeleton();
		if (m_footIKData.m_KneeTmInvertRtVec)
		{
			setup[i].m_kneeAxisLS.set(-1.0f, 0.0f, 0.0f);
		}
		else
		{
			setup[i].m_kneeAxisLS.set(1.0f, 0.0f, 0.0f);
		}
		setup[i].m_worldUpDirectionWS.set(0.0f, 1.0f, 0.0f);
		setup[i].m_modelUpDirectionMS.set(0.0f, 1.0f, 0.0f);
		setup[i].m_originalGroundHeightMS = 0.0f;
		setup[i].m_minAnkleHeightMS = m_footIKData.m_minAnkleHeightMS;
		setup[i].m_maxAnkleHeightMS = m_footIKData.m_maxAnkleHeightMS;
		setup[i].m_footPlantedAnkleHeightMS = m_footIKData.m_footPlantedAnkleHeightMS;
		setup[i].m_footRaisedAnkleHeightMS = m_footIKData.m_footRaisedAnkleHeightMS;
		setup[i].m_cosineMaxKneeAngle = m_footIKData.m_cosineMaxKneeAngle;
		setup[i].m_cosineMinKneeAngle = m_footIKData.m_cosineMinKneeAngle;
		setup[i].m_raycastDistanceUp = m_footIKData.m_raycastDistanceUp;
		setup[i].m_raycastDistanceDown = m_footIKData.m_raycastDistanceDown;
	}

	if (unk7C)
	{
		unk7C->~hkaFootPlacementIkSolver();
		unk7C = NULL;
	}
	if (unk80)
	{
		unk80->~hkaFootPlacementIkSolver();
		unk80 = NULL;
	}

	TMatrix4 footBallLocalTM;
	pInst->GetBoneLocalTM(m_footIKData.m_leftBallBoneId, footBallLocalTM);
	hkVector4 footLength;
	footLength.set(footBallLocalTM.rl.x, footBallLocalTM.rl.y, footBallLocalTM.rl.z);
	setup[0].m_footEndLS.set(footLength(0), footLength(1), footLength(2));
	setup[0].m_hipIndex = m_footIKData.m_leftHipBoneId;
	setup[0].m_kneeIndex = m_footIKData.m_leftKneeBoneId;
	setup[0].m_ankleIndex = m_footIKData.m_leftAnkleBoneId;
	unk7C = new (m_leftSolver) hkaFootPlacementIkSolver(setup[0]);

	pInst->GetBoneLocalTM(m_footIKData.m_rightBallBoneId, footBallLocalTM);
	hkVector4 rightFootLength;
	rightFootLength.set(footBallLocalTM.rl.x, footBallLocalTM.rl.y, footBallLocalTM.rl.z);
	if (m_footIKData.m_toeBoneScalar < 1.0f)
	{
		rightFootLength.set(rightFootLength(0) * m_footIKData.m_toeBoneScalar,
			rightFootLength(1) * m_footIKData.m_toeBoneScalar,
			rightFootLength(2) * m_footIKData.m_toeBoneScalar);
	}
	setup[1].m_footEndLS.set(rightFootLength(0), rightFootLength(1), rightFootLength(2));
	setup[1].m_hipIndex = m_footIKData.m_rightHipBoneId;
	setup[1].m_kneeIndex = m_footIKData.m_rightKneeBoneId;
	setup[1].m_ankleIndex = m_footIKData.m_rightAnkleBoneId;
	unk80 = new (m_rightSolver) hkaFootPlacementIkSolver(setup[1]);
}















































// Bends both legs so that the feet rest on the ground below them, and sets m_isOnGround if either foot found
// any. With ResetIK the feet move there at once instead of gradually. The whole body is never raised or
// lowered, as m_VerticalOffset always ends up as 0.
void THavokIKFoot::SolveFootPlacementIK(bool ResetIK) // FUNCTION: SHH 0x10f8e880
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "HavokFootIK_AnimCB");

	THavokSkeletonInst* pInst = static_cast<THavokSkeletonInst*>(m_SkelInst);
	ASSERT(pInst != NULL);

	if (!unk7C && !unk80)
		SetupFootIKSolver();

	TTimerManager::SetTimer("HavokFootIK_SetupIO");

	TMatrix4 actualModelToWorld(pInst->GetModelToWorldTM());
	if (m_VerticalOffset < 19.0f && m_VerticalOffset > -19.0f)
		actualModelToWorld.rl.y += m_VerticalOffset;

	hkQsTransform worldFromModel;
	worldFromModel.setIdentity();
	worldFromModel.set4x4ColumnMajor(&actualModelToWorld.rx.x);

	bool leftHit = false;
	bool rightHit = false;

	hkaFootPlacementIkSolver::Input FootIKInput;
	FootIKInput.m_raycastInterface = m_pHavokFootIKRaycastInterface;
	FootIKInput.m_worldFromModel = worldFromModel;
	FootIKInput.m_footPlacementOn = m_footIKData.m_footPlacementOn;
	if (ResetIK)
	{
		FootIKInput.m_groundAscendingGain = 1.0f;
		FootIKInput.m_groundDescendingGain = 1.0f;
		FootIKInput.m_footPlantedGain = 1.0f;
		FootIKInput.m_footRaisedGain = 1.0f;
		FootIKInput.m_onOffGain = 1.0f;
	}
	else
	{
		FootIKInput.m_groundAscendingGain = m_footIKData.m_groundAscendingGain;
		FootIKInput.m_groundDescendingGain = m_footIKData.m_groundDescendingGain;
		FootIKInput.m_footPlantedGain = m_footIKData.m_footPlantedGain;
		FootIKInput.m_footRaisedGain = m_footIKData.m_footRaisedGain;
		FootIKInput.m_onOffGain = m_footIKData.m_onOffGain;
	}

	TTimerManager::SetTimer("HavokFootIK_Solver");

	FootIKInput.m_originalAnkleTransformMS = pInst->GetBonePoseModelSpace(m_footIKData.m_leftAnkleBoneId);
	hkaFootPlacementIkSolver::Output footIKOutput;
	unk7C->doFootPlacement(FootIKInput, footIKOutput, *pInst->GetCurrentPose());
	float leftVerticalError = footIKOutput.m_verticalError;
	leftHit = footIKOutput.m_hitSomething;

	FootIKInput.m_originalAnkleTransformMS = pInst->GetBonePoseModelSpace(m_footIKData.m_rightAnkleBoneId);
	unk80->doFootPlacement(FootIKInput, footIKOutput, *pInst->GetCurrentPose());
	float rightVerticalError = footIKOutput.m_verticalError;
	rightHit = footIKOutput.m_hitSomething;

	if (!leftHit && !rightHit)
	{
		m_VerticalOffset = 0.0f;
		m_isOnGround = false;



















		TTimerManager::PopTimer(__FILE__, __LINE__);
		return;
	}

	TTimerManager::SetTimer("HavokFootIK_Result");

	m_isOnGround = true;
	hkQsTransform rootBoneLS(pInst->GetBonePoseLocalSpace(0));
	m_VerticalOffset = 0.0f;
	rootBoneLS.m_translation(1) += m_VerticalOffset;
	pInst->SetBonePoseLocalSpace(0, rootBoneLS);












	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Rebuilds the foot solvers, so that the ground at the old place no longer has an influence.
void THavokIKFoot::Teleport() // FUNCTION: SHH 0x10f8ecb0
{
	CreateFootPlacementIkSolvers();
}

























THavokSpring::THavokSpring(void* skelInst, TIDString boneName, float springConstant, float springSpeed,
	float maxValue, float dampening, SpringDirection eDirection) // FUNCTION: SHH 0x10f8ecd0
	: TAnimationCallback(skelInst), m_sineMultiplier(0.0f), m_totalElapsed(0.0f), m_springConstant(springConstant),
	  m_springSpeed(springSpeed), m_maxValue(maxValue), m_dampening(dampening), m_eSpringDirection(eDirection)
{
	m_endBoneIndex = GetBoneIndexFromName(skelInst, boneName);
}
// Nothing to release beyond the members.
THavokSpring::~THavokSpring() // FUNCTION: SHH 0x10f8edd0
{
}
int THavokSpring::GetBoneIndexFromName(void* skelInst, TIDString boneName) // FUNCTION: SHH 0x10f8ee10
{
	THavokSkeletonInst* pInst = static_cast<THavokSkeletonInst*>(m_SkelInst);
	ASSERT(pInst != NULL);
	return pInst->GetBoneIndex(boneName);
}
// Lets the bone swing along one axis when it has moved, in a sine wave that fades out.
void THavokSpring::Update(float Elapsed) // FUNCTION: SHH 0x10f8eeb0
{
	if (Elapsed == 0.0f)
		return;


	THavokSkeletonInst* pInst = static_cast<THavokSkeletonInst*>(m_SkelInst);
	ASSERT(pInst != NULL);

	hkQsTransform rootBoneLS(pInst->GetBonePoseModelSpace(m_endBoneIndex));
	hkVector4 currentRealLocation;
	currentRealLocation = rootBoneLS.getTranslation();
	hkVector4 deltaLocation;
	deltaLocation = currentRealLocation;
	deltaLocation.sub4(physics::ToHavokVector(m_lastFrameTranslation));
	m_lastFrameTranslation = physics::ToSlayerVector(currentRealLocation);

	if (m_sineMultiplier == 0.0f && deltaLocation(m_eSpringDirection) < 0.0f)
	{
		m_totalElapsed = 0.0f;
		m_sineMultiplier = MAbs(deltaLocation(m_eSpringDirection)) * m_springConstant;
	}
	else if (m_sineMultiplier == 0.0f && deltaLocation(m_eSpringDirection) > 0.0f)
	{
		m_totalElapsed = 3.1415927f;
		m_sineMultiplier = MAbs(deltaLocation(m_eSpringDirection)) * m_springConstant;
	}

	if (m_sineMultiplier > m_maxValue)
	{
		m_sineMultiplier = m_maxValue;
	}

	currentRealLocation(m_eSpringDirection) += MSin(m_totalElapsed) * m_sineMultiplier;
	m_totalElapsed += Elapsed * m_springSpeed;

	if (m_sineMultiplier > 0.0f)
	{
		m_sineMultiplier -= Elapsed / m_dampening;
		if (m_sineMultiplier < 0.0f)
		{
			m_sineMultiplier = 0.0f;
		}
	}

	rootBoneLS.setTranslation(currentRealLocation);
	pInst->SetBonePoseModelSpace(m_endBoneIndex, rootBoneLS, 1);
}

// FUNCTION: SHH 0x10f8fa20 // Inline closest ray hit collector constructor (HavokWorldApi.h).
// FUNCTION: SHH 0x10f8fb20 // Compiler-generated closest ray hit collector deleting destructor.
// FUNCTION: SHH 0x10f8fb70 // Inline closest ray hit collector destructor (HavokWorldApi.h).
// FUNCTION: SHH 0x10f8fba0 // Compiler-generated foot IK deleting destructor.
// FUNCTION: SHH 0x10f8fbe0 // The stand-alone animation callback destructor depends on the foot solver cleanup.
// FUNCTION: SHH 0x10f8fc20 // Compiler-generated raycast interface deleting destructor.
// FUNCTION: SHH 0x10f8fc60 // Compiler-generated foot IK raycast interface deleting destructor.
// FUNCTION: SHH 0x10f8ffb0 // Compiler-generated spring deleting destructor.

// FUNCTION: SHH 0x10f8fff0 ??C?$TResource@UTHavokSkeletonData@HavokAnimationAPI@@@@QAEPAUTHavokSkeletonData@HavokAnimationAPI@@XZ

