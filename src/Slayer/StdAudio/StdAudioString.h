#ifndef STDAUDIOSTRING_H
#define STDAUDIOSTRING_H

#include "Lib/Common/StdAudioObject.h"

namespace StdAudio
{
struct StdAudioString : public StdAudioObject
{
	StdAudioString();
	StdAudioString(const StdAudioString& s);
	StdAudioString(const char* pString);
	~StdAudioString();
	const StdAudioString& operator=(const StdAudioString& s);
	const StdAudioString& operator=(const char* pString);
	const StdAudioString& Set(const StdAudioString& s);
	const StdAudioString& Set(const char* pString);
	bool operator==(const StdAudioString& s) const;
	bool operator==(const char* pString) const;
	bool operator!=(const StdAudioString& s) const;
	bool operator!=(const char* pString) const;
	int Compare(const StdAudioString& s) const;
	unsigned int Length() const;
	bool IsEmpty() const;
	unsigned int GetHash() const;























	const char* operator*() const { return m_pString; }
private:
	const char* m_pString;
};











static StdAudioString SA_NAME_DEFAULT_CONTEXT("Default Context");
static StdAudioString SA_NAME_LOADING_CONTEXT("Loading Context");
static StdAudioString SA_NAME_INPUT("Input");
static StdAudioString SA_NAME_OUTPUT("Output");
const char SA_DEFAULT_ITEM_NAME[] = "";
const char SA_DEFAULT_OUTPUT_NAME[] = "Default Output";
const double SA_TIME_UNKNOWN = -1.0;
}

#endif
