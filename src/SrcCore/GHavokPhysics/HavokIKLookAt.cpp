// include: c:\slayer\PC\Slayer\Engine\EAnimation
#include "HavokIKLookAt.h"
#include "../../Slayer/Standard/StdAssert.h"
#include <HavokAnimationAPI.h>
#include "HavokRigidBodyApi.h"
using namespace HavokAnimationAPI;
struct hkQuadReal { float f[4]; }; extern const hkQuadReal hkQuadRealMinusHalf;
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





THavokIKLookAt::THavokIKLookAt(void* skelInst) : TAnimationCallback(skelInst) // FUNCTION: SHH 0x10f90150

{
}





THavokIKLookAt::~THavokIKLookAt() // FUNCTION: SHH 0x10f90190
{
}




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













void THavokIKLookAt::Update(float Elapsed) // FUNCTION: SHH 0x10f904a0
{
	SolveLookAtIK();
}

// FUNCTION: SHH 0x10f90590 // Compiler-generated deleting destructor.

void hkVector4::setAdd4(const hkVector4& a, const hkVector4& b) // FUNCTION: SHH 0x10f90720
{
	x = a.x + b.x;
	y = a.y + b.y;
	z = a.z + b.z;
	w = a.w + b.w;
}

void hkVector4::setMul4(const hkVector4& a, const hkVector4& b) // FUNCTION: SHH 0x10f907d0
{
	x = a.x * b.x;
	y = a.y * b.y;
	z = a.z * b.z;
	w = a.w * b.w;
}

// FUNCTION: SHH 0x10f90880 ?addMul4@hkVector4@@QAEXMABV1@@Z








void hkVector4::addMul4(const hkVector4& a, const hkVector4& b) // FUNCTION: SHH 0x10f90970
{
	x += a.x * b.x;
	y += a.y * b.y;
	z += a.z * b.z;
	w += a.w * b.w;
}

float hkVector4::dot3(const hkVector4& a) const // FUNCTION: SHH 0x10f90ce0
{
	return x * a.x
		+ y * a.y
		+ z * a.z;
}

void hkVector4::setRotatedDir(const hkQuaternion& quat, const hkVector4& direction) // FUNCTION: SHH 0x10f905d0
{
	hkVector4 half;
	*reinterpret_cast<hkQuadReal*>(&half) = hkQuadRealMinusHalf;
	float r = quat.getReal();
	hkVector4 qreal;
	qreal.set(r, r, r, r);
	hkVector4 q2minus1;
	q2minus1.setAddMul4(half, qreal, qreal);
	hkVector4 ret;
	ret.setMul4(direction, q2minus1);
	const float imagDotDir = quat.m_vec.dot3(direction);
	ret.addMul4(imagDotDir, quat.m_vec);
	hkVector4 imagCrossDir;
	imagCrossDir.setCross(quat.m_vec, direction);
	ret.addMul4(imagCrossDir, qreal);
	setAdd4(ret, ret);
}

void hkVector4::setAddMul4(const hkVector4& a, const hkVector4& b, const hkVector4& c) // FUNCTION: SHH 0x10f90a60
{
	x = a.x + b.x * c.x;
	y = a.y + b.y * c.y;
	z = a.z + b.z * c.z;
	w = a.w + b.w * c.w;
}

// FUNCTION: SHH 0x10f90b50 ?setCross@hkVector4@@QAEXABV1@0@Z







// FUNCTION: SHH 0x10f90d30 ?GetBoneParentIndex@THavokSkeletonInst@HavokAnimationAPI@@QAEHH@Z
