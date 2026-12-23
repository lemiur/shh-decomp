#ifndef STDTHREADING_H
#define STDTHREADING_H
#include <exception>
// Partial: only what this tree calls so far (stdos\pc\stdthreading_pcxbox.cpp). The thread, mutex and event
// classes are in the platform header (the X360 PDB's home for TThread is stdos\pc\stdthreading_pcxbox.h).
int Threading_GetCurrentThreadIndex();
#define RunningFromMainThread (Threading_GetCurrentThreadIndex() == 0)
unsigned long Threading_GetCurrentThreadId();

#include "PC/StdThreading_PCXbox.h"

TMutex* Threading_CreateMutex();
void Threading_KillMutex(TMutex* pMutex);

void Threading_Sleep(float seconds, bool alertable);

#endif
