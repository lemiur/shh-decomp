#include "HavokIKTwoJoint.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "../../Slayer/Engine/EAnimation/HavokAnimationAPI.h"
#include "HavokRigidBodyApi.h"
using namespace HavokAnimationAPI;
struct hkQuadReal { float f[4]; }; extern const hkQuadReal hkQuadReal0000;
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
			{ const hkQuadReal& z = hkQuadReal0000; hkQuadReal* d = reinterpret_cast<hkQuadReal*>(&m_hingeAxisLS); d->f[0] = z.f[0]; d->f[1] = z.f[1]; d->f[2] = z.f[2]; d->f[3] = z.f[3]; }
			m_cosineMaxHingeAngle = -1.0f; m_cosineMinHingeAngle = 1.0f; m_firstJointIkGain = 1.0f; m_secondJointIkGain = 1.0f;
			{ const hkQuadReal& z = hkQuadReal0000; hkQuadReal* d = reinterpret_cast<hkQuadReal*>(&m_endTargetMS); d->f[0] = z.f[0]; d->f[1] = z.f[1]; d->f[2] = z.f[2]; d->f[3] = z.f[3]; }
		}
	};
	static hkBool __cdecl solve(const Setup& setup, hkaPose& poseInOut);
};
THavokIKTwoJoint::THavokIKTwoJoint(void* skelInst) : TAnimationCallback(skelInst) // FUNCTION: SHH 0x10f90db0

{
}





THavokIKTwoJoint::~THavokIKTwoJoint() // FUNCTION: SHH 0x10f90df0
{
}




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











void THavokIKTwoJoint::Update(float Elapsed) // FUNCTION: SHH 0x10f91030
{
	SolveTwoJointIK(m_TwoJointIKData);
}

// FUNCTION: SHH 0x10f91100 // Compiler-generated deleting destructor.
// FUNCTION: SHH 0x10f91140 ??0Setup@hkaTwoJointsIkSolver@@QAE@XZ
// FUNCTION: SHH 0x10f91260 ??1hkaTwoJointsIkSolver@@UAE@XZ
// FUNCTION: SHH 0x10f91290 ??_GhkaTwoJointsIkSolver@@UAEPAXI@Z
// FUNCTION: SHH 0x10f912e0 ??3hkaTwoJointsIkSolver@@SAXPAX@Z
