#ifndef TMODULATORCOS_H
#define TMODULATORCOS_H

#include "TModulatorTable.h"
#include "TSplineCos.h"

struct TModulatorCos : public TModulatorTable
{
private:
	TSplineCos spline;

public:
	TModulatorCos();
	virtual ~TModulatorCos();
	float GetSplineValue(float aTime);
	virtual int GetType() { return 3; } // FUNCTION: SHH 0x10caccf0
	virtual void GenerateTable();
	virtual void AppendKnot(int nKnot, float x, float y);
	virtual int GetKnotCount();
	virtual bool GetKnotPos(int index, TVector& vPos);
	virtual void ClearKnots();
	virtual bool Serialize(TArchive& aArchive);
};

#endif
