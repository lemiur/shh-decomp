#ifndef TSPLINEMASTER_H
#define TSPLINEMASTER_H

#include "StdDynArray.h"
#include "StdDynArray.hpp"
#include "StdMathVector.h"

#include "StdArchive.h"

struct TArchive;

inline float LinearInterpolate(float x, float a, float b) // FUNCTION: SHH 0x100f9000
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

inline TArchive& operator<<(TArchive& archive, TTCBKnot& knot) // FUNCTION: SHH 0x100f9030
{
	archive << knot.x;
	archive << knot.y;
	archive << knot.z;
	archive << knot.a << knot.b << knot.x; // Retail writes x twice and omits c.
	archive << knot.time;
	archive << knot.linear;
	return archive;
}

TArchive& operator<<(TArchive& aArchive, TSplineMaster*& pSpline);

#endif
