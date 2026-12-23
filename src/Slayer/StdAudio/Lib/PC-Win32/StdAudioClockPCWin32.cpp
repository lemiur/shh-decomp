#include "XMLHeader.h"
#include "StdAudioClockPCWin32.h"
#include <windows.h>
#include "../../StdAudioFilter.h"
















// Looks up how fast the system's performance counter runs, so that Get() can convert it to microseconds.
StdAudio::StdAudioClock::StdAudioClock() // FUNCTION: SHH 0x10c7d910
{
	LARGE_INTEGER frequency;
	QueryPerformanceFrequency(&frequency);
	m_fTicksPerMicrosecond = frequency.QuadPart * 0.000001;

}
// Nothing to release.
StdAudio::StdAudioClock::~StdAudioClock() // FUNCTION: SHH 0x10c7d950
{

}
// Returns the current time in microseconds; only the difference between two calls has a meaning.
double StdAudio::StdAudioClock::Get() // FUNCTION: SHH 0x10c7d990
{
	LARGE_INTEGER counter;
	QueryPerformanceCounter(&counter);

	return counter.QuadPart / m_fTicksPerMicrosecond;
}
