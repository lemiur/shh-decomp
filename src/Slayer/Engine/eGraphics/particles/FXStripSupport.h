#ifndef FXSTRIPSUPPORT_H
#define FXSTRIPSUPPORT_H

#include "StdMathVector.h"
#include "StdColor.h"
#include "StdDynArray.h"
#include "StdList.h"
#include "StdMathTrig.h"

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

template <class T>
struct TFXStripInterpolator
{
	TFXStripInterpolator() : m_active(false), m_time(0.0f), m_elapsed(0.0f) {}

	TFXStripInterpolator(const T& src, const T& dst, float time)
		: m_active(false), m_src(src), m_dst(dst), m_time(time), m_elapsed(0.0f)
	{
		if (m_time > 0.0)
			m_active = true;
	}

	void Tick(float elapsed)
	{
		if (!m_active)
			return;
		m_elapsed += elapsed;
		if (m_elapsed > m_time)
		{
			m_elapsed = m_time;
			m_active = false;
		}
	}

	float GetInterpolant() const
	{
		return MClamp(m_elapsed / m_time, 0.0f, 1.0f);
	}

	T GetCurrent() const
	{
		float t = GetInterpolant();
		return m_src * (1.0f - t) + m_dst * t;
	}

	bool IsActive() const { return m_active; }

private:
	bool m_active;
	T m_src;
	T m_dst;
	float m_time;
	float m_elapsed;
};

inline TFXStripSegment::TFXStripSegment()
{
}

struct TFXStripBuildData
{
	TFXStripBuildData() : m_firstSeg(0) {}
	void Reset(TFXStripSegment* firstSeg)
	{
		m_firstSeg = firstSeg;
		m_lastU = 0.0f;
		m_lastDir.Set(0.0f, 0.0f, 0.0f);
		m_lastPerp.Set(0.0f, 0.0f, 0.0f);
	}

	TFXStripSegment* m_firstSeg;
	TVector m_dirtyDir;
	TVector m_lastDir;
	TVector m_lastPerp;
	TVector m_camPos;
	TVector2 m_uvOffset;
	int m_numSegs;
	float m_dirtyLen;
	float m_lastU;
	float m_fadeInRatio;
	float m_fadeOutRatio;
	float m_texLength;
};

#endif
