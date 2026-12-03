#ifndef TFXSTRIPTRACER_H
#define TFXSTRIPTRACER_H

#include "../../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"
#include "StdMathVector.h"

struct TFXStripTracerTemplate : public TFXStripTemplate
{
	RTTI_DECLARE(TFXStripTracerTemplate, TFXStripTemplate) // STUB: SHH 0x104cdcc0 // STUB: SHH 0x104cdcf0 // STUB: SHH 0x104cde90 // STUB: SHH 0x104cdec0
	TFXStripTracerTemplate() : m_numSegments(2) {}
	virtual TFXStripInstance* CreateInstance(TResource<TFXStripTemplate>& pTemplate) const;

	int m_numSegments; /* +0x230 */
	float m_stripWidth; /* +0x234 */
	TVector m_startPos; /* +0x240 */
	TVector m_endPos; /* +0x250 */
}; // sizeof 0x260

#endif
