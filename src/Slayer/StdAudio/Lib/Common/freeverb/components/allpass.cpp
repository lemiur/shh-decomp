#include "XMLHeader.h"
#include "allpass.hpp"











StdAudio::allpass::allpass() // FUNCTION: SHH 0x10c75a00
{
	bufidx = 0;
}

void StdAudio::allpass::setbuffer(float* buf, int size) // FUNCTION: SHH 0x10c75a20
{
	buffer = buf;
	bufsize = size;
}

void StdAudio::allpass::mute() // FUNCTION: SHH 0x10c75a40
{
	for (int i = 0; i < bufsize; i++)
		buffer[i] = 0.0f;
}

void StdAudio::allpass::setfeedback(float val) // FUNCTION: SHH 0x10c75a90
{
	feedback = val;
}

float StdAudio::allpass::getfeedback() // FUNCTION: SHH 0x10c75ab0
{
	return feedback;
}
