#include "StdAudioFactory.h"

#include "../../StdAudioCoder.h"
#include "StdAudioContext.h"
#include "../../StdAudioCue.h"
#include "../../StdAudioCurve.h"
#include "../../StdAudioEffect.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioFilter.h"
#include "../../StdAudioGenerator.h"
#include "../../StdAudioGroup.h"
#include "../../StdAudioItem.h"
#include "../../StdAudioKnob.h"
#include "StdAudioPatch.h"
#include "../../StdAudioPlayer.h"
#include "../../StdAudioPlug.h"
#include "../../StdAudioPositioner.h"
#include "../../StdAudioProcess.h"
#include "StdAudioEmitter.h"
#include "StdAudioPipe.h"
#include "StdAudioReaper.h"
#include "StdAudioSpeaker.h"
#include "StdMemory.h"
#include "StdString.h"

#define STDAUDIO_CREATE_ITEM(T) \
	if (StrICmp(name, T::XML_GetName()) == 0) \
	{ \
		memory::TScopeMemTracker __scope_mem_tracker(name, MEMORYGROUP_AUDIO); \
		return new T(); \
	}

namespace StdAudio
{
StdAudioFactory* StdAudioFactory::pInstance_ = 0; // GLOBAL: SHH 0x11b7c3dc
static StdAudioItem* _CreateItem(const char* name) // FUNCTION: SHH 0x10c39710 static StdAudio::_CreateItem
{
	STDAUDIO_CREATE_ITEM(StdAudioCollector) STDAUDIO_CREATE_ITEM(StdAudioContext) STDAUDIO_CREATE_ITEM(StdAudioCue) STDAUDIO_CREATE_ITEM(StdAudioCurve) STDAUDIO_CREATE_ITEM(StdAudioDecoderOGG) STDAUDIO_CREATE_ITEM(StdAudioDecoderWAV) STDAUDIO_CREATE_ITEM(StdAudioDecoderXMA) STDAUDIO_CREATE_ITEM(StdAudioEmitter) STDAUDIO_CREATE_ITEM(StdAudioEvent) STDAUDIO_CREATE_ITEM(StdAudioFunction) STDAUDIO_CREATE_ITEM(StdAudioGain) STDAUDIO_CREATE_ITEM(StdAudioGroup) STDAUDIO_CREATE_ITEM(StdAudioItem) STDAUDIO_CREATE_ITEM(StdAudioKnob) STDAUDIO_CREATE_ITEM(StdAudioKnobInt) STDAUDIO_CREATE_ITEM(StdAudioListener) STDAUDIO_CREATE_ITEM(StdAudioNoise) STDAUDIO_CREATE_ITEM(StdAudioOscillator) STDAUDIO_CREATE_ITEM(StdAudioPatchByte) STDAUDIO_CREATE_ITEM(StdAudioPatchFloat) STDAUDIO_CREATE_ITEM(StdAudioPatchInt16) STDAUDIO_CREATE_ITEM(StdAudioPipe) STDAUDIO_CREATE_ITEM(StdAudioPitchGain) STDAUDIO_CREATE_ITEM(StdAudioPitchGainStripped) STDAUDIO_CREATE_ITEM(StdAudioPitchShifter) STDAUDIO_CREATE_ITEM(StdAudioPlayer) STDAUDIO_CREATE_ITEM(StdAudioPlug) STDAUDIO_CREATE_ITEM(StdAudioPositioner) STDAUDIO_CREATE_ITEM(StdAudioPositionerManual) STDAUDIO_CREATE_ITEM(StdAudioPositionerStripped) STDAUDIO_CREATE_ITEM(StdAudioPossessions) STDAUDIO_CREATE_ITEM(StdAudioProcess) STDAUDIO_CREATE_ITEM(StdAudioRateConverter) STDAUDIO_CREATE_ITEM(StdAudioReaper) STDAUDIO_CREATE_ITEM(StdAudioReverbFree) STDAUDIO_CREATE_ITEM(StdAudioReverbSimple) STDAUDIO_CREATE_ITEM(StdAudioSample) STDAUDIO_CREATE_ITEM(StdAudioSamplePlayer) STDAUDIO_CREATE_ITEM(StdAudioSelector) STDAUDIO_CREATE_ITEM(StdAudioStateVariableFilter) STDAUDIO_CREATE_ITEM(StdAudioStream) STDAUDIO_CREATE_ITEM(StdAudioStreamPlayer) STDAUDIO_CREATE_ITEM(StdAudioTimeline) STDAUDIO_CREATE_ITEM(StdAudioTriangle) STDAUDIO_CREATE_ITEM(StdAudioTrimmer)

	return NULL;
}


// Creates the audio item whose class has the given XML name and reads all of its data from f. Returns null for
// an unknown name and for "GroupEntry", which is an entry in a group's list and not an item.
StdAudioItem* StdAudioController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10c39660
{
	if (StrICmp("GroupEntry", name) == 0)
		return NULL;

	StdAudioItem* pItem = _CreateItem(name);
	if (pItem)
	{
		memory::TScopeMemTracker __scope_mem_tracker(name, MEMORYGROUP_AUDIO);
		pItem->XML_Serialize(f);
		return pItem;
	}


	return NULL;
}

// Creates the audio item whose class has the given XML name, together with its private items, and reads only
// its adjustable properties. Returns null for "GroupEntry" or an unknown name.
StdAudioItem* StdAudioController::Instance(const char* name, TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c3b8a0
{
	if (StrICmp("GroupEntry", name) == 0)
		return NULL;

	StdAudioItem* pItem = _CreateItem(name);
	if (pItem)
	{
		memory::TScopeMemTracker __scope_mem_tracker(name, MEMORYGROUP_AUDIO);
		pItem->CreatePossessions();
		pItem->SerializeProperties(f);
		return pItem;
	}


	return NULL;
}

}
