#ifndef FREEVERB_ALLPASS_HPP
#define FREEVERB_ALLPASS_HPP

namespace StdAudio
{
class allpass
{
public:
	allpass();
	void setbuffer(float* buf, int size);
	float process(float input);
	void mute();
	void setfeedback(float val);
	float getfeedback();
	float feedback;
	float* buffer;
	int bufsize;
	int bufidx;
};
// Runs one sample through the filter, which spreads the sound over time to make the reverb denser.
inline float allpass::process(float input) // FUNCTION: SHH 0x10c76ee0
{
	float bufout = buffer[bufidx];



	float output = -input + bufout;


	buffer[bufidx] = input + (bufout * feedback);
	++bufidx;
	bufidx %= bufsize;

	return output;
}
}

#endif
