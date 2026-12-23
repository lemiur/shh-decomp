// StdMapSequencer.cpp -- map sequence parsing and navigation.
// flags: /O2 /Ob2
#include "StdMapSequencer.h"
#include "../Standard/StdTextReader.h"
#include "StdDynArray.hpp"
#include "../Standard/StdAssert.h"













// Returns true for the keywords that start a new entry in the map list: Exec, Special and Shell, in any case.
static bool IsNewItem(const char* pBuffer) // FUNCTION: SHH 0x10f40230 static IsNewItem
{
	return StrICmp(pBuffer, "Exec") == 0 || StrICmp(pBuffer, "Special") == 0 || StrICmp(pBuffer, "Shell") == 0;
}
// Reads the mission list: one entry for each Exec, Special or Shell item, up to 100.
TMapSequencer::TMapSequencer(TTextReader* pData) // FUNCTION: SHH 0x10f41280
{


	curMapIdx = -1;
	scanIdx = 0;
	done = false;
	pReader = pData;
	hasMapName = false;
	TArray<TEntry> reserveList;
	reserveList.Reserve(100);
	int idx = 0;
	do
	{
		const char* pBuffer = Next();
		if (IsNewItem(pBuffer))
		{
			ASSERT(idx < 100);

			TEntry entry;

			entry.standard = false;
			entry.shell = false;
			entry.special = false;
			if (StrICmp(pBuffer, "Special") == 0)
				entry.special = true;
			else if (StrICmp(pBuffer, "Shell") == 0)
				entry.shell = true;
			else
				entry.standard = true;

			entry.spawnIndex = TString(Next()).ToInt();
			entry.meshIndex = TString(Next()).ToInt();
			if (done)
				break;
			entry.description = TIDString(Next());

			entry.objective = TString(const_cast<char*>("%s"), Next());

			entry.mapName = TString(const_cast<char*>("%s"), Next());


			if (!done)
			{
				pBuffer = Next();
				if (IsNewItem(pBuffer))
				{
					UnNext();
				}
				else
				{
					entry.mapParams = TString(const_cast<char*>("%s"), pBuffer);
				}
			}

			reserveList.Add(entry);
			++idx;
		}
	} while (!done);



	dEntry.Reserve(reserveList.Length());
	dEntry.Add(reserveList);
	reserveList.Reset();
}
// Nothing to release beyond the entries; the text reader belongs to the caller.
TMapSequencer::~TMapSequencer() // FUNCTION: SHH 0x10f41060
{
}
int TMapSequencer::GetIndexOfCurrentMap() // FUNCTION: SHH 0x10f40380
{
	return curMapIdx;
}
// Returns the index of a map by name, searching from the first standard entry on, or -1 when it is not there.
int TMapSequencer::GetIndexOfMap(const TString& mapToFind) // FUNCTION: SHH 0x10f40c20
{

	int i = GetIndexOfFirstMap();
	int length = dEntry.Length();
	for (; i < length; ++i)
	{
		if (EqualsI(mapToFind, dEntry[i].mapName))
			return i;
	}

	return -1;

}
// Makes the entry for a map and spawn point (-1: any) current. Returns false, with none current, if missing.
bool TMapSequencer::SetCurrentMap(const TString& name, int spawnIndex) // FUNCTION: SHH 0x10f40910
{
	curMapIdx = -1;
	hasMapName = name.Length() != 0;

	for (int i = 0; i < dEntry.Length(); ++i)
	{
		TEntry& entry = dEntry[i];
		if ((spawnIndex == -1 || entry.spawnIndex == spawnIndex) && EqualsI(entry.mapName, name))
		{
			curMapIdx = i;
			return true;
		}
	}
	return false;
}
int TMapSequencer::GetIndexOfFirstMap() // FUNCTION: SHH 0x10f409a0
{
	for (int i = 0; i < dEntry.Length(); ++i)
		if (dEntry[i].standard)
			return i;
	return -1;
}
bool TMapSequencer::InShellMode() // FUNCTION: SHH 0x10f409e0
{
	if (!dEntry.Length())
		return true;
	if (curMapIdx != -1 && dEntry[curMapIdx].shell)
		return true;
	if (!hasMapName)
		return true;
	return false;
}
int TMapSequencer::IndexNext(bool debugNextmap) // FUNCTION: SHH 0x10f40a20
{
	for (int i = curMapIdx + 1; i < dEntry.Length(); ++i)
	{
		if (dEntry[i].standard || (dEntry[i].special && debugNextmap))
			return i;
	}
	return -1;
}
// Returns the next string of the map list and notes when it was the last one.
const char* TMapSequencer::Next() // FUNCTION: SHH 0x10f40390
{
	ASSERT(!done);
	const char* pBuffer = pReader->GetString(scanIdx++);
	done = scanIdx == pReader->nStrings;
	return pBuffer;
}
void TMapSequencer::UnNext() // FUNCTION: SHH 0x10f40400
{
	ASSERT(scanIdx && !done);
	--scanIdx;
}






// Compiler-generated in this object:
// FUNCTION: SHH 0x10f40280 ??0TEntry@TMapSequencer@@QAE@XZ
// FUNCTION: SHH 0x10f40300 ??1TEntry@TMapSequencer@@QAE@XZ
// FUNCTION: SHH 0x10f404b0 ??0TEntry@TMapSequencer@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f40600 ??4TEntry@TMapSequencer@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10f40670 ??_GTEntry@TMapSequencer@@QAEPAXI@Z
// FUNCTION: SHH 0x10f40e50 ??_E?$TArray@UTEntry@TMapSequencer@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10f40450 ??0?$TArray@UTEntry@TMapSequencer@@@@QAE@XZ
// FUNCTION: SHH 0x10f40480 ?OnHeapSwitch@?$TArray@UTEntry@TMapSequencer@@@@UAEXXZ
// FUNCTION: SHH 0x10f404a0 ?Length@?$TArray@UTEntry@TMapSequencer@@@@QBEHXZ
// FUNCTION: SHH 0x10f40570 ?IsPtrType@?$type_utils@UTEntry@TMapSequencer@@@@SA_NXZ
// FUNCTION: SHH 0x10f40580 ?IsInGlobalHeap@?$type_utils@UTEntry@TMapSequencer@@@@SA_NABUTEntry@TMapSequencer@@@Z
// FUNCTION: SHH 0x10f40590 ?Begin@?$TArray@UTEntry@TMapSequencer@@@@QAEPAUTEntry@TMapSequencer@@XZ
// FUNCTION: SHH 0x10f405a0 ?Begin@?$TArray@UTEntry@TMapSequencer@@@@QBEPBUTEntry@TMapSequencer@@XZ
// FUNCTION: SHH 0x10f405b0 ?End@?$TArray@UTEntry@TMapSequencer@@@@QAEPAUTEntry@TMapSequencer@@XZ
// FUNCTION: SHH 0x10f405c0 ?End@?$TArray@UTEntry@TMapSequencer@@@@QBEPBUTEntry@TMapSequencer@@XZ
// FUNCTION: SHH 0x10f405d0 ?Allocate@?$TArray@UTEntry@TMapSequencer@@@@CAPAUTEntry@TMapSequencer@@H@Z
// FUNCTION: SHH 0x10f406a0 ??$placement_new@UTEntry@TMapSequencer@@U12@@@YAPAUTEntry@TMapSequencer@@PAXABU01@@Z
// FUNCTION: SHH 0x10f406f0 ??A?$TArray@UTEntry@TMapSequencer@@@@QAEAAUTEntry@TMapSequencer@@H@Z
// FUNCTION: SHH 0x10f40700 ??$DestroyOpt@PAUTEntry@TMapSequencer@@@detail@opt@@YAXPAUTEntry@TMapSequencer@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f407b0 ??$UninitializedCopyOpt@PAUTEntry@TMapSequencer@@PAU12@@detail@opt@@YAXPAUTEntry@TMapSequencer@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f40840 ??$MoveOpt@PAUTEntry@TMapSequencer@@PAU12@@detail@opt@@YAXPAUTEntry@TMapSequencer@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f40a80 ??$Destroy@PAUTEntry@TMapSequencer@@@opt@@YAXPAUTEntry@TMapSequencer@@0@Z
// FUNCTION: SHH 0x10f40ab0 ?Erase@?$TArray@UTEntry@TMapSequencer@@@@QAEXPAUTEntry@TMapSequencer@@0@Z
// FUNCTION: SHH 0x10f40bc0 ??$UninitializedCopy@PAUTEntry@TMapSequencer@@PAU12@@opt@@YAXPAUTEntry@TMapSequencer@@00@Z
// FUNCTION: SHH 0x10f40bf0 ??$Move@PAUTEntry@TMapSequencer@@PAU12@@opt@@YAXPAUTEntry@TMapSequencer@@00@Z
// FUNCTION: SHH 0x10f40cb0 ??1?$TArray@UTEntry@TMapSequencer@@@@UAE@XZ
// FUNCTION: SHH 0x10f40d70 ?Reset@?$TArray@UTEntry@TMapSequencer@@@@QAEXXZ
// FUNCTION: SHH 0x10f40de0 ?OnHeapReset@?$TArray@UTEntry@TMapSequencer@@@@UAEXXZ
// FUNCTION: SHH 0x10f40e80 ?SetAllocLength@?$TArray@UTEntry@TMapSequencer@@@@QAEXH@Z
// FUNCTION: SHH 0x10f40f80 ?Expand@?$TArray@UTEntry@TMapSequencer@@@@AAEXH@Z
// FUNCTION: SHH 0x10f40ff0 ?MoveToNewBuffer@?$TArray@UTEntry@TMapSequencer@@@@AAEXXZ
// FUNCTION: SHH 0x10f41070 ?Reserve@?$TArray@UTEntry@TMapSequencer@@@@QAEXH@Z
// FUNCTION: SHH 0x10f41090 ?Add@?$TArray@UTEntry@TMapSequencer@@@@QAEHABUTEntry@TMapSequencer@@@Z
// FUNCTION: SHH 0x10f411f0 ??$Add@PBUTEntry@TMapSequencer@@@?$TArray@UTEntry@TMapSequencer@@@@QAEXPBUTEntry@TMapSequencer@@0@Z
// FUNCTION: SHH 0x10f41220 ?Add@?$TArray@UTEntry@TMapSequencer@@@@QAEXABU1@@Z
