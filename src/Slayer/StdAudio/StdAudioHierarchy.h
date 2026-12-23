#ifndef STDAUDIOHIERARCHY_H
#define STDAUDIOHIERARCHY_H

#include "../Standard/StdDynArray.h"
#include "../Standard/StdString.h"
#include "TXMLPropertyFormatter.h"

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

// Serializes one node of the sound hierarchy (name, id and group flag) and all nodes below it.
inline void StdAudioHierarchy::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c89a60
{
	f.XML_Attr("Name", m_Name);
	f.XML_Attr("ID", m_Id);
	f.XML_Attr("IsGroup", m_bIsGroup);
	f.XML_ElementList("Child", m_Children, 0x7FFFFFFF);
}
}

#endif
