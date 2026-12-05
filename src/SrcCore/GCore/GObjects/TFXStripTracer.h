#ifndef TFXSTRIPTRACER_H
#define TFXSTRIPTRACER_H

#include "../../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"
#include "StdMathVector.h"

struct TFXStripTracerTemplate : public TFXStripTemplate
{
	RTTI_DECLARE_NO_ID(TFXStripTracerTemplate, TFXStripTemplate) // FUNCTION: SHH 0x104cdcc0 // FUNCTION: SHH 0x104cdcf0 // FUNCTION: SHH 0x104cde90 // FUNCTION: SHH 0x104cdec0
	TFXStripTracerTemplate() : m_numSegments(2) {}
	virtual TFXStripInstance* CreateInstance(TResource<TFXStripTemplate>& pTemplate) const;

	int m_numSegments; /* +0x230 */
	float m_stripWidth; /* +0x234 */
	TVector m_startPos; /* +0x240 */
	TVector m_endPos; /* +0x250 */
}; // sizeof 0x260

#include "../../../Slayer/Engine/eGraphics/particles/FXStripInstance.h"

struct TFXStripTracer : public TFXStripInstance
{
	RTTI_DECLARE_NO_ID(TFXStripTracer, TFXStripInstance) // FUNCTION: SHH 0x107c9810 // FUNCTION: SHH 0x107c9840 // FUNCTION: SHH 0x107c99e0 // FUNCTION: SHH 0x107c9a10

	TFXStripTracer(const TResource<TFXStripTracerTemplate>& pTemplate);
	virtual bool Init(TResource<TFXTemplate>& pTemplate);
	virtual void UpdateStrip(float elapsed);
	virtual void Reset();

	TResource<TFXStripTracerTemplate> m_tracerProps;

protected:
	bool ResetTracer();
};

#endif
