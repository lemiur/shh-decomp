#include "RenderAPI.h"
#include "TFXStripTracer.h"
#include "StdMem_Track.h"
#include "StdAssert.h"
#include "StdMathVector.h"
#include <math.h>











// Creates a tracer strip for the given template, which must be a tracer template itself.
TFXStripInstance* TFXStripTracerTemplate::CreateInstance(TResource<TFXStripTemplate>& pTemplate) const // FUNCTION: SHH 0x107c90f0
{
	return new TFXStripTracer(TResource<TFXStripTracerTemplate>(pTemplate.GetResourceBase()));
}


// Keeps the template a second time as a tracer template, to reach its end points, width and segment count.
TFXStripTracer::TFXStripTracer(const TResource<TFXStripTracerTemplate>& pTemplate) : Parent(reinterpret_cast<TResource<TFXStripTemplate>&>(const_cast<TResource<TFXStripTracerTemplate>&>(pTemplate))), m_tracerProps(pTemplate) // FUNCTION: SHH 0x107c9180
{
}


// Attaches the template and lays out the tracer's segments. Returns false if the base class cannot start.
bool TFXStripTracer::Init(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x107c91c0
{
	if (!Parent::Init(pTemplate))
		return false;
	ResetTracer();
	return true;

}

// Fades each segment out as its lifetime runs down, and calls UnTrigger() while no segment is alive. Expired
// segments stay in the list, unlike in the base class.
void TFXStripTracer::UpdateStrip(float elapsed) // FUNCTION: SHH 0x107c91f0
{
	bool anyAlive = false;
	for (TCircularArray<TFXStripSegment>::iterator it = m_segList.Begin(); it != m_segList.End(); ++it)
	{
		TFXStripSegment& seg = *it;
		seg.m_lifetime -= elapsed;
		seg.m_color.a = MClamp(seg.m_lifetime / m_StripTemplate->m_segLifetime, 0.0f, 1.0f);
		if (seg.m_lifetime > 0.0f)
			anyAlive = true;
	}

	if (!anyAlive)
	{
		UnTrigger();
	}

}
// Sets the strip's time back to 0 and lays out new segments between the tracer's two end points.
void TFXStripTracer::Reset() // FUNCTION: SHH 0x107c9370
{
	Parent::Reset();
	ResetTracer();
}

// Replaces the segments with white ones, evenly spaced from the start to the end point. Those near the start
// get a shorter life, so the tracer fades from there to its end. Always returns true.
bool TFXStripTracer::ResetTracer() // FUNCTION: SHH 0x107c9390
{
	while (!m_segList.IsEmpty())
		m_segList.Pop();
	int numSegments = m_tracerProps->m_numSegments;
	ASSERT(numSegments > 1);
	for (int i = 0; i < numSegments; ++i)
	{
		float t = (float)i / (float)(numSegments - 1);
		TVector pos;
		MVectorLerp(pos, m_tracerProps->m_startPos, m_tracerProps->m_endPos, t);

		TFXStripSegment newPoint;
		newPoint.m_tip = pos;
		newPoint.m_color = TRGBA(1.0f, 1.0f, 1.0f, 1.0f);
		newPoint.m_width = m_tracerProps->m_stripWidth;
		newPoint.m_lifetime = sqrtf(t) * m_StripTemplate->m_segLifetime;

		PushNewSegment(newPoint);
	}

	return true;
}

// FUNCTION: SHH 0x107c9720 (no PDB evidence: ?FreeData@TFXInstance@@UAEXXZ)


// Compiler-generated in this object:
// FUNCTION: SHH 0x107c9a30 ??_GTFXStripTracer@@UAEPAXI@Z
// FUNCTION: SHH 0x107c9730 ?SetRenderOptions@TFXInstance@@UAEXI@Z
// FUNCTION: SHH 0x107c9740 ?FreeDependents@TFXInstance@@UAEXXZ
// FUNCTION: SHH 0x107c9750 ?GetType@TFXStripInstance@@UBE?AW4TFXType@@XZ
// FUNCTION: SHH 0x107c9770 ?GetEndFrameSegment@TFXStripInstance@@UBE_NAAUTFXStripSegment@@@Z
// FUNCTION: SHH 0x107c9790 ?RequiresFixedTick@TFXStripInstance@@UBE_NXZ
// FUNCTION: SHH 0x107c97a0 ?toString@TFXStripInstance@@UBE?AUTString@@XZ
// FUNCTION: SHH 0x107c97e0 ?GetOptionsList@TFXStripInstance@@UAEXAAUTOptionsList@@@Z
// FUNCTION: SHH 0x107c97f0 ?GetAge@TFXStripInstance@@UAEMXZ
// FUNCTION: SHH 0x107c9800 ?GetNormalizedAge@TFXStripInstance@@UAEMXZ
// FUNCTION: SHH 0x107c98c0 ?IsTypeOf@TFXStripInstance@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x107c9940 ?IsTypeOf@TFXInstance@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x107c9a70 ??Eiterator@?$TCircularArray@UTFXStripSegment@@@@QAE?AU01@XZ
// FUNCTION: SHH 0x107c9af0 ?Pop@?$TCircularArray@UTFXStripSegment@@@@QAEXXZ
