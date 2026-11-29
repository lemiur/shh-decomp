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
}

#endif
