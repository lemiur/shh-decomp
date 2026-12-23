#ifndef FREEVERB_COMB_HPP
#define FREEVERB_COMB_HPP

namespace StdAudio
{
class comb
{
public:
	comb();
	void setbuffer(float* buf, int size);
	float process(float input);
	void mute();
	void setdamp(float val);
	float getdamp();
	void setfeedback(float val);
	float getfeedback();
private:
	float feedback;
	float filterstore;
	float damp1;
	float damp2;
	float* buffer;
	int bufsize;
	int bufidx;
};
// Returns the delayed sample and stores the new one, together with a muffled, weaker repeat of the old one.
inline float comb::process(float input) // FUNCTION: SHH 0x10c76e00
{
	float output = buffer[bufidx];


	filterstore = (output * damp2) + (filterstore * damp1);


	buffer[bufidx] = input + (filterstore * feedback);
	++bufidx;
	bufidx %= bufsize;

	return output;
}
}

#endif
