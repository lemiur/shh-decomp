#include "StdLoadFileParser.h"
#include "../Standard/StdTextReader.h"
#include "../Standard/StdFileName.h"
#include <exception>
TLoadFileParser::TLoadFileParser() // FUNCTION: SHH 0x10f3fb20
{
}
// Nothing to release.
TLoadFileParser::~TLoadFileParser() // FUNCTION: SHH 0x10f3fb40
{
}
// Reads a load list and reports its entries to OnResource(); throws if the closing ENDING line is missing.
void TLoadFileParser::Parse(const TString& name) // FUNCTION: SHH 0x10f3fb60
{

	TTextReaderParams params(" ", "'\"", " \t", "#");

	params.bReturnDelimiters = params.bReturnSeparators = false;

	TTextReader reader(TFileName(name, LOWERCASE), params);
	bool terminated = false;

	for (unsigned int line = 0; line < reader.nLines; line++)
	{
		if (reader.dLine[line].indexStringCount >= 1)
		{

			const char* pGet[256];
			MemSet(pGet, 0, sizeof(pGet));
			pGet[0] = reader.GetString(reader.dLine[line].indexFirstString);

			if (!StrCmp(pGet[0], "ENDING"))
			{
				terminated = true;
				break;
			}
			if (!StrCmp(pGet[0], "CREATING"))
				continue;
			if (!StrCmp(pGet[0], "MEMORYIMAGES"))
			{
				OnMemoryImages();
				continue;
			}

			bool suspended = false;
			unsigned int index = TString(pGet[0]).ToInt();
			unsigned int type;

			if (reader.dLine[line].indexStringCount > 256)
				reader.dLine[line].indexStringCount = 256;
			for (unsigned int token = 1; token < reader.dLine[line].indexStringCount; token++)
				pGet[token] = reader.GetString(reader.dLine[line].indexFirstString + token);

			unsigned int nToken = 1;
			TString extension;
			int nSegment = -1;
			const char* pCompare; // Original quirk (R36): uninitialized if no '(' token is found.
			while (nToken < reader.dLine[line].indexStringCount)
			{
				if (*pGet[nToken] == '(')
				{
					type = TString(pGet[nToken + 1]).ToInt();
					extension = TString(pGet[nToken + 2]);
					pCompare = pGet[nToken + 3];
					break;
				}
				if (!StrCmp(pGet[nToken], "SUSPENDED"))
					suspended = true;
				else if (!StrNCmp(pGet[nToken], "Seg[", 4) && nToken + 2 < reader.dLine[line].indexStringCount)
				{
					nSegment = AToI(pGet[nToken + 1]);
					nToken++;
				}
				nToken++;
			}

			if (!pCompare)
				throw TString("File '%s', line %d, couldn't find valid compare string", *name, line);
			OnResource(pCompare, *extension, nSegment, type, suspended);
		}
	}
	if (!terminated)
		throw TString("Resource file '%s' doesn't appear to be terminated!", *name);








}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f401c0 ??_GTLoadFileParser@@UAEPAXI@Z
