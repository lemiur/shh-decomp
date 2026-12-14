// Standard.cpp -- processor capability probe.
// flags: /O2 /Ob2
#include "Standard.h"
#include <excpt.h>
#include "StdTime.h"
// GLOBAL: SHH 0x11b7e74c
bool g_bUseSSE = QuerySSE();
int TTickTime::m_tps = 60;
float TTickTime::m_tickTime = 1.0f / 60.0f;














































































































































































































// FUNCTION: SHH 0x10c94450 // ORIGINAL-ASM: original PC inline __asm SSE probe (checked _mm_empty() and <xmmintrin.h> under /O2 /Ob2: _mm_empty omits movaps xmm0,xmm1 and any __m128 is dead-code eliminated while forcing and esp,-16; retail emits unaligned movaps xmm0,xmm1 + emms; X360 skips lines 216-233); needs owner ruling on counting ORIGINAL-ASM functions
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
