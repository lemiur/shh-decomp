#include "XMLHeader.h"
#include "DodgeTable.h"
#include "StdDynArray.hpp"
#include "csvtable.h"
#include "GO.h"
#include "StdGlobalResource.h"
#include "StdFileName.h"
#include "ScriptCharacter.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../GScriptCore/ScriptMoveConditions.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; } static inline bool EqualsI(const TString& a, const char* b) { return StrICmp(*a, b) == 0; }
// GLOBAL: SHH 0x11a9fc5c
static TDodgeTable* g_pDodgeTableList;
const char* DODGETABLE_STRINGS[] = { "AttackType", "Attacker", "Weapon", "Condition", "Range", "Facing", "Priority", "CommandScript", "AIDefensePercent_0", "DodgeSequence_0", "AttackerSequence_0", "BlendSkip_0", "AIDefensePercent_1", "DodgeSequence_1", "AttackerSequence_1", "BlendSkip_1", "AIDefensePercent_2", "DodgeSequence_2", "AttackerSequence_2", "BlendSkip_2", "AIDefensePercent_3", "DodgeSequence_3", "AttackerSequence_3", "BlendSkip_3", 0 }; // GLOBAL: SHH 0x118e8230
enum
{
	DODGETABLE_ATTACKTYPE = 0,
	DODGETABLE_ATTACKER,
	DODGETABLE_WEAPON,
	DODGETABLE_CONDITION,
	DODGETABLE_RANGE,
	DODGETABLE_FACING,
	DODGETABLE_PRIORITY,
	DODGETABLE_COMMANDSCRIPT,
	DODGETABLE_AIDEFENSEPERCENT_0,
	DODGETABLE_DODGESEQUENCE_0,
	DODGETABLE_ATTACKERSEQUENCE_0,
	DODGETABLE_BLENDSKIP_0,
	DODGETABLE_AIDEFENSEPERCENT_1,
	DODGETABLE_DODGESEQUENCE_1,
	DODGETABLE_ATTACKERSEQUENCE_1,
	DODGETABLE_BLENDSKIP_1,
	DODGETABLE_AIDEFENSEPERCENT_2,
	DODGETABLE_DODGESEQUENCE_2,
	DODGETABLE_ATTACKERSEQUENCE_2,
	DODGETABLE_BLENDSKIP_2,
	DODGETABLE_AIDEFENSEPERCENT_3,
	DODGETABLE_DODGESEQUENCE_3,
	DODGETABLE_ATTACKERSEQUENCE_3,
	DODGETABLE_BLENDSKIP_3,
	LAST_DODGETABLE_INDEX
};

































// Returns the column that a header name stands for, ignoring case, or -1 if the name is unknown.
static int GetHeaderIndex(const char* name) // static: not in the PC map
{
	for (int i = 0; DODGETABLE_STRINGS[i]; ++i)
	{
		if (StrICmp(DODGETABLE_STRINGS[i], name) == 0)
		{
			return i;
		}
	}
	return -1;
}





















// Reads a cell with a name. An empty cell leaves the output unchanged, and returns false if the value is
// required.
static bool ProcessIDString(const char* string, bool required, TIDString& output) // static: not in the PC map
{
	if (string && string[0])
	{
		output = TIDString(string);
	}
	else if (required)
	{
		return false;
	}
	return true;
}


















// Reads a cell with two numbers, such as "0,500". Returns false if there is no comma, even when the value is
// optional; the defaults are used only if nothing follows the comma.
static bool ProcessShortPair(const char* string, bool required, short& output1, short& output2, short optionalDefault1, short optionalDefault2) // static: not in the PC map
{
	int length = StrLen(string);
	int commaPos = 0;
	char temp[256];

	ASSERT(length < 256);

	for (int i = 0; i < length; ++i)
	{
		if (string[i] == ',')
		{
			commaPos = i;
			break;
		}
	}

	if (commaPos < 1)
	{
		return false;
	}
	else
	{
		StrNCpy(temp, string, length);
		temp[length] = '\0';
		temp[commaPos] = '\0';
	}

	if (temp[commaPos + 1])
	{
		output1 = (short)AToI(temp);
		output2 = (short)AToI(&temp[commaPos + 1]);
	}
	else
	{
		if (required)
		{
			return false;
		}
		else
		{
			output1 = optionalDefault1;
			output2 = optionalDefault2;
		}
	}
	return true;
}


// Reads a cell with a direction and an arc in degrees, such as "Front,360". The direction becomes an angle in
// 256ths of a turn. Returns false for an unknown direction or without a comma; the defaults are used only if
// nothing follows the comma.
static bool ProcessFacing(const char* string, bool required, unsigned char& angle, short& arc, unsigned char defaultAngle, short defaultArc) // static: not in the PC map
{
	int length = StrLen(string);
	int commaPos = 0;
	char temp[256];

	ASSERT(length < 256);

	for (int i = 0; i < length; ++i)
	{
		if (string[i] == ',')
		{
			commaPos = i;
			break;
		}
	}

	if (commaPos < 1)
	{
		return false;
	}
	else
	{
		StrNCpy(temp, string, length);
		temp[length] = '\0';
		temp[commaPos] = '\0';
	}

	if (temp[commaPos + 1])
	{
		struct TFacingMap
		{
			const char* name;
			unsigned char angle;
		};
		TFacingMap map[] =
		{
			{ "Front", 0 },
			{ "FrontRight", 32 },
			{ "Right", 64 },
			{ "BackRight", 96 },
			{ "Back", 128 },
			{ "BackLeft", 160 },
			{ "Left", 192 },
			{ "FrontLeft", 224 },
			{ 0, 0 }
		};
		int i;
		for (i = 0; map[i].name; ++i)
		{
			if (StrICmp(map[i].name, temp) == 0)
			{
				angle = map[i].angle;
				break;
			}
		}
		if (!map[i].name)
		{
			return false;
		}
		arc = (short)AToI(&temp[commaPos + 1]);
	}
	else
	{
		if (required)
		{
			return false;
		}
		else
		{
			angle = defaultAngle;
			arc = defaultArc;
		}
	}
	return true;
}


// Reads a cell with a number from 0 to 255. An empty cell gives the default, or returns false if the value is
// required.
static bool ProcessByte(const char* string, bool required, unsigned char& output, unsigned char optionalDefault) // static: not in the PC map
{
	if (string && string[0])
	{
		output = (unsigned char)AToI(string);
	}
	else
	{
		if (required)
		{
			return false;
		}
		else
		{
			output = optionalDefault;
		}
	}
	return true;
}





























// Reads a cell with a blend time, a skip value and a blend weight. Missing numbers get their defaults, or
// return false if they are required. An empty cell leaves all three outputs unset instead of using the
// defaults.
static bool ProcessBlendSkip(const char* string, bool required, unsigned char& tween, unsigned char& skip, float& blendWeight, unsigned char defaultTween, unsigned char defaultSkip, float defaultWeight) // static: not in the PC map
{
	if (string[0])
	{
		float values[3];
		int num = TOpCharArray::GetCommaDelimitedFloatArray(string, values, 3);
		if (required && num < 3)
		{
			return false;
		}
		if (num)
		{
			tween = (unsigned char)values[0];
			if (num > 1)
			{
				skip = (unsigned char)values[1];
			}
			else
			{
				skip = defaultSkip;
				blendWeight = defaultWeight;
			}
			if (num > 2)
			{
				blendWeight = values[2];
			}
			else
			{
				blendWeight = defaultWeight;
			}
		}
		else
		{
			tween = defaultTween;
			skip = defaultSkip;
			blendWeight = defaultWeight;
		}
	}
	else if (required)
	{
		return false;
	}
	return true;
}




// Reads a cell with the name of a move condition. The default is used only if the output is zero afterwards, so
// an empty cell keeps the value that was there before.
static bool ProcessMoveCondition(const char* string, bool required, unsigned int& output, unsigned int optionalDefault) // static: not in the PC map
{
	if (string && string[0])
	{
		output = MoveCondition_Get(string);
	}
	if (!output)
	{
		if (required)
		{
			return false;
		}
		else
		{
			output = optionalDefault;
		}
	}
	return true;
}

// Stores one table cell in this entry; index is its column. Returns false if the cell is invalid. The attack
// type, range, facing, and the first defense's percentage and dodge sequence must not be empty.
bool TDodgeEntry::Process(const char* string, int index) // FUNCTION: SHH 0x10701370
{
	ASSERT(index < LAST_DODGETABLE_INDEX);

	switch (index)
	{
	case DODGETABLE_ATTACKTYPE:
		return ProcessIDString(string, true, attackType);
	case DODGETABLE_ATTACKER:
		return ProcessIDString(string, false, attacker);
	case DODGETABLE_WEAPON:
		return ProcessIDString(string, false, weapon);
	case DODGETABLE_CONDITION:
		return ProcessMoveCondition(string, false, moveCondition, 0);
	case DODGETABLE_RANGE:
		return ProcessShortPair(string, false, minRange, maxRange, 0, 10000);
	case DODGETABLE_FACING:
		return ProcessFacing(string, false, targetAngle, arcLength, 0, 360);
	case DODGETABLE_PRIORITY:
		return ProcessByte(string, false, priority, 0);
	case DODGETABLE_COMMANDSCRIPT:
		return ProcessIDString(string, false, commandScript);
	case DODGETABLE_AIDEFENSEPERCENT_0:
		return ProcessByte(string, true, aiDefenseEntries[0].aiDefensePercent, 0);
	case DODGETABLE_DODGESEQUENCE_0:
		return ProcessIDString(string, true, aiDefenseEntries[0].dodgeSequence);
	case DODGETABLE_ATTACKERSEQUENCE_0:
		return ProcessIDString(string, false, aiDefenseEntries[0].attackerSequence);
	case DODGETABLE_BLENDSKIP_0:
		return ProcessBlendSkip(string, false, aiDefenseEntries[0].blend, aiDefenseEntries[0].skip, aiDefenseEntries[0].blendWeight, 4, 4, 0.0f);
	case DODGETABLE_AIDEFENSEPERCENT_1:
		return ProcessByte(string, false, aiDefenseEntries[1].aiDefensePercent, 0);
	case DODGETABLE_DODGESEQUENCE_1:
		return ProcessIDString(string, false, aiDefenseEntries[1].dodgeSequence);
	case DODGETABLE_ATTACKERSEQUENCE_1:
		return ProcessIDString(string, false, aiDefenseEntries[1].attackerSequence);
	case DODGETABLE_BLENDSKIP_1:
		return ProcessBlendSkip(string, false, aiDefenseEntries[1].blend, aiDefenseEntries[1].skip, aiDefenseEntries[1].blendWeight, 4, 4, 0.0f);
	case DODGETABLE_AIDEFENSEPERCENT_2:
		return ProcessByte(string, false, aiDefenseEntries[2].aiDefensePercent, 0);
	case DODGETABLE_DODGESEQUENCE_2:
		return ProcessIDString(string, false, aiDefenseEntries[2].dodgeSequence);
	case DODGETABLE_ATTACKERSEQUENCE_2:
		return ProcessIDString(string, false, aiDefenseEntries[2].attackerSequence);
	case DODGETABLE_BLENDSKIP_2:
		return ProcessBlendSkip(string, false, aiDefenseEntries[2].blend, aiDefenseEntries[2].skip, aiDefenseEntries[2].blendWeight, 4, 4, 0.0f);
	case DODGETABLE_AIDEFENSEPERCENT_3:
		return ProcessByte(string, false, aiDefenseEntries[3].aiDefensePercent, 0);
	case DODGETABLE_DODGESEQUENCE_3:
		return ProcessIDString(string, false, aiDefenseEntries[3].dodgeSequence);
	case DODGETABLE_ATTACKERSEQUENCE_3:
		return ProcessIDString(string, false, aiDefenseEntries[3].attackerSequence);
	case DODGETABLE_BLENDSKIP_3:
		return ProcessBlendSkip(string, false, aiDefenseEntries[3].blend, aiDefenseEntries[3].skip, aiDefenseEntries[3].blendWeight, 4, 4, 0.0f);
	}
	return false;
}























// Returns the dodge table with this name and adds a reference to it. Loads the table from the common character
// folder on first use; returns null if the file is missing or invalid.
TDodgeTable* TDodgeTable::Cache(const char* szTableName, const scripting::TScriptCharacter* pDst, unsigned char type) // FUNCTION: SHH 0x10701ca0
{
	if (!szTableName)
	{
		return 0;
	}
	TString fullPath("%s%s.%s", "Meshes\\Chars\\Common\\", szTableName, "csv");
	TString lockName("%s", szTableName, pDst->GetScriptName());
	for (TDodgeTable* pScan = g_pDodgeTableList; pScan; pScan = pScan->pNext)
	{
		if (EqualsI(pScan->pLockInfo->lockName, szTableName))
		{
			++pScan->pLockInfo->lockCount;
			return pScan;
		}
	}
	if (!IEngine()->pRes->QueryResourceExists(fullPath, 9))
	{
		if (!IStandard->base.pIF->pRes->IsLoadComplete())
		{
			TGO::UIMessage(TString("Couldn't open dodge table file '%s'", *fullPath), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		}
		return 0;
	}
	TDodgeTable* pNew = LoadTable(fullPath);
	if (!pNew)
	{
		return 0;
	}
	pNew->pLockInfo = new TTableLockInfo;
	pNew->pLockInfo->lockCount = 1;
	pNew->pLockInfo->lockName = szTableName;
	if (g_pDodgeTableList)
	{
		g_pDodgeTableList->pPrev = pNew;
	}
	pNew->pNext = g_pDodgeTableList;
	pNew->pPrev = 0;
	g_pDodgeTableList = pNew;
	return pNew;
}







// Drops one reference to the table. Deletes the table once no references are left, but only if the caller asks
// for that.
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
// Reads a dodge table from a CSV file, up to the row that starts with "END". Returns null on any error.
TDodgeTable* TDodgeTable::LoadTable(const TString& fullPath) // FUNCTION: SHH 0x10702120
{
	TCSVTable csv;
	if (!csv.LoadTable(fullPath)) {
		TGO::UIMessage(TString("Unable to load dodge table %s", *fullPath), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return 0; }
	TDodgeTable* pDodgeTable = new TDodgeTable;
	ASSERT(pDodgeTable);
	TArray<const char*> topLine;
	TArray<const char*> tableString;
	csv.ReadRow(topLine);
	while (true)
	{
		tableString.Clear();
		if (!csv.ReadRow(tableString))
		{
			break;
		}
		if (!tableString.Length())
		{
			continue;
		}
		if (!tableString[0][0])
		{
			continue;
		}
		{ const char* pFirst = tableString[0];
		if (pFirst[0] == 'E' && pFirst[1] == 'N' && pFirst[2] == 'D')
		{
			break;
		} }
		if (StrNCmp(tableString[0], "//", 2) == 0)
		{
			continue;
		}


		TDodgeEntry* entry = new TDodgeEntry;
		ASSERT(entry);

		char buffer[256] = "";
		for (int i = 0; i < LAST_DODGETABLE_INDEX; ++i)
		{
			if (i < tableString.Length())
			{

				ASSERT(StrLen(tableString[i]) < 256);
				StrCpy(buffer, tableString[i]);
				TOpCharArray::RemoveCharacter(buffer, ' ');
			}
			int index = i;
			if (i < topLine.Length())
			{
				index = GetHeaderIndex(topLine[i]);
			}
			if (!entry->Process(buffer, index))
			{
				TGO::UIMessage(TString("Error processing dodge table command '%s' for table '%s'.", DODGETABLE_STRINGS[i], *fullPath), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
				delete pDodgeTable;
				return 0;
			}
		}
		pDodgeTable->dodgeEntries.Add(entry);
	}
	if (!pDodgeTable->dodgeEntries.Length())
	{
		TGO::UIMessage(TString("No dodge entries processed for table '%s'.", *fullPath), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		delete pDodgeTable;
		return 0;
	}
	return pDodgeTable;
}




















// Compiler-generated in this object:
// FUNCTION: SHH 0x10702f00 ??_ETDodgeTable@@UAEPAXI@Z
// FUNCTION: SHH 0x10702fb0 ??0TDodgeEntry@@QAE@XZ
// FUNCTION: SHH 0x10703060 ??0TAIDefenseEntry@@QAE@XZ
// FUNCTION: SHH 0x107030d0 ??1TAIDefenseEntry@@QAE@XZ
// FUNCTION: SHH 0x10703220 ??1TDodgeEntry@@QAE@XZ

// FUNCTION: SHH 0x10703140 ??$ClearAndDelete@U?$TArray@PAUTDodgeEntry@@@@@@YAXAAU?$TArray@PAUTDodgeEntry@@@@@Z


