#ifndef FXSTRIPSUPPORT_H
#define FXSTRIPSUPPORT_H

#include "StdMathVector.h"
#include "StdColor.h"
#include "StdDynArray.h"
#include "StdList.h"

struct TStripFXSineWave
{
	TStripFXSineWave(bool, float, float, float, float, float);
	bool m_valid;
	float m_amplitude;
	float m_frequency;
	float m_phaseSpeed;
	float m_attackRatio;
	float m_decayRatio;

};

struct TFXStripSegment
{
	TFXStripSegment();
	TFXStripSegment(const TVector&, const TRGBA&, float, float);
	TFXStripSegment(const TVector&, const TVector&, const TRGBA&, const TRGBA&, float);

	TVector m_tip;
	TVector m_base;
	TRGBA m_color;
	TRGBA m_baseColor;
	float m_width;
	float m_lifetime;
};

struct TFXStripWaveDeformer
{
	TFXStripWaveDeformer();

	void AddWave(const TStripFXSineWave& waveForm);
	void DeformStripForward(const TCircularArray<TFXStripSegment>::iterator& begin, const TCircularArray<TFXStripSegment>::iterator& end, float totalTimeElapsed);
	void DeformStripBackward(const TCircularArray<TFXStripSegment>::iterator& begin, const TCircularArray<TFXStripSegment>::iterator& end, float totalTimeElapsed);
	float m_waveModifier;
	TVector m_upDir;
protected:
	float DeformSegment(TFXStripSegment& thisSeg, const TFXStripSegment& nextSeg, const TVector& up, float lenFromStart, float dirtyT, float totalTimeElapsed);
	TVector CalcUp(const TVector& forward) { TVector side = (m_upDir % forward).Normal(); return (forward % side).Normal(); } // FUNCTION: SHH 0x110278d0
	TArray<TStripFXSineWave> m_waveList;



};

#endif
