#include "XMLHeader.h"
#include "TSoundTypes.h"
#include "TProperty.h"
#include "../../StdAudioFilter.h"
namespace
{
// Inferred name for the default emitter falloff distance.
const float s_DefaultVolumeRange = 1500.0f;
}
struct X3DAUDIO_DISTANCE_CURVE_POINT
{
	float Distance;
	float DSPSetting;
};

struct X3DAUDIO_DISTANCE_CURVE
{
	X3DAUDIO_DISTANCE_CURVE_POINT* pPoints;
	unsigned int PointCount;
};

// GLOBAL: SHH 0x11b7e6b0
float g_EmitterAzimuths[1] = { 0.0f };





const float QUARTER_PI = 3.14159265358979323846f / 4.0f;
const float THREE_QUARTER_PI = QUARTER_PI * 3.0;
const float FIVE_QUARTER_PI = QUARTER_PI * 5.0;
const float SEVEN_QUARTER_PI = QUARTER_PI * 7.0;
const float TWO_PI = 6.28318530717958647692f;

float g_SixChannelEmitterAzimuths[6] = { SEVEN_QUARTER_PI, QUARTER_PI, 0.0f, TWO_PI, FIVE_QUARTER_PI, THREE_QUARTER_PI }; // GLOBAL: SHH 0x11b7e714
float g_FourChannelEmitterAzimuths[4] = { SEVEN_QUARTER_PI, QUARTER_PI, FIVE_QUARTER_PI, THREE_QUARTER_PI }; // GLOBAL: SHH 0x11b7e704


const float LOG_CURVE_REF_DISTANCE = 1e-6f;
const float ATTENUATION_3DB = 0.70794578f;

// GLOBAL: SHH 0x118f40c8
X3DAUDIO_DISTANCE_CURVE_POINT g_logCurveArray[20] =
{
	{ 0.0f, 1.0f },
	{ LOG_CURVE_REF_DISTANCE, 1.0f },
	{ LOG_CURVE_REF_DISTANCE * 2.0, ATTENUATION_3DB },
	{ LOG_CURVE_REF_DISTANCE * 4.0, 0.5f },
	{ LOG_CURVE_REF_DISTANCE * 8.0, ATTENUATION_3DB / 2.0 },
	{ LOG_CURVE_REF_DISTANCE * 16.0, 0.25f },
	{ LOG_CURVE_REF_DISTANCE * 32.0, ATTENUATION_3DB / 4.0 },
	{ LOG_CURVE_REF_DISTANCE * 64.0, 0.125f },
	{ LOG_CURVE_REF_DISTANCE * 128.0, ATTENUATION_3DB / 8.0 },
	{ LOG_CURVE_REF_DISTANCE * 256.0, 0.0625f },
	{ LOG_CURVE_REF_DISTANCE * 512.0, ATTENUATION_3DB / 16.0 },
	{ LOG_CURVE_REF_DISTANCE * 1024.0, 0.03125f },
	{ LOG_CURVE_REF_DISTANCE * 2048.0, ATTENUATION_3DB / 32.0 },
	{ LOG_CURVE_REF_DISTANCE * 4096.0, 0.015625f },
	{ LOG_CURVE_REF_DISTANCE * 8192.0, ATTENUATION_3DB / 64.0 },
	{ LOG_CURVE_REF_DISTANCE * 16384.0, 0.0078125f },
	{ LOG_CURVE_REF_DISTANCE * 32768.0, ATTENUATION_3DB / 128.0 },
	{ LOG_CURVE_REF_DISTANCE * 65536.0, 0.00390625f },
	{ LOG_CURVE_REF_DISTANCE * 131072.0, 1.0f / 131072.0f },
	{ 1.0f, 0.0f },
};
// GLOBAL: SHH 0x118f4068
X3DAUDIO_DISTANCE_CURVE g_logCurve = { g_logCurveArray, 20 };

// GLOBAL: SHH 0x118f4070
X3DAUDIO_DISTANCE_CURVE_POINT g_linCurveArray[10] =
{
	{ 0.0f, 1.0f },
	{ 0.00390625f, 1.0f },
	{ 0.0078125f, 1.0f },
	{ 0.015625f, 1.0f },
	{ 0.03125f, 1.0f },
	{ 0.0625f, 1.0f },
	{ 0.125f, 0.5f },
	{ 0.25f, 0.125f },
	{ 0.5f, 0.0891250938f },
	{ 1.0f, 0.0f },
};
// GLOBAL: SHH 0x118f40c0
X3DAUDIO_DISTANCE_CURVE g_linCurve = { g_linCurveArray, 10 };





















// Nothing to set up; none of this class's own functions does anything.
TSoundEmitter::TSoundEmitter() // FUNCTION: SHH 0x10c8af10
{

}

// Nothing to release beyond the members.
TSoundEmitter::~TSoundEmitter() // FUNCTION: SHH 0x10c8af40
{

}

// Does nothing; the position is not even stored.
void TSoundEmitter::SetPositionMatrix(const TMatrix4& position) // FUNCTION: SHH 0x10c8af60
{

}

// Does nothing; the velocity is ignored.
void TSoundEmitter::SetVelocity(const TVector& velocity) // FUNCTION: SHH 0x10c8af70
{

}

// Does nothing and leaves v unchanged.
void TSoundEmitter::GetHeading(TVector& v) // FUNCTION: SHH 0x10c8af80
{

}
// Does nothing; the parameters are not stored.
void TSoundEmitter::SetEmitterParams(const TSoundEmitterParams& params) // FUNCTION: SHH 0x10c8af90
{

}

// Does nothing; an emitter has no state to reset.
void TSoundEmitter::Reset() // FUNCTION: SHH 0x10c8afa0
{


}

// Nothing to set up; the pointer to the X3DAudio listener data is left uninitialized.
TSoundListener::TSoundListener() // FUNCTION: SHH 0x10c8afb0
{

}

// Nothing to release; the listener owns nothing.
TSoundListener::~TSoundListener() // FUNCTION: SHH 0x10c8afd0
{

}

// Does nothing; the audio engine takes the listener's position from TSoundAPI::SetListenerMatrix().
void TSoundListener::SetPositionMatrix(const TMatrix4& position) // FUNCTION: SHH 0x10c8aff0
{
}

// Does nothing; the listener's velocity is ignored.
void TSoundListener::SetVelocity(const TVector& velocity) // FUNCTION: SHH 0x10c8b000
{
}



// Starts with a falloff range of 1500, meant as the distance at which the volume reaches 0. Nothing reads the
// range, so it has no effect on sounds.
TSoundEmitterParams::TSoundEmitterParams() // FUNCTION: SHH 0x10c8b010
{
	fVolumeRange = s_DefaultVolumeRange;
}
// Exposes the volume falloff range to the editor.
void TSoundEmitterParams::Prop_Serialize(TPropertySystem* pPropSystem) // FUNCTION: SHH 0x10c8b040
{
	pPropSystem->Prop_AddFlt("Volume Falloff Range", fVolumeRange, 0, 0.0f, 1e38f)->SetHelpText("Distance from the source where volume will be 0");
}
