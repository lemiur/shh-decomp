// FXTemplate.cpp -- base particle effect template
#include "RenderAPI.h"
#include "FXTemplate.h"
#include <exception>












// TFXTemplate::TFXTemplate
TFXTemplate::TFXTemplate() : m_bLoaded(false), m_bModified(false) // FUNCTION: SHH 0x1101ed10
{
}
// TFXTemplate::Copy
void TFXTemplate::Copy(const TFXTemplate& aSource) // FUNCTION: SHH 0x1101ed40
{
	m_bLoaded = aSource.m_bLoaded;
	m_bModified = aSource.m_bModified;
}
// TFXTemplate::operator=
TFXTemplate& TFXTemplate::operator=(const TFXTemplate& aSource) // FUNCTION: SHH 0x1101ed70
{
	Copy(aSource);
	return *this;
}
// TFXTemplate::SetLoaded
void TFXTemplate::SetLoaded(bool bLoaded) // FUNCTION: SHH 0x1101eda0
{
	m_bLoaded = bLoaded;
}
// TFXTemplate::toString
TString TFXTemplate::toString() const // FUNCTION: SHH 0x1101edc0
{
	return TString("Loaded = %s; Modified = %s\n", m_bLoaded ? "TRUE" : "FALSE", m_bModified ? "TRUE" : "FALSE");
}

// TFXTemplate::Setup
void TFXTemplate::Setup() // FUNCTION: SHH 0x1101ee40
{

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1101ef20 ??_ETFXTemplate@@UAEPAXI@Z
