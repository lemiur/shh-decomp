#ifndef STDAUDIOMATH_H
#define STDAUDIOMATH_H
#include "XMLHeader.h"
#include <math.h>
#include "../Standard/StdMathInclude.h"

namespace StdAudio
{
class StdAudioMath
{
public:
	static unsigned int RandomUnsignedInt();
	static unsigned int RandomUnsignedInt(unsigned int iMax);
	static float RandomFloat();
	static float RandomFloat(float fMin, float fMax);
	static void NextSeed();
	static float DecibelsToVoltage(float decibels);
	static float VoltageToDecibels(float voltage);
	static float SemitonesToRatio(float fSemitones);
	static unsigned int m_iSeed;
};

inline void StdAudioMath::NextSeed()
{
	// Linear congruential generator constants recovered from the PC audio routines.
	m_iSeed = m_iSeed * 0x0BB38435u + 0x3619636Bu;
}

inline unsigned int StdAudioMath::RandomUnsignedInt(unsigned int iMax)
{
	NextSeed();
	return m_iSeed % iMax;
}

inline float StdAudioMath::RandomFloat()
{
	NextSeed();
	return static_cast<float>(m_iSeed / -2147483648.0);
}
inline float StdAudioMath::RandomFloat(float fMin, float fMax) // FUNCTION: SHH 0x10c3e9c0
{
	float maxF = MMax(fMax, fMin);
	float minF = MMin(fMax, fMin);
	NextSeed();
	float temp = static_cast<float>(m_iSeed / 4294967296.0);
	return (maxF - minF) * temp + minF;
}

inline float StdAudioMath::DecibelsToVoltage(float decibels)
{
	return static_cast<float>(pow(10.0, decibels / 10.0));
}

inline float StdAudioMath::SemitonesToRatio(float fSemitones)
{
	return static_cast<float>(pow(2.0, fSemitones / 12.0));
}
}

#endif
