#ifndef STDAUDIOFACTORY_H
#define STDAUDIOFACTORY_H

#include "StdAudioObject.h"

struct TXMLPropertyFormatter;
namespace StdAudio { struct StdAudioItem; }

namespace StdAudio
{
struct StdAudioController : public StdAudioObject
{
	StdAudioItem* operator()(TXMLPropertyFormatter& f, const char* name) const;
	static StdAudioItem* Instance(const char* name, TXMLPropertyFormatter& f);
};
}

#endif
