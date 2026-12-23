#include "XMLHeader.h"
#include "StdAudioClockPCWin32.h"
#include <windows.h>
#include "../../StdAudioFilter.h"

















StdAudio::StdAudioClock::StdAudioClock() // FUNCTION: SHH 0x10c7d910
{
	LARGE_INTEGER frequency;
	QueryPerformanceFrequency(&frequency);
	m_fTicksPerMicrosecond = frequency.QuadPart * 0.000001;

}

StdAudio::StdAudioClock::~StdAudioClock() // FUNCTION: SHH 0x10c7d950
{

}

double StdAudio::StdAudioClock::Get() // FUNCTION: SHH 0x10c7d990
{
	LARGE_INTEGER counter;
	QueryPerformanceCounter(&counter);

	return counter.QuadPart / m_fTicksPerMicrosecond;
}
