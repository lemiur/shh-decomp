#ifndef STDAUDIOPLUG_H
#define STDAUDIOPLUG_H
#include "XMLHeader.h"
#include "StdAudioItem.h"
#include "StdAudioPatchType.h"
#include "StdAudioError.h"

struct TXMLPropertyFormatter;
namespace StdAudio { struct StdAudioContext; }
template <class T> struct THashMulti;

namespace StdAudio
{
struct StdAudioPlug : public StdAudioItem
{
	StdAudioPlug();
	virtual ~StdAudioPlug() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioPlug"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual int MoveToContext(StdAudioContext& context, THashMulti<int>& idHash);
	int m_Process;
	int m_Patch;
	bool m_bIsInput;
	bool m_bControlDataRate;
	SA_PATCH_MAJOR_TYPE m_MajorType;
	StdAudioPatchMinorType m_MinorType;
	SA_ERROR CanConnectTo(const StdAudioPlug* otherPlug) const;
	SA_ERROR ConnectTo(StdAudioPlug* otherPlug);
};

inline StdAudioPlug::StdAudioPlug()
{
	m_Process = 0;
	m_Type = SA_ITEM_PLUG;
	m_Size = sizeof(StdAudioPlug);
	m_Patch = 0;
	m_bIsInput = false;
	m_bControlDataRate = false;
	m_MajorType = SA_PATCH_AUDIO;
	m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
	m_MinorType.m_Format = SA_PATCH_RAW;
	m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
	m_MinorType.m_BitsPerSample = 32;
	m_MinorType.m_NumChannels = 1;
	m_MinorType.m_SampleRate = 44100;
}
}

#endif
