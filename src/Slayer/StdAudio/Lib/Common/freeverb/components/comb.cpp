#include "XMLHeader.h"
#include "comb.hpp"










// Starts at the beginning of the delay line. The delay line, damping and feedback must be set before use.
StdAudio::comb::comb() // FUNCTION: SHH 0x10c75af0
{
	filterstore = 0.0f;
	bufidx = 0;
}
// Sets the delay line that holds the echo; its size in samples is the time between two repeats.
void StdAudio::comb::setbuffer(float* buf, int size) // FUNCTION: SHH 0x10c75b20
{
	buffer = buf;
	bufsize = size;
}
// Clears the delay line; the damping filter keeps its last sample.
void StdAudio::comb::mute() // FUNCTION: SHH 0x10c75b40
{
	for (int i = 0; i < bufsize; i++)
		buffer[i] = 0.0f;
}
// Sets how much each repeat of the echo is muffled: 0 not at all, up to 1 for the most.
void StdAudio::comb::setdamp(float val) // FUNCTION: SHH 0x10c75b90
{
	damp1 = val;
	damp2 = 1.0 - val;
}
// Returns how much each repeat of the echo is muffled, from 0 to 1.
float StdAudio::comb::getdamp() // FUNCTION: SHH 0x10c75bd0
{
	return damp1;
}
// Sets how loud each repeat of the echo is compared to the one before, and so how long the echo lasts.
void StdAudio::comb::setfeedback(float val) // FUNCTION: SHH 0x10c75bf0
{
	feedback = val;
}
// Returns how loud each repeat of the echo is compared to the one before.
float StdAudio::comb::getfeedback() // FUNCTION: SHH 0x10c75c10
{
	return feedback;
}
