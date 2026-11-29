#include "TSoundTypes.h"
#include "../../../Standard/TProperty.h"

namespace
{
// Inferred name for the default emitter falloff distance.
const float s_DefaultVolumeRange = 1500.0f;
}


































































































TSoundEmitter::TSoundEmitter() // FUNCTION: SHH 0x10c8af10
{

}


TSoundEmitter::~TSoundEmitter() // FUNCTION: SHH 0x10c8af40
{

}


void TSoundEmitter::SetPositionMatrix(const TMatrix4& position) // FUNCTION: SHH 0x10c8af60
{

}


void TSoundEmitter::SetVelocity(const TVector& velocity) // FUNCTION: SHH 0x10c8af70
{

}


void TSoundEmitter::GetHeading(TVector& v) // FUNCTION: SHH 0x10c8af80
{

}

void TSoundEmitter::SetEmitterParams(const TSoundEmitterParams& params) // FUNCTION: SHH 0x10c8af90
{

}


void TSoundEmitter::Reset() // FUNCTION: SHH 0x10c8afa0
{


}


TSoundListener::TSoundListener() // FUNCTION: SHH 0x10c8afb0
{

}


TSoundListener::~TSoundListener() // FUNCTION: SHH 0x10c8afd0
{

}


void TSoundListener::SetPositionMatrix(const TMatrix4& position) // FUNCTION: SHH 0x10c8aff0
{
}


void TSoundListener::SetVelocity(const TVector& velocity) // FUNCTION: SHH 0x10c8b000
{
}





TSoundEmitterParams::TSoundEmitterParams() // FUNCTION: SHH 0x10c8b010
{
	fVolumeRange = s_DefaultVolumeRange;
}

void TSoundEmitterParams::Prop_Serialize(TPropertySystem* pPropSystem) // FUNCTION: SHH 0x10c8b040
{
	pPropSystem->Prop_AddFlt("Volume Falloff Range", fVolumeRange, 0, 0.0f, 1e38f)->SetHelpText("Distance from the source where volume will be 0");
}
