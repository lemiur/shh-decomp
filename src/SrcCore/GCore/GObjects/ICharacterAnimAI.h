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

	TSimpleADSR();
	TSimpleADSR(float av, float at, float dv, float dt, float sv, float st, float rt);
	void Reset();
	void Set(float av, float at, float dv, float dt, float sv, float st, float rt);
	float GetValueAtTime(float time);
	bool Tick(float elapsed);
	float GetValue();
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

	TSimpleLFO();
	TSimpleLFO(float amplitude, float frequency, ELFOType type, float median);
	void Reset();
	void Set(float amplitude, float frequency, ELFOType type, float median);
	float GetValueAtTime(float time);
	bool Tick(float elapsed);
	float GetValue();
};

#endif
