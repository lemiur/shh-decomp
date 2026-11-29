#ifndef TSPLINECUBIC_H
#define TSPLINECUBIC_H

#include "TSplineMaster.h"

struct TSplineCubic : public TSplineMaster
{
	TSplineCubic();
	virtual ~TSplineCubic();
	virtual TVector Interpolate(float fPortion, int nStartKnot);
	virtual int GetType() { return 2; } // FUNCTION: SHH 0x10cae7f0
};

#endif
