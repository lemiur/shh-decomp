#ifndef TINSTRENDERDATA_HPP
#define TINSTRENDERDATA_HPP

#include "TInstRenderData.h"

// The X360 PDB puts this body in tinstrenderdata.h. It assigns the IInstancePtr members, which needs the complete
// IInstance, so here only units that already see IInstance include it (the spline debug draw is its one caller).
inline TInstRenderDataLink::TInstRenderDataLink(const TVector& _vFrom, const TVector& _vTo, const TRGB& _rgbColor, bool _bDirectional, float _fArrowDist, bool alwaysDraw) // FUNCTION: SHH 0x10eba820
	: TInstRenderData(RENDER_DEFAULT), rgbColor(1.0f, 1.0f, 1.0f), m_alwaysDraw(alwaysDraw)
{
	m_nFilter = RENDER_LINK;
	pInstanceFrom = NULL;
	pInstanceTo = NULL;
	vFrom = _vFrom;
	vTo = _vTo;
	rgbColor = _rgbColor;
	bDirectional = _bDirectional;
	bOrigPoints = true;
	fArrowDist = _fArrowDist;
	offsetTo.Zero();
	bindToBonename[0] = 0;
}

#endif
