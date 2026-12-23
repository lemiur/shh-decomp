// TUUEncoder.cpp -- encode and decode uuencoded lines.
#include "TUUEncoder.h"
#include "StdAssert.h"
#include <exception>
static const char encodeTable[] = "`!\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_";

enum
{
	UU_BYTES_PER_LINE = 45,
	UU_LINE_OVERHEAD = 3,
	UU_HEADER_ALLOWANCE = 272,
	UU_TRAILER_ALLOWANCE = 8
};

// Adapted from ATL's atlenc.h UUEncode and UUDecode; the local names follow it.

// Returns a buffer size that is always enough for the encoded form of nSrcLen bytes.
int TUUEncoder::UUEncodeGetRequiredLength(int nSrcLen) // FUNCTION: SHH 0x10108150
{
	int nDestLen = nSrcLen * 4 / 3;
	nDestLen += nSrcLen / UU_BYTES_PER_LINE * UU_LINE_OVERHEAD;
	nDestLen += UU_HEADER_ALLOWANCE;
	nDestLen += UU_TRAILER_ALLOWANCE;
	nDestLen += 1;
	return nDestLen;
}

// Returns nSrcLen. Decoded data is shorter than its text, unless the text breaks off in the middle of a line.
int TUUEncoder::UUDecodeGetRequiredLength(int nSrcLen) // FUNCTION: SHH 0x101081a0
{
	return nSrcLen;
}

// Encodes data in lines of up to 45 bytes, without begin and end lines or a terminating zero.
bool TUUEncoder::UUEncode(const unsigned char* pbSrcData, int nSrcLen, char* pszDest, int* pnDestLen) // FUNCTION: SHH 0x101081b0
{
	bool bSuccess = false;

	if (pbSrcData && pszDest && pnDestLen)
	{










		ASSERT(*pnDestLen >= UUEncodeGetRequiredLength(nSrcLen));
		unsigned char ch1 = 0;
		unsigned char ch2 = 0;
		unsigned char ch3 = 0;
		int nTotal = 0;
		int nCurr = 0;
		int nWritten = 0;
		int nCnt = 0;

		while (nTotal < nSrcLen)
		{
			int nRemaining = nSrcLen - nTotal;
			nCurr = nRemaining <= UU_BYTES_PER_LINE ? nRemaining : UU_BYTES_PER_LINE;
			*pszDest = static_cast<unsigned char>(nCurr)
				? (static_cast<unsigned char>(nCurr) & 0x3f) + ' ' : '`';
			++nCurr;
			nCnt = 1;
			++nWritten;
			++pszDest;
			while (nCnt < nCurr)
			{
				ch1 = ch2 = ch3 = ' ';
				ch1 = *pbSrcData++;
				++nCnt;
				++nTotal;
				if (nTotal < nSrcLen)
				{
					ch2 = *pbSrcData++;
					++nCnt;
					++nTotal;
				}
				if (nTotal < nSrcLen)
				{
					ch3 = *pbSrcData++;
					++nCnt;
					++nTotal;
				}

				*pszDest++ = encodeTable[(ch1 >> 2) & 0x3f];
				*pszDest++ = encodeTable[((ch1 << 4) & 0x30) | ((ch2 >> 4) & 0xf)];
				*pszDest++ = encodeTable[((ch2 << 2) & 0x3c) | ((ch3 >> 6) & 3)];
				*pszDest++ = encodeTable[ch3 & 0x3f];
				nWritten += 4;
			}
			*pszDest++ = '\r';
			*pszDest++ = '\n';
			nWritten += 2;
		}
		*pnDestLen = nWritten;
		bSuccess = true;
	}
	return bSuccess;
}














// Decodes uuencoded text and skips lines that start with "begin" or "end". Returns false when an argument is
// null, or when a line break comes before the line has delivered the number of bytes it announced. If the text
// itself stops too early, zeros fill the rest of the line.
bool TUUEncoder::UUDecode(unsigned char* pbSrcData, int nSrcLen, unsigned char* pbDest, int* pnDestLen) // FUNCTION: SHH 0x10108420
{
	bool bSuccess = false;
	if (pbSrcData && pbDest && pnDestLen)
	{
		bSuccess = true;
		int nConvert = 0;
		int nDecoded = 0;
		int nWritten = 0;
		int fSkipLine = 0;
		int nLineLen = 0;
		char szChars[4];
		char ch;

		while (nSrcLen > 0 && bSuccess)
		{
			if (*pbSrcData == '\r' || *pbSrcData == '\n')
			{
				fSkipLine = 0;
				++pbSrcData;
				--nSrcLen;
				nLineLen = 0;
			}
			else if (fSkipLine)
			{
				++pbSrcData;
				--nSrcLen;
			}
			else if ((static_cast<unsigned int>(nSrcLen) >= sizeof("begin") - 1
				&& StrNICmp(reinterpret_cast<const char*>(pbSrcData), "begin", sizeof("begin") - 1) == 0)
				|| (static_cast<unsigned int>(nSrcLen) >= sizeof("end") - 1
				&& StrNICmp(reinterpret_cast<const char*>(pbSrcData), "end", sizeof("end") - 1) == 0))
			{
				fSkipLine = 1;
			}
			else
			{
				nLineLen = *pbSrcData == '`' ? 0 : (*pbSrcData - ' ') & 0x3f;
				++pbSrcData;
				--nSrcLen;
				nConvert = 0;
				nDecoded = 0;
				while (nDecoded < nLineLen)
				{
					if (nSrcLen > 0)
					{
						if (*pbSrcData == '\r' || *pbSrcData == '\n')
						{
							bSuccess = false;
							break;
						}
						ch = *pbSrcData++;
						--nSrcLen;
					}
					else
					{
						ch = ' ';
					}

					szChars[nConvert] = ch == '`' ? 0 : (ch - ' ') & 0x3f;
					++nConvert;
					if (nConvert == sizeof(szChars))
					{
						if (nDecoded++ < nLineLen)
							*pbDest++ = ((szChars[0] & 0x3f) << 2) | ((szChars[1] & 0x3f) >> 4);
						if (nDecoded++ < nLineLen)
							*pbDest++ = ((szChars[1] & 0x3f) << 4) | ((szChars[2] & 0x3f) >> 2);
						if (nDecoded++ < nLineLen)
							*pbDest++ = ((szChars[2] & 0x3f) << 6) | (szChars[3] & 0x3f);
						nConvert = 0;
					}
				}
				nWritten += nLineLen;
			}
		}
		*pnDestLen = nWritten;
	}
	return bSuccess;
}
