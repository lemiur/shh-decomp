#include "InstanceManagerLog.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdTextReader.h"
#include "StdFileName.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"


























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
template TArray<TTrackScriptDef>::TArray();
// FUNCTION: SHH 0x103216f0 ??1?$TArray@UTTrackScriptDef@@@@UAE@XZ
template TArray<TTrackScriptDef>::~TArray();
// FUNCTION: SHH 0x10321800 ?OnHeapSwitch@?$TArray@UTTrackScriptDef@@@@UAEXXZ
template void TArray<TTrackScriptDef>::OnHeapSwitch();
// FUNCTION: SHH 0x10321840 ?OnHeapReset@?$TArray@UTTrackScriptDef@@@@UAEXXZ
template void TArray<TTrackScriptDef>::OnHeapReset();
// FUNCTION: SHH 0x10321920 ?Add@?$TArray@UTTrackScriptDef@@@@QAEHABUTTrackScriptDef@@@Z
template int TArray<TTrackScriptDef>::Add(TTrackScriptDef const&);
// FUNCTION: SHH 0x10321ad0 ?At@?$TArray@UTTrackScriptDef@@@@QAEAAUTTrackScriptDef@@H@Z
template TTrackScriptDef& TArray<TTrackScriptDef>::At(int);
// FUNCTION: SHH 0x10321bc0 ?Expand@?$TArray@UTTrackScriptDef@@@@AAEXH@Z
template void TArray<TTrackScriptDef>::Expand(int);
// FUNCTION: SHH 0x10321c60 ?MoveToNewBuffer@?$TArray@UTTrackScriptDef@@@@AAEXXZ
template void TArray<TTrackScriptDef>::MoveToNewBuffer();
// FUNCTION: SHH 0x10321d40 ?SetAllocLength@?$TArray@UTTrackScriptDef@@@@QAEXH@Z
template void TArray<TTrackScriptDef>::SetAllocLength(int);
// FUNCTION: SHH 0x10321f80 ?Allocate@?$TArray@UTTrackScriptDef@@@@CAPAUTTrackScriptDef@@H@Z
template TTrackScriptDef* TArray<TTrackScriptDef>::Allocate(int);
// FUNCTION: SHH 0x10321fd0 ?Erase@?$TArray@UTTrackScriptDef@@@@QAEXPAUTTrackScriptDef@@0@Z
template void TArray<TTrackScriptDef>::Erase(TTrackScriptDef*, TTrackScriptDef*);
