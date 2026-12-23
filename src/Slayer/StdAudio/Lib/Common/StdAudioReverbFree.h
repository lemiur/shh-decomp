#ifndef STDAUDIOREVERBFREE_H
#define STDAUDIOREVERBFREE_H
#include "XMLHeader.h"
#include "../../StdAudioFilter.h"

struct TXMLPropertyFormatter;

namespace StdAudio
{
struct StdAudioReverbParams
{
	float m_fDry;
	float m_fWet;
	float m_fWidth;
	float m_fMode;
	float m_fRoomSize;
	float m_fDamp;
	StdAudioReverbParams();
	bool operator==(const StdAudioReverbParams& ref) const;
	bool operator!=(const StdAudioReverbParams& ref) const;
	void XML_Serialize(TXMLPropertyFormatter& formatter);
	void SwapEndian();
};
}

#endif
