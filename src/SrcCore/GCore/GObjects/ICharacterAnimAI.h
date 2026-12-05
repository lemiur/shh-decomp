#ifndef ICHARACTERANIMAI_H
#define ICHARACTERANIMAI_H

struct TSimpleADSR
{
	float m_time;
	float m_attackValue;
	float m_attackTime;
	float m_decayValue;
	float m_decayTime;
	float m_sustainValue;
	float m_sustainTime;
	float m_releaseTime;

	TSimpleADSR() { Reset(); }
	TSimpleADSR(float av, float at, float dv, float dt, float sv, float st, float rt);
	void Reset() { m_time = 0.0f; m_attackValue = 0.0f; m_attackTime = 0.0f; m_decayValue = 0.0f; m_decayTime = 0.0f; m_sustainValue = 0.0f; m_sustainTime = 0.0f; m_releaseTime = 0.0f; }
	void Set(float av, float at, float dv, float dt, float sv, float st, float rt)
	{
		m_time = 0.0f;
		m_attackValue = av;
		m_attackTime = at;
		m_decayValue = dv;
		m_decayTime = dt;
		m_sustainValue = sv;
		m_sustainTime = st;
		m_releaseTime = rt;
	}
	float GetValueAtTime(float time);
	bool Tick(float elapsed) { m_time += elapsed; return m_time < m_releaseTime; }
	float GetValue() { return GetValueAtTime(m_time); }
};

struct TSimpleLFO
{
	float m_time;
	float m_amplitude;
	float m_median;
	float m_frequency;

	enum ELFOType
	{
		LFO_NONE,
		LFO_SINE,
		LFO_SQUARE,
		LFO_TRIANGLE,
	};
	ELFOType m_type;

	TSimpleLFO() { Reset(); }
	TSimpleLFO(float amplitude, float frequency, ELFOType type, float median);
	void Reset() { m_time = 0.0f; m_amplitude = 0.0f; m_frequency = 0.0f; m_type = LFO_NONE; m_median = 0.0f; }
	void Set(float amplitude, float frequency, ELFOType type, float median)
	{
		m_time = 0.0f;
		m_amplitude = amplitude;
		m_frequency = frequency;
		m_type = type;
		m_median = median;
	}
	float GetValueAtTime(float time);
	bool Tick(float elapsed);
	float GetValue();
};

#endif
