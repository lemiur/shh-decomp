#ifndef TINSTRENDERDATA_H
#define TINSTRENDERDATA_H

#include "TInstRenderDataPrim.h"
#include "../../../Slayer/Standard/StdString.h"

struct TTypeInfoPrim;
struct TInstRenderDataSprite : public TInstRenderData /* +0x0 */ {
	RTTI_DECLARE(TInstRenderDataSprite, TInstRenderData)
	TString name; /* +0x040 */
	float size; /* +0x044 */
	TInstRenderDataSprite(const TString& _name, float _size) : TInstRenderData(RENDER_DEFAULT) { name = _name; size = _size; } // tinstrenderdata.h:140
	virtual ~TInstRenderDataSprite(); // override, tinstrenderdata.h:141
}; // sizeof 0x50

#endif
