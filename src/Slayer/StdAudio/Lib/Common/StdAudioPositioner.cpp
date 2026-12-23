#include "../../../Standard/StdMathMatrix.h"
#include "StdAudioSpeaker.h"
#include "../../StdAudioPositioner.h"
#include <string.h>
#include "../../StdAudioPlug.h"
#include "../../StdAudioCurve.h"
#include "StdAudioMemory.h"
#include "../../../Standard/StdMathVector.h"
namespace
{
// Inferred name for the exponent-bias seed of the inverse-square-root approximation.
const int INVERSE_SQRT_SEED = 0x5F3759DF;
}
#include <TXMLPropertyFormatter.hpp>
namespace StdAudio
{
const char SA_STRING_SCALE0[] = "Scale0";
const char SA_STRING_SCALE1[] = "Scale1";
const char SA_STRING_SCALE2[] = "Scale2";
const char SA_STRING_SCALE3[] = "Scale3";
const char SA_STRING_SCALE4[] = "Scale4";
const char SA_STRING_SCALE5[] = "Scale5";
const char SA_STRING_SCALE6[] = "Scale6";
const char SA_STRING_SCALE7[] = "Scale7";
// GLOBAL: SHH 0x118f38c8
const char* SA_STRINGS_SCALE[8] =
{
	SA_STRING_SCALE0, SA_STRING_SCALE1, SA_STRING_SCALE2, SA_STRING_SCALE3, SA_STRING_SCALE4, SA_STRING_SCALE5, SA_STRING_SCALE6, SA_STRING_SCALE7
};
}



























// Starts at the zero position without a falloff curve. The position is allocated separately so that it is
// 16-byte aligned; if that fails, Attach() reports it.
StdAudio::StdAudioPositioner::StdAudioPositioner() // FUNCTION: SHH 0x10c50ac0
{
	m_Size = sizeof(StdAudioPositioner);
	m_FalloffCurve = 0;
	m_pFalloffCurve = 0;
	m_pPosition = static_cast<TVector*>(StdAudioMemory::Memalign(16, sizeof(TVector)));
	if (m_pPosition)
		m_pPosition->Zero();
}









// Frees the separately allocated position.
StdAudio::StdAudioPositioner::~StdAudioPositioner() // FUNCTION: SHH 0x10c50b90
{
	if (m_pPosition)
		StdAudioMemory::Free(m_pPosition);
}





// Serializes the number of channels and the volume of each channel. The falloff curve is not included.
void StdAudio::StdAudioPositioner::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c50c30 // Positioner serialization still differs in the function-pointer dispatch and frame.
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Channels", m_nChannels);
	TString attrName;
	for (unsigned int i = 0; i < m_nChannels; ++i)
	{
		attrName.Set("Scale%d", i);
		f.XML_Attr(attrName.GetBufPtr(), m_fScale[i]);
	}
}










// Loads the id of the falloff curve from packed data and returns its size in bytes.
long StdAudio::StdAudioPositioner::SetProperties(const char* pProperties) // FUNCTION: SHH 0x10c50d00
{
	m_FalloffCurve = *reinterpret_cast<const int*>(pProperties);
	return sizeof(m_FalloffCurve);
}
// Writes the id of the falloff curve, byte-swapped if asked, and returns its size in bytes.
long StdAudio::StdAudioPositioner::GetProperties(char* pProperties, bool bSwapEndian) const // FUNCTION: SHH 0x10c50d20
{
	*reinterpret_cast<int*>(pProperties) = m_FalloffCurve;
	if (bSwapEndian)
	{
		char ch = pProperties[0];
		pProperties[0] = pProperties[3];
		pProperties[3] = ch;
		ch = pProperties[1];
		pProperties[1] = pProperties[2];
		pProperties[2] = ch;
	}
	return sizeof(m_FalloffCurve);
}
StdAudio::SA_ERROR StdAudio::StdAudioPositioner::Attach() // FUNCTION: SHH 0x10c50d90
{
	if (!m_pPosition)
		return SA_ERROR_OUT_OF_MEMORY;
	if (m_FalloffCurve)
	{
		m_pFalloffCurve = LockTurn<StdAudioCurve>(m_FalloffCurve);
		if (IsError(m_pFalloffCurve))
			return SA_ERROR_CANNOT_ATTACH;
		m_pFalloffCurve->Unlock();
	}
	return StdAudioPositionerBase::Attach();
}















// Adapts the input plug to a new sample format. The output keeps the channel count of the speaker. Always
// returns SA_INFORMATION_IMPEDANCE_CHANGED.
StdAudio::SA_ERROR StdAudio::StdAudioPositioner::ChangeImpedance(StdAudio::SA_PATCH_MAJOR_TYPE* pMajorType, StdAudio::StdAudioPatchMinorType* pMinorType) // FUNCTION: SHH 0x10c50e30
{
	if (pMinorType && *pMinorType != m_MinorType)
	{
		memcpy(&m_MinorType, pMinorType, sizeof(m_MinorType));
		StdAudioPlug* pPlug = GetInputPlug();
		if (!IsError(pPlug))
		{
			pPlug->m_MajorType = *pMajorType;
			memcpy(&pPlug->m_MinorType, &m_MinorType, sizeof(m_MinorType));
			pPlug->Unlock();
		}
	}
	return SA_INFORMATION_IMPEDANCE_CHANGED;
}




















// Forgets the falloff curve pointer, which Attach() looks up again, and detaches the positioner.
StdAudio::SA_ERROR StdAudio::StdAudioPositioner::Detach() // FUNCTION: SHH 0x10c50ee0
{
	m_pFalloffCurve = 0;
	return StdAudioPositionerBase::Detach();
}



// Fast approximation of 1 / sqrt(x) that starts from the bit pattern of the float.
float StdAudio::StdAudioPositioner::InvSqrt(float x) // FUNCTION: SHH 0x10c50f00
{
	float xhalf = x * 0.5;
	int i = reinterpret_cast<const int&>(x);
	// Initial bit approximation followed by one Newton iteration.
	i = INVERSE_SQRT_SEED - (i >> 1);
	x = reinterpret_cast<const float&>(i);
	x *= 1.5 - xhalf * x * x;
	return x;
}












// Fast approximation of atan2(y, x), in radians.
float StdAudio::StdAudioPositioner::arctan2(float y, float x) // FUNCTION: SHH 0x10c50f80
{
	const float ONEQTR_PI = 0.7853981633974483f;
	const float THRQTR_PI = 2.356194490192345f;
	float abs_y = static_cast<float>(fabs(static_cast<double>(y))) + 1.0e-10f;
	float angle;
	float r;

	if (x < 0)
	{
		r = (x + abs_y) / (abs_y - x);
		angle = THRQTR_PI;
	}
	else
	{
		r = (x - abs_y) / (x + abs_y);
		angle = ONEQTR_PI;
	}

	angle += (0.1963f * r * r - 0.9817f) * r;
	if (y < 0)
		return -angle;
	else
		return angle;
}



















// Works out the volume of every speaker channel from the sound's direction and distance to the listener. The
// falloff curve is looked up with the squared distance and gives decibels; without a curve, sounds fade only
// when they are more than about 224 units away. A position of zero plays from straight ahead.
StdAudio::SA_ERROR StdAudio::StdAudioPositioner::PollControlPatches() // FUNCTION: SHH 0x10c510b0
{
	TVector vLocation;
	if (m_pPosition->IsZero())
	{
		vLocation.x = 0.0f;
		vLocation.y = 0.0f;
		vLocation.z = 1.0f;
	}
	else
	{
		vLocation = m_pSpeaker->GetListenerMatrix() * (*m_pPosition);
	}

	float fAngle = arctan2(vLocation.z, vLocation.x);
	m_pSpeaker->CalculateEarCoefficientsFromAngle(fAngle, m_fScale, m_nChannels);

	float fDistanceScale = 1.0f;
	float fDistanceSquared = static_cast<float>(
		static_cast<double>(vLocation.z) * static_cast<double>(vLocation.z) +
		static_cast<double>(vLocation.y) * static_cast<double>(vLocation.y) +
		static_cast<double>(vLocation.x) * static_cast<double>(vLocation.x));

	if (m_pFalloffCurve)
	{
		float fDb = m_pFalloffCurve->GetValue(fDistanceSquared);
		fDistanceScale = static_cast<float>(pow(10.0, fDb / 10.0));
	}
	else if (fDistanceSquared > 50000.0)
	{
		fDistanceScale = static_cast<float>(50000.0 / fDistanceSquared);
	}

	for (unsigned int t = 0; t < m_nChannels; ++t)
		m_fScale[t] = static_cast<float>(static_cast<double>(m_fScale[t]) * static_cast<double>(fDistanceScale));

	return SA_ERROR_OK;
}


// Sets the world position of the sound. A position that contains invalid numbers is replaced by zero, which
// plays from straight ahead.
StdAudio::SA_ERROR StdAudio::StdAudioPositioner::SetPosition(const TVector& position) // FUNCTION: SHH 0x10c51340
{ // The retail validation path reserves additional stack space whose source is unresolved.
	if (!m_pPosition)
		return SA_ERROR_OUT_OF_MEMORY;
	*m_pPosition = position;
	if (!m_pPosition->ValidNumbers())
		m_pPosition->Zero();
	return SA_ERROR_OK;
}














// Chooses the curve that turns distance into volume; 0 returns to the default falloff. Detaches the positioner,
// so the curve takes effect at the next Attach().
StdAudio::SA_ERROR StdAudio::StdAudioPositioner::SetFalloffCurve(StdAudio::StdAudioCurve* pFallofCurve) // FUNCTION: SHH 0x10c513e0
{
	if (IsError(LockTurn<StdAudioPositioner>(m_Id)))
		return SA_ERROR_CANNOT_LOCK;
	Detach();
	if (pFallofCurve)
		m_FalloffCurve = pFallofCurve->m_Id;
	else
		m_FalloffCurve = 0;
	Unlock();
	return SA_ERROR_OK;
}











// Chooses the falloff curve by id; 0 returns to the default falloff. Detaches the positioner, so the curve
// takes effect at the next Attach().
StdAudio::SA_ERROR StdAudio::StdAudioPositioner::SetFalloffCurve(int falloffCurveId) // FUNCTION: SHH 0x10c51470
{
	if (IsError(LockTurn<StdAudioPositioner>(m_Id)))
		return SA_ERROR_CANNOT_LOCK;
	Detach();
	m_FalloffCurve = falloffCurveId;
	Unlock();
	return SA_ERROR_OK;
}











// Compiler-generated in this object:
// FUNCTION: SHH 0x10c51910 ??_GStdAudioPositioner@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c51950 ??1StdAudioPositionerBase@StdAudio@@UAE@XZ
