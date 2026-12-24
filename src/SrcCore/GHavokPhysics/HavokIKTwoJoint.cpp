#include "HavokIKTwoJoint.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "HavokAnimationAPI.h"
#include "HavokRigidBodyApi.h"
#include "../../Slayer/Tools/HavokTools/BoneGroupFileNames.h"
using namespace HavokAnimationAPI;
class hkaTwoJointsIkSolver : public hkReferencedObject {
public:
	static void operator delete(void* p) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunk(p, b->m_memSizeAndFlags, (HK_MEMORY_CLASS)0x3c); }
	struct Setup {
		short m_firstJointIdx; short m_secondJointIdx; short m_endBoneIdx;
		hkVector4 m_hingeAxisLS;
		float m_cosineMaxHingeAngle; float m_cosineMinHingeAngle; float m_firstJointIkGain; float m_secondJointIkGain;
		hkVector4 m_endTargetMS;
		Setup() {
			m_firstJointIdx = -1; m_secondJointIdx = -1; m_endBoneIdx = -1;
			{ const hkQuadReal& z = hkQuadReal0000; hkQuadReal* d = reinterpret_cast<hkQuadReal*>(&m_hingeAxisLS); d->x = z.x; d->y = z.y; d->z = z.z; d->w = z.w; }
			m_cosineMaxHingeAngle = -1.0f; m_cosineMinHingeAngle = 1.0f; m_firstJointIkGain = 1.0f; m_secondJointIkGain = 1.0f;
			{ const hkQuadReal& z = hkQuadReal0000; hkQuadReal* d = reinterpret_cast<hkQuadReal*>(&m_endTargetMS); d->x = z.x; d->y = z.y; d->z = z.z; d->w = z.w; }
		}
	};
	static hkBool __cdecl solve(const Setup& setup, hkaPose& poseInOut);
};
THavokIKTwoJoint::THavokIKTwoJoint(void* skelInst) : TAnimationCallback(skelInst) // FUNCTION: SHH 0x10f90db0

{
}




// Nothing to release beyond the members.
THavokIKTwoJoint::~THavokIKTwoJoint() // FUNCTION: SHH 0x10f90df0
{
}


// Bends a limb with two joints, such as an arm or a leg, so that its end bone reaches a target in model space.
// The second joint is a hinge that stays within the given angles. Changes the current pose.
void THavokIKTwoJoint::SolveTwoJointIK(const TTwoJointIKData& TwoJointIKData) // FUNCTION: SHH 0x10f90e30
{
	THavokSkeletonInst* pInst = static_cast<THavokSkeletonInst*>(m_SkelInst);
	ASSERT(pInst != NULL);

	hkaTwoJointsIkSolver::Setup setup;
	setup.m_firstJointIdx = TwoJointIKData.m_firstJointIdx;
	setup.m_firstJointIkGain = TwoJointIKData.m_firstJointIkGain;
	setup.m_secondJointIdx = TwoJointIKData.m_secondJointIdx;
	setup.m_secondJointIkGain = TwoJointIKData.m_secondJointIkGain;
	setup.m_hingeAxisLS.set(TwoJointIKData.m_hingeAxisLS.x, TwoJointIKData.m_hingeAxisLS.y, TwoJointIKData.m_hingeAxisLS.z);
	setup.m_cosineMaxHingeAngle = TwoJointIKData.m_cosineMaxHingeAngle;
	setup.m_cosineMinHingeAngle = TwoJointIKData.m_cosineMinHingeAngle;
	setup.m_endBoneIdx = TwoJointIKData.m_endBoneIdx;
	setup.m_endTargetMS.set(TwoJointIKData.m_endTargetMS.x, TwoJointIKData.m_endTargetMS.y, TwoJointIKData.m_endTargetMS.z);

	hkaTwoJointsIkSolver solver;
	solver.solve(setup, *pInst->GetCurrentPose());
}










// Solves the limb again for the target in m_TwoJointIKData. The elapsed time is not used.
void THavokIKTwoJoint::Update(float Elapsed) // FUNCTION: SHH 0x10f91030
{
	SolveTwoJointIK(m_TwoJointIKData);
}

// FUNCTION: SHH 0x10f91100 // Compiler-generated deleting destructor.
// FUNCTION: SHH 0x10f91140 ??0Setup@hkaTwoJointsIkSolver@@QAE@XZ
// FUNCTION: SHH 0x10f91260 ??1hkaTwoJointsIkSolver@@UAE@XZ
// FUNCTION: SHH 0x10f91290 ??_GhkaTwoJointsIkSolver@@UAEPAXI@Z
// FUNCTION: SHH 0x10f912e0 ??3hkaTwoJointsIkSolver@@SAXPAX@Z
