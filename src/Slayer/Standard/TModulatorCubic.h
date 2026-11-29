#ifndef TMODULATORCUBIC_H
#define TMODULATORCUBIC_H

#include "TModulatorTable.h"
#include "TSplineCubic.h"

struct TModulatorCubic : public TModulatorTable
{
private:
	TSplineCubic spline;

public:
	TModulatorCubic();
	virtual ~TModulatorCubic();
	float GetSplineValue(float aTime);
	virtual int GetType() { return 4; }
	virtual void GenerateTable();
	virtual void AppendKnot(int nKnot, float x, float y);
	virtual int GetKnotCount();
	virtual bool GetKnotPos(int index, TVector& vPos);
	virtual void ClearKnots();
	virtual bool Serialize(TArchive& aArchive);
};

#endif
