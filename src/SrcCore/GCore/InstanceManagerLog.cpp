#include "InstanceManagerLog.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdTextReader.h"
#include "StdFileName.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"

























// Adds a class, its depth in the class tree and whether it was ever spawned to the array in pAppData.
bool TInstanceManagerLog::ScriptDefCallback(TScriptDef* pDef, int depth, void* pAppData) // FUNCTION: SHH 0x10320cf0
{
	TArray<TTrackScriptDef>* pDefinitions = static_cast<TArray<TTrackScriptDef>*>(pAppData);

	TTrackScriptDef def;
	def.pDef = pDef;
	def.depth = depth;
	def.usage = pDef->m_spawnCount != 0;
	pDefinitions->Add(def);

	return true;
}
// With logClassUsage set, lists the classes in ClassUsage.log, each with 1 if it was spawned and 0 if not.
void TInstanceManagerLog::Execute() // FUNCTION: SHH 0x10320d30
{
	if (!IStandard->base.pIF->pStaticParams->logClassUsage)
		return;

	int mapCount = 1;
	TArray<TTrackScriptDef> dLoaded;

	if (IStandard->base.pIF->pStaticParams->preserveBackBuffer && StdFile::Exists("ClassUsage.log", false))
	{
		TTextReaderParams params("", "'\"", " \t", "#");
		TTextReader reader(TFileName("ClassUsage.log", LOWERCASE), params);
		mapCount += TString(reader.GetString(0)).ToInt();

		unsigned int scan = 0;
		while (scan < reader.nStrings && StrCmp(reader.GetString(scan), "BEGINCOUNT") != 0)
			scan++;
		scan++;

		while (scan < reader.nStrings)
		{
			int count = TString(reader.GetString(scan++)).ToInt();
			if (scan == reader.nStrings)
				break;

			TScriptDef* pDef = TInstanceManager::FindScriptDef(reader.GetString(scan));
			if (pDef)
			{
				TTrackScriptDef def;
				def.pDef = pDef;
				def.depth = 0;
				def.usage = count;
				dLoaded.Add(def);
			}
		}
	}

	TArray<TTrackScriptDef> dList;
	TScriptDef::ForEachScriptDef(ScriptDefCallback, &dList, 0, 0);

	if (dLoaded.Length())
	{
		for (int i = 0; i < dLoaded.Length(); i++)
		{
			for (int j = 0; j < dList.Length(); j++)
			{
				if (dLoaded[i].pDef == dList[j].pDef)
				{
					dList[j].usage += dLoaded[i].usage;
					break;
				}
			}
		}
	}

	const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, "ClassUsage.log", false);
	if (StdFile::GetError(fileHandle))
		return;

	TString spacing("  ");
	int used = 0;
	for (int i = 0; i < dList.Length(); i++)
	{
		if (dList[i].usage)
			used++;
	}

	TString text("%2d loads transitioned", mapCount);
	StdFile::Serialize(fileHandle, text.Length(), (void*)*text);

	text.Set("%3d classes tracked (%d in use)", dList.Length(), used);
	StdFile::Serialize(fileHandle, text.Length(), (void*)*text);

	text.Set("");
	StdFile::Serialize(fileHandle, text.Length(), (void*)*text);

	text.Set("BEGINCOUNT");
	StdFile::Serialize(fileHandle, text.Length(), (void*)*text);

	for (int i = 0; i < dList.Length(); i++)
	{
		TString str("%2d ", dList[i].usage);
		for (int j = 0; j < dList[i].depth; j++)
			str.Append(spacing);
		str.Append(TString("%s", dList[i].pDef->m_szScript));
		StdFile::Serialize(fileHandle, str.Length(), (void*)*str);
	}

	StdFile::Close(fileHandle);
}








































































































// Compiler-generated in this object:
// FUNCTION: SHH 0x10321a90 ??_E?$TArray@UTTrackScriptDef@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10321670 ??0?$TArray@UTTrackScriptDef@@@@QAE@XZ

// FUNCTION: SHH 0x103216f0 ??1?$TArray@UTTrackScriptDef@@@@UAE@XZ

// FUNCTION: SHH 0x10321800 ?OnHeapSwitch@?$TArray@UTTrackScriptDef@@@@UAEXXZ

// FUNCTION: SHH 0x10321840 ?OnHeapReset@?$TArray@UTTrackScriptDef@@@@UAEXXZ

// FUNCTION: SHH 0x10321920 ?Add@?$TArray@UTTrackScriptDef@@@@QAEHABUTTrackScriptDef@@@Z

// FUNCTION: SHH 0x10321ad0 ?At@?$TArray@UTTrackScriptDef@@@@QAEAAUTTrackScriptDef@@H@Z

// FUNCTION: SHH 0x10321bc0 ?Expand@?$TArray@UTTrackScriptDef@@@@AAEXH@Z

// FUNCTION: SHH 0x10321c60 ?MoveToNewBuffer@?$TArray@UTTrackScriptDef@@@@AAEXXZ

// FUNCTION: SHH 0x10321d40 ?SetAllocLength@?$TArray@UTTrackScriptDef@@@@QAEXH@Z

// FUNCTION: SHH 0x10321f80 ?Allocate@?$TArray@UTTrackScriptDef@@@@CAPAUTTrackScriptDef@@H@Z

// FUNCTION: SHH 0x10321fd0 ?Erase@?$TArray@UTTrackScriptDef@@@@QAEXPAUTTrackScriptDef@@0@Z

