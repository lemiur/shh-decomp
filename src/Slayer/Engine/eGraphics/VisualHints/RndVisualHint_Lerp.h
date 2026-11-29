#ifndef RNDVISUALHINT_LERP_H
#define RNDVISUALHINT_LERP_H

#include "RndVisualHint.h"

struct TRndVisualHint_Lerp : public TRndVisualHint
{
	float m_percentile;
	void Init(float percentile);
	TRndVisualHint_Lerp(const float percentile);
	TRndVisualHint_Lerp(TRndVisualHint_Lerp* in);
	virtual ~TRndVisualHint_Lerp();
	static void* operator new(unsigned int size);
	static void operator delete(void* ptr);
	virtual TRndVisualHint* Duplicate();
};

#endif
