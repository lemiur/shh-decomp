#include "SHV_SilentHillConsole.h"
#include "StdDynArray.hpp"

















// GLOBAL: SHH 0x11debde4
int TConsoleDebugDisplayGrappleCam::m_selectionIndex;

// GLOBAL: SHH 0x118fa038
float TConsoleDebugDisplayGrappleCam::m_prevElapsed;





TConsoleDebugDisplayGrappleCam::TConsoleDebugDisplayGrappleCam() // FUNCTION: SHH 0x10df45a0
{
	m_selectionIndex = 0;
	m_prevElapsed = 9999999.0f;
}







void TConsoleDebugDisplayGrappleCam::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // STUB: SHH 0x10df4620
{
	// Pending the debug rendering and grapple behavior display.



















































}

const char* TConsoleDebugDisplayGrappleCam::GetBehaviorTypeString(const TCamComGrapple::TBehaviorData& behavior) // STUB: SHH 0x10df5460
{
	// Pending the behavior type and object-name formatting.
	return 0;





















}

const char* TConsoleDebugDisplayGrappleCam::GetBehaviorInfoString(const TCamComGrapple::TBehavior& behavior) // STUB: SHH 0x10df5660
{
	// Pending formatting of the active and queued behaviors.
	return 0;




















}

void TConsoleDebugDisplayGrappleCam::Tick() // STUB: SHH 0x10df58f0
{
	// Pending console input and debug display registration.






































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10df6210 ??_ETConsoleDebugDisplayGrappleCam@@UAEPAXI@Z

// STUB: SHH 0x10df6260 ?At@?$TArray@UTBehavior@TCamComGrapple@@@@QBEABUTBehavior@TCamComGrapple@@H@Z
// The element type is private to TCamComGrapple.
