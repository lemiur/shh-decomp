#include "XMLHeader.h"
#include "../../StdAudioError.h"
#include "../../StdAudioFilter.h"
namespace StdAudio
{
const unsigned int SA_ERROR_MASK = 0xFFFF0000;
const unsigned int SA_ERROR_SIGNATURE = 0xDEAF0000;
const unsigned int FLOAT_EXPONENT_MASK = 0x7F800000;
}







// Returns true if the pointer is null or holds a status code. Many audio functions report a failure in this
// way, in place of the pointer they would return. Information and warning codes count as errors, too.
bool StdAudio::IsError(void* ptr) // FUNCTION: SHH 0x10c38810
{
	return (reinterpret_cast<unsigned int>(ptr) & SA_ERROR_MASK) == SA_ERROR_SIGNATURE || ptr == 0;
}
// Returns true for any information, warning or error code. Item IDs and SA_ERROR_OK give false.
bool StdAudio::IsError(int id) // FUNCTION: SHH 0x10c38840
{
	return (id & SA_ERROR_MASK) == SA_ERROR_SIGNATURE;
}
// Returns true if a length, count or ID is really an information, warning or error code.
bool StdAudio::IsError(unsigned int id) // FUNCTION: SHH 0x10c38860
{
	return (id & SA_ERROR_MASK) == SA_ERROR_SIGNATURE;
}
// Returns true if the sample is infinite or not a number.
bool StdAudio::IsError(float fSignal) // FUNCTION: SHH 0x10c38880
{
	const unsigned int bits = reinterpret_cast<const unsigned int&>(fSignal);
	return (bits & FLOAT_EXPONENT_MASK) == FLOAT_EXPONENT_MASK;
}
// Returns true if the pointer is neither null nor a status code.
bool StdAudio::IsOK(void* ptr) // FUNCTION: SHH 0x10c388b0
{
	return !IsError(ptr);
}
// Returns true if the ID or result is not an information, warning or error code.
bool StdAudio::IsOK(int id) // FUNCTION: SHH 0x10c388d0
{
	return !IsError(id);
}
// Returns true if a length, count or ID is a real value and not a status code.
bool StdAudio::IsOK(unsigned int id) // FUNCTION: SHH 0x10c388f0
{
	return !IsError(id);
}
// Returns true if the sample is a finite number.
bool StdAudio::IsOK(float fSignal) // FUNCTION: SHH 0x10c38910
{
	return !IsError(fSignal);
}
