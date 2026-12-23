#include "XMLHeader.h"
#include "comb.hpp"











StdAudio::comb::comb() // FUNCTION: SHH 0x10c75af0
{
	filterstore = 0.0f;
	bufidx = 0;
}

void StdAudio::comb::setbuffer(float* buf, int size) // FUNCTION: SHH 0x10c75b20
{
	buffer = buf;
	bufsize = size;
}

void StdAudio::comb::mute() // FUNCTION: SHH 0x10c75b40
{
	for (int i = 0; i < bufsize; i++)
		buffer[i] = 0.0f;
}

void StdAudio::comb::setdamp(float val) // FUNCTION: SHH 0x10c75b90
{
	damp1 = val;
	damp2 = 1.0 - val;
}

float StdAudio::comb::getdamp() // FUNCTION: SHH 0x10c75bd0
{
	return damp1;
}

void StdAudio::comb::setfeedback(float val) // FUNCTION: SHH 0x10c75bf0
{
	feedback = val;
}

float StdAudio::comb::getfeedback() // FUNCTION: SHH 0x10c75c10
{
	return feedback;
}
