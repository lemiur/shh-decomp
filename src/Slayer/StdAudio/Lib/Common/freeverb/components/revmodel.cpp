#include "revmodel.h"

using namespace StdAudio;








// Connects the comb and allpass filters of both channels to their delay lines, applies the default settings
// (medium room, medium damping, full width, reverb only) and starts with silence.
StdAudio::revmodel::revmodel() // FUNCTION: SHH 0x10c75c70
{


	combL[0].setbuffer(bufcombL1, combtuningL1);
	combR[0].setbuffer(bufcombR1, combtuningR1);
	combL[1].setbuffer(bufcombL2, combtuningL2);
	combR[1].setbuffer(bufcombR2, combtuningR2);
	combL[2].setbuffer(bufcombL3, combtuningL3);
	combR[2].setbuffer(bufcombR3, combtuningR3);
	combL[3].setbuffer(bufcombL4, combtuningL4);
	combR[3].setbuffer(bufcombR4, combtuningR4);
	combL[4].setbuffer(bufcombL5, combtuningL5);
	combR[4].setbuffer(bufcombR5, combtuningR5);
	combL[5].setbuffer(bufcombL6, combtuningL6);
	combR[5].setbuffer(bufcombR6, combtuningR6);
	combL[6].setbuffer(bufcombL7, combtuningL7);
	combR[6].setbuffer(bufcombR7, combtuningR7);
	combL[7].setbuffer(bufcombL8, combtuningL8);
	combR[7].setbuffer(bufcombR8, combtuningR8);
	allpassL[0].setbuffer(bufallpassL1, allpasstuningL1);
	allpassR[0].setbuffer(bufallpassR1, allpasstuningR1);
	allpassL[1].setbuffer(bufallpassL2, allpasstuningL2);
	allpassR[1].setbuffer(bufallpassR2, allpasstuningR2);
	allpassL[2].setbuffer(bufallpassL3, allpasstuningL3);
	allpassR[2].setbuffer(bufallpassR3, allpasstuningR3);
	allpassL[3].setbuffer(bufallpassL4, allpasstuningL4);
	allpassR[3].setbuffer(bufallpassR4, allpasstuningR4);

	allpassL[0].setfeedback(0.5f);
	allpassR[0].setfeedback(0.5f);
	allpassL[1].setfeedback(0.5f);
	allpassR[1].setfeedback(0.5f);
	allpassL[2].setfeedback(0.5f);
	allpassR[2].setfeedback(0.5f);
	allpassL[3].setfeedback(0.5f);
	allpassR[3].setfeedback(0.5f);

	setwet(initialwet);
	setroomsize(initialroom);
	setdry(initialdry);
	setdamp(initialdamp);
	setwidth(initialwidth);
	setmode(initialmode);

	mute();
}
// Clears the echo of all filters. Does nothing in freeze mode, where the echo has to go on.
void StdAudio::revmodel::mute() // FUNCTION: SHH 0x10c76120
{
	if (getmode() >= freezemode)
		return;

	int i;
	for (i = 0; i < numcombs; i++)
	{
		combL[i].mute();
		combR[i].mute();
	}
	for (i = 0; i < numallpasses; i++)
	{
		allpassL[i].mute();
		allpassR[i].mute();
	}
}
// Overwrites the output with the reverb of a stereo sound; skip is the step to the channel's next sample.
void StdAudio::revmodel::processreplace(float* inputL, float* inputR, float* outputL, float* outputR, long numsamples, int skip) // FUNCTION: SHH 0x10c761d0
{


	float outL, outR, input;

	while (numsamples-- > 0)
	{
		outL = outR = 0.0f;
		input = (*inputL + *inputR) * gain;
		int i = 0;

		for (i = 0; i < numcombs; i++)
		{
			outL += combL[i].process(input);
			outR += combR[i].process(input);
		}

		for (i = 0; i < numallpasses; i++)
		{
			outL = allpassL[i].process(outL);
			outR = allpassR[i].process(outR);
		}

		*outputL = outL * wet1 + outR * wet2 + *inputL * dry;
		*outputR = outR * wet1 + outL * wet2 + *inputR * dry;

		inputL += skip;
		inputR += skip;
		outputL += skip;
		outputR += skip;
	}
}

// Adds the reverb of a stereo sound to the output; skip is the step from one sample to the next of the same
// channel.
void StdAudio::revmodel::processmix(float* inputL, float* inputR, float* outputL, float* outputR, long numsamples, int skip) // FUNCTION: SHH 0x10c763b0
{


	float outL, outR, input;
	int i;

	while (numsamples-- > 0)
	{
		outL = outR = 0.0f;
		input = (*inputL + *inputR) * gain;

		for (i = 0; i < numcombs; i++)
		{
			outL += combL[i].process(input);
			outR += combR[i].process(input);
		}

		for (i = 0; i < numallpasses; i++)
		{
			outL = allpassL[i].process(outL);
			outR = allpassR[i].process(outR);
		}

		*outputL += outL * wet1 + outR * wet2 + *inputL * dry;
		*outputR += outR * wet1 + outL * wet2 + *inputR * dry;

		inputL += skip;
		inputR += skip;
		outputL += skip;
		outputR += skip;
	}
}

// Adds the reverb of a mono sound to the output, using only the filters of the left channel. skip is the step
// from one sample to the next.
void StdAudio::revmodel::processmixmono(float* inputL, float* outputL, long numsamples, int skip) // FUNCTION: SHH 0x10c765a0
{



	float outL, input;
	int i;

	while (numsamples-- > 0)
	{
		outL = 0.0f;
		input = *inputL * gain;

		for (i = 0; i < numcombs; i++)
		{
			outL += combL[i].process(input);
		}

		for (i = 0; i < numallpasses; i++)
		{
			outL = allpassL[i].process(outL);
		}

		*outputL += outL * wet1 + *inputL * dry;

		inputL += skip;
		outputL += skip;
	}

}
// Passes the settings on to the filters. In freeze mode the echo never fades and takes in no new sound.
void StdAudio::revmodel::update() // FUNCTION: SHH 0x10c766c0
{



	int i;

	wet1 = wet * (width / 2 + 0.5f);
	wet2 = wet * ((1.f - width) / 2);

	if (mode >= freezemode)
	{
		roomsize1 = 1.0f;
		damp1 = 0.0f;
		gain = muted;
	}
	else
	{
		roomsize1 = roomsize;
		damp1 = damp;
		gain = fixedgain;
	}

	for (i = 0; i < numcombs; i++)
	{
		combL[i].setfeedback(roomsize1);
		combR[i].setfeedback(roomsize1);
	}
	for (i = 0; i < numcombs; i++)
	{
		combL[i].setdamp(damp1);
		combR[i].setdamp(damp1);
	}
}





// Sets the size of the room, from 0 to 1. In a larger room the echo lasts longer.
void StdAudio::revmodel::setroomsize(float value) // FUNCTION: SHH 0x10c76850
{
	roomsize = value * scaleroom + offsetroom;
	update();
}

// Returns the size of the room on the 0 to 1 scale of setroomsize().
float StdAudio::revmodel::getroomsize() // FUNCTION: SHH 0x10c76890
{
	return (roomsize - offsetroom) / scaleroom;
}
// Sets how much the echo is muffled as it fades, from 0 to 1.
void StdAudio::revmodel::setdamp(float value) // FUNCTION: SHH 0x10c768c0
{
	damp = value * scaledamp;
	update();
}

// Returns how much the echo is muffled, on the 0 to 1 scale of setdamp().
float StdAudio::revmodel::getdamp() // FUNCTION: SHH 0x10c76900
{
	return damp / scaledamp;
}
// Sets the volume of the reverb. The value is multiplied by 3, so one third means full volume.
void StdAudio::revmodel::setwet(float value) // FUNCTION: SHH 0x10c76920
{
	wet = value * scalewet;
	update();
}

// Returns the volume of the reverb on the scale of setwet().
float StdAudio::revmodel::getwet() // FUNCTION: SHH 0x10c76960
{
	return wet / scalewet;
}
// Sets the volume of the original sound. The value is multiplied by 2, so 0.5 means unchanged.
void StdAudio::revmodel::setdry(float value) // FUNCTION: SHH 0x10c76980
{
	dry = value * scaledry;
}
// Returns the volume of the original sound on the scale of setdry().
float StdAudio::revmodel::getdry() // FUNCTION: SHH 0x10c769b0
{
	return dry / scaledry;
}
// Sets the stereo width of the reverb: 1 keeps the two channels apart, 0 makes them the same.
void StdAudio::revmodel::setwidth(float value) // FUNCTION: SHH 0x10c769d0
{
	width = value;
	update();
}

// Returns the stereo width of the reverb, from 0 for mono to 1 for full width.
float StdAudio::revmodel::getwidth() // FUNCTION: SHH 0x10c76a00
{
	return width;
}
// Turns freeze mode on with a value of 0.5 or more, or off with a lower one.
void StdAudio::revmodel::setmode(float value) // FUNCTION: SHH 0x10c76a20
{
	mode = value;
	update();
}

// Returns 1 in freeze mode and 0 otherwise.
float StdAudio::revmodel::getmode() // FUNCTION: SHH 0x10c76a50
{
	if (mode >= freezemode)
		return 1.0f;
	else
		return 0.0f;
}
