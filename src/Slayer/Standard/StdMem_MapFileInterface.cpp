// StdMem_MapFileInterface.cpp -- resolve stack addresses against a linker map.
#include "StdMem_CallstackHelper.h"
#include "StdAssert.h"
#include "StdMem_Helper.h"
#include "StdMem_Track.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>

// GLOBAL: SHH 0x11a72490
TStdMem_MapFileInterface::TStackEntry* TStdMem_MapFileInterface::m_pEntryHead;
// GLOBAL: SHH 0x11a72494
TStdMem_MapFileInterface::TStackEntry* TStdMem_MapFileInterface::m_pEntryTail = 0;
// GLOBAL: SHH 0x11a72498
bool TStdMem_MapFileInterface::m_bMapFileRead = false;
// GLOBAL: SHH 0x11a7249c
unsigned int TStdMem_MapFileInterface::m_nNumEntries = 0;
// GLOBAL: SHH 0x11a724a0
unsigned int TStdMem_MapFileInterface::m_preferredLoadAddress = 0;

// Bytes read by the Win32 map-file reader.
int s_dummy; // GLOBAL: SHH 0x11a7248c























// Reads the public symbols of a linker map file. Without addresses it keeps all of them in a list. With
// addresses it keeps no list, but stores for each address the function that contains it in pDestEntries;
// m_addressOffset is then the distance to the start of the next function.
void TStdMem_MapFileInterface::ProcessMapFile(const char* szMapFile, unsigned int* pForAddresses, unsigned int nNumAddress, TStackEntry* pDestEntries) // FUNCTION: SHH 0x10103780
{
	TStackEntry* pEntry = m_pEntryHead;
	while (pEntry)
	{
		TStackEntry* pNext = pEntry->m_pNext;
		delete pEntry;
		pEntry = pNext;
	}

	if (pForAddresses)
	{
		if (!nNumAddress)
		{
			ASSERTMSG(0, "Provided an address array but no count!");
			return;
		}

		if (!pDestEntries)
		{
			ASSERTMSG(0, "Provided an address array but no destination entries!");
			return;
		}
	}

	m_pEntryHead = 0;
	m_pEntryTail = 0;
	m_bMapFileRead = false;
	m_nNumEntries = 0;
	m_preferredLoadAddress = 0;

	TStackEntry previousEntry;
	TStackEntry currentEntry;
	const unsigned int nBufferSize = 1024;
	char szTempBuffer[nBufferSize + 1] = { 0 };
	char szLineBuffer[nBufferSize + 1] = { 0 };
	unsigned int nPosInLine = 0;
	// NOTE: The original initializes this index but scans addresses with a loop-local index.
	unsigned int nInputAddrIndex = 0;
	bool bStopParsing = false;
	unsigned int n = 0;

	HANDLE hMapFile = CreateFileA(szMapFile, GENERIC_READ, 0, 0, OPEN_EXISTING, 0, 0);
	if (hMapFile && hMapFile != INVALID_HANDLE_VALUE)
	{
		unsigned int nLength = 0;
		nLength = GetFileSize(hMapFile, reinterpret_cast<DWORD*>(&nLength));
		unsigned int nTotalRead = 0;
		while (nTotalRead < nLength && !bStopParsing)
		{
			unsigned int nReadThisTime = 0;
			if (nTotalRead + nBufferSize < nLength)
			{
				nReadThisTime = nBufferSize;
				ReadFile(hMapFile, szTempBuffer, nBufferSize, reinterpret_cast<DWORD*>(&s_dummy), 0);
				nTotalRead += nBufferSize;
				szTempBuffer[nBufferSize] = '\0';
			}
			else
			{
				nReadThisTime = nLength - nTotalRead;
				ReadFile(hMapFile, szTempBuffer, nReadThisTime, reinterpret_cast<DWORD*>(&s_dummy), 0);
				szTempBuffer[nReadThisTime] = '\0';
				nTotalRead = nLength;
			}

			for (unsigned int i = 0; i < nReadThisTime; ++i)
			{
				bool bProcLine = false;
				unsigned int nProcLineLen = 0;
				char c = szTempBuffer[i];
				if (c == '\r')
				{
					continue;
				}
				if (c == '\n')
				{
					if (nPosInLine > 0)
					{
						szLineBuffer[nPosInLine] = '\0';
						bProcLine = true;
						nProcLineLen = nPosInLine;
						nPosInLine = 0;
					}
				}
				else
				{
					szLineBuffer[nPosInLine++] = c;
					if (nPosInLine >= nBufferSize)
					{











						ASSERTMSG(0, "Hit maximum line length!");
						szLineBuffer[nBufferSize] = '\0';
						bProcLine = true;
						nProcLineLen = nBufferSize;
						nPosInLine = 0;
					}
				}

				if (bProcLine)
				{
					++n;
					if (StrNCmp(szLineBuffer, " Static symbols", sizeof(" Static symbols") - 1) == 0)
					{
						bStopParsing = true;
						break;
					}
					if (ProcessLine(szLineBuffer, nProcLineLen, currentEntry))
					{
						if (pDestEntries)
						{
							for (unsigned int i = 0; i < nNumAddress; ++i)
							{
								unsigned int addrWeCareAbout = pForAddresses[i];
								unsigned int prevAddr = previousEntry.m_functionAddress;
								unsigned int currentAddr = currentEntry.m_functionAddress;
								if (currentAddr >= addrWeCareAbout && prevAddr <= addrWeCareAbout)
								{
									pDestEntries[i] = previousEntry;
									pDestEntries[i].m_addressOffset = currentAddr - addrWeCareAbout;
								}
							}
						}
						else
						{
							TStackEntry* pNewEntry = new TStackEntry;
							*pNewEntry = currentEntry;
							pNewEntry->m_pNext = 0;
							if (m_pEntryTail)
							{
								m_pEntryTail->m_pNext = pNewEntry;
							}
							else
							{
								m_pEntryHead = pNewEntry;
							}
							m_pEntryTail = pNewEntry;
							++m_nNumEntries;
						}
						previousEntry = currentEntry;
					}
					bProcLine = false;
					nProcLineLen = 0;
				}
			}
		}

		m_bMapFileRead = true;
		CloseHandle(hMapFile);
		hMapFile = 0;
	}
}













// Returns true if the character is a hexadecimal digit, in upper or lower case.
bool IsHex(char c) // FUNCTION: SHH 0x10103f00
{
	if ((c >= '0' && c <= '9')
		|| (c >= 'a' && c <= 'f')
		|| (c >= 'A' && c <= 'F'))
	{
		return true;
	}
	return false;
}

// Reads one line of a map file. Returns true if it describes a symbol, and then fills in its address, module
// and readable name. Also picks up the preferred load address.
bool TStdMem_MapFileInterface::ProcessLine(const char* szLine, unsigned int nLineLen, TStackEntry& entry) // FUNCTION: SHH 0x10103f50
{
	if (nLineLen == 0)
	{
		return false;
	}
	if (StrStr(szLine, " Preferred load address is"))
	{
		sscanf(szLine, " Preferred load address is %8x", &m_preferredLoadAddress);
		return false;
	}

	const unsigned int nMaxColSize = 1024;
	char szCols[4][nMaxColSize + 1];
	unsigned int nColChar = 0;
	unsigned int nColumn = 0;
	// NOTE: These parser state flags are recorded in Slayer_d.pdb; both are initialized and unused in retail.
	bool bReadingFuncName = true;
	unsigned int nTypePos = 0;
	bool bDoneReadingName = false;
	bool bLastCharWasSpecial = false;
	unsigned int iChar;
	for (iChar = 0; iChar < nLineLen; ++iChar)
	{
		char c = szLine[iChar];
		if (c == '\n')
		{
			return false;
		}
		else if ((c == ' ' || c == '\t') && (nColumn < 3 || nColChar == 0))
		{
			if (nColChar == 0)
			{
				continue;
			}
			else
			{
				szCols[nColumn++][nColChar] = '\0';
				nColChar = 0;
				if (nColumn == 4)
				{
					break;
				}
				continue;
			}
		}

		switch (nColumn)
		{
		case 0:
			szCols[nColumn][nColChar++] = c;
			break;
		case 1:
			if (nColChar == 0)
			{
				bDoneReadingName = false;
			}
			if (bDoneReadingName)
			{
				continue;
			}
			if (bLastCharWasSpecial && (c == '0' || c == 'Q' || c == 'A' || c == 'U'
				|| c == 'Z' || c == 'X' || c == 'P' || c == 'H' || c == 'B'))
			{
				continue;
			}
			else if (c == '?' || c == '$' || c == '@')
			{
				if (c == '@' && szLine[iChar + 1] == '@')
				{
					bDoneReadingName = true;
				}
				if (bLastCharWasSpecial || nColChar == 0)
				{
					continue;
				}
				else
				{
					szCols[nColumn][nColChar++] = '@';
				}
				bLastCharWasSpecial = true;
				break;
			}
			else
			{
				bLastCharWasSpecial = false;
			}
			szCols[nColumn][nColChar++] = c;
			break;
		case 2:





























































































			if (IsHex(c))
			{
				szCols[nColumn][nColChar++] = c;
			}
			break;
		case 3:
			if (c == 'f' && szLine[iChar + 1] == ' '
				&& (szLine[iChar + 2] == ' ' || szLine[iChar + 2] == 'i') && szLine[iChar + 3] == ' ')
			{
				iChar += 3;
				continue;
			}
			if (nColChar < sizeof(entry.m_moduleName))
			{
				szCols[nColumn][nColChar++] = c;
			}
			else
			{
				szCols[nColumn][sizeof(entry.m_moduleName) - 1] = '\0';
			}
			break;
		}

		if (nColChar >= nMaxColSize)
		{
			ASSERTMSG(0, "Column is too long!");
			szCols[nColumn++][nMaxColSize] = '\0';
			nColChar = 0;
			if (nColumn == 4)
			{
				break;
			}
		}
	}

	if (iChar == nLineLen)
	{
		szCols[nColumn++][nColChar] = '\0';
	}
	if (nColumn == 4)
	{
		if (!StrStr(szCols[0], ":"))
		{
			return false;
		}
		if (StrLen(szCols[2]) != 8)
		{
			return false;
		}

		TStackEntry* pEntry = &entry;
		sscanf(szCols[2], "%8x", &pEntry->m_functionAddress);
		static unsigned int nDebugAddr = 0;
		if (pEntry->m_functionAddress == nDebugAddr)
		{
			int _i = 1; // Original debug breakpoint hook recorded in Slayer_d.pdb (R36).
		}
		if (StrLen(szCols[1]) > 0)
		{
			StrNCpy(pEntry->m_functionName, szCols[1], sizeof(pEntry->m_functionName) - 1);
		}
		if (StrLen(szCols[3]) > 0)
		{
			StrNCpy(pEntry->m_moduleName, szCols[3], sizeof(pEntry->m_moduleName) - 1);
		}
		return true;
	}
	return false;
}


















































































































// Finds the function and module of each address in the map file and stores them in pDestEntries. An address
// past the last symbol leaves its entry unchanged; one below the first symbol gets an empty name.
void TStdMem_MapFileInterface::GetCallstackInfoForAddresses(const char* szMapFile, unsigned int* pAddresses, unsigned int nNumAddresses, TStackEntry* pDestEntries) // FUNCTION: SHH 0x10104570
{
	ProcessMapFile(szMapFile, pAddresses, nNumAddresses, pDestEntries);
}
