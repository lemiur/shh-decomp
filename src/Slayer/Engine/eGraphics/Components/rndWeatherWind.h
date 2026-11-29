#ifndef RNDWEATHERWIND_H
#define RNDWEATHERWIND_H

#include "../../../Standard/StdMathVector.h"

struct TRndWthrWind
{
	float m_constWindMag;
	float m_constWindDir;
	float m_varWindMagMax;
	float m_varWindChangeTimeMin;
	float m_varWindChangeTimeMax;
	float m_chopMagMax;
	float m_chopDelayMin;
	float m_chopDelayMax;
	float m_varWindTimer;
	float m_varWindTime;
	float m_chopTimer;
	float m_chopDelayTimer;
	TVector2 m_vConstWind;
	TVector2 m_vVarWindStart;
	TVector2 m_vVarWindEnd;
	TVector2 m_vChop;
	TVector2 m_vVarWind;
	TVector m_vWind; // check alignment
	TVector m_vWindSmooth; // check alignment
	TRndWthrWind();
	~TRndWthrWind() {}
	void Tick(const float elapseTime);
	void SetWind(float windDirInDegrees, float windMagnitude, float windChangeMinInSecond, float windChangeMaxInSecond);
};

#endif
