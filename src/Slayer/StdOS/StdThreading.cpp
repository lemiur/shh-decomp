#include <exception>
#include "StdThreading.h"
#include "PC/StdThreading_PCXbox.h"
#include "../Standard/StdMem_Track.h"














// Creates a mutex that no thread holds yet. The caller releases it with Threading_KillMutex().
TMutex* Threading_CreateMutex() // FUNCTION: SHH 0x10cc0570
{
	return new TMutex;
}


// Destroys a mutex made by Threading_CreateMutex(); null is allowed.
void Threading_KillMutex(TMutex* pMutex) // FUNCTION: SHH 0x10cc05e0
{
	delete pMutex;
}
