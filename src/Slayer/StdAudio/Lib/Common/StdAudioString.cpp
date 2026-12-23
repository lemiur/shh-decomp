#include "XMLHeader.h"
#include "../../StdAudioString.h"
#include "../../StdAudioFilter.h"
namespace
{
// Inferred name for the empty string stored in this unit.
const char emptyString[] = "";
}


















// Starts as an empty string.
StdAudio::StdAudioString::StdAudioString() // FUNCTION: SHH 0x10c62510
{
	m_pString = emptyString;
}
// Points to the same text as the other string; the characters are not copied.
StdAudio::StdAudioString::StdAudioString(const StdAudio::StdAudioString& s) // FUNCTION: SHH 0x10c62530
{
	m_pString = s.m_pString;
}
// Wraps the given text without copying it, so the text must outlive this object.
StdAudio::StdAudioString::StdAudioString(const char* pString) // FUNCTION: SHH 0x10c62560
{
	m_pString = pString;
}
// Nothing to free, because the string never owns its text.
StdAudio::StdAudioString::~StdAudioString() // FUNCTION: SHH 0x10c62580
{

}
// Points to the same text as the other string from now on, without copying it.
const StdAudio::StdAudioString& StdAudio::StdAudioString::operator=(const StdAudio::StdAudioString& s) // FUNCTION: SHH 0x10c625a0
{
	m_pString = s.m_pString;
	return *this;
}
// Points to the given text from now on; the text must stay valid, since it is not copied.
const StdAudio::StdAudioString& StdAudio::StdAudioString::operator=(const char* pString) // FUNCTION: SHH 0x10c625c0
{
	m_pString = pString;
	return *this;
}
// The same as assigning the other string: shares its text without copying it.
const StdAudio::StdAudioString& StdAudio::StdAudioString::Set(const StdAudio::StdAudioString& s) // FUNCTION: SHH 0x10c625e0
{
	m_pString = s.m_pString;
	return *this;
}
// The same as assigning the text: stores only the pointer.
const StdAudio::StdAudioString& StdAudio::StdAudioString::Set(const char* pString) // FUNCTION: SHH 0x10c62600
{
	m_pString = pString;
	return *this;
}
// Compares the text character by character; upper and lower case count as different.
bool StdAudio::StdAudioString::operator==(const char* pString) const // FUNCTION: SHH 0x10c62620
{
	const char* p = m_pString;

	while (*p == *pString++)
	{
		if (!*p++)
		{
			return true;
		}
	}

	return false;
}
// Returns true if both strings have the same text, even if they are stored in different places.
bool StdAudio::StdAudioString::operator==(const StdAudio::StdAudioString& s) const // FUNCTION: SHH 0x10c62670
{
	return *this == s.m_pString;
}
// Returns true if the texts of the two strings differ.
bool StdAudio::StdAudioString::operator!=(const StdAudio::StdAudioString& s) const // FUNCTION: SHH 0x10c62690
{
	return !(*this == s.m_pString);
}
// Returns true if the string differs from the given text.
bool StdAudio::StdAudioString::operator!=(const char* pString) const // FUNCTION: SHH 0x10c626c0
{
	return !(*this == pString);
}
// Returns the hash (sdbm) by which the audio context looks up items by name; upper and lower case differ.
unsigned int StdAudio::StdAudioString::GetHash() const // FUNCTION: SHH 0x10c626f0
{

	unsigned int hash = 0;
	const char* p = m_pString;
	int c;
	while ((c = *p++) != 0)
	{
		hash = c + (hash << 6) + (hash << 16) - hash;
	}
	return hash;
}
int StdAudio::StdAudioString::Compare(const StdAudioString& s) const // FUNCTION: SHH 0x10c62750
{


	const char* p = m_pString;
	const char* other = s.m_pString;
	while (*p == *other++)
	{
		if (!*p++)
		{
			return 0;
		}
	}

	return static_cast<unsigned char>(*p) - static_cast<unsigned char>(other[-1]);
}
unsigned int StdAudio::StdAudioString::Length() const // FUNCTION: SHH 0x10c627b0
{

	unsigned int length = 0;
	const char* p = m_pString;
	// BUG: the PC build walks the string without incrementing the length.
	while (*p++)
	{
	}
	return length;
}
bool StdAudio::StdAudioString::IsEmpty() const // FUNCTION: SHH 0x10c627f0
{
	if (!m_pString || !*m_pString)
	{
		return true;
	}
	return false;
}
