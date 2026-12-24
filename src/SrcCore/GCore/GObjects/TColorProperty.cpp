#include "TColorProperty.h"
#include <exception>







// Starts as opaque white.
TColorProperty::TColorProperty() // FUNCTION: SHH 0x10322280
{
	r = 255; g = 255; b = 255; a = 255;
}
// Nothing to release beyond the members.
TColorProperty::~TColorProperty() // FUNCTION: SHH 0x103222c0
{

}
void TColorProperty::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x103222e0
{
	aArchive << b;
	aArchive << g;
	aArchive << r;
	aArchive << a;
}

// FUNCTION: SHH 0x10322370 ?UpdateRefLinks@TRefLinkBase@@UAEXAAU?$THash@PAE@@I@Z
// FUNCTION: SHH 0x10322380 ?IsRef@TRefLinkBase@@UAE_NPAEI@Z
// FUNCTION: SHH 0x103223a0 ?UpdateRef@TRefLinkBase@@UAEXPAE0I@Z
// FUNCTION: SHH 0x103223b0 ?AccumulateRef@TRefLinkBase@@UAEXAAU?$TArray@PAE@@I@Z
