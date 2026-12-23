#include <exception>
#include "StdThreading.h"
#include "PC/StdThreading_PCXbox.h"
#include "../Standard/StdMem_Track.h"















TMutex* Threading_CreateMutex() // FUNCTION: SHH 0x10cc0570
{
	return new TMutex;
}



void Threading_KillMutex(TMutex* pMutex) // FUNCTION: SHH 0x10cc05e0
{
	delete pMutex;
}
