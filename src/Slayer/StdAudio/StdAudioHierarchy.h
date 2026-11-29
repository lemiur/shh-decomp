#ifndef STDAUDIOHIERARCHY_H
#define STDAUDIOHIERARCHY_H

#include "../Standard/StdDynArray.h"
#include "../Standard/StdString.h"

struct TXMLPropertyFormatter;

namespace StdAudio
{
struct StdAudioHierarchy
{
	TString m_Name;
	unsigned int m_Id;
	bool m_bIsGroup;
	TArray<StdAudioHierarchy> m_Children;

	void XML_Serialize(TXMLPropertyFormatter& f);
};
}

#endif
