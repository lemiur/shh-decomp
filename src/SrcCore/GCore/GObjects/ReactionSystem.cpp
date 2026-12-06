#include "ReactionSystem.h"
#include "StdDynArray.hpp"
#include "StdStringTable.h"
#include "csvtable.h"
#include "GO.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "StdColor.h"
#include <stdio.h>
typedef short Sshort;
typedef unsigned char Byte;

// GLOBAL: SHH 0x11a9fe68
static char g_szBuffer[1024];
// GLOBAL: SHH 0x11aa0268
static TReactionTable* g_pReactionTableList;









































































































TReactionTable::TReactionTable() // FUNCTION: SHH 0x10704ad0
{
	m_pTableData = 0;
	pLockInfo = 0;
}


TReactionTable::~TReactionTable() // STUB: SHH 0x10704b70
{
	if (m_pTableData)
	{
		Mem_Free(m_pTableData);
		m_pTableData = 0;
	}
	if (pLockInfo)
	{
		delete pLockInfo;
		pLockInfo = 0;
	}
}


void TReactionTable::InitAfterLoad() // STUB: SHH 0x10704c80
{
	dSound.Clear();
	int i = 0;
	if (StrLen(Get_SoundString(0)) == 0)
	{
		i = 1;
		dSound.Add(TString(""));
	}
	for (; i < count_sound; ++i)
		dSound.Add(TString(Get_SoundString(i)));
}

































































































































































































































































































































































































































































































































































short TReactionTable::Find_StringIndex(const TString& compare) const // FUNCTION: SHH 0x10706ef0
{
	const char* pCompare = compare.GetBufPtr();
	short l = 1;
	short r = (short)count_string - 1;
	if (r < l)
		return 0;



	ASSERT(( m_pTableData + m_TableDataSize ) > ( m_pTableData + offset_string + count_string * sizeof(Sshort) ));
	short* dSort = (short*)(m_pTableData + offset_string + count_string * sizeof(Sshort));
	for (;;)
	{

		ASSERT(l <= r);
		short m = (short)((l + r) >> 1);


		ASSERT(( m_pTableData + m_TableDataSize ) > (Byte*)( dSort + m ));
		const char* pStr = Get_String(dSort[m]);
		int cmp = StrICmp(pStr, pCompare);
		if (cmp == 0)
			return dSort[m];
		if (l == r)
			return 0;
		if (cmp > 0)
			r = m;
		else
		{
			if (l == m)
				l++;
			else
				l = m;
		}
	}
}

bool TReactionTable::ReCache(const char* baseFilename) // STUB: SHH 0x107070c0 // blocked on EqualsI(const TString&, const char*) overload and IStandard->base.pIF->Res() temp
{
	TReactionTable* pTable = NULL;
	for (TReactionTable* pScan = g_pReactionTableList; pScan; pScan = pScan->pNext)
	{
		if (EqualsI(pScan->pLockInfo->lockName.GetBufPtr(), baseFilename))
		{
			pTable = pScan;
			break;
		}
	}
	if (!pTable)
		return false;

	char fullPath[256];
	StrCpy(fullPath, "Meshes\\Chars\\Common\\");
	StrCat(fullPath, baseFilename);
	StrCat(fullPath, ".csv");

	if (!IStandard->base.pIF->Res()->QueryResourceExists(fullPath, RESOURCETYPE_CSVFILE))
	{
		sprintf(g_szBuffer, "Couldn't open character table file '%s'", fullPath);
		Abort(g_szBuffer);
		TGO::UIMessage(g_szBuffer, false, 5.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return false;
	}

	IStandard->base.pIF->Res()->BeginDebugLock();
	TReactionTable* pData = LoadReactions(fullPath, pTable->tableType);
	IStandard->base.pIF->Res()->EndDebugLock();
	if (!pData)
		return false;

	delete[] pTable->m_pTableData;
	pTable->m_TableDataSize = pData->m_TableDataSize;
	pTable->m_pTableData = pData->m_pTableData;
	pTable->m_reactionRules = pData->m_reactionRules;
	pTable->m_reactionSubtables = pData->m_reactionSubtables;
	pTable->tbl_defaultReaction = pData->tbl_defaultReaction;
	for (int i = 0; i < 64; i++)
		pTable->dtbl_classes[i] = pData->dtbl_classes[i];
	pTable->count_string = pData->count_string;
	pTable->count_sound = pData->count_sound;
	pTable->offset_string = pData->offset_string;
	pTable->offset_sound = pData->offset_sound;
	pData->m_pTableData = NULL;
	delete pData;
	return true;
}

TReactionTable* TReactionTable::Cache(const char* baseFilename, int tableType) // STUB: SHH 0x10707530 // 886/886 (98.4%): retail saves IStandard->base.pIF in temp before loading pRes.
{
	if (!baseFilename)
		return NULL;
	char szFilename[256];
	StrCpy(szFilename, "Meshes\\Chars\\Common\\");
	StrCat(szFilename, baseFilename);
	StrCat(szFilename, ".csv");

	for (TReactionTable* pTable = g_pReactionTableList; pTable; pTable = pTable->pNext)
	{
		if (EqualsI(pTable->pLockInfo->lockName.GetBufPtr(), baseFilename))
		{
			pTable->pLockInfo->lockCount++;
			return pTable;
		}
	}

	if (!IStandard->base.pIF->Res()->QueryResourceExists(szFilename, RESOURCETYPE_CSVFILE))
	{
		sprintf(g_szBuffer, "Couldn't open character table file '%s'", szFilename);
		Abort(g_szBuffer);
		TGO::UIMessage(g_szBuffer, false, 5.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return NULL;
	}

	TReactionTable* pTable = LoadReactions(szFilename, tableType);
	if (!pTable)
		return NULL;

	pTable->pLockInfo = new TTableLockInfo;
	pTable->pLockInfo->lockCount = 1;
	pTable->pLockInfo->lockName = baseFilename;

	if (g_pReactionTableList)
		g_pReactionTableList->pPrev = pTable;
	pTable->pNext = g_pReactionTableList;
	pTable->pPrev = NULL;
	g_pReactionTableList = pTable;
	return pTable;
}

void TReactionTable::Uncache(TReactionTable* pTable, bool bDeleteIfNoRefs) // FUNCTION: SHH 0x107078b0
{
	if (!pTable)
		return;
	if (pTable->pLockInfo->lockCount)
		pTable->pLockInfo->lockCount--;
	if (bDeleteIfNoRefs && pTable->pLockInfo->lockCount == 0)
	{
		if (pTable->pPrev)
			pTable->pPrev->pNext = pTable->pNext;
		else
			g_pReactionTableList = pTable->pNext;
		if (pTable->pNext)
			pTable->pNext->pPrev = pTable->pPrev;
		delete pTable;
	}
}

void TReactionTable::GetSoundEntry(TSubtable_Rule* pRule, TReactionRule& rule, const TString& baseFileName, TCSVTable& csv, TCSVStringTable& soundTable) // FUNCTION: SHH 0x10707990
{
	if (StrICmp(*pRule->sound, "None") == 0)
		rule.tbl_sound = (unsigned short)-1;
	else if (StrICmp(*pRule->sound, "NULL") == 0)
		rule.tbl_sound = (unsigned short)-1;
	else if (pRule->sound.Length())
		rule.tbl_sound = soundTable.Insert(pRule->sound, true);
	rule.tbl_soundVolume = (unsigned short)(pRule->soundVolume * 65535.0);
	rule.tbl_pitch = pRule->pitch;
	rule.tbl_pitchVariation = pRule->pitchVariation;
}

int TReactionTable::Constrain(int value, int min, int max, const char* desc) // FUNCTION: SHH 0x1070cb80
{
	if (value >= min && value <= max)
		return value;
	else if (value == 0x600df00d)
		return value;
	sprintf(g_szBuffer, "%s must be between %d and %d: you entered %d", desc, min, max, value);
	TGO::UIMessage(g_szBuffer, true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
	if (value < min)
		return min;
	return max;
}

reaction::TStringArray::TStringArray() : pStrTable(0) // FUNCTION: SHH 0x1070f3d0
{
}


reaction::TStringArray::~TStringArray() // FUNCTION: SHH 0x1070f400
{
	delete pStrTable;
}

void reaction::TStringArray::InitializeFromDelimitedData(const char* pInput, char* delimiter) // FUNCTION: SHH 0x1070f490
{
	pStrTable = new TStrTable(StrLen(pInput) + 1, 64);
	int nString = TOpCharArray::GetDelimited_Count(pInput, delimiter);
	dEntry.SetLength(nString, NULL);
	const char* pDelimitScan = pInput;
	char buffer[256];
	for (int i = 0; i < nString; i++)
	{
		TOpCharArray::GetDelimited_Value(buffer, pDelimitScan, delimiter, 256);
		unsigned short idx = pStrTable->Insert(buffer, false);
		dEntry.At(i) = (*pStrTable)[idx];
	}
}

inline void reaction::TStringArray::MustOwnData() // FUNCTION: SHH 0x1070f7d0
{
	if (pStrTable)
		return;
	int nBytes = 0;
	for (int i = 0; i < dEntry.Length(); i++)
	{
		nBytes += StrLen(dEntry[i]) + 1;
	}
	pStrTable = new TStrTable(nBytes, 64);
	for (int i = 0; i < dEntry.Length(); i++)
	{
		unsigned short idx = pStrTable->Insert(dEntry[i], false);
		dEntry.At(i) = (*pStrTable)[idx];
	}
}































void reaction::TStringArray::RemoveChar(char ch, int index) // STUB: SHH 0x1070f6d0
{
	MustOwnData();
	for (int i = 0; i < dEntry.Length(); ++i)
	{
		if (index >= 0 && i != index)
			continue;
		const char* pSrc = dEntry.At(i);
		char* pDst = const_cast<char*>(dEntry.At(i));
		while (*pSrc)
		{
			if (*pSrc == ch)
			{
				++pSrc;
				continue;
			}
			*pDst++ = *pSrc++;
		}
		if (pDst != pSrc)
			*pDst = *pSrc;
	}
}
























































TSubtable_Rule::TSubtable_Rule() // STUB: SHH 0x1070f9b0
{
	attackPowerLevel = 0;
	attackRankFlags = 0;
	momentumX = momentumY = momentumZ = 0;
	timingLengthMod = timingLengthMod2 = 0;
	tween = tweenAttacker = skip = skipAttacker = 0;
	blendWeight = blendWeightAttacker = 0.0f;
	damage = damageAttacker = damageTicks = 0;
	flagConditions = 0;
	homingTicks = homingOffset = 0;
	soundVolume = 0.0f;
	pitch = 1.0f;
	pitchVariation = 0.0f;
	minRange = maxRange = 0xffff;
	attackerAngleMin = attackerAngleMax = 65535.0f;
}












TSubtable::TSubtable() : defaultHandler(false) {} // FUNCTION: SHH 0x1070feb0
inline TSubtable::~TSubtable() { ClearAndDelete(dMove); ClearAndDelete(dRule); } // FUNCTION: SHH 0x1070ff20

// FUNCTION: SHH 0x10710b90 ??0?$TArray@PAUTSubtable_Move@@@@QAE@XZ
// FUNCTION: SHH 0x10710c10 ??1?$TArray@PAUTSubtable_Move@@@@UAE@XZ
// FUNCTION: SHH 0x10710d00 ?OnHeapSwitch@?$TArray@PAUTSubtable_Move@@@@UAEXXZ
// FUNCTION: SHH 0x10710d40 ?OnHeapReset@?$TArray@PAUTSubtable_Move@@@@UAEXXZ
// FUNCTION: SHH 0x10710e00 ?Add@?$TArray@PAUTSubtable_Move@@@@QAEHABQAUTSubtable_Move@@@Z
// FUNCTION: SHH 0x10710f60 ??0?$TArray@PAUTSubtable_Rule@@@@QAE@XZ
// FUNCTION: SHH 0x10710fe0 ??1?$TArray@PAUTSubtable_Rule@@@@UAE@XZ
// FUNCTION: SHH 0x107110d0 ?OnHeapSwitch@?$TArray@PAUTSubtable_Rule@@@@UAEXXZ
// FUNCTION: SHH 0x10711110 ?OnHeapReset@?$TArray@PAUTSubtable_Rule@@@@UAEXXZ
// FUNCTION: SHH 0x107111d0 ?Add@?$TArray@PAUTSubtable_Rule@@@@QAEHABQAUTSubtable_Rule@@@Z
// FUNCTION: SHH 0x107114f0 ??0?$TArray@PAUTSubtable@@@@QAE@XZ
// FUNCTION: SHH 0x10711570 ??1?$TArray@PAUTSubtable@@@@UAE@XZ
// FUNCTION: SHH 0x10711660 ?OnHeapSwitch@?$TArray@PAUTSubtable@@@@UAEXXZ
// FUNCTION: SHH 0x107116a0 ?OnHeapReset@?$TArray@PAUTSubtable@@@@UAEXXZ
// FUNCTION: SHH 0x10711760 ?Add@?$TArray@PAUTSubtable@@@@QAEHABQAUTSubtable@@@Z
// FUNCTION: SHH 0x10711e30 ??_G?$TArray@PAUTSubtable_Move@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10711e70 ??_G?$TArray@PAUTSubtable_Rule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10711eb0 ??_E?$TArray@PAUTSubtable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107129d0 ?Clear@?$TArray@PAUTSubtable_Move@@@@QAEXXZ
// FUNCTION: SHH 0x10712a50 ?At@?$TArray@PAUTSubtable_Move@@@@QAEAAPAUTSubtable_Move@@H@Z
// FUNCTION: SHH 0x10712b40 ?Expand@?$TArray@PAUTSubtable_Move@@@@AAEXH@Z
// FUNCTION: SHH 0x10712be0 ?MoveToNewBuffer@?$TArray@PAUTSubtable_Move@@@@AAEXXZ
// FUNCTION: SHH 0x10712c90 ?Clear@?$TArray@PAUTSubtable_Rule@@@@QAEXXZ
// FUNCTION: SHH 0x10712d10 ?At@?$TArray@PAUTSubtable_Rule@@@@QAEAAPAUTSubtable_Rule@@H@Z
// FUNCTION: SHH 0x10712e00 ?Expand@?$TArray@PAUTSubtable_Rule@@@@AAEXH@Z
// FUNCTION: SHH 0x10712ea0 ?MoveToNewBuffer@?$TArray@PAUTSubtable_Rule@@@@AAEXXZ
// FUNCTION: SHH 0x10712f50 ?Clear@?$TArray@PAUTSubtable@@@@QAEXXZ
// FUNCTION: SHH 0x10712fd0 ?At@?$TArray@PAUTSubtable@@@@QAEAAPAUTSubtable@@H@Z
// FUNCTION: SHH 0x107130c0 ?Expand@?$TArray@PAUTSubtable@@@@AAEXH@Z
// FUNCTION: SHH 0x10713160 ?MoveToNewBuffer@?$TArray@PAUTSubtable@@@@AAEXXZ
// FUNCTION: SHH 0x107137c0 ?SetAllocLength@?$TArray@PAUTSubtable_Move@@@@QAEXH@Z
// FUNCTION: SHH 0x10713970 ?Allocate@?$TArray@PAUTSubtable_Move@@@@CAPAPAUTSubtable_Move@@H@Z
// FUNCTION: SHH 0x107139c0 ?SetAllocLength@?$TArray@PAUTSubtable_Rule@@@@QAEXH@Z
// FUNCTION: SHH 0x10713b70 ?Allocate@?$TArray@PAUTSubtable_Rule@@@@CAPAPAUTSubtable_Rule@@H@Z
// FUNCTION: SHH 0x10713bc0 ?SetAllocLength@?$TArray@PAUTSubtable@@@@QAEXH@Z
// FUNCTION: SHH 0x10713d70 ?Allocate@?$TArray@PAUTSubtable@@@@CAPAPAUTSubtable@@H@Z
// FUNCTION: SHH 0x10713e90 ?Erase@?$TArray@PAUTSubtable_Move@@@@QAEXPAPAUTSubtable_Move@@0@Z
// FUNCTION: SHH 0x10713f70 ?Erase@?$TArray@PAUTSubtable_Rule@@@@QAEXPAPAUTSubtable_Rule@@0@Z
// FUNCTION: SHH 0x10714050 ?Erase@?$TArray@PAUTSubtable@@@@QAEXPAPAUTSubtable@@0@Z

template TArray<TSubtable_Move*>::TArray();
template TArray<TSubtable_Move*>::~TArray();
template void TArray<TSubtable_Move*>::OnHeapSwitch();
template void TArray<TSubtable_Move*>::OnHeapReset();
template int TArray<TSubtable_Move*>::Add(TSubtable_Move* const&);
template TArray<TSubtable_Rule*>::TArray();
template TArray<TSubtable_Rule*>::~TArray();
template void TArray<TSubtable_Rule*>::OnHeapSwitch();
template void TArray<TSubtable_Rule*>::OnHeapReset();
template int TArray<TSubtable_Rule*>::Add(TSubtable_Rule* const&);
template TArray<TSubtable*>::TArray();
template TArray<TSubtable*>::~TArray();
template void TArray<TSubtable*>::OnHeapSwitch();
template void TArray<TSubtable*>::OnHeapReset();
template int TArray<TSubtable*>::Add(TSubtable* const&);
template void TArray<TSubtable_Move*>::Clear();
template TSubtable_Move*& TArray<TSubtable_Move*>::At(int);
template void TArray<TSubtable_Move*>::Expand(int);
template void TArray<TSubtable_Move*>::MoveToNewBuffer();
template void TArray<TSubtable_Rule*>::Clear();
template TSubtable_Rule*& TArray<TSubtable_Rule*>::At(int);
template void TArray<TSubtable_Rule*>::Expand(int);
template void TArray<TSubtable_Rule*>::MoveToNewBuffer();
template void TArray<TSubtable*>::Clear();
template TSubtable*& TArray<TSubtable*>::At(int);
template void TArray<TSubtable*>::Expand(int);
template void TArray<TSubtable*>::MoveToNewBuffer();
template void TArray<TSubtable_Move*>::SetAllocLength(int);
template TSubtable_Move** TArray<TSubtable_Move*>::Allocate(int);
template void TArray<TSubtable_Rule*>::SetAllocLength(int);
template TSubtable_Rule** TArray<TSubtable_Rule*>::Allocate(int);
template void TArray<TSubtable*>::SetAllocLength(int);
template TSubtable** TArray<TSubtable*>::Allocate(int);
template void TArray<TSubtable_Move*>::Erase(TSubtable_Move**, TSubtable_Move**);
template void TArray<TSubtable_Rule*>::Erase(TSubtable_Rule**, TSubtable_Rule**);
template void TArray<TSubtable*>::Erase(TSubtable**, TSubtable**);
// FUNCTION: SHH 0x1070fe00 ??0TReactionRule@@QAE@XZ
// FUNCTION: SHH 0x107119e0 ??0TReactionRule@@QAE@ABU0@@Z
// STUB: SHH 0x10711ef0 ??1TSubtable_Rule@@QAE@XZ

// FUNCTION: SHH 0x10710040 ??0?$TArray@UTReactionRule@@@@QAE@XZ
template TArray<TReactionRule>::TArray();
// FUNCTION: SHH 0x107100c0 ??1?$TArray@UTReactionRule@@@@UAE@XZ
template TArray<TReactionRule>::~TArray();
// FUNCTION: SHH 0x107101d0 ??4?$TArray@UTReactionRule@@@@QAEAAU0@ABU0@@Z
template TArray<TReactionRule>& TArray<TReactionRule>::operator=(TArray<TReactionRule> const&);
// FUNCTION: SHH 0x107102b0 ?OnHeapSwitch@?$TArray@UTReactionRule@@@@UAEXXZ
template void TArray<TReactionRule>::OnHeapSwitch();
// FUNCTION: SHH 0x107102f0 ?OnHeapReset@?$TArray@UTReactionRule@@@@UAEXXZ
template void TArray<TReactionRule>::OnHeapReset();
// FUNCTION: SHH 0x107103d0 ?Add@?$TArray@UTReactionRule@@@@QAEHABUTReactionRule@@@Z
template int TArray<TReactionRule>::Add(TReactionRule const&);
// FUNCTION: SHH 0x10710630 ??0?$TArray@UTReactionSubtable@@@@QAE@XZ
template TArray<TReactionSubtable>::TArray();
// FUNCTION: SHH 0x107106b0 ??1?$TArray@UTReactionSubtable@@@@UAE@XZ
template TArray<TReactionSubtable>::~TArray();
// FUNCTION: SHH 0x107107c0 ??4?$TArray@UTReactionSubtable@@@@QAEAAU0@ABU0@@Z
template TArray<TReactionSubtable>& TArray<TReactionSubtable>::operator=(TArray<TReactionSubtable> const&);
// FUNCTION: SHH 0x107108a0 ?OnHeapSwitch@?$TArray@UTReactionSubtable@@@@UAEXXZ
template void TArray<TReactionSubtable>::OnHeapSwitch();
// FUNCTION: SHH 0x107108e0 ?OnHeapReset@?$TArray@UTReactionSubtable@@@@UAEXXZ
template void TArray<TReactionSubtable>::OnHeapReset();
// FUNCTION: SHH 0x107109c0 ?Add@?$TArray@UTReactionSubtable@@@@QAEHABUTReactionSubtable@@@Z
template int TArray<TReactionSubtable>::Add(TReactionSubtable const&);
// FUNCTION: SHH 0x10711330 ??$ClearAndDelete@U?$TArray@PAUTSubtable_Move@@@@@@YAXAAU?$TArray@PAUTSubtable_Move@@@@@Z
template void ClearAndDelete<TArray<TSubtable_Move*> >(TArray<TSubtable_Move*>&);
// STUB: SHH 0x10711410 ??$ClearAndDelete@U?$TArray@PAUTSubtable_Rule@@@@@@YAXAAU?$TArray@PAUTSubtable_Rule@@@@@Z
template void ClearAndDelete<TArray<TSubtable_Rule*> >(TArray<TSubtable_Rule*>&);
// FUNCTION: SHH 0x107118c0 ??$ClearAndDelete@U?$TArray@PAUTSubtable@@@@@@YAXAAU?$TArray@PAUTSubtable@@@@@Z
template void ClearAndDelete<TArray<TSubtable*> >(TArray<TSubtable*>&);
// FUNCTION: SHH 0x107119a0 ??_E?$TArray@UTReactionRule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10711df0 ??_E?$TArray@UTReactionSubtable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10712000 ?Reset@?$TArray@UTReactionRule@@@@QAEXXZ
template void TArray<TReactionRule>::Reset();
// FUNCTION: SHH 0x107120e0 ?At@?$TArray@UTReactionRule@@@@QAEAAUTReactionRule@@H@Z
template TReactionRule& TArray<TReactionRule>::At(int);
// FUNCTION: SHH 0x107121e0 ?Add@?$TArray@UTReactionRule@@@@QAEXABU1@@Z
template void TArray<TReactionRule>::Add(TArray<TReactionRule> const&);
// FUNCTION: SHH 0x10712280 ?Erase@?$TArray@UTReactionRule@@@@QAEXPAUTReactionRule@@0@Z
template void TArray<TReactionRule>::Erase(TReactionRule*, TReactionRule*);
// FUNCTION: SHH 0x10712390 ?Expand@?$TArray@UTReactionRule@@@@AAEXH@Z
template void TArray<TReactionRule>::Expand(int);
// FUNCTION: SHH 0x10712430 ?MoveToNewBuffer@?$TArray@UTReactionRule@@@@AAEXXZ
template void TArray<TReactionRule>::MoveToNewBuffer();
// FUNCTION: SHH 0x107124b0 ?Reset@?$TArray@UTReactionSubtable@@@@QAEXXZ
template void TArray<TReactionSubtable>::Reset();
// FUNCTION: SHH 0x10712590 ?At@?$TArray@UTReactionSubtable@@@@QAEAAUTReactionSubtable@@H@Z
template TReactionSubtable& TArray<TReactionSubtable>::At(int);
// FUNCTION: SHH 0x10712690 ?Add@?$TArray@UTReactionSubtable@@@@QAEXABU1@@Z
template void TArray<TReactionSubtable>::Add(TArray<TReactionSubtable> const&);
// FUNCTION: SHH 0x10712730 ?Erase@?$TArray@UTReactionSubtable@@@@QAEXPAUTReactionSubtable@@0@Z
template void TArray<TReactionSubtable>::Erase(TReactionSubtable*, TReactionSubtable*);
// FUNCTION: SHH 0x10712850 ?Expand@?$TArray@UTReactionSubtable@@@@AAEXH@Z
template void TArray<TReactionSubtable>::Expand(int);
// FUNCTION: SHH 0x107128f0 ?MoveToNewBuffer@?$TArray@UTReactionSubtable@@@@AAEXXZ
template void TArray<TReactionSubtable>::MoveToNewBuffer();
// FUNCTION: SHH 0x10713210 ?SetAllocLength@?$TArray@UTReactionRule@@@@QAEXH@Z
template void TArray<TReactionRule>::SetAllocLength(int);
// FUNCTION: SHH 0x10713380 ?Allocate@?$TArray@UTReactionRule@@@@CAPAUTReactionRule@@H@Z
template TReactionRule* TArray<TReactionRule>::Allocate(int);
// FUNCTION: SHH 0x107133d0 ??$Add@PBUTReactionRule@@@?$TArray@UTReactionRule@@@@QAEXPBUTReactionRule@@0@Z
template void TArray<TReactionRule>::Add<TReactionRule const*>(TReactionRule const*, TReactionRule const*);
// FUNCTION: SHH 0x107134e0 ?SetAllocLength@?$TArray@UTReactionSubtable@@@@QAEXH@Z
template void TArray<TReactionSubtable>::SetAllocLength(int);
// FUNCTION: SHH 0x10713730 ?Allocate@?$TArray@UTReactionSubtable@@@@CAPAUTReactionSubtable@@H@Z
template TReactionSubtable* TArray<TReactionSubtable>::Allocate(int);
// FUNCTION: SHH 0x10713780 ??$Add@PBUTReactionSubtable@@@?$TArray@UTReactionSubtable@@@@QAEXPBUTReactionSubtable@@0@Z
template void TArray<TReactionSubtable>::Add<TReactionSubtable const*>(TReactionSubtable const*, TReactionSubtable const*);

void TReactionTable::Term() // FUNCTION: SHH 0x1070cc40
{
	g_pReactionTableList = 0;
}
// FUNCTION: SHH 0x1070ece0 ??_GTReactionGenericTable@@UAEPAXI@Z
// FUNCTION: SHH 0x1070ed30 ??_GTReactionTable@@UAEPAXI@Z

// FUNCTION: SHH 0x10713410 ??$UninitializedCopy@PAUTReactionRule@@PAU1@@opt@@YAXPAUTReactionRule@@00@Z
// FUNCTION: SHH 0x10713dc0 ??$Move@PAUTReactionRule@@PAU1@@opt@@YAXPAUTReactionRule@@00@Z
