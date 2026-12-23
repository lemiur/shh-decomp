#include "RenderAPI.h"
#include "../../system/RndRenderTargetGroup.h"
// Retail reserves these; nothing uses them on PC. Names and types: Xbox 360 debug build.
static unsigned int s_renderTargetStackSize = 0;
static unsigned char* s_pRenderTargetMemory = 0;
static unsigned int s_renderTargetMemoryOffset = 0;



// Does nothing on PC.
void TRndRenderTargetGroup::Enable() // FUNCTION: SHH 0x1116eb20
{



















}


// Does nothing on PC, like Enable.
void TRndRenderTargetGroup::Disable() // FUNCTION: SHH 0x1116eb30
{















}


// Does nothing on PC: render targets do not share memory here.
void TRndRenderTargetGroup::ConsolidateAndAllocate() // FUNCTION: SHH 0x1116eb40
{























}


// Does nothing on PC, because no shared memory is allocated.
void TRndRenderTargetGroup::DeallocateSharedMemory() // FUNCTION: SHH 0x1116eb50
{







}
