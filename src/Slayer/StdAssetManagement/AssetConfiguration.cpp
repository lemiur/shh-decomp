#include "AssetConfiguration.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdFileName.h"
#include "../Standard/StdSimple.h"
#include "../Standard/StdTextReader.h"
#include <stdio.h>

namespace PackageSystem
{
	// GLOBAL: SHH 0x11b7a188
	bool s_dIsMultiPlatformType[ASSET_TYPE_COUNT];
	// GLOBAL: SHH 0x118f3494
	bool s_isScanningPCPlatform;
	// GLOBAL: SHH 0x11b7a288
	int s_maxFilenameLength;
}




PackageSystem::TAssetConfiguration::TAssetConfiguration(PackageSystem::TTargetPlatform platform) // FUNCTION: SHH 0x10bccfe0
{
	MemSet(s_dIsMultiPlatformType, 0, sizeof(s_dIsMultiPlatformType));
	s_isScanningPCPlatform = platform == PLATFORM_PC;

	enum { MAX_CONSOLE_FILENAME = 42 };
	enum { MAX_PS3_FILENAME = 255 };
	switch (platform)
	{
	default:
		s_maxFilenameLength = MAX_CONSOLE_FILENAME;
		break;
	case PLATFORM_XENON:
		s_maxFilenameLength = MAX_CONSOLE_FILENAME;
		break;
	case PLATFORM_PS3:
		s_maxFilenameLength = MAX_PS3_FILENAME;
		break;
	}








}

PackageSystem::TAssetConfiguration::~TAssetConfiguration() // FUNCTION: SHH 0x10bcd080
{
}



bool PackageSystem::TAssetConfiguration::Read(const char* configFile) // STUB: SHH 0x10bcd0a0 // The text-reader setup and PC file-name temporary lifetimes still differ.
{
	TTextReaderParams params(" 	", "	\"", " 	", "#");
	TFileName filename(configFile, LOWERCASE);
	TTextReader reader(filename, params);
	printf("Reading configuration file: %s\n", configFile);

	if (reader.m_bInitialized && reader.m_dErrors.Length() == 0)
	{
		enum { TOKENS_PER_ENTRY = 6 };
		unsigned int nStrings = reader.nStrings;
		if ((nStrings / TOKENS_PER_ENTRY) * TOKENS_PER_ENTRY != nStrings)
		{
			printf("Configuration file error!\n");
			return false;
		}

		for (unsigned int i = 0; i < nStrings; i += TOKENS_PER_ENTRY)
		{
			if (reader.pBuffer[reader.dIndexArray[i + 3]] != '"' || reader.pBuffer[reader.dIndexArray[i + 5]] != '"')
			{
				printf("Configuration file error!  Entry: %d\n", i / TOKENS_PER_ENTRY);
				return false;
			}

			TEntry entry;
			entry.m_Type = AToI(reader.pBuffer + reader.dIndexArray[i + 1]);
			entry.m_Extension = reader.pBuffer + reader.dIndexArray[i];
			entry.m_Description = reader.pBuffer + reader.dIndexArray[i + 4];
			entry.m_Platforms = TString(reader.pBuffer + reader.dIndexArray[i + 2]);
			entry.m_Platforms.ToLower();
			m_ConfigEntries.Add(entry);
		}

		return true;
	}
	else
	{
		printf("There were errors in the text reader.\n");
		for (int i = 0; i < reader.m_dErrors.Length(); ++i)
			printf("	%s\n", reader.m_dErrors.At(i).GetBufPtr());
	}

	printf("Error reading %s!\n", configFile);
	return false;












}

bool PackageSystem::TAssetConfiguration::EnumerateEntries(const TTargetPlatform platform, TAssetTypeList& outList) // FUNCTION: SHH 0x10bcd440
{
	for (TEntryList::iterator it = m_ConfigEntries.Begin(); it != m_ConfigEntries.End(); ++it)
	{


		TEntry& entry = *it;
		if (StrStr(entry.m_Platforms.GetBufPtr(), GetPlatformString(platform)))
			outList.Add(entry);
		else
			s_dIsMultiPlatformType[entry.m_Type] = true;
	}

	return outList.Length() != 0;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10bcd620 ??0TEntry@TAssetConfiguration@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10bcd6a0 ??1TEntry@TAssetConfiguration@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10bcd720 ??1TAssetType@TAssetConfiguration@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10bcde90 ??_G?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10bcded0 ??0TEntry@TAssetConfiguration@PackageSystem@@QAE@ABU012@@Z
// FUNCTION: SHH 0x10bce670 ??_GTEntry@TAssetConfiguration@PackageSystem@@QAEPAXI@Z
// FUNCTION: SHH 0x10bceab0 ??4TEntry@TAssetConfiguration@PackageSystem@@QAEAAU012@ABU012@@Z
// FUNCTION: SHH 0x10bcd790 ??0?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@QAE@XZ
// STUB: SHH 0x10bcd810 ??1?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@UAE@XZ // The entry-array destructor has different inlined destruction temporaries.
// FUNCTION: SHH 0x10bcd930 ?OnHeapSwitch@?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10bcd970 ?OnHeapReset@?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@UAEXXZ // The entry-array heap reset has different inlined destruction temporaries.
// STUB: SHH 0x10bcda60 ?Add@?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@QAEHABUTEntry@TAssetConfiguration@PackageSystem@@@Z // Entry insertion still differs in its copy and exception cleanup.
// STUB: SHH 0x10bcdc20 ?Add@?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@QAEHABUTAssetType@TAssetConfiguration@PackageSystem@@@Z // Asset-type insertion expands different copy and growth paths.
// FUNCTION: SHH 0x10bcdf80 ?Expand@?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10bce020 ?MoveToNewBuffer@?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10bce0a0 ?Expand@?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10bce140 ?MoveToNewBuffer@?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@AAEXXZ
// STUB: SHH 0x10bce200 ?SetAllocLength@?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@QAEXH@Z // Entry-array resizing expands a different allocation and move sequence.
// STUB: SHH 0x10bce360 ?Allocate@?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@CAPAUTEntry@TAssetConfiguration@PackageSystem@@H@Z // Entry allocation uses a different raw-storage temporary.
// FUNCTION: SHH 0x10bce3b0 ??$UninitializedCopy@PAUTEntry@TAssetConfiguration@PackageSystem@@PAU123@@opt@@YAXPAUTEntry@TAssetConfiguration@PackageSystem@@00@Z
// STUB: SHH 0x10bce470 ?SetAllocLength@?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@QAEXH@Z // Asset-type array resizing expands a different allocation and move sequence.
// STUB: SHH 0x10bce620 ?Allocate@?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@CAPAUTAssetType@TAssetConfiguration@PackageSystem@@H@Z // Asset-type allocation uses a different raw-storage temporary.
// FUNCTION: SHH 0x10bce710 ?Erase@?$TArray@UTEntry@TAssetConfiguration@PackageSystem@@@@QAEXPAUTEntry@TAssetConfiguration@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bce820 ??$Move@PAUTEntry@TAssetConfiguration@PackageSystem@@PAU123@@opt@@YAXPAUTEntry@TAssetConfiguration@PackageSystem@@00@Z
// FUNCTION: SHH 0x10bce8f0 ?Erase@?$TArray@UTAssetType@TAssetConfiguration@PackageSystem@@@@QAEXPAUTAssetType@TAssetConfiguration@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bcea00 ??$Destroy@PAUTAssetType@TAssetConfiguration@PackageSystem@@@opt@@YAXPAUTAssetType@TAssetConfiguration@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bceb20 ??$MoveOpt@PAUTAssetType@TAssetConfiguration@PackageSystem@@PAU123@@detail@opt@@YAXPAUTAssetType@TAssetConfiguration@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10bcebe0 ??$placement_new@UTAssetType@TAssetConfiguration@PackageSystem@@U123@@@YAPAUTAssetType@TAssetConfiguration@PackageSystem@@PAXABU012@@Z
