#include "TDebugGrapher.h"
#include "StdMathTrig.h"



TVector TDebugGraph_Locator_Relative::GetRelativeAxisVecN() // STUB: SHH 0x10872790 // Needs the character and camera basis selectors.
{
	// Needs the character and camera basis selectors.
	return TVector();
























}

void TDebugGraph_Locator_Relative::CalcRelativePos() // STUB: SHH 0x10872aa0 // Needs the graph locator or renderer geometry.
{








}

void TDebugGraph_Bar::RenderNormalizedValue(float value) // STUB: SHH 0x10872bf0 // Needs the graph locator or renderer geometry.
{
	value = MClamp(value, 0.0f, 1.0f);
	RenderValue(value);
}


void TDebugGraph_Bar::RenderValue(float value) // STUB: SHH 0x10872c70 // Needs the graph locator or renderer geometry.
{




}
