#include "StdGlobalLocalizedText.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdMemory.h"
#include "../Standard/StdMem_Track.h"
#include <exception>
namespace localization
{

enum { HUGE_BUFFER_SIZE = 4096 };
static unsigned short g_hugeBuffer[HUGE_BUFFER_SIZE];
namespace { TString Unicode2ASCII(const unsigned short* value, int length) // FUNCTION: SHH 0x10efb6f0
{
	ASSERT(length<1024);
	char buffer[1024];
	for (int i = 0; i != length; i++)
		buffer[i] = static_cast<char>(value[i]);
	buffer[length] = '\0';
	return TString(buffer);
}
}
}
// Wraps a stored text without copying it. The first value of the array is the text's length.
localization::TText::TText(unsigned short* value) // FUNCTION: SHH 0x10efb7b0
	: m_Value(value), m_ValuePersistent(0)
{
}
// Returns the text with each character cut down to 8 bits. The text must be shorter than 1024 characters.
TString localization::TText::ASCIIString() const // FUNCTION: SHH 0x10efb7f0
{
	if (m_Value)
		return Unicode2ASCII(m_Value + 1, Length());
	else
		return TString();
}

// Remembers the current text, so OnHeapReset() can go back to it.
void localization::TText::OnHeapSwitch() // FUNCTION: SHH 0x10efb870
{
	m_ValuePersistent = m_Value;
}
// Drops a text that is not in the global heap and goes back to the one remembered by OnHeapSwitch().
void localization::TText::OnHeapReset() // FUNCTION: SHH 0x10efb890
{
	if (!Mem_DataIsInGlobalHeap(m_Value))
	{
		delete[] m_Value;
		if (m_Value == m_ValuePersistent)
			m_ValuePersistent = 0;

		m_Value = m_ValuePersistent;
	}
}






























































// Empties the text. The old buffer is freed, except when it is in the global heap while allocations come from
// the level heap; OnHeapReset() may still need it then.
void localization::TTextModified::Clear() // FUNCTION: SHH 0x10efb8f0
{
	if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_Value))
	{
		delete[] m_Value;
		if (m_Value == m_ValuePersistent)
			m_ValuePersistent = 0;
	}
	m_Value = 0;
}
// Makes its own copy of a text with the given number of characters.
localization::TTextModified::TTextModified(const unsigned short* value, int length) // FUNCTION: SHH 0x10efb960
{
	SetValue(value, length);
}
// Makes its own copy of another text, which can then be edited.
localization::TTextModified::TTextModified(const localization::TText& copy) // FUNCTION: SHH 0x10efb9e0
{
	SetValue(copy.UnicodeString(), copy.Length());
}
// Replaces the text with a copy of the given characters. The old buffer is freed as in Clear().
void localization::TTextModified::SetValue(const unsigned short* value, int length) // FUNCTION: SHH 0x10efbaa0
{
	if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_Value))
	{
		delete[] m_Value;
		if (m_Value == m_ValuePersistent)
			m_ValuePersistent = 0;
	}

	m_Value = new unsigned short[length + 2];
	MemCpy(m_Value + 1, value, length * sizeof(unsigned short));
	m_Value[0] = length;
	m_Value[length + 1] = 0;
}
localization::TTextModified::~TTextModified() // FUNCTION: SHH 0x10efbb80
{
	if (!Mem_IsInLevelHeap() || !Mem_DataIsInGlobalHeap(m_Value))
	{
		delete[] m_Value;
		if (m_Value == m_ValuePersistent)
			m_ValuePersistent = 0;
	}
}




// Replaces every occurrence of a character with a string.
void localization::TTextModified::ReplaceCharacterWithString(char characterToReplace, const TString& stringToInsert) // FUNCTION: SHH 0x10efbc30
{
	ReplaceCharacterWithString(characterToReplace, *stringToInsert);
}




































// Replaces every occurrence of a character with a string. Does nothing to an empty text. The result must be
// shorter than 4096 characters.
void localization::TTextModified::ReplaceCharacterWithString(char characterToReplace, const char* stringToInsert) // FUNCTION: SHH 0x10efbc60
{
	if (IsEmpty())
		return;
	int pos = 0;
	for (const unsigned short* p = UnicodeString(); *p; p++)
	{
		if (*p == characterToReplace)
		{
			for (const char* replacement = stringToInsert; *replacement; replacement++)
			{
				g_hugeBuffer[pos++] = *replacement;

				ASSERT(pos < HUGE_BUFFER_SIZE);
			}
		}
		else
		{
			g_hugeBuffer[pos++] = *p;
			ASSERT(pos < HUGE_BUFFER_SIZE);
		}
	}
	SetValue(g_hugeBuffer, pos);
}
// Adds another text at the end. The result must be shorter than 4096 characters.
void localization::TTextModified::AppendText(const localization::TText& textToAppend) // FUNCTION: SHH 0x10efbdc0
{
	int pos = 0;
	if (!IsEmpty())
	{
		for (const unsigned short* p = UnicodeString(); *p; p++)
		{
			g_hugeBuffer[pos++] = *p;

			ASSERT(pos < HUGE_BUFFER_SIZE);
		}
	}
	for (const unsigned short* suffix = textToAppend.UnicodeString(); *suffix; suffix++)
	{
		g_hugeBuffer[pos++] = *suffix;
		ASSERT(pos < HUGE_BUFFER_SIZE);
	}
	SetValue(g_hugeBuffer, pos);
}
// Adds a plain character string at the end. The result must be shorter than 4096 characters.
void localization::TTextModified::AppendText(const char* textToAppend) // FUNCTION: SHH 0x10efbf20
{
	int pos = 0;
	if (!IsEmpty())
	{
		for (const unsigned short* p = UnicodeString(); *p; p++)
		{
			g_hugeBuffer[pos++] = *p;

			ASSERT(pos < HUGE_BUFFER_SIZE);
		}
	}
	for (const char* suffix = textToAppend; *suffix; suffix++)
	{
		g_hugeBuffer[pos++] = *suffix;
		ASSERT(pos < HUGE_BUFFER_SIZE);
	}
	SetValue(g_hugeBuffer, pos);
}

// Removes characters from the middle. Copies startIndex bytes, not characters, of the part before them.
void localization::TTextModified::Remove(int startIndex, int numCharacters) // FUNCTION: SHH 0x10efc070
{
	ASSERT(startIndex >= 0 && startIndex + numCharacters < Length() && !IsEmpty());

	int pos = 0;
	const unsigned short* value = UnicodeString();
	if (startIndex > 0)
	{
		MemCpy(g_hugeBuffer, UnicodeString(), startIndex);
		pos = startIndex;
	}
	for (value += startIndex + numCharacters; *value; value++)
	{
		g_hugeBuffer[pos] = *value;
		pos++;
	}
	SetValue(g_hugeBuffer, pos);
}
// Shortens the text to lastChar characters. Only lastChar bytes are copied, which is half of the text.
void localization::TTextModified::Trim(int lastChar) // FUNCTION: SHH 0x10efc1c0
{
	ASSERT(lastChar >= 0 && lastChar <= Length() && !IsEmpty());

	MemCpy(g_hugeBuffer, UnicodeString(), lastChar);
	SetValue(g_hugeBuffer, lastChar);
}
