#ifndef FREEVERB_TUNING_H
#define FREEVERB_TUNING_H

namespace StdAudio
{
const int numcombs = 8;
const int numallpasses = 4;
const int stereospread = 23;

const float muted = 0.0f;
const float fixedgain = 0.015f;
const float scalewet = 3.0f;
const float scaledry = 2.0f;
const float scaledamp = 0.4f;
const float scaleroom = 0.28f;
const float offsetroom = 0.7f;
const float initialroom = 0.5f;
const float initialdamp = 0.5f;
const float initialwet = 1.0f / scalewet;
const float initialdry = 0.0f;
const float initialwidth = 1.0f;
const float initialmode = 0.0f;
const float freezemode = 0.5f;

const int combtuningL1 = 1116;
const int combtuningR1 = combtuningL1 + stereospread;
const int combtuningL2 = 1188;
const int combtuningR2 = combtuningL2 + stereospread;
const int combtuningL3 = 1277;
const int combtuningR3 = combtuningL3 + stereospread;
const int combtuningL4 = 1356;
const int combtuningR4 = combtuningL4 + stereospread;
const int combtuningL5 = 1422;
const int combtuningR5 = combtuningL5 + stereospread;
const int combtuningL6 = 1491;
const int combtuningR6 = combtuningL6 + stereospread;
const int combtuningL7 = 1557;
const int combtuningR7 = combtuningL7 + stereospread;
const int combtuningL8 = 1617;
const int combtuningR8 = combtuningL8 + stereospread;
const int allpasstuningL1 = 556;
const int allpasstuningR1 = allpasstuningL1 + stereospread;
const int allpasstuningL2 = 441;
const int allpasstuningR2 = allpasstuningL2 + stereospread;
const int allpasstuningL3 = 341;
const int allpasstuningR3 = allpasstuningL3 + stereospread;
const int allpasstuningL4 = 225;
const int allpasstuningR4 = allpasstuningL4 + stereospread;
}

#endif
