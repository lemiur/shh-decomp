#include "XMLHeader.h"
#include "allpass.hpp"










// Starts at the beginning of the delay line. The delay line and the feedback must be set before use.
StdAudio::allpass::allpass() // FUNCTION: SHH 0x10c75a00
{
	bufidx = 0;
}
// Sets the delay line to use; its size in samples is the length of the delay. The caller keeps owning it.
void StdAudio::allpass::setbuffer(float* buf, int size) // FUNCTION: SHH 0x10c75a20
{
	buffer = buf;
	bufsize = size;
}
// Clears the delay line, so that no earlier sound comes out of the filter.
void StdAudio::allpass::mute() // FUNCTION: SHH 0x10c75a40
{
	for (int i = 0; i < bufsize; i++)
		buffer[i] = 0.0f;
}
// Sets how much of the delayed sound is fed back into the delay line.
void StdAudio::allpass::setfeedback(float val) // FUNCTION: SHH 0x10c75a90
{
	feedback = val;
}
// Returns how much of the delayed sound is fed back into the delay line.
float StdAudio::allpass::getfeedback() // FUNCTION: SHH 0x10c75ab0
{
	return feedback;
}
