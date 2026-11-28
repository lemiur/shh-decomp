#ifndef TINSTRENDERDATAPRIM_H
#define TINSTRENDERDATAPRIM_H

#include "../../../Slayer/Standard/StdRTTI.h"
#include "../../../Slayer/Standard/StdColor.h"
#include "../../../Slayer/Standard/StdMathVector.h"

enum ERenderFilter {
	RENDER_DEFAULT = 0,
	RENDER_GENERIC = 1,
	RENDER_LIGHT = 2,
	RENDER_LINK = 3,
	RENDER_SOUND = 4,
	RENDER_BOUND = 5,
	RENDER_SFX = 6,
	RENDER_FILTER_COUNT = 7,
	RENDER_TOTAL = 8,
}; // sizeof 0x4

struct TTypeInfoPrim;
struct TInstRenderData : public TRTTI /* +0x0 */ {
	RTTI_DECLARE(TInstRenderData, TRTTI)
	TInstRenderData(ERenderFilter nFilter); // tinstrenderdataprim.cpp:11
	virtual ~TInstRenderData(); // override, tinstrenderdataprim.cpp:15
	ERenderFilter m_nFilter; /* +0x004 */
	bool m_bUseOverrideColor; /* +0x008 */
	bool m_alwaysDraw; /* +0x009 */
	TRGB m_rgbColor; /* +0x00C */
	TVector m_offset; /* +0x020 */
	bool m_allowNonVertical; /* +0x030 */
	void* m_pToolData; /* +0x034 */
}; // sizeof 0x40

#endif
