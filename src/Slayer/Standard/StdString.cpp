// flags: /O2 /Ob2

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "StdString.h"
#include "StdStrHashNode.h"
#include "StdSimple.h"
#include "StdAssert.h"
#include "StdArchive.h"
#include "StdCriticalSection.h"
#include "StdMem_Helper.h"
#include "StdMem_Track.h"
#include "StdDynArray.h"
#include "StdDynArray.hpp"

// The names of these constants are not recorded; they are invented. A string shorter than the stack buffer is
// edited there; a longer one in a heap buffer.
#define STRING_TEMP_SIZE 256
#define STRING_FORMAT_SIZE 1024
#define ERRORSTRING_SIZE 2048
#define ERRORSTRING_DEPTH 8







unsigned short* TString::UnicodeString(unsigned short* result, int maxResultSize) const // FUNCTION: SHH 0x1009a5d0
{
	ASSERT(maxResultSize>=1);
	const unsigned char* pSrc = (const unsigned char*)pData;
	while (*pSrc && --maxResultSize) *result++ = *pSrc++;
	*result = 0;
	return result;
}

















































int VSPrintf(char* buffer, const char* format, void* argList) // FUNCTION: SHH 0x1009a650
{
	return vsprintf(buffer, format, (va_list)argList);
}


char* FToA(float f, char* result, int precision) // FUNCTION: SHH 0x1009a660
{
	char* pStart = result;
	int i;
	if (f < 0.0f)
	{
		*result = '-'; f *= -1.0f; result++;
	}

	if (f >= 1.0f)
	{
		float t = f; float div = 1.0f;

		while (t >= 1.0f)
		{ t *= 0.1f; div *= 10.0f; }

		while (div > 1.0f)
		{
			div *= 0.1f; i = (int)(f / div);

			*result++ = '0' + i; f -= i * div;
		}
	}
	else
		*result++ = '0';


	if (f > 0.0f)
	{
		*result++ = '.';
		for (i = 0; i < precision; i++)
		{
			f *= 10.0f; int digit = (int)f; *result++ = '0' + digit;

			f -= digit;
		}
	}
	*result = 0;
	return pStart;
}
#define ATOF_BUFFER_SIZE 64
float AToF(const char* data) // STUB: SHH 0x1009b2a0 // 17 bytes short; the sign and scan-start selection and the digit loop are not in retail's shape yet
{
	char tempString[ATOF_BUFFER_SIZE];
	int exponent;
	char* pScan; int i;

	ASSERTMSG(StrLen(data)<=ATOF_BUFFER_SIZE, "AToF(), Input Data is bigger then interal buffer");
	StrCpy(tempString, data);


	float sign;
	if (*data == '-')
	{ sign = -1.0f; pScan = tempString + 1; }
	else
	{ sign = 1.0f; pScan = (*data == '+') ? tempString + 1 : tempString; }


	char* pExp = pScan;

	while (*pExp && *pExp != 'e' && *pExp != 'E')
		pExp++;




	exponent = 0;




	if (*pExp)
	{
		float expSign = 1.0f;

		for (i = 1; pExp[i]; i++)
		{

			if (pExp[i] == '-')
				expSign = -1.0f;

			// A '0' digit is skipped: "e10" reads as an exponent of 1.
			else if (pExp[i] > '0' && pExp[i] <= '9')
				exponent = exponent * 10 + (pExp[i] - '0');
		}
		float fExponent = (float)exponent;
		fExponent *= expSign;
		exponent = (int)fExponent;


		*pExp = 0;
	}

	char* pDot = pScan; while (*pDot && *pDot != '.') pDot++;

	float value = 0.0f;


	if (*pDot == 0)
	{
		int len = 0; while (pScan[len]) len++;



		if (len + 2 >= ((sign < 0.0f) ? ATOF_BUFFER_SIZE - 1 : ATOF_BUFFER_SIZE)) return 0.0f;

		pDot = pScan + len;
		pDot[0] = '.';
		pDot[1] = 0;
	}

	for (i = 0; pScan[i]; i++)
	{

		if (pScan[i] != '.')
		{








			if (pScan[i] != 'f' && pScan[i] != 'F')

				value = value * 10.0 + pScan[i] - 48.0;




			else

				value = value * 10.0;
		}
	}
	int places = i - (pDot - pScan) - 1;
	if (exponent < 0)
		places -= exponent;
	else if (exponent > 0)
		places += exponent;
	for (; places; places--)

		value /= 10.0;


	return value * sign;
}














int AToI(const char* data) // FUNCTION: SHH 0x1009a7c0
{
	int sign;
	int value;


	if (*data == '-')
	{
		sign = -1;
		data++;
	}
	else
	{
		sign = 1;
		if (*data == '+')
			data++;
	}







	value = 0;

	while (*data)
	{
		if (*data >= '0' && *data <= '9')
			value = value * 10 + (*data - '0');
		else if (*data != ' ')
			break;
		data++;
	}

	return value * sign;
}





TString::TString() // FUNCTION: SHH 0x1009b590
{
	Register("");
}








TString::TString(TString::static_initialization_helper) // FUNCTION: SHH 0x1009a830
{
	pData = StringsManager::EmptyStrHashNode().Value();
}































TString::TString(const char* cs) // FUNCTION: SHH 0x1009b5b0
{
	Register(cs);
}





TString::TString(const unsigned short* cs) // FUNCTION: SHH 0x1009dc70
{
	Register("");
	while (*cs)
	{
		char buffer[256];
		char* p = buffer;
		for (; *cs && p != &buffer[255]; cs++)


		{ unsigned short ch = *cs; if (ch > 255) ch = 255; *p++ = (char)ch; }
		*p = 0;


		Append((const char*)buffer); // const, so that the char* overload does not take buffer for a format string
	}
}

TString& TString::SetSimple(const char* cs) // FUNCTION: SHH 0x1009b5d0
{
	Unregister();
	Register(cs);
	return *this;
}





TString::TString(int len, const unsigned short* cs) // FUNCTION: SHH 0x1009b5f0
{
	if (len < STRING_TEMP_SIZE)
	{
		char temp[STRING_TEMP_SIZE];
		for (int i = 0; i < len; i++, cs++)
		{
			unsigned short ch = *cs;
			if (ch == 0) break;

			if (ch > 255) ch = 255;
			temp[i] = (char)ch;
		}
		temp[len] = 0;
		Register(temp);
	}
	else
	{

		char* pTemp = new char[len + 1];
		for (int i = 0; i < len; i++, cs++)
		{
			unsigned short ch = *cs;
			if (ch == 0) break;

			if (ch > 255) ch = 255;
			pTemp[i] = (char)ch;
		}
		pTemp[len] = 0;
		Register(pTemp);
		delete[] pTemp;
	}
}




TString::TString(int len, const char* cs) // FUNCTION: SHH 0x1009b700
{
	if (len < STRING_TEMP_SIZE)
	{
		char temp[STRING_TEMP_SIZE];
		StrNCpy(temp, cs, len);
		temp[len] = 0;
		Register(temp);
	}
	else
	{
		char* pTemp = new char[len + 1];
		StrNCpy(pTemp, cs, len);
		pTemp[len] = 0;
		Register(pTemp);
		delete[] pTemp;
	}
}






TString::TString(const TString& ws) // FUNCTION: SHH 0x1009b7c0
{
	pData = ws.pData; AddRef();
}

TString::~TString() // FUNCTION: SHH 0x1009b7e0
{
	Unregister();
}














TString::TString(char* fmt, ...) // FUNCTION: SHH 0x1009b7f0
{
	if (fmt == 0 || *fmt == 0)
	{
		Register("");
		return;
	}

	char buffer[STRING_FORMAT_SIZE];
	va_list va;
	va_start(va, fmt);
	int n = _vsnprintf(buffer, 1000, fmt, va);
	if (n < 0)
	{



		int size = 2048;
		char* pBuffer = new char[size];
		n = _vsnprintf(pBuffer, size - 1, fmt, va);
		while (n < 0)
		{
			delete[] pBuffer;
			size *= 2;
			pBuffer = new char[size];
			n = _vsnprintf(pBuffer, size - 1, fmt, va);
		}
		pBuffer[size - 1] = 0;
		Register(pBuffer);
		delete[] pBuffer;
	}
	else
	{
		Register(buffer);
	}

	ASSERT(pData);

}


TString& TString::Set(const char* fmt, ...) // FUNCTION: SHH 0x1009b980
{
	Unregister();

	if (fmt == 0 || *fmt == 0)
	{
		Register("");
		return *this;
	}

	char buffer[STRING_FORMAT_SIZE];
	va_list va;
	va_start(va, fmt);
	int n = _vsnprintf(buffer, 1000, fmt, va);
	if (n < 0)
	{



		int size = 2048;
		char* pBuffer = new char[size];
		n = _vsnprintf(pBuffer, size - 1, fmt, va);
		while (n < 0)
		{
			delete[] pBuffer;
			size *= 2;
			pBuffer = new char[size];
			n = _vsnprintf(pBuffer, size - 1, fmt, va);
		}
		pBuffer[size - 1] = 0;
		Register(pBuffer);
		delete[] pBuffer;
	}
	else
	{
		Register(buffer);
	}

	return *this;
}


































































void TString::GetDelimited(TArray<TString>& dList, char delimiter, bool keepEmptyStrings) const // FUNCTION: SHH 0x1009e130
{
	char* pTemp = new char[Length() + 1];
	const char* pSrc = GetBufPtr();
	bool bInValue = false;
	int n = 0;
	char ch;

	do
	{







		ch = *pSrc++;

		if (bInValue)
		{
			if (ch == delimiter || ch == 0)
			{
				pTemp[n] = 0;
				dList.Add(TString("%s", pTemp)); n = 0; bInValue = false;
			}
			else
				pTemp[n++] = ch;
		}
		else
		{
			if (ch != delimiter && ch != 0)
			{
				pTemp[0] = ch; n = 1; bInValue = true;
			}
			else if (keepEmptyStrings)
			{
				if (ch == delimiter || ch == 0)

					dList.Add(TString(""));
			}
		}
	} while (ch);
	delete[] pTemp;
}

void TString::GetMultiDelimited(TArray<TString>& dList, int nDelimiters, char* delimiters, bool keepEmptyStrings) const // FUNCTION: SHH 0x1009e2c0
{
	char* pTemp = new char[Length() + 1];
	const char* pSrc = GetBufPtr();
	int n = 0;
	bool bInValue = false;
	int bInQuote = 0;
	char ch;

	do
	{
		ch = *pSrc++;



		if (ch == '"')

			bInQuote = (bInQuote - 1) & 1;

		bool bIsDelimiter = false;
		if (!bInQuote)
			for (int i = 0; i < nDelimiters; i++)

				bIsDelimiter |= (ch == delimiters[i]);


		if (bInValue)
		{
			if (bIsDelimiter || ch == 0)
			{
				pTemp[n] = 0;
				dList.Add(TString("%s", pTemp)); n = 0; bInValue = false;
			}
			else

				pTemp[n++] = ch;
		}
		else
		{
			if (!bIsDelimiter && ch != 0)
			{
				pTemp[0] = ch; n = 1; bInValue = true;
			}
			else if (keepEmptyStrings)
			{
				if (bIsDelimiter || ch == 0)

					dList.Add(TString(""));
			}
		}
	} while (ch);

	delete[] pTemp;
}

void TString::RemoveCharacter(char ch) // FUNCTION: SHH 0x1009bae0
{
	if (ch == 0)
		return;

	if (!Contains(ch))
		return;


	if (Length() < STRING_TEMP_SIZE)
	{
		char temp[STRING_TEMP_SIZE];
		const char* pSrc = GetBufPtr(); char* pDst = temp;

		while (*pSrc)
		{ if (*pSrc != ch) *pDst++ = *pSrc;
			pSrc++; }




		*pDst = 0; SetSimple(temp);
	}
	else
	{

		char* pTemp = new char[Length() + 1];
		const char* pSrc; char* pDst = pTemp;

		for (pSrc = pData; *pSrc; pSrc++)

			if (*pSrc != ch)
				*pDst++ = *pSrc;




		*pDst = 0; SetSimple(pTemp);
		delete[] pTemp;
	}
}

void TString::ReplaceCharacter(char from, char to) // STUB: SHH 0x1009bc10 // same size; retail re-reads `from` from its stack home in both loops and copies the length to ebp after the Contains scan (register/schedule)
{
	if (!Contains(from))
		return;

	int len = Length();
	if (len < STRING_TEMP_SIZE)
	{
		char temp[STRING_TEMP_SIZE];

		const char* pSrc = GetBufPtr(); char* pDst = temp;
		for (int i = len; i >= 0; i--)
		{
			if (*pSrc == from)
			{

				*pDst = to; pSrc++; pDst++;
			}
			else
			{ *pDst = *pSrc; pDst++; pSrc++; }
		}

		SetSimple(temp);
	}
	else
	{

		char* pTemp = new char[len + 1];
		const char* pSrc = GetBufPtr(); char* pDst = pTemp;

		for (int i = len; i >= 0; i--)
		{
			if (*pSrc == from)
			{

				*pDst = to; pSrc++; pDst++;
			}
			else
			{ *pDst = *pSrc; pDst++; pSrc++; }
		}

		SetSimple(pTemp);
		delete[] pTemp;
	}
}




void TString::ReplaceSingleCharacter(int idx, char newChar) // FUNCTION: SHH 0x1009bd70
{
	if (idx < 0 || idx >= Length())
		return;

	if (Length() < STRING_TEMP_SIZE)
	{
		char temp[STRING_TEMP_SIZE];
		StrCpy(temp, pData);
		temp[idx] = newChar;
		SetSimple(temp);
	}
	else
	{
		char* pTemp = new char[Length() + 1];
		StrCpy(pTemp, pData);
		pTemp[idx] = newChar;
		SetSimple(pTemp);
		delete[] pTemp;
	}
}


int TString::GenerateHashIndex() // FUNCTION: SHH 0x1009a850
{
	int index;
	const char* p;
	index = 0;
	p = pData;

	while (*p)
		index += *p++;

	return index;
}


unsigned int TString::GetBetterHash() const { return GetBetterHash(pData); } // FUNCTION: SHH 0x1009be60
unsigned int TString::GetBetterHash(const char* str) // FUNCTION: SHH 0x1009a880
{
	int c;

	unsigned int hash = 0;
	while ((c = *str++) != 0) hash = hash * 65599 + c;

	return hash;
}
TString& TString::SetLength(int _len) // FUNCTION: SHH 0x1009be90
{
	if (Length() != _len)
	{

		ASSERTMSG(_len <= Length(), "You can't make a string longer except by appending!");

		if (_len < STRING_TEMP_SIZE)
		{
			char temp[STRING_TEMP_SIZE];
			StrNCpy(temp, pData, _len);
			temp[_len] = 0;
			SetSimple(temp);
		}
		else
		{

			char* pTemp = new char[_len + 1];
			StrNCpy(pTemp, pData, _len);
			pTemp[_len] = 0;
			SetSimple(pTemp);

			delete[] pTemp;
		}
	}
	return *this;
}
TString& TString::Append(const TString& string) // FUNCTION: SHH 0x1009c010
{
	if (string.Length() + Length() < STRING_TEMP_SIZE)
	{
		char temp[STRING_TEMP_SIZE];
		StrCpy(temp, pData);
		StrCat(temp, string.pData);
		SetSimple(temp);
	}
	else
	{
		char* pTemp = new char[string.Length() + Length() + 1];
		StrCpy(pTemp, pData);
		StrCat(pTemp, string.pData);
		SetSimple(pTemp);
		delete pTemp;
	}

	return *this;
}

TString& TString::Append(char ch) // FUNCTION: SHH 0x1009c100
{
	if (Length() < STRING_TEMP_SIZE - 2)
	{
		char temp[STRING_TEMP_SIZE];
		StrCpy(temp, pData);
		temp[Length()] = ch;
		temp[Length() + 1] = 0;
		SetSimple(temp);
	}
	else
	{
		char* pTemp = new char[Length() + 2];
		StrCpy(pTemp, pData);
		pTemp[Length()] = ch;
		pTemp[Length() + 1] = 0;
		SetSimple(pTemp);
		delete[] pTemp;
	}

	return *this;
}

TString& TString::SetToChar(char ch, int count) // FUNCTION: SHH 0x1009c1f0
{
	if (count < STRING_TEMP_SIZE)
	{
		char temp[STRING_TEMP_SIZE];
		MemSet(temp, ch, count);
		temp[count] = 0;
		SetSimple(temp);
	}
	else
	{
		// The original allocates count bytes and then writes the terminator one past them.
		char* pTemp = new char[count];
		MemSet(pTemp, ch, count);
		pTemp[count] = 0;
		SetSimple(pTemp);
		delete[] pTemp;
	}

	return *this;
}
void TString::Empty() // FUNCTION: SHH 0x1009c2c0
{
	*this = "";
}

inline int ClampValue(int value, int min, int max) // FUNCTION: SHH 0x1009a8b0
{
	if (value < min) return min;
	if (value > max) return max;
	return value;
}

TString TString::Left(int count) const // FUNCTION: SHH 0x1009c2e0
{
	count = ClampValue(count, 0, Length());
	return count ? TString(count, pData) : TString("");
}

TString TString::Mid(int index, int count) const // FUNCTION: SHH 0x1009c3e0
{
	index = ClampValue(index, 0, Length());
	count = ClampValue(count, 0, Length() - index);
	return count ? TString(count, GetBufPtr() + index) : TString("");
}

TString TString::Right(int count) const // FUNCTION: SHH 0x1009c500
{
	count = ClampValue(count, 0, Length());
	return count ? TString(count, GetSubStr(Length() - count)) : TString("");
}

TString TString::Caps() const // FUNCTION: SHH 0x1009dd80
{
	TString result(*this);
	result.ToUpper();
	return result;
}

TString& TString::operator=(const TString& src) // FUNCTION: SHH 0x1009c610
{
	if (GetBufPtr() != src.GetBufPtr())
		SetSimple(src.pData);
	return *this;
}

TString& TString::operator=(const char* pSrc) // FUNCTION: SHH 0x1009c640
{
	SetSimple(pSrc);
	return *this;
}

TString TString::operator+(const TString& str) const // FUNCTION: SHH 0x1009de00
{
	TString result(*this);
	result.Append(str);
	return result;
}

TString& TString::operator+=(const TString& str) // FUNCTION: SHH 0x1009c660
{
	Append(str);
	return *this;
}

TString& TString::operator+=(char ch) // FUNCTION: SHH 0x1009c680
{
	Append(ch);
	return *this;
}

bool TString::operator>(const TString& str) const // FUNCTION: SHH 0x1009a8d0
{
	return StrCmp(GetBufPtr(), str.GetBufPtr()) > 0;
}

bool TString::operator<(const TString& str) const // FUNCTION: SHH 0x1009a900
{
	return StrCmp(GetBufPtr(), str.GetBufPtr()) < 0;
}

bool TString::operator>=(const TString& str) const // FUNCTION: SHH 0x1009a930
{
	return StrCmp(GetBufPtr(), str.GetBufPtr()) >= 0;
}

bool TString::operator<=(const TString& str) const // FUNCTION: SHH 0x1009a960
{
	return StrCmp(GetBufPtr(), str.GetBufPtr()) <= 0;
}

bool TString::operator==(const char* pSrc) const // FUNCTION: SHH 0x1009a990
{
	return StrCmp(pData, pSrc) == 0;
}

bool TString::operator!=(const char* pSrc) const // FUNCTION: SHH 0x1009a9b0
{
	return StrCmp(pData, pSrc) != 0;
}

void TString::ToUpper() // FUNCTION: SHH 0x1009c6a0
{
	const char* pSrc = pData; if (pSrc)
	{
		int len = Length();
		if (len < STRING_TEMP_SIZE - 1)
		{
			char temp[STRING_TEMP_SIZE];
			StrCpy(temp, pSrc);
			for (int i = 0; i < len; i++)
			{
				if (temp[i] >= 'a' && temp[i] <= 'z')
					temp[i] -= 'a' - 'A';
			}
			SetSimple(temp);
		}
		else
		{
			char* pTemp = new char[len + 1];
			StrCpy(pTemp, pSrc);
			for (int i = 0; i < len; i++)
			{
				if (pTemp[i] >= 'a' && pTemp[i] <= 'z')
					pTemp[i] -= 'a' - 'A';
			}
			SetSimple(pTemp);
			delete[] pTemp;
		}
	}
}

void TString::ToLower() // FUNCTION: SHH 0x1009c7a0
{
	const char* pSrc = pData; if (pSrc)
	{
		int len = Length();
		if (len < STRING_TEMP_SIZE - 1)
		{
			char temp[STRING_TEMP_SIZE];
			StrCpy(temp, pSrc);
			for (int i = 0; i < len; i++)
			{
				if (temp[i] >= 'A' && temp[i] <= 'Z')
					temp[i] += 'a' - 'A';
			}
			SetSimple(temp);
		}
		else
		{
			char* pTemp = new char[len + 1];
			StrCpy(pTemp, pSrc);
			for (int i = 0; i < len; i++)
			{
				if (pTemp[i] >= 'A' && pTemp[i] <= 'Z')
					pTemp[i] += 'a' - 'A';
			}
			SetSimple(pTemp);
			delete[] pTemp;
		}
	}
}

bool TString::IsInt() const // FUNCTION: SHH 0x1009a9d0
{
	const char* data = pData;
	int i = 0;


	while (data[i] && data[i] == ' ')
		i++;
	if (data[i] == 0) return false;

	if (data[i] == '-')
		i++;

	if (data[i] >= '0' && data[i] <= '9')
		return true;

	return false;
}

int TString::ToInt() const // FUNCTION: SHH 0x1009aa20
{
	return AToI(pData);
}

float TString::ToFloat() const // FUNCTION: SHH 0x1009c8a0
{

	return AToF(GetBufPtr());
}

TString TString::FromHexDump() const // FUNCTION: SHH 0x1009c8b0
{
	struct TInline
	{
		static unsigned char HexToByte(const char* pszHex) // FUNCTION: SHH 0x1009aa30
		{
			unsigned char hi = 0;
			unsigned char lo = 0;

			if (pszHex[0] >= '0' && pszHex[0] <= '9')

				hi = pszHex[0] - '0';

			else if (pszHex[0] >= 'A' && pszHex[0] <= 'F')

				hi = pszHex[0] - 'A' + 10;

			hi <<= 4;


			if (pszHex[1] >= '0' && pszHex[1] <= '9')

				lo = pszHex[1] - '0';

			else if (pszHex[1] >= 'A' && pszHex[1] <= 'F')

				lo = pszHex[1] - 'A' + 10;


			return hi | lo;
		}
	};

	TString result;

	if (!IsEmpty())
	{
		const char* pSrc = GetBufPtr(); int len = Length() / 2;

		char* pBuffer = new char[len + 1];

		for (int i = 0; i < len; i++)

			pBuffer[i] = TInline::HexToByte(pSrc + i * 2);


		pBuffer[len] = 0;
		result = pBuffer;
		delete[] pBuffer;
	}

	return result;
}

TString TString::ToHexDump() const // FUNCTION: SHH 0x1009ca30
{
	struct TInline
	{
		static void ByteToHex(char* pszHex, unsigned char bValue) // FUNCTION: SHH 0x1009aaa0
		{
			pszHex[0] = bValue >> 4;

			if (pszHex[0] < 10)

				pszHex[0] += '0';

			else


				pszHex[0] += 'A' - 10;


			pszHex[1] = bValue % 16;

			if (pszHex[1] < 10)

				pszHex[1] += '0';

			else


				pszHex[1] += 'A' - 10;

		}
	};

	TString result;

	if (!IsEmpty())
	{
		const char* pSrc = GetBufPtr(); unsigned int len = Length();

		char* pBuffer = new char[len * 2 + 1];

		for (unsigned int i = 0; i < len; i++)

			TInline::ByteToHex(pBuffer + i * 2, pSrc[i]);


		pBuffer[len * 2] = 0;
		result = pBuffer;
		delete[] pBuffer;
	}

	return result;
}

void TString::Path_StripExt() // FUNCTION: SHH 0x1009cb50
{
	if (!IsEmpty())
	{
		int i; const char* pBuf = pData;
		for (i = Length(); i > 0 && pBuf[i] != '.' && pBuf[i] != '/' && pBuf[i] != '\\' && pBuf[i] != ':'; i--);

		if (pBuf[i] == '.')
			SetLength(i);
	}
}


void TString::Path_StripPath() // FUNCTION: SHH 0x1009cba0
{
	if (!IsEmpty())
	{
		int i; const char* pBuf = pData;
		for (i = Length(); i > 0 && pBuf[i] != '\\' && pBuf[i] != '/' && pBuf[i] != ':'; i--);

		if (pBuf[i] == '\\' || pBuf[i] == '/' || pBuf[i] == ':')
		{

			i++;
			*this = TString(pBuf + i);
		}
	}
}


void TString::Path_StripName() // FUNCTION: SHH 0x1009cc80
{
	if (!IsEmpty())
	{
		int i; const char* pBuf = pData;


		for (i = Length(); i > 0 && pBuf[i] != '\\' && pBuf[i] != '/' && pBuf[i] != ':'; i--);
		if (i == 0 || pBuf[i] == '\\' || pBuf[i] == '/' || pBuf[i] == ':')
		{
			TString temp(*this);
			temp.SetLength(i);
			*this = temp;
		}
	}
}

void TString::Path_GetFullName() // FUNCTION: SHH 0x1009cd70
{
	char b1[256]; char b2[256];
	_splitpath(pData, 0, 0, b1, b2);
	Set("%s%s", b1, b2);
}

void TString::Path_GetName() // FUNCTION: SHH 0x1009cdd0
{
	char b1[256];
	if (Contains('\\') || Contains('/'))
	{

		_splitpath(pData, 0, 0, b1, 0);
		*this = b1;
	}
}

void TString::Path_GetExt() // FUNCTION: SHH 0x1009ce60
{
	char b1[256];
	_splitpath(pData, 0, 0, 0, b1);
	*this = b1;
}

void TString::Path_GetPath() // FUNCTION: SHH 0x1009ceb0
{
	char b1[256]; char b2[256];
	_splitpath(pData, b1, b2, 0, 0);
	Set("%s%s", b1, b2);
}

void TString::Path_GetFolderPath() // FUNCTION: SHH 0x1009cf10
{
	char b1[256];
	_splitpath(pData, 0, b1, 0, 0);
	*this = b1;
}
void TString::Path_Split(TString* pDstPath, TString* pDstName, TString* pDstExt) const // FUNCTION: SHH 0x1009cf60
{
	char b1[256]; char b2[256]; char b3[256]; char b4[256];
	_splitpath(GetBufPtr(), b1, b2, b3, b4);
	if (pDstPath)
		*pDstPath = TString("%s%s", b1, b2);
	if (pDstName)
		*pDstName = b3;
	if (pDstExt)
		*pDstExt = b4;
}

void TString::Path_ReplaceExtension(const TString& newExt) // FUNCTION: SHH 0x1009d0b0
{
	Path_StripExt();
	if (newExt[0] != '.')
		Append(".");

	Append(newExt);
}

int TString::FindNext(const TString& searchStr, unsigned int startPos, bool bCaseSensitive) const // STUB: SHH 0x1009d150 // 4 bytes short; retail reloads searchStr from its stack home at the loop end and keeps one register fewer (register/schedule)
{


	for (int i = startPos; i <= Length() - searchStr.Length(); i++)
	{
		if (bCaseSensitive)
		{ if (StrNCmp(searchStr.GetBufPtr(), GetBufPtr() + i, searchStr.Length()) == 0)
			return i; }
		else
		{ if (StrNICmp(searchStr.GetBufPtr(), GetBufPtr() + i, searchStr.Length()) == 0)
			return i; }
	}


	return -1;
}

unsigned int TString::ReplaceAll(const TString& searchStr, const TString& replaceStr, bool bCaseSensitive) // FUNCTION: SHH 0x1009de80
{
	unsigned int count = 0;
	int start = 0;

	do
	{

		int pos = FindNext(searchStr, start, bCaseSensitive);

		if (pos == -1)
			break;




		Remove(pos, searchStr.Length());








		if (pos >= Length())

			Append(replaceStr);
		else
			Insert(pos, replaceStr);


		count++;


		start = pos + replaceStr.Length();

	} while (start <= Length() - searchStr.Length());




	return count;
}

void TString::Remove(const unsigned int pos, const unsigned int numChars) // FUNCTION: SHH 0x1009d1e0
{
	const char* pBuf = GetBufPtr(); if (pos >= (unsigned int)Length())
		return;
	if (numChars == 0)
		return;

	if (pos + numChars >= (unsigned int)Length())
	{
		SetLength(pos);
		return;
	}
	if (pos == 0)
	{
		TString temp(pBuf + numChars);
		*this = temp;
		return;
	}

	if (Length() < STRING_TEMP_SIZE)
	{
		char temp[STRING_TEMP_SIZE];
		StrNCpy(temp, pBuf, pos);
		StrCpy(temp + pos, pBuf + pos + numChars);
		SetSimple(temp);
	}
	else
	{
		char* pTemp = new char[Length() + 1];
		StrNCpy(pTemp, pBuf, pos);
		StrCpy(pTemp + pos, pBuf + pos + numChars);
		SetSimple(pTemp);
		delete[] pTemp;
	}
}

void TString::Insert(const unsigned int& pos, const TString& str) // FUNCTION: SHH 0x1009d350
{
	const char* pBuf = GetBufPtr(); if (pos >= (unsigned int)Length())
		return;



	if (str.Length() + Length() < STRING_TEMP_SIZE)
	{
		char temp[STRING_TEMP_SIZE];
		StrNCpy(temp, pBuf, pos);
		StrCpy(temp + pos, str.GetBufPtr());
		StrCpy(temp + pos + str.Length(), pBuf + pos);
		SetSimple(temp);
	}
	else
	{
		char* pTemp = new char[Length() + str.Length() + 1];
		StrNCpy(pTemp, pBuf, pos);
		StrCpy(pTemp + pos, str.GetBufPtr());
		StrCpy(pTemp + pos + str.Length(), pBuf + pos);
		SetSimple(pTemp);
		delete[] pTemp;
	}
}

bool TString::Path_ContainsExtension() const // FUNCTION: SHH 0x1009d4b0
{
	const char* pBuf = pData; for (int i = Length() - 1; i >= 0; i--)
	{
		char ch = pBuf[i];
		if (ch == '.')
			return true;
		if (ch == '\\' || ch == ':')
			break;
	}

	return false;
}
TString TString::Res_GetName() const // FUNCTION: SHH 0x1009d4f0
{
	const char* pBuf = pData;
	for (int i = Length() - 1; i >= 0; i--)
	{
		if (pBuf[i] == ':' && pBuf[i + 1] != '\\' && pBuf[i + 1] != '/')

			return TString(pBuf + i + 1);
	}

	return TString("");
}

TString TString::Res_GetFile() const // FUNCTION: SHH 0x1009d570
{
	const char* pBuf = pData;
	for (int i = Length() - 1; i >= 0; i--)
	{
		if (pBuf[i] == ':' && pBuf[i + 1] != '\\' && pBuf[i + 1] != '/')
		{
			TString ret(*this);
			ret.SetLength(i);
			return ret;
		}
	}
	return *this;
}
void TString::ToBufferCap(char* pDst, int bufferSize) const // FUNCTION: SHH 0x1009d660
{
	StrNCpy(pDst, pData, bufferSize);
	if (Length() >= bufferSize)
		pDst[bufferSize - 1] = 0;
}
void TString::ToBuffer(char* pDst, int bufferSize) const // FUNCTION: SHH 0x1009d6a0
{
	ASSERTMSG(Length() < bufferSize, TErrorString("Can't copy string '%s' into a buffer of size %d", pData, bufferSize));
	StrCpy(pDst, pData);
}

TArchive& operator<<(TArchive& archive, TString& string) // FUNCTION: SHH 0x1009d770
{


	int len = string.Length();
	archive.LabelBegin("TString");

	archive << len;

	if (archive.IsReading())
	{

		if (len < STRING_TEMP_SIZE)
		{
			char temp[STRING_TEMP_SIZE]; archive.Serialize(temp, len);
			temp[len] = 0;
			string = temp;
		} else {
			ASSERTMSG(len < 8192, TErrorString("You are attempting to serialize a string longer than 8k in length! (archive name %s)", archive.GetName()));
			char* pTemp = new char[len + 1];
			archive.Serialize(pTemp, len);

			pTemp[len] = 0;
			string = pTemp;


			delete[] pTemp; }
	} else
		archive << const_cast<char*&>(string.pData);


	archive.LabelEnd();

	return archive;
}

TArchive& operator<<(TArchive& archive, TString*& string) // FUNCTION: SHH 0x1009d960
{
	if (archive.IsReading())
		string = new TString;

	int len = string->Length();

	archive.LabelBegin("TString");
	archive << len;

	if (archive.IsReading())
	{
		if (len < STRING_TEMP_SIZE)
		{
			char temp[STRING_TEMP_SIZE];
			archive.Serialize(temp, len);

			temp[len] = 0;

			*string = temp;
		} else {
			char* pTemp = new char[len + 1];
			archive.Serialize(pTemp, len);
			pTemp[len] = 0;
			*string = pTemp;
			delete[] pTemp;
		}
	} else
		archive.Serialize((void*)string->GetBufPtr(), len);




	archive.LabelEnd();

	return archive;
}
















































































































int TOpCharArray::GetDelimited_Count(const char* pInput, const char* pDelimiters) // FUNCTION: SHH 0x1009aaf0
{


	bool bHasValue = false; int nCount = 1;

	while (*pInput)
	{
		if (StrChr(pDelimiters, *pInput))
		{

			if (!StrChr(pDelimiters, pInput[1]))
				nCount++;
		}
		else
			bHasValue = true;
		pInput++;
	}
	if (!bHasValue) return 0; return nCount;
}


bool TOpCharArray::GetDelimited_Value(char* pDst, const char*& pSrc, const char* pDelimiters, int maxLen) // FUNCTION: SHH 0x1009ab70
{
	*pDst = 0;

	if (*pSrc == 0)
		return false;






	maxLen--; int i = 0;
	while (StrChr(pDelimiters, *pSrc)) pSrc++;





	while (*pSrc && !StrChr(pDelimiters, *pSrc))
	{
		if (i < maxLen)
			pDst[i++] = *pSrc;


		pSrc++;
	}
	pDst[i] = 0;
	if (*pSrc)
	{

		while (StrChr(pDelimiters, *pSrc)) pSrc++;
	}
	return *pSrc != 0;
}

bool TOpCharArray::IsInt(const char* data) // FUNCTION: SHH 0x1009ac70
{
	int i = 0;

	while (data[i] && data[i] == ' ')
		i++;
	if (data[i] == 0) return false;

	if (data[i] == '-')
		i++;

	if (data[i] >= '0' && data[i] <= '9')
		return true;

	return false;
}



int TOpCharArray::RemoveCharacter(char* buffer, char characterToRemove) // FUNCTION: SHH 0x1009acc0
{
	if (characterToRemove == 0)
		return 0;



	char* pSrc = buffer; char* pDst = buffer;

	while (*pSrc)
	{
		if (*pSrc != characterToRemove)
			*pDst++ = *pSrc;

		pSrc++;
	}

	if (pSrc == pDst)
		return 0;

	*pDst = *pSrc;
	return pSrc - pDst;
}



int TOpCharArray::GetCommaDelimitedNumberArray(const char* pInput, int* dDst, int maxDst) // FUNCTION: SHH 0x1009ad10
{
	char buffer[512];
	StrCpy(buffer, pInput);
	RemoveCharacter(buffer, ' ');


	int nCount = 0;
	int nTotal = GetDelimited_Count(buffer, ",");
	const char* pScan = buffer;


	for (int i = 0; i < nTotal; i++)
	{
		char myString[256];
		GetDelimited_Value(myString, pScan, ",", sizeof(myString));

		dDst[nCount++] = AToI(myString);
		if (nCount == maxDst) return maxDst;
	}

	return nCount;
}


int TOpCharArray::GetCommaDelimitedFloatArray(const char* pInput, float* dDst, int maxDst) // FUNCTION: SHH 0x1009df30
{
	char buffer[512];
	StrCpy(buffer, pInput);
	RemoveCharacter(buffer, ' ');


	int nCount = 0;
	int nTotal = GetDelimited_Count(buffer, ",");
	const char* pScan = buffer;


	for (int i = 0; i < nTotal; i++)
	{
		char myString[256];
		GetDelimited_Value(myString, pScan, ",", sizeof(myString));

		dDst[nCount++] = AToF(myString);
		if (nCount == maxDst) return maxDst;
	}

	return nCount;
}


void TOpCharArray::ToLower(char* buffer) // FUNCTION: SHH 0x1009ae20
{
	while (*buffer)
	{
		if (*buffer >= 'A' && *buffer <= 'Z')
			*buffer += 'a' - 'A';
		buffer++;
	}
}


float TOpCharArray::ToFloat(const char* buffer) // FUNCTION: SHH 0x1009db30
{
	return AToF(buffer);
}



unsigned int TOpCharArray::SimpleHash(const char* buffer) // STUB: SHH 0x1009ae50 // same size; VC8 folds the two compares when both test c. Byte-exact when both test the character read as unsigned char, ((unsigned char)*buffer >= 'A' && (unsigned char)*buffer <= 'Z'); the original spelling is open
{
	unsigned char c;



	unsigned int hash = 0;

	for (; *buffer; buffer++)
	{ c = *buffer; if (c >= 'A' && c <= 'Z') c += 'a' - 'A'; hash = ((hash << 5) + c) % 17837; }


	return hash + 1;
}



unsigned int TOpCharArray::SimpleHashI(const char* buffer) // FUNCTION: SHH 0x1009aea0
{
	unsigned char c;



	unsigned int hash = 0;

	for (; *buffer; buffer++) { c = *buffer; hash = ((hash << 5) + c) % 17837; }


	return hash + 1;
}



int TString::Length() const // FUNCTION: SHH 0x1009aee0
{
	return StringsManager::TStrHashNode::CastFromCharPtr(GetBufPtr())->Length();
}


void TString::IndicateUse() const // FUNCTION: SHH 0x1009aef0
{
	StringsManager::TStrHashNode::CastFromCharPtr(const_cast<char*>(pData))->AddUse();
}


inline void TString::Register(const char* str) // FUNCTION: SHH 0x1009af00
{



	ASSERT(IStandard && IStandard->base.RegisterString);
	pData = IStandard->base.RegisterString(str);
	ASSERT(pData);
}


inline void TString::AddRef() // FUNCTION: SHH 0x1009afa0
{
	ASSERT(pData);
	ASSERT(IStandard && IStandard->base.AddStringRef);
	IStandard->base.AddStringRef((char*)pData);
}


inline void TString::Unregister() // FUNCTION: SHH 0x1009b040
{
	ASSERT(pData);
	ASSERT(IStandard && IStandard->base.UnregisterString);
	IStandard->base.UnregisterString((char*)pData);



}

// The message buffers of nested TErrorStrings; past ERRORSTRING_DEPTH they all share the last one. The names
// of the two statics are not recorded.
static int s_nErrorStringIndex = -1;
static char s_aErrorStringBuffer[ERRORSTRING_DEPTH + 1][ERRORSTRING_SIZE];



void TErrorString::PushStringMemory() // FUNCTION: SHH 0x1009b0e0
{
	TCriticalSection::StdCriticalSection(STD_CRITSEC_ERRORSTRING).Enter();

	s_nErrorStringIndex++;

	if (s_nErrorStringIndex < ERRORSTRING_DEPTH)
		m_pBuffer = s_aErrorStringBuffer[s_nErrorStringIndex];
	else
		m_pBuffer = s_aErrorStringBuffer[ERRORSTRING_DEPTH];
}


void TErrorString::PopStringMemory() // FUNCTION: SHH 0x1009b130
{
	s_nErrorStringIndex--;

	TCriticalSection::StdCriticalSection(STD_CRITSEC_ERRORSTRING).Exit();
}


void TErrorString::Copy(const char* string, int len) // FUNCTION: SHH 0x1009b150
{
	if (len > ERRORSTRING_SIZE - 1)
		len = ERRORSTRING_SIZE - 1;

	StrNCpy(m_pBuffer, string, len);

	m_pBuffer[len] = 0;
}


TErrorString::TErrorString(char* fmt, ...) // FUNCTION: SHH 0x1009b190
{
	PushStringMemory();

	va_list va;

	va_start(va, fmt);


	vsprintf(m_pBuffer, fmt, va);


}

// TXString has no lines in the X360 PDB (PC only).
TXString::TXString() : TString(static_initialization_helper()) // FUNCTION: SHH 0x1009dbe0
{
}

TXString::TXString(const TString& string) : TString(string) // FUNCTION: SHH 0x1009dc00
{
}

TString& TXString::operator=(const char* pSrc) // FUNCTION: SHH 0x1009dc20
{
	return TString::operator=(pSrc);
}

TString& TXString::operator=(const TString& src) // FUNCTION: SHH 0x1009dc40
{
	return TString::operator=(src);
}

// FUNCTION: SHH 0x1009db50 ??_GTString@@QAEPAXI@Z
