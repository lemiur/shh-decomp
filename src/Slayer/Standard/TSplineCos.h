#ifndef TSPLINECOS_H
#define TSPLINECOS_H
#include <exception>
#include "TSplineMaster.h"

class TSplineCos : public TSplineMaster
{
public:
	TSplineCos();
	virtual ~TSplineCos();
	virtual TVector Interpolate(float fPortion, int nStartKnot);
	virtual int GetType() { return 1; } // FUNCTION: SHH 0x10cae450
};

#endif
