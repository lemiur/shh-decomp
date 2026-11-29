// FXStripSupport.cpp -- wave deformation for particle strips

#include "FXStripSupport.h"
#include "StdDynArray.hpp"


















// TFXStripWaveDeformer::TFXStripWaveDeformer
TFXStripWaveDeformer::TFXStripWaveDeformer() : m_waveModifier(1.0f), m_upDir(g_vY) // FUNCTION: SHH 0x11027270
{
}
// TFXStripWaveDeformer::AddWave
void TFXStripWaveDeformer::AddWave(const TStripFXSineWave& waveForm) // FUNCTION: SHH 0x110272e0
{
	if (waveForm.m_valid)
		m_waveList.Add(waveForm);
}


// TFXStripWaveDeformer::DeformStripForward
void TFXStripWaveDeformer::DeformStripForward(const TCircularArray<TFXStripSegment>::iterator& begin, const TCircularArray<TFXStripSegment>::iterator& end, float totalTimeElapsed) // STUB: SHH 0x11027310 // The iterator and vector lifetimes produce different code.
{
	TVector up = CalcUp((end->m_base - begin->m_base).Normal());
	float lenFromStart = 0.0f;
	TVector forward = end->m_base - begin->m_base;
	float length = forward.Length();
	forward.Normalize();
	for (TCircularArray<TFXStripSegment>::iterator it(begin); it != end; ++it)
	{
		float dirtyT = (forward ^ (it->m_base - begin->m_base)) / length;
		lenFromStart = DeformSegment(*it, *it.GetNext(), up, lenFromStart, dirtyT, totalTimeElapsed);
	}
}


// TFXStripWaveDeformer::DeformStripBackward
void TFXStripWaveDeformer::DeformStripBackward(const TCircularArray<TFXStripSegment>::iterator& begin, const TCircularArray<TFXStripSegment>::iterator& end, float totalTimeElapsed) // STUB: SHH 0x11027550 // The iterator and vector lifetimes produce different code.
{
	TVector up = CalcUp((begin->m_base - end->m_base).Normal());
	float lenFromStart = 0.0f;
	TVector forward = begin->m_base - end->m_base;
	float length = forward.Length();
	forward.Normalize();
	for (TCircularArray<TFXStripSegment>::iterator it(end); it != begin; --it)
	{
		float dirtyT = (forward ^ (it->m_base - end->m_base)) / length;
		lenFromStart = DeformSegment(*it, *it.GetPrev(), up, lenFromStart, dirtyT, totalTimeElapsed);
	}
}


// TFXStripWaveDeformer::DeformSegment
float TFXStripWaveDeformer::DeformSegment(TFXStripSegment& thisSeg, const TFXStripSegment& nextSeg, const TVector& up, float lenFromStart, float dirtyT, float totalTimeElapsed) // STUB: SHH 0x11027940 // The sine intrinsic and float temporary evaluation differ.
{
	float height = 0.0f;
	for (int i = 0; i < m_waveList.Length(); ++i)
	{
		const TStripFXSineWave& wave = m_waveList[i];
		float phase = totalTimeElapsed * wave.m_phaseSpeed;
		float cycles = lenFromStart / wave.m_frequency;
		float amplitude = wave.m_amplitude * m_waveModifier;
		if (dirtyT < wave.m_attackRatio)
			amplitude *= dirtyT / wave.m_attackRatio;
		else if (dirtyT > 1.0f - wave.m_decayRatio)
			amplitude *= (1.0f - dirtyT) / wave.m_decayRatio;
		const float TWO_PI = 6.2831855f;
		height += amplitude * static_cast<float>(sin(cycles * TWO_PI + phase));
	}
	thisSeg.m_tip = thisSeg.m_base + up * height;
	return (nextSeg.m_base - thisSeg.m_base).Length() + lenFromStart;
}
// STUB: SHH 0x11027bc0 ??Fiterator@?$TCircularArray@UTFXStripSegment@@@@QAE?AU01@XZ // The expanded previous-index helper uses different stack slots.
// FUNCTION: SHH 0x11027c30 ??0?$TArray@UTStripFXSineWave@@@@QAE@XZ
// FUNCTION: SHH 0x11027cb0 ?At@?$TArray@UTStripFXSineWave@@@@QAEAAUTStripFXSineWave@@H@Z
