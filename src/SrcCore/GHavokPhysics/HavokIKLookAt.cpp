// include: c:\slayer\PC\Slayer\Engine\EAnimation
#include "HavokIKLookAt.h"
#include "../../Slayer/Standard/StdAssert.h"
#include <HavokAnimationAPI.h>
#include "HavokRigidBodyApi.h"
#include "../../Slayer/Tools/HavokTools/BoneGroupFileNames.h"
using namespace HavokAnimationAPI;
class hkaLookAtIkSolver : public hkReferencedObject {
public:
	struct Setup {
		hkVector4 m_fwdLS;
		hkVector4 m_eyePositionLS;
		hkVector4 m_limitAxisMS;
		float m_limitAngle;
		Setup() { m_eyePositionLS.setZero4(); }
	};
	static hkBool __cdecl solve(const Setup& setup, const hkVector4& targetMS, float gain, hkQsTransform& boneModelSpaceInOut);
};



// Creates a look-at solver for one skeleton. The bone, target and limits in m_LookAtIKData are not set here and
// must be filled in before the first update.
THavokIKLookAt::THavokIKLookAt(void* skelInst) : TAnimationCallback(skelInst) // FUNCTION: SHH 0x10f90150

{
}




// Nothing to release beyond the members.
THavokIKLookAt::~THavokIKLookAt() // FUNCTION: SHH 0x10f90190
{
}

// Turns a bone, and all bones below it, so that its aim axis points at the target, a position in model space. A
// m_gain below 1 turns it only part of the way. The direction it aims for stays within m_limitAngle of the Z
// axis of its parent bone.
void THavokIKLookAt::SolveLookAtIK() // FUNCTION: SHH 0x10f901d0
{
	THavokSkeletonInst* pInst = static_cast<THavokSkeletonInst*>(m_SkelInst);
	ASSERT(pInst != NULL);

	int parentBoneId = pInst->GetBoneParentIndex(m_LookAtIKData.m_boneId);

	hkaLookAtIkSolver::Setup setup;
	setup.m_fwdLS = hkVector4(m_LookAtIKData.m_aimAxis.x, m_LookAtIKData.m_aimAxis.y, m_LookAtIKData.m_aimAxis.z, 0.0f);

	hkVector4 parentLimitAxis(0.0f, 0.0f, 1.0f, 0.0f);
	setup.m_limitAxisMS.setRotatedDir(pInst->GetCurrentPose()->getBoneModelSpace(parentBoneId).getRotation(), parentLimitAxis);
	setup.m_limitAngle = m_LookAtIKData.m_limitAngle;

	hkVector4 targetP(m_LookAtIKData.m_targetPoint.x, m_LookAtIKData.m_targetPoint.y, m_LookAtIKData.m_targetPoint.z, 0.0f);
	hkaLookAtIkSolver::solve(setup, targetP, m_LookAtIKData.m_gain, pInst->GetCurrentPose()->accessBoneModelSpace(m_LookAtIKData.m_boneId, hkaPose::PROPAGATE));
}












// Turns the bone toward the current target again. The elapsed time is not used.
void THavokIKLookAt::Update(float Elapsed) // FUNCTION: SHH 0x10f904a0
{
	SolveLookAtIK();
}

// FUNCTION: SHH 0x10f90590 // Compiler-generated deleting destructor.

// FUNCTION: SHH 0x10f90720 ?setAdd4@hkVector4@@QAEXABV1@0@Z







// FUNCTION: SHH 0x10f907d0 ?setMul4@hkVector4@@QAEXABV1@0@Z







// FUNCTION: SHH 0x10f90880 ?addMul4@hkVector4@@QAEXMABV1@@Z








// FUNCTION: SHH 0x10f90970 ?addMul4@hkVector4@@QAEXABV1@0@Z







// FUNCTION: SHH 0x10f90ce0 ?dot3@hkVector4@@QBEMABV1@@Z






// FUNCTION: SHH 0x10f905d0 ?setRotatedDir@hkVector4@@QAEXABVhkQuaternion@@ABV1@@Z


















// FUNCTION: SHH 0x10f90a60 ?setAddMul4@hkVector4@@QAEXABV1@00@Z







// FUNCTION: SHH 0x10f90b50 ?setCross@hkVector4@@QAEXABV1@0@Z







// FUNCTION: SHH 0x10f90d30 ?GetBoneParentIndex@THavokSkeletonInst@HavokAnimationAPI@@QAEHH@Z
