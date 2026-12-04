// TUUEncoder.cpp -- encode and decode uuencoded lines.
#include "TUUEncoder.h"
#include "StdAssert.h"

static const char encodeTable[] = "`!\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_";

enum
{
	UU_BYTES_PER_LINE = 45,
	UU_LINE_OVERHEAD = 3,
	UU_HEADER_ALLOWANCE = 272,
	UU_TRAILER_ALLOWANCE = 8
};

// Adapted from ATL's atlenc.h UUEncode and UUDecode; the local names follow it.


int TUUEncoder::UUEncodeGetRequiredLength(int nSrcLen) // FUNCTION: SHH 0x10108150
{
	int nDestLen = nSrcLen * 4 / 3;
	nDestLen += nSrcLen / UU_BYTES_PER_LINE * UU_LINE_OVERHEAD;
	nDestLen += UU_HEADER_ALLOWANCE;
	nDestLen += UU_TRAILER_ALLOWANCE;
	nDestLen += 1;
	return nDestLen;
}


int TUUEncoder::UUDecodeGetRequiredLength(int nSrcLen) // FUNCTION: SHH 0x101081a0
{
	return nSrcLen;
}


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

















bool TUUEncoder::UUDecode(unsigned char* pbSrcData, int nSrcLen, unsigned char* pbDest, int* pnDestLen) // STUB: SHH 0x10108420 // Line counters, character and decode buffer occupy different VC8 stack slots.
{
	bool bSuccess = false;
	if (pbSrcData && pbDest && pnDestLen)
	{
		bSuccess = true;
		int nGroup = 0;
		int nLineWritten = 0;
		int nWritten = 0;
		int nSkipLine = 0;
		int nLineLength = 0;
		char szBuffer[4];

		while (nSrcLen > 0 && bSuccess)
		{
			if (*pbSrcData == '\r' || *pbSrcData == '\n')
			{
				nSkipLine = 0;
				++pbSrcData;
				--nSrcLen;
				nLineLength = 0;
			}
			else if (nSkipLine)
			{
				++pbSrcData;
				--nSrcLen;
			}
			else if ((static_cast<unsigned int>(nSrcLen) >= sizeof("begin") - 1
				&& StrNICmp(reinterpret_cast<const char*>(pbSrcData), "begin", sizeof("begin") - 1) == 0)
				|| (static_cast<unsigned int>(nSrcLen) >= sizeof("end") - 1
				&& StrNICmp(reinterpret_cast<const char*>(pbSrcData), "end", sizeof("end") - 1) == 0))
			{
				nSkipLine = 1;
			}
			else
			{
				nLineLength = *pbSrcData == '`' ? 0 : (*pbSrcData - ' ') & 0x3f;
				++pbSrcData;
				--nSrcLen;
				nGroup = 0;
				nLineWritten = 0;
				while (nLineWritten < nLineLength)
				{
					char c;
					if (nSrcLen > 0)
					{
						if (*pbSrcData == '\r' || *pbSrcData == '\n')
						{
							bSuccess = false;
							break;
						}
						c = *pbSrcData++;
						--nSrcLen;
					}
					else
					{
						c = ' ';
					}

					szBuffer[nGroup] = c == '`' ? 0 : (c - ' ') & 0x3f;
					++nGroup;
					if (nGroup == sizeof(szBuffer))
					{
						if (nLineWritten++ < nLineLength)
							*pbDest++ = ((szBuffer[0] & 0x3f) << 2) | ((szBuffer[1] & 0x3f) >> 4);
						if (nLineWritten++ < nLineLength)
							*pbDest++ = ((szBuffer[1] & 0x3f) << 4) | ((szBuffer[2] & 0x3f) >> 2);
						if (nLineWritten++ < nLineLength)
							*pbDest++ = ((szBuffer[2] & 0x3f) << 6) | (szBuffer[3] & 0x3f);
						nGroup = 0;
					}
				}
				nWritten += nLineLength;
			}
		}
		*pnDestLen = nWritten;
	}
	return bSuccess;
}
