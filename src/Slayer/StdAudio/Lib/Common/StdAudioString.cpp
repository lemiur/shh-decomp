#include "XMLHeader.h"
#include "../../StdAudioString.h"
#include "../../StdAudioFilter.h"
namespace
{
// Inferred name for the empty string stored in this unit.
const char emptyString[] = "";
}



















StdAudio::StdAudioString::StdAudioString() // FUNCTION: SHH 0x10c62510
{
	m_pString = emptyString;
}

StdAudio::StdAudioString::StdAudioString(const StdAudio::StdAudioString& s) // FUNCTION: SHH 0x10c62530
{
	m_pString = s.m_pString;
}

StdAudio::StdAudioString::StdAudioString(const char* pString) // FUNCTION: SHH 0x10c62560
{
	m_pString = pString;
}

StdAudio::StdAudioString::~StdAudioString() // FUNCTION: SHH 0x10c62580
{

}

const StdAudio::StdAudioString& StdAudio::StdAudioString::operator=(const StdAudio::StdAudioString& s) // FUNCTION: SHH 0x10c625a0
{
	m_pString = s.m_pString;
	return *this;
}

const StdAudio::StdAudioString& StdAudio::StdAudioString::operator=(const char* pString) // FUNCTION: SHH 0x10c625c0
{
	m_pString = pString;
	return *this;
}

const StdAudio::StdAudioString& StdAudio::StdAudioString::Set(const StdAudio::StdAudioString& s) // FUNCTION: SHH 0x10c625e0
{
	m_pString = s.m_pString;
	return *this;
}

const StdAudio::StdAudioString& StdAudio::StdAudioString::Set(const char* pString) // FUNCTION: SHH 0x10c62600
{
	m_pString = pString;
	return *this;
}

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

bool StdAudio::StdAudioString::operator==(const StdAudio::StdAudioString& s) const // FUNCTION: SHH 0x10c62670
{
	return *this == s.m_pString;
}

bool StdAudio::StdAudioString::operator!=(const StdAudio::StdAudioString& s) const // FUNCTION: SHH 0x10c62690
{
	return !(*this == s.m_pString);
}

bool StdAudio::StdAudioString::operator!=(const char* pString) const // FUNCTION: SHH 0x10c626c0
{
	return !(*this == pString);
}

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
