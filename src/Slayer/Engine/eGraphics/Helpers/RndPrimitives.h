// RndPrimitives.h -- vertex descriptions for the 2D primitive helpers (TRnd2DPrim).
#ifndef RNDPRIMITIVES_H
#define RNDPRIMITIVES_H

#include "../../../Standard/StdMathVector.h"




















struct TRndRectanglePrim
{
	TVector2 m_dSSVertex[4];
	TVector2 m_dUV[4];

	TRndRectanglePrim()
	{
		m_dUV[0].Set(0.0f, 0.0f);
		m_dUV[1].Set(1.0f, 0.0f);
		m_dUV[2].Set(1.0f, 1.0f);
		m_dUV[3].Set(0.0f, 1.0f);
	}
};

#endif
