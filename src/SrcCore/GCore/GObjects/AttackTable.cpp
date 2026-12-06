#include "AttackTable.h"
#include "StdDynArray.hpp"
#include "../TGCoreInterface.h"
#include "csvtable.h"
#include "GO.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "StdTimer.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "StdFileName.h"
struct TItemBase;
struct TTableField;
unsigned int MoveCondition_Get(const char* pName); // defined later in this unit
#include "../../GScriptCore/ScriptCharacter.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "CharScriptImplement.h"
#define SCRIPT_SUBCLASS_MAX 24
// Attack-table statics at PC 0x11a9f890 (attack name) and 0x11a9fb98 (current field); LoadTable uses them too.
// Provisional names until LoadTable is decoded.
static const char* s_szCurrentAttack;
static TTableField* s_pCurrentField;
static TAttackTable* s_pTableHead;
int s_nSubClasses;
char s_szSubClasses[SCRIPT_SUBCLASS_MAX][32];
static TCSVStringTable* g_pStringTable;
// FUNCTION: SHH 0x106fb8d0
TTableField::TTableField(const TString& _fieldName)
{
	fieldName = _fieldName;
}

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
	if (s_szCurrentAttack != 0)
	{
		display = TString("Attack table error!\nAttack '%s', field '%s'\n", s_szCurrentAttack, s_pCurrentField->fieldName.GetBufPtr());
	}
	else
	{
		display = TString("Attack table error!\nInvalid attack\n");
	}
	display.Append(data);
	Abort(display);
}
// FUNCTION: SHH 0x106f9680 static ?RangeCheck@@YAXHHH@Z

static void RangeCheck(int value, int min, int max)
{
	if (value < min || value > max)
	{
		InvalidTableEntry(TString("Value %d is out of range %d to %d", value, min, max));
	}
}

// FUNCTION: SHH 0x106f9710 static ?RangeCheck@@YAXMMM@Z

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












// FUNCTION: SHH 0x106fbec0 // MATCH-PENDING: R4, offset2 is a runtime field offset from the attack-table schema (field-description table), not a fixed struct offset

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







void TItemString::Process(void* pAddress, const char* source) // FUNCTION: SHH 0x106fc160
{
	if (*source == 0 && mustContainData)
	{
		TString error("String value must be non-zero length");
		InvalidTableEntry(error);
	}
	*(unsigned short*)pAddress = g_pStringTable->Insert(source, false);
}










// FUNCTION: SHH 0x106fc250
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
			InvalidTableEntry("String value must be non-zero length");
		}
		else
		{
			unsigned int* addr = (unsigned int*)pAddress;
			*addr = 0;
			return;
		}
	}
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
void TItemRotationDir::Process(void* pAddress, const char* source)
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
void TItemReverseRotationDir::Process(void* pAddress, const char* source)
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








// FUNCTION: SHH 0x106fcbb0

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







// FUNCTION: SHH 0x106fccc0
// blocked: TItemCharSeqCategory::Process 14.3% (462 vs 461 bytes), EH funclet referent
void TItemCharSeqCategory::Process(void* pAddress, const char* source)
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




// FUNCTION: SHH 0x106fd100
inline unsigned int MoveCondition_Get(const char* pName)
{
	if (StrICmp(pName, "CRITICAL") == 0) return 0x1;
	if (StrICmp(pName, "STUN_INSTANT") == 0) return 0x1000;
	if (StrICmp(pName, "DEATH_HEALTH") == 0) return 0x2000;
	if (StrICmp(pName, "LEFTLEG_HURT") == 0) return 0x4000;
	if (StrICmp(pName, "RIGHTLEG_HURT") == 0) return 0x8000;
	if (StrICmp(pName, "INCAPACITATED_CRITICAL") == 0) return 0x10000;
	if (StrICmp(pName, "AMMOL_CRITICAL") == 0) return 0x20000;
	if (StrICmp(pName, "AMMOM_CRITICAL") == 0) return 0x40000;
	if (StrICmp(pName, "AMMOH_CRITICAL") == 0) return 0x80000;
	if (StrICmp(pName, "UNWOUNDED") == 0) return 0x100000;
	if (StrICmp(pName, "PRECISION_MODE") == 0) return 0x200000;
	if (StrICmp(pName, "BLOCK_1HAND") == 0) return 0x400000;
	if (StrICmp(pName, "BLOCK_2HAND") == 0) return 0x800000;
	if (StrICmp(pName, "INCAPACITATED") == 0) return 0x1000000;
	if (StrICmp(pName, "WALLHUG") == 0) return 0x2000000;
	if (StrICmp(pName, "WALLHUGSHORTWALL") == 0) return 0x4000000;
	if (StrICmp(pName, "IMS_REACTION") == 0) return 0x8000000;
	if (StrICmp(pName, "IMS_ISUSING") == 0) return 0x10000000;
	if (StrICmp(pName, "SOLO") == 0) return 0x20000000;
	if (StrICmp(pName, "INAIR") == 0) return 0x1000;
	if (StrICmp(pName, "IS_RUNNING") == 0) return 0x2000;
	if (StrICmp(pName, "BB_ISBIPED") == 0) return 0x4000;
	if (StrICmp(pName, "BB_ISWALLCHARGE") == 0) return 0x8000;
	if (StrICmp(pName, "BB_ISONCEILING") == 0) return 0x10000;
	if (StrICmp(pName, "LEFTLEG_HIT") == 0) return 0x20000;
	if (StrICmp(pName, "RIGHTLEG_HIT") == 0) return 0x40000;
	if (StrICmp(pName, "WOULDKILL") == 0) return 0x80000;
	if (StrICmp(pName, "PLAYSTUNREACT") == 0) return 0x100000;
	if (StrICmp(pName, "ARMORED") == 0) return 0x200000;
	if (StrICmp(pName, "AMN_ISHF") == 0) return 0x400000;
	if (StrICmp(pName, "AMN_NEARDEATH") == 0) return 0x800000;
	if (StrICmp(pName, "BB_LEGSBROKE") == 0) return 0x1000000;
	if (StrICmp(pName, "WOULDSTUN") == 0) return 0x2000000;
	return 0;
}

// FUNCTION: SHH 0x106fd040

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










// FUNCTION: SHH 0x106fd690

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


// FUNCTION: SHH 0x106fd7f0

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







// FUNCTION: SHH 0x106fd9a0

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

TAttackTable::~TAttackTable()
{
}

// FUNCTION: SHH 0x106f3080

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

// FUNCTION: SHH 0x106f3170

const TAttackEntry* TAttackTable::GetAttackEntry(int idxMove)
{
	if (idxMove >= 0 && idxMove < count_attack)
	{
		return &Get_Attack()[idxMove];
	}
	else
		return 0;
}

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
		MemSet(&dst.momentumData, 0, sizeof(dst.momentumData));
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

// Cache defined below.
// TAttackTable* TAttackTable::Cache(const char* szTableName, const scripting::TScriptCharacter* pDst, unsigned char type)
// FUNCTION: SHH 0x106f46a0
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
		delete pTable->pLockInfo;
		pTable->pLockInfo = 0;
		delete pTable->m_attackNameMap;
		pTable->m_attackNameMap = 0;
		delete[] (unsigned char*)pTable;
	}
}
TAttackTable* TAttackTable::Cache(const char* szTableName, const scripting::TScriptCharacter* pDst, unsigned char type) // FUNCTION: SHH 0x106f3aa0
{
	if (!szTableName)
		return 0;
	TString fullPath("%s%s.%s", "Meshes\\Chars\\Common\\", szTableName, "csv");
	TString lockName("%s", szTableName, pDst->GetScriptName());
	for (TAttackTable* pScan = s_pTableHead; pScan != 0; pScan = pScan->pNext)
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
	if (s_pTableHead != 0)
		s_pTableHead->pPrev = pData;
	pData->pNext = s_pTableHead;
	pData->pPrev = 0;
	s_pTableHead = pData;

















	TTimerManager::PopTimer(__FILE__, __LINE__);
	return pData;
}





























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

// FUNCTION: SHH 0x106f4ea0
TString TAttackTable::GetTableName()
{
	return pLockInfo->lockName;
}

inline TItemBase::TItemBase() : optional(false), offset(0) {}
inline TItemByte::TItemByte(int _offset, unsigned char _min, unsigned char _max) : defaultValue(0), min(_min), max(_max) { offset = _offset; }
inline TItemPowerRank::TItemPowerRank(int _offset) { offset = _offset; }
inline TItemUnit::TItemUnit(int _offset, float _min, float _max) : defaultValue(0.0f), min(_min), max(_max) { offset = _offset; }
inline TItemShort::TItemShort(int _offset, short _min, short _max) : defaultValue(0), min(_min), max(_max) { offset = _offset; }
inline TItemModifiedShort::TItemModifiedShort(int _offset, int _offset2, short _min, short _max) : defaultValue(0), min(_min), max(_max), index(0), offset2(_offset2) { offset = _offset; }
inline TItemString::TItemString(int _offset, bool _mustContainData) : mustContainData(_mustContainData) { offset = _offset; }
inline TItemStandardFlags::TItemStandardFlags(int _offset, bool _mustContainData) : mustContainData(_mustContainData) { offset = _offset; }
inline TItemRotationDir::TItemRotationDir(int _offset) : defaultValid(false), defaultValue(0) { offset = _offset; }
inline TItemReverseRotationDir::TItemReverseRotationDir(int _offset) : defaultValid(false), defaultValue(0) { offset = _offset; }
inline TItemRotationAngle::TItemRotationAngle(int _offset) : defaultValid(false), defaultValue(0) { offset = _offset; }
inline TItemAggression::TItemAggression(int _offset) { offset = _offset; }
inline TItemCharState::TItemCharState(int _offset, bool _mustContainData) : mustContainData(_mustContainData) { offset = _offset; }
inline TItemCharSeqCategory::TItemCharSeqCategory(int _offset, int _offsetNotCategories, int _offsetClasses, bool _mustContainData) : mustContainData(_mustContainData), offsetNotCategories(_offsetNotCategories), offsetClasses(_offsetClasses) { offset = _offset; }
inline TItemCounterCategory::TItemCounterCategory(int _offset, bool _mustContainData) : mustContainData(_mustContainData) { offset = _offset; }
inline TItemMoveCondition::TItemMoveCondition(int _offset, bool _mustContainData) : mustContainData(_mustContainData) { offset = _offset; }
inline TItemMoveRequirement::TItemMoveRequirement(int _offset, bool _mustContainData) : mustContainData(_mustContainData) { offset = _offset; }
inline TItemCharSubClass::TItemCharSubClass(int _offset, bool _mustContainData) : mustContainData(_mustContainData) { offset = _offset; }
inline TItemPickup::TItemPickup(int _offset, bool _mustContainData) : mustContainData(_mustContainData) { offset = _offset; }
inline TItemStunDamage::TItemStunDamage(int _offset, bool _mustContainData) : mustContainData(_mustContainData) { offset = _offset; }

// STUB: SHH 0x106f4ee0 // 18652B CSV field-loader registration and row parsing not yet reconstructed.
TAttackTable* TAttackTable::LoadTable(const TString& fullPath)
{
	TAttackEntry entryDefault;
	TAttackEntry entryInit(0);
	TArray<TTableField*> fields;
	fields.Add(new TTableField(fullPath));
	fields[0]->dData.Add(new TItemByte(0, 0, 255));
	fields[0]->dData.Add(new TItemPowerRank(0));
	fields[0]->dData.Add(new TItemUnit(0, 0.0f, 1.0f));
	fields[0]->dData.Add(new TItemShort(0, 0, 100));
	fields[0]->dData.Add(new TItemModifiedShort(0, 0, 0, 100));
	fields[0]->dData.Add(new TItemString(0, false));
	fields[0]->dData.Add(new TItemStandardFlags(0, false));
	fields[0]->dData.Add(new TItemRotationDir(0));
	fields[0]->dData.Add(new TItemReverseRotationDir(0));
	fields[0]->dData.Add(new TItemRotationAngle(0));
	fields[0]->dData.Add(new TItemAggression(0));
	fields[0]->dData.Add(new TItemCharState(0, false));
	fields[0]->dData.Add(new TItemCharSeqCategory(0, 0, 0, false));
	fields[0]->dData.Add(new TItemCounterCategory(0, false));
	fields[0]->dData.Add(new TItemMoveCondition(0, false));
	fields[0]->dData.Add(new TItemMoveRequirement(0, false));
	fields[0]->dData.Add(new TItemCharSubClass(0, false));
	fields[0]->dData.Add(new TItemPickup(0, false));
	fields[0]->dData.Add(new TItemStunDamage(0, false));
	ClearAndDelete(fields);
	return 0;
}


// FUNCTION: SHH 0x106f97c0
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
// FUNCTION: SHH 0x106fe7f0 ??$ClearAndDelete@U?$TArray@PAUTTableField@@@@@@YAXAAU?$TArray@PAUTTableField@@@@@Z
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
