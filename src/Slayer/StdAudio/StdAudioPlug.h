#ifndef STDAUDIOPLUG_H
#define STDAUDIOPLUG_H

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
	static const char* XML_GetName();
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
}

#endif
