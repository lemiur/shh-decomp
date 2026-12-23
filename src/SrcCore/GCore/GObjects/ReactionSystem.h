#ifndef REACTIONSYSTEM_H
#define REACTIONSYSTEM_H

#include "AttackTable.h"

struct TAttackInfo;
struct TStrTable;
// Momentum that a table rule gives to the defender; it only counts when bSpecified is set.
struct TTableRep_MomentumAttackReaction
{
	short x;
	short y;
	short z;
	unsigned char bSpecified;
	unsigned char pad_2;
	void Clear();
};
// One row of a reaction table: what an attack must match, and the reaction that follows.
struct TReactionRule
{
	// The flag name is unrecorded.
	enum { DAMAGE_SPECIFIED = 1, DAMAGE_ATTACKER_SPECIFIED = 2, DAMAGE_TICKS_SPECIFIED = 4 };
	unsigned int flagAttacker[2];
	TBitField<128> flagMove;
	unsigned int flagAttackRankFlags;
	unsigned int flagDefender[2];
	unsigned int flagLocation;
	TBitField<96> flagCategory;
	TBitField<96> flagNotCategory;
	unsigned int flagConditions;
	TBitField<96> attackerCategory;
	TBitField<96> attackerNotCategory;
	unsigned short tbl_reaction;
	unsigned short tbl_reactionAttacker;
	short damage;
	short damageTicks;
	short damageAttacker;
	unsigned char fDamage;
	unsigned char fTimings;
	signed char timingLengthMod;
	signed char timingLengthMod2;
	unsigned short minRange;
	unsigned short maxRange;
	unsigned char tween;
	unsigned char skip;
	float blendWeight;
	unsigned char tweenAttacker;
	unsigned char skipAttacker;
	float blendWeightAttacker;
	TTableRep_MomentumAttackReaction momentumData;
	TTableRep_Homing homing;
	unsigned short flagAttackPowerLevel;
	float attackerAngleMin;
	float attackerAngleMax;
	unsigned short tbl_sound;
	unsigned short tbl_soundVolume;
	float tbl_pitch;
	float tbl_pitchVariation;
	unsigned short tbl_effect;
	unsigned short tbl_characterSkinDamageType;
	unsigned short tbl_woundDamageType;
	TReactionRule& operator=(const TReactionRule& in);
	int GetDamage(const TAttackInfo* pAttack) const;
	void SetDamage(int& setDamage) const;
	void SetDamageTicks(int& setDamageTicks) const;
};
// One REACTION block of a table: the moves it applies to and where its rules start in the rule array.
struct TReactionSubtable
{
	short dtbl_moveName[128];
	short rule_index;
	short rule_count;
};

namespace reaction
{
struct TStringArray
{
	TArray<char const *> dEntry;
	TStrTable* pStrTable;
	TStringArray();
	~TStringArray();
	void MustOwnData();
	void InitializeFromDelimitedData(const char* pInput, char* delimiter);
	void RemoveChar(char ch, int index);
};
}
// Loader data for one move of a REACTION block: its name and the number by which rules refer to it.
struct TSubtable_Move
{
	TString name;
	int index;
	int stringIndex;
};
// Loader data for one rule row as read from the .csv file, before it is packed into a TReactionRule.
struct TSubtable_Rule
{
	reaction::TStringArray dAttacker;
	TArray<int> dMove;
	unsigned int attackPowerLevel;
	unsigned int attackRankFlags;
	reaction::TStringArray dClass;
	reaction::TStringArray dLocation;
	TBitField<96> flagCategory;
	TBitField<96> flagNotCategory;
	TBitField<96> attackerCategory;
	TBitField<96> attackerNotCategory;
	unsigned int flagConditions;
	TString reaction;
	TString reactionAttacker;
	bool bMomentumSpecified;
	int momentumX;
	int momentumY;
	int momentumZ;
	int timingLengthMod;
	int timingLengthMod2;
	unsigned short minRange;
	unsigned short maxRange;
	int tween;
	int tweenAttacker;
	int skip;
	int skipAttacker;
	float blendWeight;
	float blendWeightAttacker;
	int damage;
	int damageTicks;
	int damageAttacker;
	int homingTicks;
	int homingOffset;
	int tempDummy;
	TString sound;
	float soundVolume;
	float pitch;
	float pitchVariation;
	TString effect;
	TString woundDamageType;
	TString characterSkinDamageType;
	float attackerAngleMin;
	float attackerAngleMax;
	TReactionRule rule;
	TSubtable_Rule();
};
// Loader data for one REACTION block. The first rule holds the defaults for the rules after it.
struct TSubtable
{
	TArray<TSubtable_Move *> dMove;
	TArray<TSubtable_Rule *> dRule;
	bool defaultHandler;
	TReactionSubtable subtable;
	TSubtable();
	~TSubtable();
};




























































// Stores the rule's damage in setDamage if the rule has any, otherwise leaves it alone. A negative value is a
// percentage; see GetDamage.
inline void TReactionRule::SetDamage(int& setDamage) const
{
	if (fDamage & DAMAGE_SPECIFIED)
		setDamage = damage;
}
// Stores the rule's damage ticks. Damage without ticks gives 0; a rule without either changes nothing.
inline void TReactionRule::SetDamageTicks(int& setDamageTicks) const
{
	if (fDamage & DAMAGE_TICKS_SPECIFIED)
		setDamageTicks = damageTicks;
	else if (fDamage & DAMAGE_SPECIFIED)
		setDamageTicks = 0;
}
inline TReactionRule& TReactionRule::operator=(const TReactionRule& in) // FUNCTION: SHH 0x1070efb0
{
	flagAttacker[0] = in.flagAttacker[0];
	flagAttacker[1] = in.flagAttacker[1];
	flagMove = in.flagMove;
	flagAttackPowerLevel = in.flagAttackPowerLevel;
	flagAttackRankFlags = in.flagAttackRankFlags;
	flagDefender[0] = in.flagDefender[0];
	flagDefender[1] = in.flagDefender[1];
	flagLocation = in.flagLocation;
	flagCategory = in.flagCategory;
	flagNotCategory = in.flagNotCategory;
	attackerCategory = in.attackerCategory;
	attackerNotCategory = in.attackerNotCategory;
	flagConditions = in.flagConditions;
	tbl_reaction = in.tbl_reaction;
	tbl_reactionAttacker = in.tbl_reactionAttacker;
	damage = in.damage;
	damageTicks = in.damageTicks;
	damageAttacker = in.damageAttacker;
	fDamage = in.fDamage;
	fTimings = in.fTimings;
	timingLengthMod = in.timingLengthMod;
	timingLengthMod2 = in.timingLengthMod2;
	minRange = in.minRange;
	maxRange = in.maxRange;
	tween = in.tween;
	skip = in.skip;
	blendWeight = in.blendWeight;
	tweenAttacker = in.tweenAttacker;
	skipAttacker = in.skipAttacker;
	blendWeightAttacker = in.blendWeightAttacker;
	momentumData = in.momentumData;
	homing = in.homing;

	attackerAngleMin = in.attackerAngleMin;
	attackerAngleMax = in.attackerAngleMax;
	tbl_sound = in.tbl_sound;
	tbl_soundVolume = in.tbl_soundVolume;
	tbl_pitchVariation = in.tbl_pitchVariation;
	tbl_pitch = in.tbl_pitch;
	tbl_effect = in.tbl_effect;
	tbl_characterSkinDamageType = in.tbl_characterSkinDamageType;
	tbl_woundDamageType = in.tbl_woundDamageType;
	return *this;
}




// Returns the damage that an attack does under this rule: the rule's own amount, a percentage of the attack's
// damage if that amount is negative, or simply the attack's damage if the rule has none. Because the loader
// stores 50% as -51, percentages come out one point higher than written in the table.
inline int TReactionRule::GetDamage(const TAttackInfo* pAttack) const // FUNCTION: SHH 0x1053b300
{

	if (fDamage & DAMAGE_SPECIFIED)
	{

		float result = damage;
		if (damage < 0 && pAttack)
		{
			result = pAttack->damage * (static_cast<float>(-damage) * 0.01f);
		}
		return static_cast<int>(result);
	}
	else
		return pAttack ? pAttack->damage : 0;
}

struct TAttackCollision;
struct TReaction;
struct TGReactionConditionChecker
{
	virtual bool Check(const TAttackInfo*, const TReactionRule*, unsigned int) const = 0;
	virtual ~TGReactionConditionChecker() {}
};
struct TCSVTable;
struct TCSVStringTable;
// Interface for tables that can choose the reaction to an attack.
struct TReactionGenericTable : public TGenericTable
{
	virtual ~TReactionGenericTable() {} // FUNCTION: SHH 0x1070ecb0
	virtual bool Detect(const TAttackCollision&, TReaction&, unsigned int&, const TBitField<96>&,
		const TBitField<96>*, TArray<TString>&, const TArray<TString>&,
		const TAttackInfo*, const TGReactionConditionChecker&) = 0;
};
// A reaction table loaded from a .csv file; Cache and Uncache share it by file name.
struct TReactionTable : public TReactionGenericTable
{
	int m_TableDataSize;
	unsigned char* m_pTableData;
	char m_name[64];
	int tableType;
	int tbl_defaultReaction;
	short dtbl_classes[64];
	int count_string;
	int count_sound;
	int offset_string;
	int offset_sound;
	TArray<TReactionRule> m_reactionRules;
	TArray<TReactionSubtable> m_reactionSubtables;
	TReactionTable* pNext;
	TReactionTable* pPrev;
	TArray<TString> dSound;

	struct TSoundBlock
	{
		int idxStart;
		int randomCount;
	};

	TReactionTable();
	virtual ~TReactionTable();
	void InitAfterLoad();
	virtual bool Detect(const TAttackCollision& attackData, TReaction& dst, unsigned int& testHitLocation,
		const TBitField<96>& testCategory, const TBitField<96>* pAttackerCategory, TArray<TString>& dAttackerClass,
		const TArray<TString>& dDefenderClass, const TAttackInfo* attackInfo, const TGReactionConditionChecker& aCondChecker);
	TReactionRule* Get_Rule(int index);
	TReactionSubtable* Get_Subtable(int index);
	const char* Get_String(short index) const;
	const char* Get_SoundString(short index);
	short Find_StringIndex(const TString& compare) const;
	static TReactionTable* Cache(const char* baseFilename, int tableType);
	static void Uncache(TReactionTable* pTable, bool bDeleteIfNoRefs);
	static bool ReCache(const char* baseFilename);
	static void Term();
protected:
	static void GetSoundEntry(TSubtable_Rule* pRule, TReactionRule& rule, const TString& baseFileName,
		TCSVTable& csv, TCSVStringTable& soundTable);
	static TReactionTable* LoadReactions(const TString& baseFilename, int tableType);
	static int Constrain(int value, int min, int max, const char* desc);
};
// The outcome of an attack for defender and attacker, with the sound, effect and wound type that go with it.
struct TReaction
{
	struct TApplyData
	{
		TString reaction;
		int damage;
		int damageTicks;
		TTableRep_MomentumAttack momentumData;
		int tween;
		int skip;
		float blendWeight;
		TTableRep_Homing homing;
		int stunDamage;
		short timingLengthMod;
		short timingLengthMod2;
		float attackerAngleMin;
		float attackerAngleMax;

		TApplyData() {}
		void Clear();
	};

	TApplyData defender;
	TApplyData attacker;
	TString cueName;
	float soundVolume;
	float pitch;
	float pitchVariation;
	TIDString effect;
	TString strCharacterSkinDamageType;
	TIDString woundDamageType;
	// Leaves the numbers uninitialised; Clear must set them before Detect can fill in the reaction.
	TReaction() {} // FUNCTION: SHH 0x1053ac80
	TReaction(const TReaction& source);
	void Clear();
	void SwapDefenderAttacker();
};

struct IObject;
struct ICharacter;
// A reaction together with the attacker and the defender that it applies to.
struct TReactionExt : public TReaction
{
	virtual int GetType() const { return 0; } // FUNCTION: SHH 0x1053b240
	IObject* pAttacker;
	ICharacter* pDefender;
};














// Returns a table string by its index in the offset list at the start of the string block. That is the index
// Find_StringIndex returns, not the string's place in the alphabet.
inline const char* TReactionTable::Get_String(short index) const // FUNCTION: SHH 0x1070ee90
{
	ASSERT(( m_pTableData + m_TableDataSize ) > ( m_pTableData + offset_string + index * sizeof( short ) ));
	short offset = ((short*)(m_pTableData + offset_string))[index];

	ASSERT(( m_pTableData + m_TableDataSize ) > ( m_pTableData + offset_string + offset ));
	return (const char*)(m_pTableData + offset_string + offset);
}

// Returns a sound cue name by its index in the offset list at the start of the sound block.
inline const char* TReactionTable::Get_SoundString(short index) // FUNCTION: SHH 0x1070ed70
{
	ASSERT(( m_pTableData + m_TableDataSize ) > ( m_pTableData + offset_sound + index * sizeof( short ) ));
	short offset = ((short*)(m_pTableData + offset_sound))[index];

	ASSERT(( m_pTableData + m_TableDataSize ) > ( m_pTableData + offset_sound + offset ));
	return (const char*)(m_pTableData + offset_sound + offset);
}

#endif
