#ifndef TSPLINEMASTER_H
#define TSPLINEMASTER_H

#include "StdDynArray.h"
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
	virtual int GetType();
	virtual TVector Interpolate(float fPortion, int nStartKnot);
	void InterpolationAxis(unsigned char axis);
	int GetKnotListSize();
	bool IsEmpty();
	void ClearKnotList();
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

#endif
