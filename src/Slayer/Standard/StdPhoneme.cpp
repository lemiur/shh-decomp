// StdPhoneme.cpp -- read the variable-length phoneme file format.
#include "StdPhoneme.h"
#include "StdEndian.h"
#include "StdAssert.h"
void TPhonemeData::SwapEndian() // FUNCTION: SHH 0x10c9aa50
{
	TPhonemeHeader* header = reinterpret_cast<TPhonemeHeader*>(this);
	SwapEndian16(reinterpret_cast<unsigned char*>(&header->m_version));
	SwapEndian16(reinterpret_cast<unsigned char*>(&header->m_flags));
	unsigned short* wordCount = static_cast<unsigned short*>(GetDataStart());
	SwapEndian16(reinterpret_cast<unsigned char*>(wordCount));

	if (*wordCount > 0)
	{
		TPhonemeWord* pWord = GetWord(0);
		for (unsigned int i = 0; i < *wordCount; ++i)
		{
			SwapEndian16(reinterpret_cast<unsigned char*>(&pWord->startTime));
			SwapEndian16(reinterpret_cast<unsigned char*>(&pWord->finishTime));
			++pWord;
		}

		unsigned short* phonemeCount = reinterpret_cast<unsigned short*>(static_cast<unsigned char*>(GetDataStart()) + GetSizeOfWordData());
		SwapEndian16(reinterpret_cast<unsigned char*>(phonemeCount));
		TPhoneme* pPhoneme = GetPhoneme(0);
		for (unsigned int i = 0; i < *phonemeCount; ++i)
		{
			SwapEndian16(reinterpret_cast<unsigned char*>(&pPhoneme->time));
			++pPhoneme;
		}
	}
}
#include <exception>
unsigned short TPhonemeData::GetVersion() // FUNCTION: SHH 0x10c9abf0
{
	TPhonemeHeader* header = reinterpret_cast<TPhonemeHeader*>(this);
	return header->m_version;
}
unsigned int TPhonemeData::GetFlags() // FUNCTION: SHH 0x10c9ac10
{
	TPhonemeHeader* header = reinterpret_cast<TPhonemeHeader*>(this);
	return header->m_flags;
}
// Returns the position just after the header, where the number of words is stored.
void* TPhonemeData::GetDataStart() // FUNCTION: SHH 0x10c9ac30
{
	TPhonemeHeader* header = reinterpret_cast<TPhonemeHeader*>(this); // NOTE: The original leaves header unused.
	return reinterpret_cast<TPhonemeHeader*>(this) + 1;
}
TPhonemeWord* TPhonemeData::GetWord(unsigned short index) // FUNCTION: SHH 0x10c9ac50
{

	ASSERTMSG(index >= 0 && index < GetWordCount(), "Phoneme word index out of bounds.");
	return reinterpret_cast<TPhonemeWord*>(static_cast<unsigned short*>(GetDataStart()) + 1) + index;
}
TPhoneme* TPhonemeData::GetPhoneme(unsigned short index) // FUNCTION: SHH 0x10c9ad20
{

	ASSERTMSG(index >= 0 && index < GetPhonemeCount(), "Phoneme index out of bounds.");
	return reinterpret_cast<TPhoneme*>(reinterpret_cast<unsigned short*>(static_cast<unsigned char*>(GetDataStart()) + GetSizeOfWordData()) + 1) + index;
}
