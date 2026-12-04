#include "AISensorTargetInContainmentRegion.h"
#include "AIWorldState.h"

































TAISensorTargetInContainmentRegion::TAISensorTargetInContainmentRegion() // FUNCTION: SHH 0x10695210
{

}

TAISensorTargetInContainmentRegion::~TAISensorTargetInContainmentRegion() // FUNCTION: SHH 0x10695230
{

}










void TAISensorTargetInContainmentRegion::Load() // FUNCTION: SHH 0x10695250
{

}

void TAISensorTargetInContainmentRegion::Save() // FUNCTION: SHH 0x10695260
{

}










bool TAISensorTargetInContainmentRegion::UpdateSensor() // FUNCTION: SHH 0x10695270
{


	if (!Parent::UpdateSensor())
	{
		return false;
	}


	bool bExpensive = UpdateTarget();


	bExpensive = bExpensive || UpdateContainment();

	return bExpensive;
}










bool TAISensorTargetInContainmentRegion::UpdateTarget() // STUB: SHH 0x106952d0
{
	// Recover the update calls and state transitions.




	return false;









































}










bool TAISensorTargetInContainmentRegion::UpdateContainment() // STUB: SHH 0x10695590
{





	// Recover the update calls and state transitions.
	return false;














































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10695a20 ??_ETAISensorTargetInContainmentRegion@@UAEPAXI@Z
