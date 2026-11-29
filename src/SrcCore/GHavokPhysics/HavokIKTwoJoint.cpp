#include "HavokIKTwoJoint.h"

using namespace HavokAnimationAPI;




















THavokIKTwoJoint::THavokIKTwoJoint(void* skelInst) : TAnimationCallback(skelInst) // FUNCTION: SHH 0x10f90db0

{
}





THavokIKTwoJoint::~THavokIKTwoJoint() // FUNCTION: SHH 0x10f90df0
{
}




void THavokIKTwoJoint::SolveTwoJointIK(const TTwoJointIKData& TwoJointIKData) // STUB: SHH 0x10f90e30
{
	// The skeleton pose and Havok solver setup declarations are unresolved.
}



























void THavokIKTwoJoint::Update(float Elapsed) // FUNCTION: SHH 0x10f91030
{
	SolveTwoJointIK(m_TwoJointIKData);
}

// FUNCTION: SHH 0x10f91100 // Compiler-generated deleting destructor.
