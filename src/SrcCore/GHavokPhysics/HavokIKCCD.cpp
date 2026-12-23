#include "HavokIKCCD.h"
#include "../../Slayer/Standard/StdAssert.h"
#include "HavokAnimationAPI.h"
#include "HavokRigidBodyApi.h"
#include "../../Slayer/Tools/HavokTools/BoneGroupFileNames.h"
using namespace HavokAnimationAPI;
class hkaCcdIkSolver : public hkReferencedObject {
public:
	struct IkConstraint {
		short m_startBone;
		short m_endBone;
		hkVector4 m_targetMS;
	};
	hkaCcdIkSolver(int maxIterations = 8, float gain = 0.5f);
	hkBool solve(const hkArray<IkConstraint>& constraints, hkaPose& poseInOut);
	void setGain(float gain) { m_gain = gain; }
protected:
	int m_iterations;
	float m_gain;
};



THavokIKCCD::THavokIKCCD(void* skelInst) : TAnimationCallback(skelInst) // FUNCTION: SHH 0x10f8d240

{
}





THavokIKCCD::~THavokIKCCD() // FUNCTION: SHH 0x10f8d280
{
}




void THavokIKCCD::SolveCcdIK() // FUNCTION: SHH 0x10f8d2c0
{
	THavokSkeletonInst* pInst = static_cast<THavokSkeletonInst*>(m_SkelInst);
	ASSERT(pInst != NULL);

	hkLocalArray<hkaCcdIkSolver::IkConstraint> ikConstraints(1);
	ikConstraints.setSize(1);
	ikConstraints[0].m_startBone = m_CcdIKData.m_startBoneId;
	ikConstraints[0].m_endBone = m_CcdIKData.m_endEffectorBoneId;
	ikConstraints[0].m_targetMS.set(m_CcdIKData.m_goalPosition.x, m_CcdIKData.m_goalPosition.y, m_CcdIKData.m_goalPosition.z);

	hkaCcdIkSolver ccdIkSolver(8, 0.5f);
	ccdIkSolver.setGain(m_CcdIKData.m_gain);
	ccdIkSolver.solve(ikConstraints, *pInst->GetCurrentPose());
}












void THavokIKCCD::Update(float Elapsed) // FUNCTION: SHH 0x10f8d460
{
	SolveCcdIK();
}

// FUNCTION: SHH 0x10f8d570 // Compiler-generated deleting destructor.
// FUNCTION: SHH 0x10f8d510 // Compiler-generated animation callback deleting destructor.

// FUNCTION: SHH 0x10f8d5b0 ??1hkaCcdIkSolver@@UAE@XZ
// FUNCTION: SHH 0x10f8d5e0 ??0?$hkLocalArray@UIkConstraint@hkaCcdIkSolver@@@@QAE@H@Z // -4 bytes (getInstance temp)
// FUNCTION: SHH 0x10f8d6b0 ?allocateStack@hkThreadMemory@@QAEPAXH@Z
// FUNCTION: SHH 0x10f8d720 ??1?$hkLocalArray@UIkConstraint@hkaCcdIkSolver@@@@QAE@XZ
// FUNCTION: SHH 0x10f8d790 ??1?$hkArray@UIkConstraint@hkaCcdIkSolver@@@@QAE@XZ
// FUNCTION: SHH 0x10f8d7b0 ??$hkDeallocateStack@UIkConstraint@hkaCcdIkSolver@@@@YAXPAUIkConstraint@hkaCcdIkSolver@@@Z
// FUNCTION: SHH 0x10f8d800 ?reserve@?$hkArray@UIkConstraint@hkaCcdIkSolver@@@@QAEXH@Z
// FUNCTION: SHH 0x10f8d880 ?releaseMemory@?$hkArray@UIkConstraint@hkaCcdIkSolver@@@@IAEXXZ
