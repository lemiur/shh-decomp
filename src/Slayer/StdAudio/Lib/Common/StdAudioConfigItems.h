#ifndef STDAUDIOCONFIGITEMS_H
#define STDAUDIOCONFIGITEMS_H

// The file format stores the position in this list as the item type.
#define STDAUDIO_CONFIG_ITEMS(item) \
	item(StdAudioCollector, StdAudioProcess) \
	item(StdAudioContext, StdAudioContext) \
	item(StdAudioCue, StdAudioCue) \
	item(StdAudioCurve, StdAudioItem) \
	item(StdAudioDecoderOGG, StdAudioDecoderOGG) \
	item(StdAudioDecoderWAV, StdAudioDecoderWAV) \
	item(StdAudioDecoderXMA, StdAudioDecoderXMA) \
	item(StdAudioEmitter, StdAudioProcess) \
	item(StdAudioEvent, StdAudioEvent) \
	item(StdAudioFunction, StdAudioFunction) \
	item(StdAudioGain, StdAudioGain) \
	item(StdAudioGroup, StdAudioGroup) \
	item(StdAudioItem, StdAudioItem) \
	item(StdAudioKnob, StdAudioKnob) \
	item(StdAudioKnobInt, StdAudioKnobInt) \
	item(StdAudioListener, StdAudioListener) \
	item(StdAudioNoise, StdAudioNoise) \
	item(StdAudioOscillator, StdAudioOscillator) \
	item(StdAudioPatchByte, StdAudioPatchByte) \
	item(StdAudioPatchFloat, StdAudioPatchFloat) \
	item(StdAudioPatchInt16, StdAudioPatchInt16) \
	item(StdAudioPipe, StdAudioProcess) \
	item(StdAudioPitchGain, StdAudioPitchGain) \
	item(StdAudioPitchGainStripped, StdAudioPitchGainStripped) \
	item(StdAudioPitchShifter, StdAudioPitchShifter) \
	item(StdAudioPlayer, StdAudioPlayer) \
	item(StdAudioPlug, StdAudioPlug) \
	item(StdAudioPositioner, StdAudioPositioner) \
	item(StdAudioPositionerManual, StdAudioPositionerManual) \
	item(StdAudioPositionerStripped, StdAudioPositionerStripped) \
	item(StdAudioPossessions, StdAudioPossessions) \
	item(StdAudioProcess, StdAudioProcess) \
	item(StdAudioRateConverter, StdAudioProcess) \
	item(StdAudioReaper, StdAudioProcess) \
	item(StdAudioReverbFree, StdAudioReverbFree) \
	item(StdAudioReverbSimple, StdAudioReverb) \
	item(StdAudioSample, StdAudioSample) \
	item(StdAudioSamplePlayer, StdAudioSamplePlayer) \
	item(StdAudioSelector, StdAudioSelector) \
	item(StdAudioStateVariableFilter, StdAudioStateVariableFilter) \
	item(StdAudioStream, StdAudioStream) \
	item(StdAudioStreamPlayer, StdAudioStreamPlayer) \
	item(StdAudioTimeline, StdAudioTimeline) \
	item(StdAudioTriangle, StdAudioTriangle) \
	item(StdAudioTrimmer, StdAudioTrimmer)

namespace
{
enum SA_CONFIG_ITEM_TYPE
{
#define STDAUDIO_CONFIG_ENUM(Class, XmlName) CONFIG_##Class,
	STDAUDIO_CONFIG_ITEMS(STDAUDIO_CONFIG_ENUM)
#undef STDAUDIO_CONFIG_ENUM
};
}

#endif
