// Standard.cpp -- processor capability probe.
// flags: /O2 /Ob2
#include "Standard.h"
#include <excpt.h>

// GLOBAL: SHH 0x11b7e74c
bool g_bUseSSE;
















































































































































































































// FUNCTION: SHH 0x10c94450
// ORIGINAL-ASM: SSE capability probe executes movaps + emms under SEH
bool QuerySSE()
{
	// The original probe executes SSE under a structured exception handler.
	__try
	{
		__asm
		{
			movaps xmm0, xmm1
			emms
		}
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		return false;
	}
}
