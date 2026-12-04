#include "HavokIKCCD.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
using namespace HavokAnimationAPI;




















THavokIKCCD::THavokIKCCD(void* skelInst) : TAnimationCallback(skelInst) // FUNCTION: SHH 0x10f8d240

{
}





THavokIKCCD::~THavokIKCCD() // FUNCTION: SHH 0x10f8d280
{
}




void THavokIKCCD::SolveCcdIK() // STUB: SHH 0x10f8d2c0
{
	// The skeleton pose and Havok solver setup declarations are unresolved.
}






















void THavokIKCCD::Update(float Elapsed) // FUNCTION: SHH 0x10f8d460
{
	SolveCcdIK();
}

// FUNCTION: SHH 0x10f8d570 // Compiler-generated deleting destructor.
// FUNCTION: SHH 0x10f8d510 // Compiler-generated animation callback deleting destructor.

// STUB: SHH 0x10f8d6b0 ?allocateStack@hkThreadMemory@@QAEPAXH@Z
