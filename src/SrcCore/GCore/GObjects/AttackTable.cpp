// include: c:\slayer\PC
#include "Slayer\standard\StdStringTable.h"
#include "AttackTable.h"
#include "StdDynArray.hpp"
#include "../TGCoreInterface.h"
#include "csvtable.h"
#include "GO.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "StdTimer.h"
struct TItemBase;
struct TTableField;
#include "../../GScriptCore/ScriptMoveConditions.h"
#include "ScriptCharacter.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "CharScriptImplement.h"
#define SCRIPT_SUBCLASS_MAX 24
// Attack-table statics (file statics with no symbols, so the names are provisional). LoadTable sets the current attack
// and field for InvalidTableEntry's message, and points g_pStringTable at its string table while it parses.
static const char* g_pAttack;
char s_szSubClasses[SCRIPT_SUBCLASS_MAX][32] = { 0 };
static TTableField* g_pField = 0;
int s_nSubClasses;
static TAttackTable* pAllList = 0;
static TCSVStringTable* g_pStringTable = 0;
static TCSVStringTable* g_pSoundTable = 0;
inline TTableField::TTableField(const TString& _fieldName) // FUNCTION: SHH 0x106fb8d0
{
	fieldName = _fieldName;
}
// Deletes the readers for the values of this column.
// FUNCTION: SHH 0x106fe8d0
inline TTableField::~TTableField()
{
	ClearAndDelete(dData);
}
static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}

// FUNCTION: SHH 0x106f4b50 static ?InvalidTableEntry@@YAXABUTString@@@Z
static void InvalidTableEntry(const TString& data)
{
	TString display;
	if (g_pAttack != 0)
	{
		display = TString("Attack table error!\nAttack '%s', field '%s'\n", g_pAttack, g_pField->fieldName.GetBufPtr());
	}
	else
	{
		display = TString("Attack table error!\nInvalid attack\n");
	}
	display.Append(data);
	Abort(display);
}
// FUNCTION: SHH 0x106f9680 static ?RangeCheck@@YAXHHH@Z
// Reports a table error if a whole number is not between min and max.
static void RangeCheck(int value, int min, int max)
{
	if (value < min || value > max)
	{
		InvalidTableEntry(TString("Value %d is out of range %d to %d", value, min, max));
	}
}

// FUNCTION: SHH 0x106f9710 static ?RangeCheck@@YAXMMM@Z
// Same, for a number with a fraction.
static void RangeCheck(float value, float min, float max)
{
	if (value < min || value > max)
	{
		InvalidTableEntry(TString("Value %f is out of range %f to %f", value, min, max));
	}
}









// Stores a whole number from 0 to 255 in one byte. An empty value becomes the default if the item is optional,
// and is a table error otherwise.
// FUNCTION: SHH 0x106fb960
inline void TItemByte::Process(void* pAddress, const char* source)
{
	int value;
	if (*source == 0)
	{
		if (!optional)
		{
			InvalidTableEntry(TString("Table entry must contain a valid number (range %d to %d)", min, max));
		}
		value = defaultValue;
	}
	else
	{
		value = AToI(source);
	}
	RangeCheck(value, min, max);
	*(unsigned char*)pAddress = value;
}



// Stores the power level, 1 to 254, or 1 if the value is empty. Any other text should be a rank name to add to
// the rank flags, but the game defines no ranks, so it is a table error.
// FUNCTION: SHH 0x106fbaa0
inline void TItemPowerRank::Process(void* pAddress, const char* source)
{
	TPowerLevelRank* pRank = (TPowerLevelRank*)pAddress;
	int value = AToI(source);
	if (*source == 0)
	{
		pRank->powerLevel = 1;
	}
	else if (value > 0 && value < 0xff)
	{
		pRank->powerLevel = value;
	}
	else
	{
		int rank = TGCoreInterface::GetGCoreInterface()->ConvertStringToRank(source);
		if (rank == -1)
		{
			InvalidTableEntry(TString("Can't convert %s to any rank.", source));
		}
		else
		{
			pRank->rankFlags |= 1 << rank;
		}
	}
}







// Stores a number with a fraction. An empty value becomes the default if the item is optional, and is a table
// error otherwise.
// FUNCTION: SHH 0x106fbc10
inline void TItemUnit::Process(void* pAddress, const char* source)
{
	float value;
	if (*source == 0)
	{
		if (!optional)
		{
			InvalidTableEntry(TString("Table entry must contain a valid number (range %f to %f)", min, max));
		}
		value = defaultValue;
	}
	else
	{
		value = AToF(source);
	}
	RangeCheck(value, min, max);
	*(float*)pAddress = value;
}
































// FUNCTION: SHH 0x106fbd80
// The optional default bypasses the range check.
inline void TItemShort::Process(void* pAddress, const char* source)
{
	int value;
	if (*source == 0)
	{
		if (!optional)
		{
			InvalidTableEntry(TString("Table entry must contain a valid number (range %d to %d)", min, max));
		}
		value = defaultValue;
	}
	else
	{
		value = AToI(source);
		RangeCheck(value, min, max);
	}
	*(short*)pAddress = value;
}












// FUNCTION: SHH 0x106fbec0 // MATCH-PENDING: R4, offset2 is a runtime field offset from the attack-table schema (field-description table), not a fixed struct offset
// Stores two whole numbers written as "a(b)", each in its own field. A single number goes into both.
inline void TItemModifiedShort::Process(void* pAddress, const char* source)
{
	const char* pString = source;
	int upper;
	int lower;
	int numEntries = TOpCharArray::GetDelimited_Count(pString, "()");
	if (numEntries == 0)
	{
		if (!optional)
		{
			InvalidTableEntry(TString("Table entry must contain a valid number (range %d to %d)", min, max));
		}
		lower = upper = defaultValue;
	}
	else if (numEntries == 1)
	{
		char value[256];
		TOpCharArray::GetDelimited_Value(value, pString, "()", 256);
		lower = upper = AToI(value);
	}
	else
	{
		char value[256];
		TOpCharArray::GetDelimited_Value(value, pString, "()", 256);
		lower = AToI(value);
		TOpCharArray::GetDelimited_Value(value, pString, "()", 256);
		upper = AToI(value);
	}
	RangeCheck(lower, min, max);
	RangeCheck(upper, min, max);
	*(short*)pAddress = lower;
	*(short*)((char*)pAddress + offset2 - offset) = upper;
}






// Adds the text to the string table of the file being loaded and stores its index there.
inline void TItemString::Process(void* pAddress, const char* source) // FUNCTION: SHH 0x106fc160
{
	if (*source == 0 && mustContainData)
	{
		TString error("String value must be non-zero length");
		InvalidTableEntry(error);
	}
	*(unsigned short*)pAddress = g_pStringTable->Insert(source, false);
}










// FUNCTION: SHH 0x106fc250
// Sets the flag of a named attack property, such as "Grab". Some valid names, like "Chase", set nothing.
inline void TItemStandardFlags::Process(void* pAddress, const char* source)
{
	if (*source == 0)
	{
		if (mustContainData)
		{
			InvalidTableEntry("String value must be non-zero length");
		}
		else
		{
			unsigned int* addr = (unsigned int*)pAddress;
			*addr = 0;
			return;
		}
	}
	static TStandardFlagsLookup data[] =
	{
		{ 0x1, "Grab" },
		{ 0x2, "Dodge" },
		{ 0x4, "Taunt" },
		{ 0x20, "Kill" },
		{ 0x4000, "Retreat" },
		{ 0x8, "Break" },
		{ 0x0, "Chase" },
		{ 0x0, "ChaseOnly" },
		{ 0x200, "AntiBlock" },
		{ 0x80, "DashIn" },
		{ 0x100, "DashOut" },
		{ 0x0, "Throw" },
		{ 0x2000, "Range" },
		{ 0x400, "NoMercy" },
		{ 0x800, "Helpless" },
		{ 0x1000, "Teleport" },
		{ 0x8000, "Opener" },
		{ 0x0, "Counter" },
		{ 0x40000, "Jump" },
		{ 0x80000, "ScootOut" },
		{ 0x100000, "Attack" },
		{ 0x1000000, "NoDodge" },
		{ 0x800000, "NoBlock" },
		{ 0x2000000, "HitObjects" },
		{ 0x4000000, "DeadTaunt" },
		{ 0x8000000, "AntiSpell" },
		{ 0x10000000, "AntiProjectile" },
		{ 0x0, "TakeCover" },
		{ 0x0, "Quick" } // retail has no terminating entry: the loops below stop at the padding that follows

	};
	const char* pCompare = source;
	bool notFound = true;
	for (int i = 0; data[i].pDesc != 0; i++)
	{
		if (StrICmp(data[i].pDesc, pCompare) == 0)
		{
			*(unsigned int*)pAddress |= data[i].value;
			notFound = false;
			break;
		}
	}
	if (notFound)
	{
		TString display("The state must be one of the following (case doesn't matter): ");
		for (int i = 0; data[i].pDesc != 0; i++)
		{
			display.Append(TString("\t%s\n", data[i].pDesc));
		}
		InvalidTableEntry(display);
	}
}











// FUNCTION: SHH 0x106fc480
// blocked: TItemRotationDir::Process 95.9% (537/537 bytes)
inline void TItemRotationDir::Process(void* pAddress, const char* source)
{
	TAngleLookup data[] =
	{
		{ "Front", 0x0 },
		{ "FrontRight", 0x20 },
		{ "Right", 0x40 },
		{ "BackRight", 0x60 },
		{ "Back", 0x80 },
		{ "BackLeft", 0xa0 },
		{ "Left", 0xc0 },
		{ "FrontLeft", 0xe0 },
		{ 0, 0 }
	};
	const char* pCompare = source;
	for (int i = 0; data[i].pDesc != 0; i++)
	{
		if (StrICmp(data[i].pDesc, pCompare) == 0)
		{
			*(unsigned char*)pAddress = data[i].angle;
			return;
		}
	}
	if (TOpCharArray::IsInt(source))
	{
		int toInt = AToI(source);
		toInt <<= 8;
		toInt /= 360;
		while (toInt < 0)
		{
			toInt += 256;
		}
		while (toInt > 255)
		{
			toInt -= 256;
		}
		*(unsigned char*)pAddress = toInt;
		return;
	}
	if (defaultValid)
	{
		*(unsigned char*)pAddress = defaultValue;
		return;
	}
	{
		TString display("Your rotation angle must be a value from one of the following (case doesn't matter): ");
		for (int i = 0; data[i].pDesc != 0; i++)
		{
			display.Append(TString("\t%s (angle %d)\n", data[i].pDesc, (int)((float)data[i].angle * 360.0 / 256.0)));
		}
		InvalidTableEntry(display);
	}
}
















// FUNCTION: SHH 0x106fc760
// blocked: TItemReverseRotationDir::Process 95.9% (537/537 bytes)
inline void TItemReverseRotationDir::Process(void* pAddress, const char* source)
{
	TAngleLookup data[] =
	{
		{ "Front", 0x0 },
		{ "FrontRight", 0xe0 },
		{ "Right", 0xc0 },
		{ "BackRight", 0xa0 },
		{ "Back", 0x80 },
		{ "BackLeft", 0x60 },
		{ "Left", 0x40 },
		{ "FrontLeft", 0x20 },
		{ 0, 0 }
	};
	const char* pCompare = source;
	for (int i = 0; data[i].pDesc != 0; i++)
	{
		if (StrICmp(data[i].pDesc, pCompare) == 0)
		{
			*(unsigned char*)pAddress = data[i].angle;
			return;
		}
	}
	if (TOpCharArray::IsInt(source))
	{
		int toInt = AToI(source);
		toInt <<= 8;
		toInt /= 360;
		while (toInt < 0)
		{
			toInt += 256;
		}
		while (toInt > 255)
		{
			toInt -= 256;
		}
		*(unsigned char*)pAddress = toInt;
		return;
	}
	if (defaultValid)
	{
		*(unsigned char*)pAddress = defaultValue;
		return;
	}
	{
		TString display("Your rotation angle must be a value from one of the following (case doesn't matter): ");
		for (int i = 0; data[i].pDesc != 0; i++)
		{
			display.Append(TString("\t%s (angle %d)\n", data[i].pDesc, (int)((float)data[i].angle * 360.0 / 256.0)));
		}
		InvalidTableEntry(display);
	}
}








// Stores an angle in whole degrees, or the default if the value is empty. The number is not checked.
// FUNCTION: SHH 0x106fca40
inline void TItemRotationAngle::Process(void* pAddress, const char* source)
{
	if (*source == 0)
	{
		*(short*)pAddress = defaultValue;
	}
	else
	{
		int value = AToI(source);
		*(short*)pAddress = value;
	}
}





// Stores the name of the aggression level as an id string. An empty value is allowed.
// FUNCTION: SHH 0x106fcae0
inline void TItemAggression::Process(void* pAddress, const char* source)
{
	*(TIDString*)pAddress = TIDStringLiteral(source);
}








// FUNCTION: SHH 0x106fcbb0
// Adds the flag of a named character state, or clears all state flags if the value is empty.
inline void TItemCharState::Process(void* pAddress, const char* source)
{
	if (*source == 0)
	{
		if (mustContainData)
		{
			TString error("String value must be non-zero length");
			InvalidTableEntry(error);
		}
		else
		{
			*(unsigned int*)pAddress = 0;
			return;
		}
	}
	*(unsigned int*)pAddress |= TGCoreInterface::GetGCoreInterface()->StateNameToBit(source);
}







// FUNCTION: SHH 0x106fccc0
// blocked: TItemCharSeqCategory::Process 14.3% (462 vs 461 bytes), EH funclet referent
inline void TItemCharSeqCategory::Process(void* pAddress, const char* source)
{
	if (*source == 0)
	{
		if (mustContainData)
		{
			InvalidTableEntry("String value must be non-zero length");
		}
		else
		{
			*(unsigned int*)pAddress = 0;
			return;
		}
	}
	unsigned int cat = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(source);
	bool notCat = false;
	if (cat == 0 && *source == '!')
	{
		cat = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(source + 1);
		notCat = true;
	}
	if (cat != 0)
	{
		TBitField<96>* seqCat = (TBitField<96>*)(notCat ? (unsigned char*)pAddress + offsetNotCategories - offset : (unsigned char*)pAddress);
		seqCat->Set(cat);
	}
	else if (StrICmp(source, "!") != 0)
	{
		unsigned char* pClassAddress = (unsigned char*)pAddress + offsetClasses - offset;
		TString* pString = (TString*)pClassAddress;
		if (pString->IsEmpty())
		{
			*pString = source;
		}
		else
		{
			pString->Append(TString(",%s", source));
		}
	}
}




// FUNCTION: SHH 0x106fcf40
// Obsolete: the names of counter categories are read but never stored, so the field stays 0.
inline void TItemCounterCategory::Process(void* pAddress, const char* source)
{
	if (*source == 0)
	{
		if (mustContainData)
		{
			TString error("String value must be non-zero length");
			InvalidTableEntry(error);
		}
		else
		{
			*(unsigned int*)pAddress = 0;
			return;
		}
	}
	unsigned int value = 0;
	*(unsigned int*)pAddress |= value;
}











































// FUNCTION: SHH 0x106fd040
// Adds the flag of a named move condition, or clears all conditions if the value is empty.
inline void TItemMoveCondition::Process(void* pAddress, const char* source)
{
	if (*source == 0)
	{
		if (mustContainData)
		{
			TString error("String value must be non-zero length");
			InvalidTableEntry(error);
		}
		else
		{
			*(unsigned int*)pAddress = 0;
			return;
		}
	}
	*(unsigned int*)pAddress |= MoveCondition_Get(source);
}




// Obsolete: move requirements in the table are ignored.
// FUNCTION: SHH 0x106fd640
inline void TItemMoveRequirement::Process(void* pAddress, const char* source)
{
}










// FUNCTION: SHH 0x106fd690
// Adds the bit of an attacker class, or sets all bits if the value is empty. Nothing ever reads these bits.
inline void TItemCharSubClass::Process(void* pAddress, const char* source)
{
	if (*source == 0)
	{
		if (mustContainData)
		{
			TString error("String value must be non-zero length");
			InvalidTableEntry(error);
		}
		else
		{
			*(unsigned short*)pAddress = 0xffff;
			return;
		}
	}
	const char* pSubClass = source;
	unsigned short mask = 1;
	int idx;
	for (idx = 0; idx < s_nSubClasses; idx++)
	{
		if (StrICmp(s_szSubClasses[idx], pSubClass) == 0)
		{
			*(unsigned short*)pAddress |= mask;
			return;
		}
		mask <<= 1;
	}
}


// FUNCTION: SHH 0x106fd7f0
// Adds an item name to a list separated by commas. An empty value clears the list.
inline void TItemPickup::Process(void* pAddress, const char* source)
{
	if (*source == 0)
	{
		if (mustContainData)
		{
			TString error("String value must be non-zero length");
			InvalidTableEntry(error);
		}
		else
		{
			*(TString*)pAddress = "";
			return;
		}
	}
	if (((TString*)pAddress)->IsEmpty())
	{
		*(TString*)pAddress = source;
	}
	else
	{
		((TString*)pAddress)->Append(", ");
		((TString*)pAddress)->Append(source);
	}
}







// FUNCTION: SHH 0x106fd9a0
// Stores the stun damage, or 0 if the value is empty.
inline void TItemStunDamage::Process(void* pAddress, const char* source)
{
	if (*source == 0)
	{
		if (mustContainData)
		{
			TString error("String value must be non-zero length");
			InvalidTableEntry(error);
		}
		else
		{
			*(int*)pAddress = 0;
			return;
		}
	}
	*(int*)pAddress = AToI(source);
}

























// Starts as a table whose ranges are unmodified and whose name lookup is not built yet.
// FUNCTION: SHH 0x106f2fa0
TAttackTable::TAttackTable()
{
	m_bSpecialModified = false;
	m_attackNameMap = 0;
}

// FUNCTION: SHH 0x106f3020
// Does nothing. Uncache() releases the table and its name lookup.
TAttackTable::~TAttackTable()
{
}

// FUNCTION: SHH 0x106f3080
// Lengthens the reach of all attacks by radiusChange, but only once. A minimum range of 0 stays 0.
void TAttackTable::SpecialModification(float radiusChange)
{
	if (m_bSpecialModified)
	{
		return;
	}
	for (int i = 0; i < count_attack; i++)
	{
		TAttackEntry* pEntry = &Get_Attack()[i];
		if (pEntry->aiTrans.minRange > 0)
		{
			pEntry->aiTrans.minRange += radiusChange;
		}
		pEntry->aiTrans.maxRange += radiusChange;
		if (pEntry->aiTrans.homing.scootDistance != -1)
		{
			pEntry->aiTrans.homing.scootDistance += radiusChange;
		}
	}
	m_bSpecialModified = true;
}
// Does nothing: a loaded table needs no further setup.
// FUNCTION: SHH 0x106f3160
void TAttackTable::InitAfterLoad()
{
}

// FUNCTION: SHH 0x106f3170
// Returns the entry with this index, or null if the index is out of range.
const TAttackEntry* TAttackTable::GetAttackEntry(int idxMove)
{
	if (idxMove >= 0 && idxMove < count_attack)
	{
		return &Get_Attack()[idxMove];
	}
	else
		return 0;
}
// Copies an attack into dst. A negative index gives harmless default values and returns false.
// FUNCTION: SHH 0x106f31b0
bool TAttackTable::Get(TAttackInfo& dst, int idxMove)
{
	if (idxMove < 0)
	{
		dst.attack_OLDFORMAT = "(Default)";
		dst.attackers[0] = 0;
		dst.states = 0;
		MemSet(&dst.enemyCategories, 0, sizeof(dst.enemyCategories));
		MemSet(&dst.notEnemyCategories, 0, sizeof(dst.notEnemyCategories));
		dst.countersLocationOBSELETE = 0;
		dst.stunDamage = 0;
		dst.powerLevel = 1;
		dst.rankFlags = 0;
		dst.damage = 0;
		dst.damageTicks = 0;
		dst.damageAttacker = 0;
		dst.timingLengthMod = 0;
		dst.timingLengthMod2 = 0;
		dst.momentumData.Clear();
		dst.flags = 0;
		dst.fx = TIDString();
		dst.woundDamageType = TIDString();
		dst.conditions = 0;
		dst.aiTrans.autoGenGroup = 0;
		dst.aiTrans.arcLength = 360;
		dst.aiTrans.targetAngle = 0;
		dst.aiTrans.homing.nTicks = 0;
		dst.aiTrans.homing.offset = 0;
		dst.aiTrans.minRange = 0;
		dst.aiTrans.minPlayerRange = 0;
		dst.aiTrans.maxRange = 32767;
		dst.bias = 1.0f;
		dst.requirementFlags_OBSOLETE = 0;
		dst.aiTrans.minVRange = -64;
		dst.aiTrans.maxVRange = 128;
		dst.aiTrans.safeCheckX = 0;
		dst.aiTrans.safeCheckZ = 0;
		dst.aiTrans.enemyFacingAngle = 0;
		dst.aiTrans.facingArcLength = 360;
		dst.aiTrans.speed = 0;
		dst.aiTrans.open = 0;
		dst.slayerPower = 0;
		dst.delaymin = 0.0f;
		dst.delaymax = 0.0f;
		dst.probability = 1.0f;
		return false;
	}

	ASSERT(idxMove < count_attack);

	TAttackEntry* src = &Get_Attack()[idxMove];
	dst.attack_OLDFORMAT = Get_String(src->sAttack);
	dst.states = src->states;
	dst.enemyCategories = src->enemyCategories;
	dst.notEnemyCategories = src->notEnemyCategories;
	dst.enemyClasses = src->enemyClasses;
	dst.powerLevel = src->powerLevelRank.powerLevel;
	dst.rankFlags = src->powerLevelRank.rankFlags;
	dst.damage = src->damage;
	dst.damageTicks = src->damageTicks;
	dst.damageAttacker = src->damageAttacker;
	dst.timingLengthMod = src->timingLengthMod;
	dst.timingLengthMod2 = src->timingLengthMod2;
	dst.momentumData = src->momentumData;
	dst.flags = src->flags;
	dst.conditions = src->conditions;
	dst.countersLocationOBSELETE = src->countersLocationOBSELETE;
	dst.stunDamage = src->stunDamage;
	dst.weaponName = src->weaponName;
	dst.ammoName = src->ammoName;
	dst.fx = TIDString(Get_String(src->sFX));
	dst.woundDamageType = TIDString(Get_String(src->sWoundDamageType));
	dst.aiTrans = src->aiTrans;
	dst.bias = src->bias;
	dst.requirementFlags_OBSOLETE = src->requirementFlags_OBSOLETE;
	dst.slayerPower = src->slayerPower;
	dst.delaymin = src->delaymin;
	dst.delaymax = src->delaymax;
	dst.probability = src->probability;

	return true;
}


// FUNCTION: SHH 0x106f37d0
// Finds an attack by name, or returns -1. The first call builds the lookup for later ones.
int TAttackTable::GetIndexOf(TIDString idString)
{
	TAttackEntry* pAttackEntries = Get_Attack();
	int index;
	if (m_attackNameMap == 0)
	{
		m_attackNameMap = new TMap<TIDString,int>;
		for (int i = 0; i < count_attack; i++)
		{
			m_attackNameMap->Add(TIDStringLiteral(Get_String(pAttackEntries[i].sAttack)), i);


		}
	}
	if (m_attackNameMap->Get(idString, index))
	{
		return index;
	}
	return -1;
}

































// Notes in each of the character's sequences which attack of this table describes it, matched by name. type is
// the number of the table among the character's attack tables.
void TAttackTable::LinkSequencesToTable(const scripting::TScriptCharacter* pDst, unsigned char type) // FUNCTION: SHH 0x106f3980
{
	const TArray<scripting::TSequenceMapping>& sequences = pDst->GetMySequences();
	for (int i = 0; i < sequences.Length(); i++)
	{
		const scripting::TSequenceMapping& mapping = sequences[i];
		if (!mapping.IsValid())
			continue;
		scripting::TScrSequenceInstanceData* pSequenceData = pDst->GetSequenceData(mapping.GetSequence()->GetSeqIndex());
		int tableEntry = GetIndexOf(mapping.GetName());
		if (tableEntry != -1)
		{
			pSequenceData->tableIndex = type;
			pSequenceData->attackTableEntry = tableEntry;
		}
	}
}
// Returns a shared attack table and links the character to it. Loads it if needed; null if that fails.
TAttackTable* TAttackTable::Cache(const char* szTableName, const scripting::TScriptCharacter* pDst, unsigned char type) // FUNCTION: SHH 0x106f3aa0
{
	if (!szTableName)
		return 0;
	TString fullPath("%s%s.%s", "Meshes\\Chars\\Common\\", szTableName, "csv");
	TString lockName("%s", szTableName, pDst->GetScriptName());
	for (TAttackTable* pScan = pAllList; pScan != 0; pScan = pScan->pNext)
	{
		if (EqualsI(pScan->pLockInfo->lockName, lockName))
		{
			pScan->pLockInfo->lockCount++;
			pScan->LinkSequencesToTable(pDst, type);
			return pScan;
		}
	}
	if (!IEngine()->pRes->QueryResourceExists(fullPath, 9))
	{
		if (!IStandard->base.pIF->pRes->IsLoadComplete())
		{
			TGO::UIMessage(*TString("Couldn't open attack table file '%s'", *fullPath), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		}
		return 0;
	}
	TTimerManager::PushTimer(__FILE__, __LINE__, "AttackTableLoadReactions");



	ASSERTMSG(pDst->GetClassInfo()->m_categories.Length() < SCRIPT_SUBCLASS_MAX-3, TErrorString("Maximum character subclasses exceeded"));
	s_nSubClasses = pDst->GetClassInfo()->m_categories.Length();
	for (int cat = 0; cat < s_nSubClasses; ++cat)
		StrCpy(s_szSubClasses[cat], pDst->GetClassInfo()->m_categories[cat]);
	StrCpy(s_szSubClasses[s_nSubClasses++], pDst->GetClassInfo()->m_charType1);
	StrCpy(s_szSubClasses[s_nSubClasses++], pDst->GetClassInfo()->m_charType2);
	StrCpy(s_szSubClasses[SCRIPT_SUBCLASS_MAX - 1], "NOT VALID");
	TAttackTable* pData = LoadTable(fullPath);
	if (!pData)
	{

		TTimerManager::PopTimer(__FILE__, __LINE__);
		return 0;
	}
	TArray<TIDString> dNotInTable;
	TArray<bool> dUsed;
	dUsed.SetLength(pData->count_attack, false);
	MemSet(dUsed.Data(), 0, dUsed.Length());
	const TArray<scripting::TSequenceMapping>& sequences = pDst->GetMySequences();
	for (int i = 0; i < sequences.Length(); ++i)
	{
		const scripting::TSequenceMapping& seqMap = sequences[i];
		if (!seqMap.IsValid())
			continue;
		int index = pData->GetIndexOf(seqMap.GetName());
		if (index == -1)
		{
			bool addToTable = false;
			if (!pDst->m_scriptData->pState)
			{
				if (seqMap.GetSequence()->IsDefaultSequenceCategory(_sqcat_attack))
					addToTable = true;
			}
			else if (pDst->m_scriptData->pState->IsCategory(seqMap.GetSequence(), _sqcat_attack))
			{
				addToTable = true;
			}
			if (addToTable)
				dNotInTable.Add(seqMap.GetName());
		}
		else
		{
			dUsed[index] = true;
		}
	}
	pData->LinkSequencesToTable(pDst, type);
	TArray<TString> dNotUsed;
	for (int i = 0; i < dUsed.Length(); ++i)
	{
		if (!dUsed[i])
		{
			TAttackInfo info;
			pData->Get(info, i);
			dNotUsed.Add(info.attack_OLDFORMAT);
		}
	}
	TString message;
	if (dNotInTable.Length())
	{
		message.Append("You have sequences categorized as 'attack' that are not in the attack table:\n");
		for (int i = 0; i < dNotInTable.Length(); ++i)
		{
			if (i < 16)
			{
				message.Append(TString("\t%s\n", dNotInTable[i].ToCharPtr()));
			}
			else
			{
				message.Append(TString("\t<*** %d more ***>\n", dNotInTable.Length() - 16));
				break;
			}
		}
	}
	if (dNotUsed.Length())
	{
		message.Append("You have attack table entries for which no sequences exist:\n");
		for (int i = 0; i < dNotUsed.Length(); ++i)
		{
			if (i < 16)
			{
				message.Append(TString("\t%s\n", *dNotUsed[i]));
			}
			else
			{
				message.Append(TString("\t<*** %d more ***>\n", dNotUsed.Length() - 16));
				break;
			}
		}
	}
	pData->pLockInfo = new TTableLockInfo;
	pData->pLockInfo->lockCount = 1;
	pData->pLockInfo->lockName = lockName;
	if (pAllList != 0)
		pAllList->pPrev = pData;
	pData->pNext = pAllList;
	pData->pPrev = 0;
	pAllList = pData;

















	TTimerManager::PopTimer(__FILE__, __LINE__);
	return pData;
}
// Gives up one use of a shared table and, if asked, deletes it once nobody uses it.
void TAttackTable::Uncache(TAttackTable* pTable, bool bDeleteIfNoRefs) // FUNCTION: SHH 0x106f46a0
{
	if (pTable == 0)
		return;

	if (pTable->pLockInfo->lockCount != 0)
		pTable->pLockInfo->lockCount--;

	if (bDeleteIfNoRefs && pTable->pLockInfo->lockCount == 0)
	{
		if (pTable->pPrev != 0)
			pTable->pPrev->pNext = pTable->pNext;
		else
			pAllList = pTable->pNext;

		if (pTable->pNext != 0)
			pTable->pNext->pPrev = pTable->pPrev;

		delete pTable->pLockInfo;
		pTable->pLockInfo = 0;
		delete pTable->m_attackNameMap;
		pTable->m_attackNameMap = 0;
		delete[] (unsigned char*)pTable;
	}
}

// Reads the values of one table cell into an entry, each with its own reader. Values missing at the end get
// their defaults. Too many or too few values are a table error.
void TTableField::Process(TAttackEntry& entry, TArray<char const *>& dList) // FUNCTION: SHH 0x106f4840
{
	int minRequired = dData.Length();
	int maxRequired = dData.Length();
	for (int i = 0; i < dData.Length(); i++)
	{
		if (dData[i]->optional)
		{
			minRequired = i;
			break;
		}
	}

	if (dList.Length() > maxRequired || dList.Length() < minRequired)
	{
		if (maxRequired == minRequired)
			InvalidTableEntry(TString("Wrong number of parameters: %d expected, but %d were specified", maxRequired, dList.Length()));
		else
			InvalidTableEntry(TString("Wrong number of parameters: from %d to %d expected, but %d were specified", minRequired, maxRequired, dList.Length()));
	}

	if (dList.Length() < dData.Length())
	{
		int nToUse = dList.Length();
		for (int i = 0; i < dData.Length(); i++)
		{
			TItemBase* pItem = dData.At(i);
			if (nToUse)
			{
				nToUse--;
				pItem->Process((char*)&entry + pItem->offset, dList[i]);
			}
			else
			{
				ASSERTMSG(pItem->optional, "Can't support intermixed default and optional parameters");
				pItem->Process((char*)&entry + pItem->offset, "");
			}
		}
	}
	else
	{
		for (int scan = 0; scan < dList.Length(); scan++)
		{
			TItemBase* pItem = dData.At(scan);
			pItem->Process((char*)&entry + pItem->offset, dList[scan]);
		}
	}
}
// FUNCTION: SHH 0x106f4c80 // MATCH-PENDING: R4, the item offsets are runtime field offsets from the attack-table schema (field-description table), not fixed struct offsets
// Reads the momentum of a hit as x, y, z and block. One number alone means z, two mean x and z.
void TTableFieldMomentum::Process(TAttackEntry& entry, TArray<char const *>& dList)
{
	TItemBase* pItems[4] = { dData.At(0), dData.At(1), dData.At(2), dData.At(3) };
	short* pFields[4] =
	{
		(short*)((char*)&entry + pItems[0]->offset),
		(short*)((char*)&entry + pItems[1]->offset),
		(short*)((char*)&entry + pItems[2]->offset),
		(short*)((char*)&entry + pItems[3]->offset),
	};
	TTableField::Process(entry, dList);
	if (dList.Length() == 1)
	{
		*pFields[2] = *pFields[0];
		*pFields[0] = 0;
	}
	else if (dList.Length() == 2)
	{
		*pFields[2] = *pFields[1];
		*pFields[1] = 0;
	}
}

// Reads the damage and damage ticks for the target, and a damage for the attacker that nothing applies.
// FUNCTION: SHH 0x106f4d60
void TTableFieldDamage::Process(TAttackEntry& entry, TArray<char const *>& dList)
{
	TString error;
	short damageAttackerTicks;
	if (!TGenericTable::ReadDamage(dList, entry.damage, entry.damageTicks, entry.damageAttacker, damageAttackerTicks, error))
	{
		InvalidTableEntry(error);
	}
}
// FUNCTION: SHH 0x106f4df0
void TTableFieldBlank::Process(TAttackEntry& entry, TArray<char const *>& dList)
{
}
// FUNCTION: SHH 0x106f4e00
void TTableFieldMultiString::Process(TAttackEntry& entry, TArray<char const *>& dList)
{
	TItemBase* pProcessor = dData.At(0);
	unsigned char* base = (unsigned char*)&entry;
	int offset = pProcessor->offset;
	if (int length = dList.Length())
	{
		for (int i = 0; i < length; i++)
		{
			pProcessor->Process(base + offset, dList[i]);
		}
	}
	else
	{
		pProcessor->Process(base + offset, "");
	}
}
TString TAttackTable::GetTableName() // FUNCTION: SHH 0x106f4ea0
{ return pLockInfo->lockName; }

// Reads a CSV file with one attack per row, up to a row "END". Returns null if it can't be opened.
TAttackTable* TAttackTable::LoadTable(const TString& fullPath) // FUNCTION: SHH 0x106f4ee0
{
	TCSVTable csv;
	TCSVStringTable stringTable;
	TCSVStringTable soundTable;

	g_pStringTable = &stringTable;

	if (!csv.LoadTable(fullPath))
	{
		TGO::UIMessage(*TString("Unable to load attack table %s", *fullPath), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return 0;
	}



	TArray<TTableField*> dColumn;

	{
		TAttackEntry entry;
		TTableField* pDst;

// Offset of a TAttackEntry member, measured on the local entry.
#define ENTRY_OFFSET(field) (int)((char*)&entry.field - (char*)&entry)
		dColumn.Add(pDst = new TTableField("Attack"));
		pDst->dData.Add(new TItemString(ENTRY_OFFSET(sAttack), false));


		dColumn.Add(pDst = new TTableFieldMultiString("Attacker"));
		pDst->dData.Add((new TItemCharSubClass(ENTRY_OFFSET(attackers), false))->Optional());


		dColumn.Add(pDst = new TTableFieldMultiString("State"));
		pDst->dData.Add((new TItemCharState(ENTRY_OFFSET(states), false))->Optional());


		dColumn.Add(pDst = new TTableFieldMultiString("SeqCategory"));
		pDst->dData.Add((new TItemCharSeqCategory(ENTRY_OFFSET(enemyCategories), ENTRY_OFFSET(notEnemyCategories), ENTRY_OFFSET(enemyClasses), false))->Optional());


		dColumn.Add(pDst = new TTableFieldMultiString("Power Level"));
		pDst->dData.Add(new TItemPowerRank(ENTRY_OFFSET(powerLevelRank)));


		dColumn.Add(pDst = new TTableFieldDamage("Damage"));


		dColumn.Add(pDst = new TTableField("LengthMod"));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(timingLengthMod), -30000, 32767))->SetDefault(0));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(timingLengthMod2), -30000, 32767))->SetDefault(0));


		dColumn.Add(pDst = new TTableFieldMomentum("Momentum"));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(momentumData.x), -30000, 32767))->SetDefault(0));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(momentumData.y), -30000, 32767))->SetDefault(0));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(momentumData.z), -30000, 32767))->SetDefault(0));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(momentumData.block), -30000, 32767))->SetDefault(0));


		dColumn.Add(pDst = new TTableFieldMultiString("Flags"));
		pDst->dData.Add((new TItemStandardFlags(ENTRY_OFFSET(flags), false))->Optional());


		dColumn.Add(pDst = new TTableField("Special FX"));
		pDst->dData.Add((new TItemString(ENTRY_OFFSET(sFX), false))->Optional());




		dColumn.Add(pDst = new TTableField("SpeedOpen"));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.speed), -30000, 32767))->SetDefault(0));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.open), -30000, 32767))->SetDefault(0));


		dColumn.Add(pDst = new TTableField("Distance"));
		pDst->dData.Add((new TItemModifiedShort(ENTRY_OFFSET(aiTrans.minRange), ENTRY_OFFSET(aiTrans.minPlayerRange), -30000, 32767))->SetDefault(0));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.maxRange), -30000, 32767))->SetDefault(32767));


		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.minVRange), -30000, 32767))->SetDefault(0));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.maxVRange), -30000, 32767))->SetDefault(0));


		dColumn.Add(pDst = new TTableField("Facing"));
		pDst->dData.Add((new TItemRotationDir(ENTRY_OFFSET(aiTrans.targetAngle)))->SetDefault(0)->Optional());
		pDst->dData.Add((new TItemRotationAngle(ENTRY_OFFSET(aiTrans.arcLength)))->SetDefault(360)->Optional());


		dColumn.Add(pDst = new TTableField("Homing"));
		pDst->dData.Add((new TItemByte(ENTRY_OFFSET(aiTrans.homing.nTicks), 0, 255))->SetDefault(15));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.homing.degreesPerSecond), -30000, 32767))->SetDefault(0));
		pDst->dData.Add((new TItemRotationDir(ENTRY_OFFSET(aiTrans.homing.offset)))->SetDefault(0)->Optional());
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.homing.scootDistance), -30000, 32767))->SetDefault(-1));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.homing.maxScootMove), -30000, 32767))->SetDefault(-1));


		dColumn.Add(pDst = new TTableFieldMultiString("Conditions"));
		pDst->dData.Add((new TItemMoveCondition(ENTRY_OFFSET(conditions), false))->Optional());


		dColumn.Add(pDst = new TTableFieldMultiString("Weapon"));
		pDst->dData.Add((new TItemPickup(ENTRY_OFFSET(weaponName), false))->Optional());
		pDst->dData.Add((new TItemPickup(ENTRY_OFFSET(ammoName), false))->Optional());

		dColumn.Add(pDst = new TTableField("Bias"));
		pDst->dData.Add((new TItemUnit(ENTRY_OFFSET(bias), 0.0f, 1000.0f))->SetDefault(1.0f));

		dColumn.Add(pDst = new TTableFieldMultiString("Requirements"));
		pDst->dData.Add((new TItemMoveRequirement(ENTRY_OFFSET(requirementFlags_OBSOLETE), false))->Optional());

		dColumn.Add(pDst = new TTableFieldMultiString("Counter"));
		pDst->dData.Add((new TItemCounterCategory(ENTRY_OFFSET(countersLocationOBSELETE), false))->Optional());

		dColumn.Add(pDst = new TTableField("StunDamage"));
		pDst->dData.Add((new TItemStunDamage(ENTRY_OFFSET(stunDamage), false))->Optional());


		dColumn.Add(pDst = new TTableField("SlayerPower"));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(slayerPower), -30000, 32767))->SetDefault(0));

		dColumn.Add(pDst = new TTableField("DelayMin"));
		pDst->dData.Add((new TItemUnit(ENTRY_OFFSET(delaymin), 0.0f, 1000.0f))->SetDefault(0.0f));
		dColumn.Add(pDst = new TTableField("DelayMax"));
		pDst->dData.Add((new TItemUnit(ENTRY_OFFSET(delaymax), 0.0f, 1000.0f))->SetDefault(0.0f));

		dColumn.Add(pDst = new TTableField("Probability"));
		pDst->dData.Add((new TItemUnit(ENTRY_OFFSET(probability), 0.0f, 1000.0f))->SetDefault(1.0f));


		dColumn.Add(pDst = new TTableField("SafeCheck"));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.safeCheckX), -30000, 32767))->SetDefault(0));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(aiTrans.safeCheckZ), -30000, 32767))->SetDefault(0));


		dColumn.Add(pDst = new TTableField("EnemyFacing"));
		pDst->dData.Add((new TItemReverseRotationDir(ENTRY_OFFSET(aiTrans.enemyFacingAngle)))->SetDefault(0)->Optional());
		pDst->dData.Add((new TItemRotationAngle(ENTRY_OFFSET(aiTrans.facingArcLength)))->SetDefault(360)->Optional());


		dColumn.Add(pDst = new TTableField("Aggression"));
		pDst->dData.Add(new TItemAggression(ENTRY_OFFSET(aggression)));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(confidenceMin), -100, 100))->SetDefault(-128));
		pDst->dData.Add((new TItemShort(ENTRY_OFFSET(confidenceMax), -100, 100))->SetDefault(-128));


		dColumn.Add(pDst = new TTableField("WoundDamageType"));
		pDst->dData.Add((new TItemString(ENTRY_OFFSET(sWoundDamageType), false))->Optional());
#undef ENTRY_OFFSET
	}

	TArray<const char*> dFieldString;

	csv.ReadRow(dFieldString);

	TArray<TAttackEntry> dEntry;

	TArray<const char*> dDelimitedString;

	while (true)
	{
		dFieldString.Clear();

		if (!csv.ReadRow(dFieldString))
			break;

		if (!dFieldString.Length())
			continue;

		if (!dFieldString[0][0])
			continue;

		const char* s = dFieldString[0];
		if (s[0] == 'E' && s[1] == 'N' && s[2] == 'D')
			break;

		if (!StrNCmp(dFieldString[0], "//", 2))
			continue;

		TAttackEntry entry(0);
		g_pAttack = 0;
		for (int idx = 0; idx < dColumn.Length(); idx++)
		{
			TTableField* pField = dColumn[idx];

			g_pField = pField;

			char buffer[256] = "";
			if (idx < dFieldString.Length())
			{
				ASSERT(StrLen(dFieldString[idx]) < 256);
				StrCpy(buffer, dFieldString[idx]);


				TOpCharArray::RemoveCharacter(buffer, ' ');
			}

			dDelimitedString.Clear();
			TStrTable strTable(StrLen(buffer) + 1, 64);

			int nString = TOpCharArray::GetDelimited_Count(buffer, ",[]");
			const char* pDelimiterScan = buffer;
			for (int i = 0; i < nString; i++)
			{
				char temp[256];
				TOpCharArray::GetDelimited_Value(temp, pDelimiterScan, ",[]", 256);
				unsigned short idx = strTable.Insert(temp, false);
				dDelimitedString.Add(strTable[idx]);
			}
			pField->Process(entry, dDelimitedString);

			if (idx == 0)
			{
				g_pAttack = stringTable.Get(entry.sAttack);
			}
		}
		dEntry.Add(entry);
	}

	ClearAndDelete(dColumn);

	int size = sizeof(TAttackTable);
	size += dEntry.Length() * sizeof(TAttackEntry);
	size += stringTable.GetCompactedLength();
	size += soundTable.GetCompactedLength();

	TAttackTable* pDst = (TAttackTable*)new unsigned char[size];



	MemSet(pDst, 0, size);


	pDst->count_attack = dEntry.Length();
	pDst->count_string = stringTable.Count();


	MemCpy(pDst->m_szSubClasses, s_szSubClasses, sizeof(s_szSubClasses));
	pDst->m_nSubClasses = s_nSubClasses;

	TAttackEntry* dDstEntry = (TAttackEntry*)(pDst + 1);
	void* pDstString = dDstEntry + dEntry.Length();

	pDst->offset_attack = (char*)dDstEntry - (char*)pDst;
	pDst->offset_string = (char*)pDstString - (char*)pDst;

	for (int i = 0; i < dEntry.Length(); i++)
		placement_new<TAttackEntry>(&dDstEntry[i], dEntry[i]);

	stringTable.Compact(pDstString);

	g_pStringTable = 0;
	g_pSoundTable = 0;

	return pDst;
}


// blocked: TAttackInfo::Clear 92.8% (488/488 bytes)
void TAttackInfo::Clear() // FUNCTION: SHH 0x106f97c0
{
	attack_OLDFORMAT = 0;
	attackers[0] = 0;
	states = 0;
	MemSet(&enemyCategories, 0, sizeof(enemyCategories));
	MemSet(&notEnemyCategories, 0, sizeof(notEnemyCategories));
	countersLocationOBSELETE = 0;
	stunDamage = 0;
	powerLevel = 1;
	rankFlags = 0;
	damage = 0;
	damageTicks = 0;
	momentumData.Clear();
	timingLengthMod = 0;
	timingLengthMod2 = 0;
	flags = 0;
	conditions = 0;
	fx = TIDString();
	woundDamageType = TIDString();
	aiTrans.Clear();
	bias = 1.0f;
	requirementFlags_OBSOLETE = 0;
	slayerPower = 0;
	delaymin = 0.0f;
	delaymax = 0.0f;
	probability = 1.0f;
}

// Compiler-generated in this object:

// Harvested template instances (TArray and opt helpers)





























































// blocked: ClearAndDelete<TArray<TTableField*>> 98.2% (168/168 bytes)

// FUNCTION: SHH 0x106fdb30 ??0?$TArray@PAUTItemBase@@@@QAE@XZ
// FUNCTION: SHH 0x106fdbb0 ??1?$TArray@PAUTItemBase@@@@UAE@XZ
// FUNCTION: SHH 0x106fdca0 ?OnHeapSwitch@?$TArray@PAUTItemBase@@@@UAEXXZ
// FUNCTION: SHH 0x106fdce0 ?OnHeapReset@?$TArray@PAUTItemBase@@@@UAEXXZ
// FUNCTION: SHH 0x106fdda0 ?Add@?$TArray@PAUTItemBase@@@@QAEHABQAUTItemBase@@@Z
// FUNCTION: SHH 0x106fdfa0 ??1?$TArray@PAUTTableField@@@@UAE@XZ
// FUNCTION: SHH 0x106fe090 ?OnHeapSwitch@?$TArray@PAUTTableField@@@@UAEXXZ
// FUNCTION: SHH 0x106fe0d0 ?OnHeapReset@?$TArray@PAUTTableField@@@@UAEXXZ
// FUNCTION: SHH 0x106fe190 ?Add@?$TArray@PAUTTableField@@@@QAEHABQAUTTableField@@@Z
// FUNCTION: SHH 0x106fea20 ??_G?$TArray@PAUTItemBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106fea60 ??_G?$TArray@PAUTTableField@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106fee90 ?Clear@?$TArray@PAUTItemBase@@@@QAEXXZ
// FUNCTION: SHH 0x106fef10 ?At@?$TArray@PAUTItemBase@@@@QAEAAPAUTItemBase@@H@Z
// FUNCTION: SHH 0x106ff000 ?Expand@?$TArray@PAUTItemBase@@@@AAEXH@Z
// FUNCTION: SHH 0x106ff0a0 ?MoveToNewBuffer@?$TArray@PAUTItemBase@@@@AAEXXZ
// FUNCTION: SHH 0x106ff150 ?Clear@?$TArray@PAUTTableField@@@@QAEXXZ
// FUNCTION: SHH 0x106ff1d0 ?At@?$TArray@PAUTTableField@@@@QAEAAPAUTTableField@@H@Z
// FUNCTION: SHH 0x106ff2c0 ?Expand@?$TArray@PAUTTableField@@@@AAEXH@Z
// FUNCTION: SHH 0x106ff360 ?MoveToNewBuffer@?$TArray@PAUTTableField@@@@AAEXXZ
// FUNCTION: SHH 0x106ff690 ?SetAllocLength@?$TArray@PAUTItemBase@@@@QAEXH@Z
// FUNCTION: SHH 0x106ff840 ?Allocate@?$TArray@PAUTItemBase@@@@CAPAPAUTItemBase@@H@Z
// FUNCTION: SHH 0x106ff890 ?SetAllocLength@?$TArray@PAUTTableField@@@@QAEXH@Z
// FUNCTION: SHH 0x106ffa40 ?Allocate@?$TArray@PAUTTableField@@@@CAPAPAUTTableField@@H@Z
// FUNCTION: SHH 0x106ffd30 ?Erase@?$TArray@PAUTItemBase@@@@QAEXPAPAUTItemBase@@0@Z
// FUNCTION: SHH 0x106ffe10 ?Erase@?$TArray@PAUTTableField@@@@QAEXPAPAUTTableField@@0@Z
// FUNCTION: SHH 0x106fe960 ??$ClearAndDelete@U?$TArray@PAUTItemBase@@@@@@YAXAAU?$TArray@PAUTItemBase@@@@@Z
// FUNCTION: SHH 0x106fe2f0 ??0?$TArray@UTAttackEntry@@@@QAE@XZ
// FUNCTION: SHH 0x106fe370 ??1?$TArray@UTAttackEntry@@@@UAE@XZ
// FUNCTION: SHH 0x106fe470 ?OnHeapSwitch@?$TArray@UTAttackEntry@@@@UAEXXZ
// FUNCTION: SHH 0x106fe4b0 ?OnHeapReset@?$TArray@UTAttackEntry@@@@UAEXXZ
// FUNCTION: SHH 0x106fe580 ?Add@?$TArray@UTAttackEntry@@@@QAEHABUTAttackEntry@@@Z
// FUNCTION: SHH 0x106fe7f0 ??$ClearAndDelete@U?$TArray@PAUTTableField@@@@@@YAXAAU?$TArray@PAUTTableField@@@@@Z
// FUNCTION: SHH 0x106ff410 ?At@?$TArray@UTAttackEntry@@@@QAEAAUTAttackEntry@@H@Z
// FUNCTION: SHH 0x106ff510 ?Expand@?$TArray@UTAttackEntry@@@@AAEXH@Z
// FUNCTION: SHH 0x106ff5b0 ?MoveToNewBuffer@?$TArray@UTAttackEntry@@@@AAEXXZ
// FUNCTION: SHH 0x106ff630 ??$Destroy@PAUTAttackEntry@@@opt@@YAXPAUTAttackEntry@@0@Z
// FUNCTION: SHH 0x106ffa90 ?SetAllocLength@?$TArray@UTAttackEntry@@@@QAEXH@Z
// FUNCTION: SHH 0x106ffc10 ?Allocate@?$TArray@UTAttackEntry@@@@CAPAUTAttackEntry@@H@Z
// FUNCTION: SHH 0x106ffef0 ?Erase@?$TArray@UTAttackEntry@@@@QAEXPAUTAttackEntry@@0@Z
// FUNCTION: SHH 0x106feaa0 ??_E?$TArray@UTAttackEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106fb430 ??1TGenericTable@@UAE@XZ
// FUNCTION: SHH 0x106fb490 ??_GTAttackTable@@UAEPAXI@Z
// FUNCTION: SHH 0x106fdaa0 ??1TAttackEntry@@QAE@XZ
// FUNCTION: SHH 0x106fdf00 ?Get@?$TMap@UTIDString@@H@@QBE_NABUTIDString@@AAH@Z
// FUNCTION: SHH 0x106feae0 ??0TAttackEntry@@QAE@ABU0@@Z
// FUNCTION: SHH 0x106ffc60 ??$UninitializedCopy@PAUTAttackEntry@@PAU1@@opt@@YAXPAUTAttackEntry@@00@Z
// FUNCTION: SHH 0x106ffff0 ??4TAttackEntry@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10700360 ??$MoveOpt@PAUTAttackEntry@@PAU1@@detail@opt@@YAXPAUTAttackEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x106fb450 ??_GTGenericTable@@UAEPAXI@Z
// FUNCTION: SHH 0x106fb4d0 ??0TAttackEntry@@QAE@XZ
// FUNCTION: SHH 0x106fb5e0 ??0TAttackEntry@@QAE@PBX@Z
// FUNCTION: SHH 0x106fb890 ??_GTItemBase@@UAEPAXI@Z
// FUNCTION: SHH 0x106fba60 ??_ETItemByte@@UAEPAXI@Z
// FUNCTION: SHH 0x106fbbd0 ??_GTItemPowerRank@@UAEPAXI@Z
// FUNCTION: SHH 0x106fbd40 ??_ETItemUnit@@UAEPAXI@Z
// FUNCTION: SHH 0x106fbe80 ??_GTItemShort@@UAEPAXI@Z
// FUNCTION: SHH 0x106fc120 ??_ETItemModifiedShort@@UAEPAXI@Z
// FUNCTION: SHH 0x106fc210 ??_ETItemString@@UAEPAXI@Z
// FUNCTION: SHH 0x106fc440 ??_ETItemStandardFlags@@UAEPAXI@Z
// FUNCTION: SHH 0x106fc720 ??_GTItemRotationDir@@UAEPAXI@Z
// FUNCTION: SHH 0x106fca00 ??_GTItemReverseRotationDir@@UAEPAXI@Z
// FUNCTION: SHH 0x106fcaa0 ??_ETItemRotationAngle@@UAEPAXI@Z
// FUNCTION: SHH 0x106fcb70 ??_GTItemAggression@@UAEPAXI@Z
// FUNCTION: SHH 0x106fcc80 ??_ETItemCharState@@UAEPAXI@Z
// FUNCTION: SHH 0x106fcf00 ??_ETItemCharSeqCategory@@UAEPAXI@Z
// FUNCTION: SHH 0x106fd000 ??_ETItemCounterCategory@@UAEPAXI@Z
// FUNCTION: SHH 0x106fd600 ??_ETItemMoveCondition@@UAEPAXI@Z
// FUNCTION: SHH 0x106fd650 ??_GTItemMoveRequirement@@UAEPAXI@Z
// FUNCTION: SHH 0x106fd7b0 ??_ETItemCharSubClass@@UAEPAXI@Z
// FUNCTION: SHH 0x106fd960 ??_GTItemPickup@@UAEPAXI@Z
// FUNCTION: SHH 0x106fda60 ??_GTItemStunDamage@@UAEPAXI@Z
