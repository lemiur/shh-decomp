#include "StdLoadFileParser.h"
#include "../Standard/StdTextReader.h"
#include "../Standard/StdFileName.h"

TLoadFileParser::TLoadFileParser() // FUNCTION: SHH 0x10f3fb20
{
}

TLoadFileParser::~TLoadFileParser() // FUNCTION: SHH 0x10f3fb40
{
}

void TLoadFileParser::Parse(const TString& name) // STUB: SHH 0x10f3fb60 // Open. The token loop and exception exits still diverge from the retail control flow.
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
			unsigned int type = TString(pGet[0]).ToInt();

			if (reader.dLine[line].indexStringCount > 256)
				reader.dLine[line].indexStringCount = 256;
			for (unsigned int token = 1; token < reader.dLine[line].indexStringCount; token++)
				pGet[token] = reader.GetString(reader.dLine[line].indexFirstString + token);

			unsigned int token = 1;
			TString extension;
			int segment = -1;
			const char* pCompare = 0;
			while (token < reader.dLine[line].indexStringCount)
			{
				if (*pGet[token] == '(')
				{
					type = TString(pGet[token + 1]).ToInt();
					extension = TString(pGet[token + 2]);
					pCompare = pGet[token + 3];
					break;
				}
				else if (!StrCmp(pGet[token], "SUSPENDED"))
					suspended = true;
				else if (!StrNCmp(pGet[token], "Seg[", 4) && token + 2 < reader.dLine[line].indexStringCount)
				{
					segment = AToI(pGet[token + 1]);
					token++;
				}
				token++;
			}

			if (!pCompare)
				throw TString("File '%s', line %d, couldn't find valid compare string", *name, line);
			OnResource(pCompare, *extension, segment, type, suspended);
		}
	}
	if (!terminated)
		throw TString("Resource file '%s' doesn't appear to be terminated!", *name);









}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f401c0 ??_GTLoadFileParser@@UAEPAXI@Z
