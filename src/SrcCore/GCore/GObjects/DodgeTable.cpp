#include "DodgeTable.h"
#include "StdDynArray.hpp"

// GLOBAL: SHH 0x11a9fc5c
static TDodgeTable* g_pDodgeTableList;







































































static int GetHeaderIndex(const char* name) // static: not in the PC map
{












}



















static bool ProcessIDString(const char* string, bool required, TIDString& output) // static: not in the PC map
{










}



















static bool ProcessShortPair(const char* string, bool required, short& output1, short& output2, short optionalDefault1, short optionalDefault2) // static: not in the PC map
{










































}

static bool ProcessFacing(const char* string, bool required, unsigned char& angle, short& arc, unsigned char defaultAngle, short defaultArc) // static: not in the PC map
{












































































}

static bool ProcessByte(const char* string, bool required, unsigned char& output, unsigned char optionalDefault) // static: not in the PC map
{














}








































static bool ProcessBlendSkip(const char* string, bool required, unsigned char& tween, unsigned char& skip, float& blendWeight, unsigned char defaultTween, unsigned char defaultSkip, float defaultWeight) // static: not in the PC map
{














































}

static bool ProcessMoveCondition(const char* string, bool required, unsigned int& output, unsigned int optionalDefault) // static: not in the PC map
{


















}

bool TDodgeEntry::Process(const char* string, int index) // STUB: SHH 0x10701370 // Needs the dodge and defense entry CSV column parsing.
{
	// Needs the dodge and defense entry CSV column parsing.
	return false;












































































}

TDodgeTable* TDodgeTable::Cache(const char* szTableName, const scripting::TScriptCharacter* pDst, unsigned char type) // STUB: SHH 0x10701ca0 // Needs the table cache lookup and script character filter.
{
	// Needs the table cache lookup and script character filter.
	return 0;












































}

void TDodgeTable::Uncache(TDodgeTable* pTable, bool bDeleteIfNoRefs) // FUNCTION: SHH 0x10702010
{
	if (!pTable)
	{
		return;
	}
	if (pTable->pLockInfo->lockCount)
	{
		--pTable->pLockInfo->lockCount;
	}
	if (bDeleteIfNoRefs && pTable->pLockInfo->lockCount == 0)
	{
		if (pTable->pPrev)
		{
			pTable->pPrev->pNext = pTable->pNext;
		}
		else
		{
			g_pDodgeTableList = pTable->pNext;
		}
		if (pTable->pNext)
		{
			pTable->pNext->pPrev = pTable->pPrev;
		}
		delete pTable->pLockInfo;
		pTable->pLockInfo = 0;
		delete pTable;
	}
}

TDodgeTable* TDodgeTable::LoadTable(const TString& fullPath) // STUB: SHH 0x10702120 // Needs the file parser and dodge entry allocation.
{
	// Needs the file parser and dodge entry allocation.
	return 0;





















































































}


// Compiler-generated in this object:
// STUB: SHH 0x10702f00 ??_ETDodgeTable@@UAEPAXI@Z // Needs the table load/cache path that emits the record or deleting destructor.
// STUB: SHH 0x10702fb0 ??0TDodgeEntry@@QAE@XZ // Needs the table load/cache path that emits the record or deleting destructor.
// STUB: SHH 0x10703060 ??0TAIDefenseEntry@@QAE@XZ // Needs the table load/cache path that emits the record or deleting destructor.
// FUNCTION: SHH 0x107030d0 ??1TAIDefenseEntry@@QAE@XZ
// FUNCTION: SHH 0x10703220 ??1TDodgeEntry@@QAE@XZ

// FUNCTION: SHH 0x10703140 ??$ClearAndDelete@U?$TArray@PAUTDodgeEntry@@@@@@YAXAAU?$TArray@PAUTDodgeEntry@@@@@Z
template void ClearAndDelete<TArray<TDodgeEntry*> >(TArray<TDodgeEntry*>&);

