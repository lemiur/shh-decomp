#ifndef TINSTRENDERDATA_H
#define TINSTRENDERDATA_H

#include "TInstRenderDataPrim.h"
#include "../../../Slayer/Standard/StdString.h"
#include "../IInstancePtr.hpp"

struct TTypeInfoPrim;
struct TInstRenderDataSprite : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataSprite, TInstRenderData)
	TString name; /* +0x040 */
	float size; /* +0x044 */
	TInstRenderDataSprite(const TString& _name, float _size) : TInstRenderData(RENDER_DEFAULT) { name = _name; size = _size; } // tinstrenderdata.h:140
	virtual ~TInstRenderDataSprite(); // override, tinstrenderdata.h:141
}; // sizeof 0x50

struct IInstance;
struct TInstRenderDataLink : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataLink, TInstRenderData)
	IInstancePtr<IInstance> pInstanceFrom; /* +0x040 */
	IInstancePtr<IInstance> pInstanceTo; /* +0x044 */
	TVector vFrom; /* +0x050 */
	TVector vTo; /* +0x060 */
	TRGB rgbColor; /* +0x070 */
	float fArrowDist; /* +0x07C */
	bool bOrigPoints; /* +0x080 */
	bool bDirectional; /* +0x081 */
	bool m_alwaysDraw; /* +0x082 */
	TVector offsetTo; /* +0x090 */
	char bindToBonename[32]; /* +0x0A0 */
	TInstRenderDataLink(const IInstancePtr<IInstance>&, const IInstancePtr<IInstance>&, const TVector&, const TVector&, const TRGB&, bool, float, bool);
	TInstRenderDataLink(const IInstancePtr<IInstance>& _pInstanceFrom, const IInstancePtr<IInstance>& _pInstanceTo, const TRGB& _rgbColor, bool _bDirectional, float _fArrowDist, bool alwaysDraw); // tinstrenderdata.h:526
	TInstRenderDataLink(const TVector&, const TVector&, const TRGB&, bool, float, bool);
	virtual ~TInstRenderDataLink(); // override, tinstrenderdata.h:556
}; // sizeof 0xC0

#endif
