#include "XMLHeader.h"
#include "../../StdAudioError.h"
#include "../../StdAudioFilter.h"
namespace StdAudio
{
const unsigned int SA_ERROR_MASK = 0xFFFF0000;
const unsigned int SA_ERROR_SIGNATURE = 0xDEAF0000;
const unsigned int FLOAT_EXPONENT_MASK = 0x7F800000;
}









bool StdAudio::IsError(void* ptr) // FUNCTION: SHH 0x10c38810
{
	return (reinterpret_cast<unsigned int>(ptr) & SA_ERROR_MASK) == SA_ERROR_SIGNATURE || ptr == 0;
}

bool StdAudio::IsError(int id) // FUNCTION: SHH 0x10c38840
{
	return (id & SA_ERROR_MASK) == SA_ERROR_SIGNATURE;
}

bool StdAudio::IsError(unsigned int id) // FUNCTION: SHH 0x10c38860
{
	return (id & SA_ERROR_MASK) == SA_ERROR_SIGNATURE;
}

bool StdAudio::IsError(float fSignal) // FUNCTION: SHH 0x10c38880
{
	const unsigned int bits = reinterpret_cast<const unsigned int&>(fSignal);
	return (bits & FLOAT_EXPONENT_MASK) == FLOAT_EXPONENT_MASK;
}

bool StdAudio::IsOK(void* ptr) // FUNCTION: SHH 0x10c388b0
{
	return !IsError(ptr);
}

bool StdAudio::IsOK(int id) // FUNCTION: SHH 0x10c388d0
{
	return !IsError(id);
}

bool StdAudio::IsOK(unsigned int id) // FUNCTION: SHH 0x10c388f0
{
	return !IsError(id);
}

bool StdAudio::IsOK(float fSignal) // FUNCTION: SHH 0x10c38910
{
	return !IsError(fSignal);
}
