#ifndef STDAUDIOFACTORY_H
#define STDAUDIOFACTORY_H

#include "StdAudioObject.h"
#include "../../StdAudioItem.h"
#include "../../../Standard/StdHashMulti.h"

struct TXMLPropertyFormatter;

namespace StdAudio
{
struct StdAudioFactory : public StdAudioItem
{
	static StdAudioFactory* Instance();
	bool Register(const StdAudioString, StdAudioObject*(*)());
	StdAudioObject* New(const StdAudioString);
	StdAudioObject* New(TXMLPropertyFormatter&, const char*);
protected:
	THashMulti<StdAudioObject*(*)()> m_Assocations;
private:
	StdAudioFactory();
	StdAudioFactory(const StdAudioFactory&);
	static StdAudioFactory* pInstance_;
};

struct StdAudioController : public StdAudioObject
{
	StdAudioItem* operator()(TXMLPropertyFormatter& f, const char* name) const;
	static StdAudioItem* Instance(const char* name, TXMLPropertyFormatter& f);
};
}

#endif
