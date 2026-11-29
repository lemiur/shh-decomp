#ifndef TMODULATORLINEAR_H
#define TMODULATORLINEAR_H

#include "TModulatorTable.h"
#include "TSplineMaster.h"

class TModulatorLinear : public TModulatorTable
{
private:
	TSplineMaster spline;

public:
	TModulatorLinear();
	virtual ~TModulatorLinear();
	float GetSplineValue(float aTime);
	virtual int GetType() { return 5; } // FUNCTION: SHH 0x100f7470
	virtual void GenerateTable();
	virtual void AppendKnot(int nKnot, float x, float y);
	virtual int GetKnotCount();
	virtual bool GetKnotPos(int index, TVector& vPos);
	virtual void ClearKnots();
	virtual bool Serialize(TArchive& aArchive);
};

#endif
