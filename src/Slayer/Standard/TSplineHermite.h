#ifndef TSPLINEHERMITE_H
#define TSPLINEHERMITE_H

#include "TSplineMaster.h"

class TSplineHermite : public TSplineMaster
{
	float m_fHC1;
	float m_fHC2;
	float m_fHC3;
	float m_fHC4;
	float m_fTime;
	bool m_bIsLooped;
	bool m_bIsLoopable;
	bool m_bUseSplineTime;

public:
	TSplineHermite();
	virtual ~TSplineHermite();
	void PrepareHermite(float fTime);
	TVector Interpolate(int nStartKnot);
	virtual TVector Interpolate(float fPortion, int nStartKnot);
	int AppendKnot(int ntime, float x, float y, float z, float t, float c, float b, bool bLinear);
	bool IsKnotLinear(int nKnot);
	bool IsLoop() { return m_bIsLooped; }
	bool IsLoopable() { return m_bIsLoopable; }
	bool IsSplineTime() { return m_bUseSplineTime; }
	bool SetKnotTCB(int nKnot, float t, float c, float b);
	bool SetKnotLinear(int nKnot, bool bLinear);
	void SetLoop(bool value) { m_bIsLooped = value; }
	void SetLoopable(bool value) { m_bIsLoopable = value; }
	void SetSplineTime(bool value) { m_bUseSplineTime = value; }
	TVector GetKnotTCB(int nKnot);
};

#endif
