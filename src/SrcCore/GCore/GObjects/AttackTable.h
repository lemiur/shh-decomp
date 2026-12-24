#ifndef ATTACKTABLE_H
#define ATTACKTABLE_H

#include "StdString.h"
#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "StdMap.h"
#include "../../GScriptCore/Scripting.h"
#include "GenericTable.h"

struct TItemBase;
struct TAttackEntry;
struct TAttackInfo;
struct TIDString;
struct TString;
namespace scripting { struct TScriptCharacter; }
template <class T0, class T1> struct TMap;
// How an attacker turns toward its target and closes in on it. offset is an angle, 256 for a full circle.
struct TTableRep_Homing {
	unsigned char nTicks; /* +0x000 */
	unsigned char offset; /* +0x001 */
	short degreesPerSecond; /* +0x002 */
	short scootDistance; /* +0x004 */
	short maxScootMove; /* +0x006 */
	void Clear() { scootDistance = -1; degreesPerSecond = 0; maxScootMove = -1; offset = 0; nTicks = 0; } // attacktable.h:97
}; // sizeof 0x8
// The push that a hit gives, with a separate value for a blocked hit.
struct TTableRep_MomentumAttack {
	short x; /* +0x000 */
	short y; /* +0x002 */
	short z; /* +0x004 */
	short block; /* +0x006 */
	unsigned char bSpecified; /* +0x008 */
	unsigned char pad_2; /* +0x009 */
	void Clear() { MemSet(this, 0, sizeof(*this)); } // attacktable.h:76
}; // sizeof 0xA
// When an attack can reach a target: distance, height, both facing angles, plus the homing that follows.
struct TAttackRep_AITrans {
	unsigned char autoGenGroup; /* +0x000 */
	unsigned char targetAngle; /* +0x001 */
	short arcLength; /* +0x002 */
	short minRange; /* +0x004 */
	short minPlayerRange; /* +0x006 */
	short maxRange; /* +0x008 */
	short minVRange; /* +0x00A */
	short maxVRange; /* +0x00C */
	short speed; /* +0x00E */
	short open; /* +0x010 */
	short safeCheckX; /* +0x012 */
	short safeCheckZ; /* +0x014 */
	unsigned char enemyFacingAngle; /* +0x016 */
	short facingArcLength; /* +0x018 */
	TTableRep_Homing homing; /* +0x01A */
	TAttackRep_AITrans() { Clear(); } // attacktable.h:120
	void Clear() { autoGenGroup = 0; targetAngle = 0; arcLength = 0; minRange = 0; minPlayerRange = 0; maxRange = 32767; minVRange = -32; maxVRange = 72; speed = 0; open = 0; safeCheckX = 0; safeCheckZ = 0; enemyFacingAngle = 0; facingArcLength = 0; homing.Clear(); } // attacktable.h:125 // FUNCTION: SHH 0x10465130
}; // sizeof 0x22
// The power level of an attack and one bit for each rank. The game defines no ranks, so the bits stay 0.
struct TPowerLevelRank {
	unsigned char powerLevel; /* +0x000 */
	unsigned int rankFlags; /* +0x004 */
	TPowerLevelRank() { powerLevel = 0; rankFlags = 0; } // attacktable.h:255
}; // sizeof 0x8
// One attack as stored in a loaded table. Four of its texts are kept as indexes into the table's strings.
struct TAttackEntry {
	unsigned short sAttack; /* +0x000 */
	unsigned short attackers; /* +0x002 */
	unsigned int states; /* +0x004 */
	TBitField<96> enemyCategories; /* +0x008 */
	TBitField<96> notEnemyCategories; /* +0x014 */
	TString enemyClasses; /* +0x020 */
	TPowerLevelRank powerLevelRank; /* +0x024 */
	unsigned char pad_1; /* +0x02C */
	short damage; /* +0x02E */
	short damageTicks; /* +0x030 */
	short damageAttacker; /* +0x032 */
	unsigned char pad_2; /* +0x034 */
	unsigned char pad_3; /* +0x035 */
	short timingLengthMod; /* +0x036 */
	short timingLengthMod2; /* +0x038 */
	TTableRep_MomentumAttack momentumData; /* +0x03A */
	unsigned int flags; /* +0x044 */
	unsigned int conditions; /* +0x048 */
	TString weaponName; /* +0x04C */
	TString ammoName; /* +0x050 */
	unsigned short sSound; /* +0x054 */
	unsigned short sFX; /* +0x056 */
	TAttackRep_AITrans aiTrans; /* +0x058 */
	float bias; /* +0x07C */
	unsigned int requirementFlags_OBSOLETE; /* +0x080 */
	unsigned int countersLocationOBSELETE; /* +0x084 */
	int stunDamage; /* +0x088 */
	short slayerPower; /* +0x08C */
	float delaymin; /* +0x090 */
	float delaymax; /* +0x094 */
	float probability; /* +0x098 */
	TIDString aggression; /* +0x09C */
	short confidenceMin; /* +0x0A8 */
	short confidenceMax; /* +0x0AA */
	unsigned short sWoundDamageType; /* +0x0AC */
	short dummy; /* +0x0AE */
	TAttackEntry() {} // attacktable.h:314
	TAttackEntry(const void* __formal) : sAttack(0), attackers(0), states(0), pad_1(0), damage(0), damageTicks(0), damageAttacker(0), pad_2(0), pad_3(0), timingLengthMod(0), timingLengthMod2(0), flags(0), conditions(0), sSound(0), sFX(0), bias(0.0f), requirementFlags_OBSOLETE(0), countersLocationOBSELETE(0), stunDamage(0), slayerPower(0), delaymin(0.0f), delaymax(0.0f), probability(0.0f), aggression(""), confidenceMin(-128), confidenceMax(-128), sWoundDamageType(0), dummy(0) { momentumData.Clear(); } // attacktable.h:347
}; // sizeof 0xB0
// The data of one attack as handed out by TAttackTable::Get(), with its texts looked up.
struct TAttackInfo { // FUNCTION: SHH 0x10465220
	const char* attack_OLDFORMAT; /* +0x000 */
	const char* attackers[24]; /* +0x004 */
	unsigned int states; /* +0x064 */
	TBitField<96> enemyCategories; /* +0x068 */
	TBitField<96> notEnemyCategories; /* +0x074 */
	TString enemyClasses; /* +0x080 */
	unsigned int countersLocationOBSELETE; /* +0x084 */
	int stunDamage; /* +0x088 */
	int powerLevel; /* +0x08C */
	int rankFlags; /* +0x090 */
	short damage; /* +0x094 */
	short damageAttacker; /* +0x096 */
	short damageTicks; /* +0x098 */
	TTableRep_MomentumAttack momentumData; /* +0x09A */
	short timingLengthMod; /* +0x0A4 */
	short timingLengthMod2; /* +0x0A6 */
	unsigned int flags; /* +0x0A8 */
	unsigned int conditions; /* +0x0AC */
	TString weaponName; /* +0x0B0 */
	TString ammoName; /* +0x0B4 */
	TIDString fx; /* +0x0B8 */
	TAttackRep_AITrans aiTrans; /* +0x0C4 */
	float bias; /* +0x0E8 */
	unsigned int requirementFlags_OBSOLETE; /* +0x0EC */
	short slayerPower; /* +0x0F0 */
	float delaymin; /* +0x0F4 */
	float delaymax; /* +0x0F8 */
	float probability; /* +0x0FC */
	TIDString woundDamageType; /* +0x100 */
	TAttackInfo() { Clear(); } // attacktable.h:180 // FUNCTION: SHH 0x10465010
	void Clear(); // attacktable.cpp:1578
}; // sizeof 0x10C
// The attacks from one CSV file. The entries and their texts follow the table in the same memory block.
struct TAttackTable : public TGenericTable /* +0x0 */ {
	int count_attack; /* +0x008 */
	int count_string; /* +0x00C */
	int offset_attack; /* +0x010 */
	int offset_string; /* +0x014 */
	int m_nSubClasses; /* +0x018 */
	char m_szSubClasses[24][32]; /* +0x01C */
	TAttackTable(); // attacktable.cpp:829
	virtual ~TAttackTable(); // override, attacktable.cpp:835
	void InitAfterLoad(); // attacktable.cpp:862
	bool Get(TAttackInfo& dst, int idxMove); // attacktable.cpp:875
	const TAttackEntry* GetAttackEntry(int idxMove); // attacktable.cpp:866
	int GetIndexOf(TIDString); // attacktable.cpp:994
	TString GetTableName(); // attacktable.cpp:1316
	static TAttackTable* Cache(const char* szTableName, const scripting::TScriptCharacter* pDst, unsigned char type); // attacktable.cpp:1030
	static void Uncache(TAttackTable* pTable, bool bDeleteIfNoRefs); // attacktable.cpp:1183
	void SpecialModification(float radiusChange); // attacktable.cpp:841
protected:
	TAttackTable* pNext; /* +0x31C */
	TAttackTable* pPrev; /* +0x320 */
	TArray<int> dSound; /* +0x324 */
	TMap<TIDString,int>* m_attackNameMap; /* +0x344 */
	static TAttackTable* LoadTable(const TString& fullPath); // attacktable.cpp:1321
	TAttackEntry* Get_Attack() { return (TAttackEntry*)((char*)this + offset_attack); } // attacktable.h:228
	const char* Get_String(short index) { short offset = ((short*)((char*)this + offset_string))[index]; return (char*)this + offset_string + offset; } // attacktable.h:230
private:
	void LinkSequencesToTable(const scripting::TScriptCharacter* pDst, unsigned char type); // attacktable.cpp:1012
	bool m_bSpecialModified; /* +0x348 */
}; // sizeof 0x34C
// One column of the CSV file, with a reader for each value that a cell can hold.
struct TTableField {
	TString fieldName; /* +0x004 */
	TArray<TItemBase *> dData; /* +0x008 */
	TTableField(const TString& _fieldName); // attacktable.cpp:51
	~TTableField(); // attacktable.cpp:52
	virtual void Process(TAttackEntry& entry, TArray<char const *>& dList); // vtbl slot 0, attacktable.cpp:1211
}; // sizeof 0x28
// The "Momentum" column, whose numbers change their meaning with how many there are.
struct TTableFieldMomentum : public TTableField {
	TTableFieldMomentum(const TString& _fieldName) : TTableField(_fieldName) {} // attacktable.cpp:803
	virtual void Process(TAttackEntry& entry, TArray<char const *>& dList); // override, attacktable.cpp:1260
}; // sizeof 0x28
// The "Damage" column, written as damage(ticks) for the target, then for the attacker.
struct TTableFieldDamage : public TTableField {
	TTableFieldDamage(const TString& _fieldName) : TTableField(_fieldName) {} // attacktable.cpp:809
	virtual void Process(TAttackEntry& entry, TArray<char const *>& dList); // override, attacktable.cpp:1285
}; // sizeof 0x28
// A column that is skipped.
struct TTableFieldBlank : public TTableField {
	TTableFieldBlank();
	virtual void Process(TAttackEntry& entry, TArray<char const *>& dList); // override, attacktable.cpp:1294
}; // sizeof 0x28
// A column that holds any number of values, all passed to the same reader.
struct TTableFieldMultiString : public TTableField {
	TTableFieldMultiString(const TString& _fieldName) : TTableField(_fieldName) {} // attacktable.cpp:821
	virtual void Process(TAttackEntry& entry, TArray<char const *>& dList); // override, attacktable.cpp:1299
}; // sizeof 0x28
// Reads one value of a cell and stores it at a fixed offset in the attack entry.
struct TItemBase {
	bool optional; /* +0x004 */
	int offset; /* +0x008 */
	TItemBase() : optional(false), offset(-1) {} // attacktable.cpp:40
	virtual ~TItemBase() {} // vtbl slot 0, attacktable.cpp:41
	TItemBase* Optional() { optional = true; return this; } // attacktable.cpp:43
	virtual void Process(void*, const char*) = 0; // vtbl slot 1
}; // sizeof 0xC
// Reader for a whole number stored in one byte.
struct TItemByte : public TItemBase {
	int defaultValue; /* +0x00C */
	int min; /* +0x010 */
	int max; /* +0x014 */
	TItemByte(int _offset, unsigned char _min, unsigned char _max) { min = _min; max = _max; offset = _offset; } // attacktable.cpp:97
	TItemByte* SetDefault(unsigned char _defaultValue) { optional = true; defaultValue = _defaultValue; return this; } // attacktable.cpp:98
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:100
}; // sizeof 0x18
// Reader for the power level. A rank name was meant to work too, but no ranks exist: it is a table error.
struct TItemPowerRank : public TItemBase {
	TItemPowerRank(int _offset) { offset = _offset; } // attacktable.cpp:117
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:119
}; // sizeof 0xC
// Reader for a number with a fraction.
struct TItemUnit : public TItemBase {
	float defaultValue; /* +0x00C */
	float min; /* +0x010 */
	float max; /* +0x014 */
	TItemUnit(int _offset, float _min, float _max) { min = _min; max = _max; offset = _offset; } // attacktable.cpp:147
	TItemUnit* SetDefault(float _defaultValue) { optional = true; defaultValue = _defaultValue; return this; } // attacktable.cpp:148
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:150
}; // sizeof 0x18
// Reader for a whole number stored in two bytes.
struct TItemShort : public TItemBase {
	int defaultValue; /* +0x00C */
	int min; /* +0x010 */
	int max; /* +0x014 */
	TItemShort(int _offset, short _min, short _max) { min = _min; max = _max; offset = _offset; } // attacktable.cpp:193
	TItemShort* SetDefault(short _defaultValue) { optional = true; defaultValue = _defaultValue; return this; } // attacktable.cpp:194
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:196
}; // sizeof 0x18
// Reader for a pair such as "20(35)": a value for the AI and a different one for the player.
struct TItemModifiedShort : public TItemBase {
	int defaultValue; /* +0x00C */
	int min; /* +0x010 */
	int max; /* +0x014 */
	int index; /* +0x018 */
	int offset2; /* +0x01C */
	TItemModifiedShort(int _offset, int _offset2, short _min, short _max) { min = _min; max = _max; offset = _offset; offset2 = _offset2; } // attacktable.cpp:225
	TItemModifiedShort* SetDefault(short _defaultValue) { optional = true; defaultValue = _defaultValue; return this; } // attacktable.cpp:226
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:228
}; // sizeof 0x20
// Reader for a text.
struct TItemString : public TItemBase {
	bool mustContainData; /* +0x00C */
	TItemString(int _offset, bool _mustContainData) { offset = _offset; mustContainData = _mustContainData; } // attacktable.cpp:264
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:266
}; // sizeof 0x10
// Reader for the named attack flags, such as "Dodge" or "AntiBlock".
struct TItemStandardFlags : public TItemBase {
	bool mustContainData; /* +0x00C */
	struct TStandardFlagsLookup {
		unsigned int value; /* +0x000 */
		const char* pDesc; /* +0x004 */
	}; // sizeof 0x8
	TItemStandardFlags(int _offset, bool _mustContainData) { offset = _offset; optional = true; mustContainData = _mustContainData; } // attacktable.cpp:283
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:285
}; // sizeof 0x10
// Reader for a direction, given by a name such as "FrontRight" or in degrees. Stored in 256ths of a circle.
struct TItemRotationDir : public TItemBase {
	bool defaultValid; /* +0x00C */
	int defaultValue; /* +0x010 */
	struct TAngleLookup {
		char* pDesc; /* +0x000 */
		unsigned char angle; /* +0x004 */
	}; // sizeof 0x8
	TItemRotationDir(int _offset) { offset = _offset; defaultValid = false; } // attacktable.cpp:408
	TItemRotationDir* SetDefault(unsigned char angle) { defaultValid = true; defaultValue = angle; return this; } // attacktable.cpp:409
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:412
}; // sizeof 0x14
// Same, but with left and right swapped for the named directions. Degrees are not mirrored.
struct TItemReverseRotationDir : public TItemBase {
	bool defaultValid; /* +0x00C */
	int defaultValue; /* +0x010 */
	struct TAngleLookup {
		char* pDesc; /* +0x000 */
		unsigned char angle; /* +0x004 */
	}; // sizeof 0x8
	TItemReverseRotationDir(int _offset) { offset = _offset; defaultValid = false; } // attacktable.cpp:474
	TItemReverseRotationDir* SetDefault(unsigned char angle) { defaultValid = true; defaultValue = angle; return this; } // attacktable.cpp:475
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:478
}; // sizeof 0x14
// Reader for the width of an angle in degrees.
struct TItemRotationAngle : public TItemBase {
	bool defaultValid; /* +0x00C */
	int defaultValue; /* +0x010 */
	TItemRotationAngle(int _offset) { offset = _offset; defaultValid = false; } // attacktable.cpp:534
	TItemRotationAngle* SetDefault(short angle) { defaultValid = true; defaultValue = angle; return this; } // attacktable.cpp:535
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:537
}; // sizeof 0x14
// Reader for the aggression level that an AI needs for the attack.
struct TItemAggression : public TItemBase {
	TItemAggression(int _offset) { offset = _offset; optional = true; } // attacktable.cpp:551
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:554
}; // sizeof 0xC
// Reader for the names of character states.
struct TItemCharState : public TItemBase {
	bool mustContainData; /* +0x00C */
	TItemCharState(int _offset, bool _mustContainData) { offset = _offset; mustContainData = _mustContainData; } // attacktable.cpp:563
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:566
}; // sizeof 0x10
// Reader for enemy sequence categories, "!" before one to exclude it. Other names count as enemy classes.
struct TItemCharSeqCategory : public TItemBase {
	bool mustContainData; /* +0x00C */
	int offsetNotCategories; /* +0x010 */
	int offsetClasses; /* +0x014 */
	TItemCharSeqCategory(int _offset, int _offsetNotCategories, int _offsetClasses, bool _mustContainData) : offsetNotCategories(_offsetNotCategories), offsetClasses(_offsetClasses) { offset = _offset; mustContainData = _mustContainData; } // attacktable.cpp:592
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:595
}; // sizeof 0x18
// Reader for the obsolete "Counter" column. It stores nothing.
struct TItemCounterCategory : public TItemBase {
	bool mustContainData; /* +0x00C */
	TItemCounterCategory(int _offset, bool _mustContainData) { offset = _offset; mustContainData = _mustContainData; } // attacktable.cpp:640
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:643
}; // sizeof 0x10
// Reader for the names of move conditions.
struct TItemMoveCondition : public TItemBase {
	bool mustContainData; /* +0x00C */
	TItemMoveCondition(int _offset, bool _mustContainData) { offset = _offset; mustContainData = _mustContainData; } // attacktable.cpp:667
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:670
}; // sizeof 0x10
// Reader for the obsolete "Requirements" column. It stores nothing.
struct TItemMoveRequirement : public TItemBase {
	bool mustContainData; /* +0x00C */
	TItemMoveRequirement(int _offset, bool _mustContainData) { offset = _offset; mustContainData = _mustContainData; } // attacktable.cpp:694
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:697
}; // sizeof 0x10
// Reader for the class names of the characters meant to use the attack. Nothing reads the result.
struct TItemCharSubClass : public TItemBase {
	bool mustContainData; /* +0x00C */
	TItemCharSubClass(int _offset, bool _mustContainData) { offset = _offset; mustContainData = _mustContainData; } // attacktable.cpp:710
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:713
}; // sizeof 0x10
// Reader for the names of the pickup items, such as weapons, that the attack needs.
struct TItemPickup : public TItemBase {
	bool mustContainData; /* +0x00C */
	TItemPickup(int _offset, bool _mustContainData) { offset = _offset; mustContainData = _mustContainData; } // attacktable.cpp:746
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:749
}; // sizeof 0x10
// Reader for the stun damage.
struct TItemStunDamage : public TItemBase {
	bool mustContainData; /* +0x00C */
	TItemStunDamage(int _offset, bool _mustContainData) { offset = _offset; mustContainData = _mustContainData; } // attacktable.cpp:778
	virtual void Process(void* pAddress, const char* source); // override, attacktable.cpp:781
}; // sizeof 0x10

#endif
