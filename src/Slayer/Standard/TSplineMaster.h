#ifndef TSPLINEMASTER_H
#define TSPLINEMASTER_H

#include "StdDynArray.h"
#include "StdDynArray.hpp"
#include "StdMathVector.h"

struct TArchive;

inline float LinearInterpolate(float x, float a, float b)
{
	return (b - a) * x + a;
}

struct TTCBKnot
{
	float x;
	float y;
	float z;
	float a;
	float b;
	float c;
	int time;
	bool linear;
};

struct TSplineMaster
{

protected:
	TArray<TTCBKnot> m_vKnotList;
	unsigned char m_eAxisMode;
public:
	TSplineMaster();

	virtual ~TSplineMaster();
	virtual int GetType() { return 0; } // FUNCTION: SHH 0x100f8060
	virtual TVector Interpolate(float fPortion, int nStartKnot);
	void InterpolationAxis(unsigned char axis) { m_eAxisMode = axis; }
	int GetKnotListSize() { return m_vKnotList.Length(); }
	bool IsEmpty();
	void ClearKnotList() { if (!m_vKnotList.IsEmpty()) m_vKnotList.Clear(); }
	int AppendKnot(int ntime, float x, float y, float z);
	bool DeleteKnot(int nKnot);
	TTCBKnot* GetKnot(int nKnot);
	void SortKnots();
	void SetTimeToX();
	void SampleKnots();
	bool SetKnotPosition(int nKnot, float x, float y, float z);
	TVector GetKnotPosition(int nKnot);
	virtual bool Serialize(TArchive& aArchive);



};

inline bool TSplineMaster::IsEmpty() // FUNCTION: SHH 0x100f7100
{
	return m_vKnotList.IsEmpty();
}

#endif
