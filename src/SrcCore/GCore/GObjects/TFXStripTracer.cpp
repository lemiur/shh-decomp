#include "TFXStripTracer.h"
#include "StdMem_Track.h"
















TFXStripInstance* TFXStripTracerTemplate::CreateInstance(TResource<TFXStripTemplate>& pTemplate) const // FUNCTION: SHH 0x107c90f0
{
	return new TFXStripTracer(TResource<TFXStripTracerTemplate>(pTemplate.GetResourceBase()));
}



TFXStripTracer::TFXStripTracer(const TResource<TFXStripTracerTemplate>& pTemplate) : Parent(reinterpret_cast<TResource<TFXStripTemplate>&>(const_cast<TResource<TFXStripTracerTemplate>&>(pTemplate))), m_tracerProps(pTemplate) // FUNCTION: SHH 0x107c9180
{
}



bool TFXStripTracer::Init(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x107c91c0
{
	if (!Parent::Init(pTemplate))
		return false;
	ResetTracer();
	return true;

}



void TFXStripTracer::UpdateStrip(float elapsed) // STUB: SHH 0x107c91f0 // Needs the strip segment iteration and motion updates.
{
	// Needs the strip segment iteration and motion updates.













}

void TFXStripTracer::Reset() // FUNCTION: SHH 0x107c9370
{
	Parent::Reset();
	ResetTracer();
}



bool TFXStripTracer::ResetTracer() // STUB: SHH 0x107c9390 // Needs the strip segment rebuild and interpolator inputs.
{
	// Needs the strip segment rebuild and interpolator inputs.
	return false;



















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
// STUB: SHH 0x107c9a70 ??Eiterator@?$TCircularArray@UTFXStripSegment@@@@QAE?AU01@XZ // Needs the strip segment lifecycle or circular-array helper emission.
// STUB: SHH 0x107c9af0 ?Pop@?$TCircularArray@UTFXStripSegment@@@@QAEXXZ // Needs the strip segment lifecycle or circular-array helper emission.
