#include "AttackTable.h"
#include "StdDynArray.hpp"
#include "../TGCoreInterface.h"
#include "csvtable.h"
struct TItemBase;
struct TTableField;
unsigned int MoveCondition_Get(const char* pName); // defined later in this unit
#include "../../GScriptCore/ScriptCharacter.h"
// Attack-table statics at PC 0x11a9f890 (attack name) and 0x11a9fb98 (current field); LoadTable uses them too.
// Provisional names until LoadTable is decoded.
static const char* s_szCurrentAttack;
static TTableField* s_pCurrentField;
static TAttackTable* s_pTableHead;
int s_nSubClasses;
char s_szSubClasses[24][32];
static TCSVStringTable* g_pStringTable;
// FUNCTION: SHH 0x106fb8d0
TTableField::TTableField(const TString& _fieldName)
{
	fieldName = _fieldName;
}

// FUNCTION: SHH 0x106fe8d0
TTableField::~TTableField()
{
	ClearAndDelete(dData);
}














// STUB: SHH 0x106f4b50 static ?InvalidTableEntry@@YAXABUTString@@@Z
// The retail error formatting differs in length and referents.
static void InvalidTableEntry(const TString& data)
{
	TString display;
	if (s_szCurrentAttack != 0)
	{
		display = TString("Attack table error!\nAttack '%s', field '%s'\n", s_szCurrentAttack, s_pCurrentField->fieldName.GetBufPtr());
	}
	else
	{
		display = TString("Attack table error!\nInvalid attack\n");
	}
	display.Append(data);
	Abort(TErrorString(display));
}
// FUNCTION: SHH 0x106f9680 static ?RangeCheck@@YAXHHH@Z
// blocked: static RangeCheck(int): object reports no definition (tool MISSING)static RangeCheck(int,int,int)
static void RangeCheck(int value, int min, int max)
{
	if (value < min || value > max)
	{
		InvalidTableEntry(TString("Value %d is out of range %d to %d", value, min, max));
	}
}

// FUNCTION: SHH 0x106f9710 static ?RangeCheck@@YAXMMM@Z
// blocked: static RangeCheck(float): object reports no definition (tool MISSING)static RangeCheck(float,float,float)
static void RangeCheck(float value, float min, float max)
{
	if (value < min || value > max)
	{
		InvalidTableEntry(TString("Value %f is out of range %f to %f", value, min, max));
	}
}











// FUNCTION: SHH 0x106fb960
void TItemByte::Process(void* pAddress, const char* source)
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





// FUNCTION: SHH 0x106fbaa0
void TItemPowerRank::Process(void* pAddress, const char* source)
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









// FUNCTION: SHH 0x106fbc10
void TItemUnit::Process(void* pAddress, const char* source)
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
void TItemShort::Process(void* pAddress, const char* source)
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












// STUB: SHH 0x106fbec0
// blocked: TItemModifiedShort::Process 95.8% (480/480 bytes)
void TItemModifiedShort::Process(void* pAddress, const char* source)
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







void TItemString::Process(void* pAddress, const char* source) // STUB: SHH 0x106fc160
{
	if (*source == 0 && mustContainData)
	{
		TString error("String value must be non-zero length");
		InvalidTableEntry(error);
	}
	*(unsigned short*)pAddress = g_pStringTable->Insert(source, false);
}










// STUB: SHH 0x106fc250
// blocked: TItemStandardFlags::Process 23.1% (390 vs 389 bytes)
void TItemStandardFlags::Process(void* pAddress, const char* source)
{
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
		{ 0x0, "Quick" },
		{ 0, 0 }
	};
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
	const char* pName = source;
	bool bNotFound = true;
	for (int i = 0; data[i].pDesc != 0; i++)
	{
		if (StrICmp(data[i].pDesc, pName) == 0)
		{
			*(unsigned int*)pAddress |= data[i].value;
			bNotFound = false;
			break;
		}
	}
	if (bNotFound)
	{
		TString errorList("The state must be one of the following (case doesn't matter): ");
		for (int j = 0; data[j].pDesc != 0; j++)
		{
			errorList.Append(TString("\t%s\n", data[j].pDesc));
		}
		InvalidTableEntry(errorList);
	}
}



















































// STUB: SHH 0x106fc480
// blocked: TItemRotationDir::Process 95.9% (537/537 bytes)
void TItemRotationDir::Process(void* pAddress, const char* source)
{
	const char* pName;
	TAngleLookup lookup[] =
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
	pName = source;
	for (int i = 0; lookup[i].pDesc != 0; i++)
	{
		if (StrICmp(lookup[i].pDesc, pName) == 0)
		{
			*(unsigned char*)pAddress = lookup[i].angle;
			return;
		}
	}
	if (TOpCharArray::IsInt(source))
	{
		int value = AToI(source);
		value <<= 8;
		value /= 360;
		while (value < 0)
		{
			value += 256;
		}
		while (value > 255)
		{
			value -= 256;
		}
		*(unsigned char*)pAddress = value;
		return;
	}
	if (defaultValid)
	{
		*(unsigned char*)pAddress = defaultValue;
		return;
	}
	TString errorList("Your rotation angle must be a value from one of the following (case doesn't matter): ");
	for (int i = 0; lookup[i].pDesc != 0; i++)
	{
		errorList.Append(TString("\t%s (angle %d)\n", lookup[i].pDesc, (int)((float)lookup[i].angle * 360.0 / 256.0)));
	}
	InvalidTableEntry(errorList);
}
















// STUB: SHH 0x106fc760
// blocked: TItemReverseRotationDir::Process 95.9% (537/537 bytes)
void TItemReverseRotationDir::Process(void* pAddress, const char* source)
{
	const char* pName;
	TAngleLookup lookup[] =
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
	pName = source;
	for (int i = 0; lookup[i].pDesc != 0; i++)
	{
		if (StrICmp(lookup[i].pDesc, pName) == 0)
		{
			*(unsigned char*)pAddress = lookup[i].angle;
			return;
		}
	}
	if (TOpCharArray::IsInt(source))
	{
		int value = AToI(source);
		value <<= 8;
		value /= 360;
		while (value < 0)
		{
			value += 256;
		}
		while (value > 255)
		{
			value -= 256;
		}
		*(unsigned char*)pAddress = value;
		return;
	}
	if (defaultValid)
	{
		*(unsigned char*)pAddress = defaultValue;
		return;
	}
	TString errorList("Your rotation angle must be a value from one of the following (case doesn't matter): ");
	for (int i = 0; lookup[i].pDesc != 0; i++)
	{
		errorList.Append(TString("\t%s (angle %d)\n", lookup[i].pDesc, (int)((float)lookup[i].angle * 360.0 / 256.0)));
	}
	InvalidTableEntry(errorList);
}









// FUNCTION: SHH 0x106fca40
void TItemRotationAngle::Process(void* pAddress, const char* source)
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






// FUNCTION: SHH 0x106fcae0
void TItemAggression::Process(void* pAddress, const char* source)
{
	*(TIDString*)pAddress = TIDStringLiteral(source);
}








// STUB: SHH 0x106fcbb0
// blocked: TItemCharState::Process 31.8% (173 vs 165 bytes)
void TItemCharState::Process(void* pAddress, const char* source)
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







// STUB: SHH 0x106fccc0
// blocked: TItemCharSeqCategory::Process 14.3% (462 vs 461 bytes), EH funclet referent
void TItemCharSeqCategory::Process(void* pAddress, const char* source)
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
	unsigned int bits = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(source);
	bool bNegated = false;
	if (bits == 0 && *source == '!')
	{
		bits = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(source + 1);
		bNegated = true;
	}
	if (bits != 0)
	{
		TBitField<96>* pBits = bNegated ? (TBitField<96>*)((char*)pAddress + offsetNotCategories - offset) : (TBitField<96>*)pAddress;
		pBits->Set(bits);
	}
	else if (StrICmp(source, "!") != 0)
	{
		TString* pClasses = (TString*)((char*)pAddress + offsetClasses - offset);
		if (pClasses->IsEmpty())
		{
			*pClasses = source;
		}
		else
		{
			pClasses->Append(TString(",%s", source));
		}
	}
}




// STUB: SHH 0x106fcf40
// blocked: TItemCounterCategory::Process 35.1% (154 vs 147 bytes)
void TItemCounterCategory::Process(void* pAddress, const char* source)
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




// STUB: SHH 0x106fd040
// blocked: TItemMoveCondition::Process 34.0% (156 vs 149 bytes)
void TItemMoveCondition::Process(void* pAddress, const char* source)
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





// FUNCTION: SHH 0x106fd640
void TItemMoveRequirement::Process(void* pAddress, const char* source)
{
}










// STUB: SHH 0x106fd690
// blocked: TItemCharSubClass::Process 24.1% (232 vs 229 bytes), EH funclet referent
void TItemCharSubClass::Process(void* pAddress, const char* source)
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


// STUB: SHH 0x106fd7f0
// blocked: TItemPickup::Process 18.0% (322 vs 291 bytes), EH funclet referent
void TItemPickup::Process(void* pAddress, const char* source)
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







// STUB: SHH 0x106fd9a0
// blocked: TItemStunDamage::Process 35.1% (151 vs 144 bytes)
void TItemStunDamage::Process(void* pAddress, const char* source)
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


























// FUNCTION: SHH 0x106f2fa0
TAttackTable::TAttackTable()
{
	m_bSpecialModified = false;
	m_attackNameMap = 0;
}

// FUNCTION: SHH 0x106f3020
// blocked: TAttackTable::~TAttackTable 81.1% (89 vs 90 bytes)
TAttackTable::~TAttackTable()
{
}

// STUB: SHH 0x106f3080
// blocked: TAttackTable::SpecialModification 91.9% (209/209 bytes)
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

// FUNCTION: SHH 0x106f3160
void TAttackTable::InitAfterLoad()
{
}

// STUB: SHH 0x106f3170
// blocked: TAttackTable::GetAttackEntry 44.8% (54 vs 58 bytes)
const TAttackEntry* TAttackTable::GetAttackEntry(int idxMove)
{
	if (idxMove >= 0 && idxMove < count_attack)
	{
		return &Get_Attack()[idxMove];
	}
	else
		return 0;
}

// STUB: SHH 0x106f31b0
// bool TAttackTable::Get(TAttackInfo& dst, int idxMove)


// STUB: SHH 0x106f37d0
// blocked: TAttackTable::GetIndexOf 90.6% (426/426 bytes), EH funclet referent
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

void TAttackTable::LinkSequencesToTable(const scripting::TScriptCharacter* pDst, unsigned char type) // STUB: SHH 0x106f3980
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

// STUB: SHH 0x106f3aa0
// TAttackTable* TAttackTable::Cache(const char* szTableName, const scripting::TScriptCharacter* pDst, unsigned char type)
// STUB: SHH 0x106f46a0
// blocked: TAttackTable::Uncache 49.8% (408 vs 402 bytes), EH funclet referent
void TAttackTable::Uncache(TAttackTable* pTable, bool bDeleteIfNoRefs)
{
	if (pTable == 0)
	{
		return;
	}
	if (pTable->pLockInfo->lockCount != 0)
	{
		pTable->pLockInfo->lockCount--;
	}
	if (bDeleteIfNoRefs && pTable->pLockInfo->lockCount == 0)
	{
		if (pTable->pPrev != 0)
		{
			pTable->pPrev->pNext = pTable->pNext;
		}
		else
		{
			s_pTableHead = pTable->pNext;
		}
		if (pTable->pNext != 0)
		{
			pTable->pNext->pPrev = pTable->pPrev;
		}
		TTableLockInfo* pLock = pTable->pLockInfo;
		delete pLock;
		pTable->pLockInfo = 0;
		TMap<TIDString,int>* pMap = pTable->m_attackNameMap;
		delete pMap;
		pTable->m_attackNameMap = 0;
		Mem_Free(pTable);
	}
}



void TTableField::Process(TAttackEntry& entry, TArray<char const *>& dList) // STUB: SHH 0x106f4840
{


	// statement

	// statement

	// statement




	// statement

	// statement
	// statement
	// statement
	// statement


	// statement

	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement

	// statement
	// statement






	// statement

	// statement
	// statement


}
// STUB: SHH 0x106f4c80
// blocked: TTableFieldMomentum::Process 91.9% (223/223 bytes)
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

// STUB: SHH 0x106f4e00
// blocked: TTableFieldMultiString::Process 54.1% (153 vs 159 bytes)
void TTableFieldMultiString::Process(TAttackEntry& entry, TArray<char const *>& dList)
{
	TItemBase* pItem = dData.At(0);
	char* pEntry = (char*)&entry;
	int offset = pItem->offset;
	int count = dList.Length();
	if (count != 0)
	{
		for (int i = 0; i < count; i++)
		{
			pItem->Process(pEntry + offset, dList.At(i));
		}
	}
	else
	{
		pItem->Process(pEntry + offset, "");
	}
}

// FUNCTION: SHH 0x106f4ea0
TString TAttackTable::GetTableName()
{
	return pLockInfo->lockName;
}

// STUB: SHH 0x106f4ee0
// TAttackTable* TAttackTable::LoadTable(const TString& fullPath)


// STUB: SHH 0x106f97c0
// blocked: TAttackInfo::Clear 92.8% (488/488 bytes)
void TAttackInfo::Clear()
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
	MemSet(&momentumData, 0, sizeof(momentumData));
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
template TArray<TItemBase*>::TArray();
template TArray<TItemBase*>::~TArray();
template void TArray<TItemBase*>::OnHeapSwitch();
template void TArray<TItemBase*>::OnHeapReset();
template int TArray<TItemBase*>::Add(TItemBase* const&);
template TArray<TTableField*>::~TArray();
template void TArray<TTableField*>::OnHeapSwitch();
template void TArray<TTableField*>::OnHeapReset();
template int TArray<TTableField*>::Add(TTableField* const&);
template void TArray<TItemBase*>::Clear();
template TItemBase*& TArray<TItemBase*>::At(int);
template void TArray<TItemBase*>::Expand(int);
template void TArray<TItemBase*>::MoveToNewBuffer();
template void TArray<TTableField*>::Clear();
template TTableField*& TArray<TTableField*>::At(int);
template void TArray<TTableField*>::Expand(int);
template void TArray<TTableField*>::MoveToNewBuffer();
template void TArray<TItemBase*>::SetAllocLength(int);
template TItemBase** TArray<TItemBase*>::Allocate(int);
template void TArray<TTableField*>::SetAllocLength(int);
template TTableField** TArray<TTableField*>::Allocate(int);
template void TArray<TItemBase*>::Erase(TItemBase**, TItemBase**);
template void TArray<TTableField*>::Erase(TTableField**, TTableField**);
// FUNCTION: SHH 0x106fe960 ??$ClearAndDelete@U?$TArray@PAUTItemBase@@@@@@YAXAAU?$TArray@PAUTItemBase@@@@@Z
template void ClearAndDelete<TArray<TItemBase*> >(TArray<TItemBase*>&);

// FUNCTION: SHH 0x106fe2f0 ??0?$TArray@UTAttackEntry@@@@QAE@XZ
template TArray<TAttackEntry>::TArray();
// FUNCTION: SHH 0x106fe370 ??1?$TArray@UTAttackEntry@@@@UAE@XZ
template TArray<TAttackEntry>::~TArray();
// FUNCTION: SHH 0x106fe470 ?OnHeapSwitch@?$TArray@UTAttackEntry@@@@UAEXXZ
template void TArray<TAttackEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x106fe4b0 ?OnHeapReset@?$TArray@UTAttackEntry@@@@UAEXXZ
template void TArray<TAttackEntry>::OnHeapReset();
// FUNCTION: SHH 0x106fe580 ?Add@?$TArray@UTAttackEntry@@@@QAEHABUTAttackEntry@@@Z
template int TArray<TAttackEntry>::Add(TAttackEntry const&);
// blocked: ClearAndDelete<TArray<TTableField*>> 98.2% (168/168 bytes)
// STUB: SHH 0x106fe7f0 ??$ClearAndDelete@U?$TArray@PAUTTableField@@@@@@YAXAAU?$TArray@PAUTTableField@@@@@Z
template void ClearAndDelete<TArray<TTableField*> >(TArray<TTableField*>&);
// FUNCTION: SHH 0x106ff410 ?At@?$TArray@UTAttackEntry@@@@QAEAAUTAttackEntry@@H@Z
template TAttackEntry& TArray<TAttackEntry>::At(int);
// FUNCTION: SHH 0x106ff510 ?Expand@?$TArray@UTAttackEntry@@@@AAEXH@Z
template void TArray<TAttackEntry>::Expand(int);
// FUNCTION: SHH 0x106ff5b0 ?MoveToNewBuffer@?$TArray@UTAttackEntry@@@@AAEXXZ
template void TArray<TAttackEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x106ff630 ??$Destroy@PAUTAttackEntry@@@opt@@YAXPAUTAttackEntry@@0@Z
template void opt::Destroy<TAttackEntry*>(TAttackEntry*, TAttackEntry*);
// FUNCTION: SHH 0x106ffa90 ?SetAllocLength@?$TArray@UTAttackEntry@@@@QAEXH@Z
template void TArray<TAttackEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x106ffc10 ?Allocate@?$TArray@UTAttackEntry@@@@CAPAUTAttackEntry@@H@Z
template TAttackEntry* TArray<TAttackEntry>::Allocate(int);
// FUNCTION: SHH 0x106ffef0 ?Erase@?$TArray@UTAttackEntry@@@@QAEXPAUTAttackEntry@@0@Z
template void TArray<TAttackEntry>::Erase(TAttackEntry*, TAttackEntry*);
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
