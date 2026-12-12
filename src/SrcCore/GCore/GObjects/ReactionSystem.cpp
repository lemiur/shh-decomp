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
// include: c:\slayer\PC
// GLOBAL: SHH 0x11a9fe68
static char g_szBuffer[1024];
// GLOBAL: SHH 0x11aa0268
static TReactionTable* g_pReactionTableList;
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
static inline bool EqualsI(const TString& str1, const char* str2) { return StrICmp(*str1, str2) == 0; }
#include "StdTimer.h"
#include "../TGCoreInterface.h"
#include "IFXHandleManager.h"
#include "HitLocations.h"
#include "../../GScriptCore/ScriptMoveConditions.h"
#include "Slayer/standard/StdBitField.h"
enum { LONG_UNSET = 0x600df00d, SHORT_UNSET = 0xf00d };
enum { TABLEENTRY_NOT_USED = -1, TABLEENTRY_IS_MANDATORY = -2, TABLEENTRY_IS_OPTIONAL = -3 };

enum ETableEntry {
	TABLEENTRY_ATTACKER = 0,
	TABLEENTRY_MOVE = 1,
	TABLEENTRY_LEVEL = 2,
	TABLEENTRY_DEFENDER = 3,
	TABLEENTRY_LOCATION = 4,
	TABLEENTRY_CATEGORY = 5,
	TABLEENTRY_CONDITIONS = 6,
	TABLEENTRY_REACTION = 7,
	TABLEENTRY_REACTIONATTACKER = 8,
	TABLEENTRY_MOMENTUM = 9,
	TABLEENTRY_TIMINGS = 10,
	TABLEENTRY_TWEEN = 11,
	TABLEENTRY_SKIP = 12,
	TABLEENTRY_HOMING = 13,
	TABLEENTRY_DAMAGE = 14,
	TABLEENTRY_SOUND = 15,
	TABLEENTRY_EFFECT = 16,
	TABLEENTRY_RANGE = 17,
	TABLEENTRY_SKINDAMAGE = 18,
	TABLEENTRY_BLENDWEIGHT = 19,
	TABLEENTRY_ATTACKER_CATEGORY = 20,
	TABLEENTRY_ATTACKER_ANGLE_RANGE = 21,
	TABLEENTRY_WOUNDDAMAGETYPE = 22,
	TABLEENTRY_number_of_enums = 23,
};

static inline Byte DegreesToByte(int angle)
{
	angle <<= 8;
	angle /= 360;
	while (angle < 0)
		angle += 256;
	while (angle > 255)
		angle -= 256;
	return (Byte)angle;
}
// GLOBAL: SHH 0x118e8618
char* tableEntry_Names[TABLEENTRY_number_of_enums] = {
	"Attacker",
	"Move",
	"Level",
	"Defender",
	"Location",
	"SeqCategory",
	"Conditions",
	"Reaction",
	"AttackerReaction",
	"Momentum",
	"LengthMod",
	"Tween",
	"Skip",
	"Homing",
	"Damage",
	"Sound",
	"Effect",
	"Range",
	"SkinDamage",
	"BlendWeight",
	"AttackerCategory",
	"AttackerAngleRange",
	"WoundDamageType",
};































TReactionTable::TReactionTable() // FUNCTION: SHH 0x10704ad0
{
	m_pTableData = 0;
	pLockInfo = 0;
}


TReactionTable::~TReactionTable() // FUNCTION: SHH 0x10704b70
{
	if (m_pTableData)
	{
		delete[] m_pTableData;
		m_pTableData = 0;
	}
	if (pLockInfo)
	{
		delete pLockInfo;
		pLockInfo = 0;
	}
}


void TReactionTable::InitAfterLoad() // FUNCTION: SHH 0x10704c80
{
	dSound.Clear();
	int i = 0;
	const char* pFirst = Get_SoundString(0);
	if (StrLen(pFirst) == 0)
	{
		i = 1;
		dSound.Add("");
	}
	for (; i < count_sound; ++i)
		dSound.Add(Get_SoundString(i));
}


#include "GAttackCollision.h"
#include "ICharacter.h"
#include "IPickup.h"
#include "AI.h"
#include "GameCharState.h"
#include "GOTypes.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "../../../Slayer/Standard/StdMathPlane.h"
#include <math.h>





bool TReactionTable::Detect(const TAttackCollision& attackData, TReaction& dst, unsigned int& testHitLocation, const TBitField<96>& testCategory, const TBitField<96>* pAttackerCategory, TArray<TString>& dAttackerClass, const TArray<TString>& dDefenderClass, const TAttackInfo* attackInfo, const TGReactionConditionChecker& aCondChecker) // FUNCTION: SHH 0x10704d80
{
	int i;
	int j;







	unsigned int testAttacker[2] = { 0, 0x80000000 };
	unsigned int testDefender[2] = { 0, 0x80000000 };



	TArray<short> dStringIndex;
	if (tableType == 0)
	{

		if (attackData.m_forceReactionName.Length())
			dStringIndex.Add(Find_StringIndex(attackData.m_forceReactionName));
		else
		{
			for (int iName = 0; iName < attackData.m_dReactionEntryNames.Length(); iName++)

				dStringIndex.Add(Find_StringIndex(attackData.m_dReactionEntryNames[iName]));
		}
	}



	if (tableType != 1)
	{
		for (i = 0; i < dDefenderClass.Length(); i++)
		{
			short index = Find_StringIndex(dDefenderClass[i]);
			if (index)
			{
				for (j = 0; dtbl_classes[j]; j++)
				{
					if (dtbl_classes[j] == index)
						break;
				}
				if (dtbl_classes[j])
				{
					int varIndex = j >> 5;
					int varShift = j & 31;
					testDefender[varIndex] |= (1 << varShift);
				}
			}
		}
	}




	for (i = 0; i < dAttackerClass.Length(); i++)
	{
		short index = Find_StringIndex(dAttackerClass[i]);
		if (index)
		{
			for (j = 0; dtbl_classes[j]; j++)
			{
				if (dtbl_classes[j] == index)
					break;
			}
			if (dtbl_classes[j])
			{
				int varIndex = j >> 5;
				int varShift = j & 31;

				testAttacker[varIndex] |= (1 << varShift);
			}
		}
	}


	ICharacter* pAttacker = rtti_cast<ICharacter>(attackData.m_pAttacker);
	ICharacter* pDefender = rtti_cast<ICharacter>(attackData.m_pDefender);





	for (i = 0; i < m_reactionSubtables.Length(); i++)
	{






		TBitField<128> testMove;
		TReactionSubtable* pTable = &m_reactionSubtables[i];
		if (tableType == 0)
		{
			for (j = 0; pTable->dtbl_moveName[j]; j++)
			{
				for (int k = 0; k < dStringIndex.Length(); k++)
				{
					if (pTable->dtbl_moveName[j] == dStringIndex[k])
					{
						testMove.Set(j);
						break;
					}
				}
			}


			if (testMove.IsZero())
				continue;
		}

		ASSERTMSG(pTable->rule_count > 0, "There are no rules for this reaction subtable!");


		TReactionRule* pRule = &m_reactionRules[pTable->rule_index];



		for (int iRule = 0; iRule < pTable->rule_count; iRule++, pRule++)
		{

			if (tableType == 1)
			{

				int powerLevel = attackInfo ? attackInfo->powerLevel : 1;
				unsigned int rankFlags = attackInfo ? attackInfo->rankFlags : 1;


				if (pAttacker)
					rankFlags |= pAttacker->m_setAttackRankFlags;


				if (attackData.m_attackPowerLevel)
					powerLevel = attackData.m_attackPowerLevel;
				if (attackData.m_attackRankFlags)
					rankFlags |= attackData.m_attackRankFlags;





				ICharacter* pPowerAttacker = pAttacker;
				if (!pPowerAttacker)
				{
					IPickup* pPickup = rtti_cast<IPickup>(attackData.m_pAttacker);
					if (pPickup)
						pPowerAttacker = pPickup->CharacterOwner();
				}


				pDefender->ModifyAttackerPowerLevel(pPowerAttacker, powerLevel);


				powerLevel = MathRange(powerLevel, 1, 255);
				unsigned int powerLevelBit = 1 << powerLevel;




				if (!(pRule->flagAttackPowerLevel & powerLevelBit))
					continue;


				if (pRule->flagAttackRankFlags && !(pRule->flagAttackRankFlags & rankFlags))
					continue;








				if (!(pRule->flagAttacker[0] & testAttacker[0]) && !(pRule->flagAttacker[1] & testAttacker[1]))
					continue;
			}
			else
			{
				if (tableType == 0 && !pRule->flagMove.IsSet(testMove))
					continue;



				if (!(pRule->flagDefender[0] & testDefender[0]) && !(pRule->flagDefender[1] & testDefender[1]))
					continue;




				if (!(pRule->flagAttacker[0] & testAttacker[0]) && !(pRule->flagAttacker[1] & testAttacker[1]))
					continue;
			}



			if (!THitLocations::MatchTableFlags(testHitLocation, pRule->flagLocation))
				continue;

			if (!pRule->flagNotCategory.IsZero() && pRule->flagNotCategory.IsSet(testCategory))
				continue;
			if (!pRule->flagCategory.IsZero())
			{






				if (pRule->flagCategory.IsSet(_sqcat_AND))
				{

					TBitField<96> andCategories = pRule->flagCategory;
					andCategories.Unset(_sqcat_AND);




					if (!testCategory.IsSetAll(andCategories))
						continue;
				}
				else if (!pRule->flagCategory.IsSet(testCategory))
					continue;
			}




			if (!pRule->attackerNotCategory.IsZero() && pRule->attackerNotCategory.IsSet(*pAttackerCategory))
				continue;
			if (pAttackerCategory && !pRule->attackerCategory.IsZero())
			{





				if (pRule->attackerCategory.IsSet(_sqcat_AND))
				{

					TBitField<96> andCategories = pRule->attackerCategory;
					andCategories.Unset(_sqcat_AND);




					if (!pAttackerCategory->IsSetAll(andCategories))
						continue;
				}
				else if (!pRule->attackerCategory.IsSet(*pAttackerCategory))
					continue;
			}





			if (attackData.m_pAttackerCharacter && pDefender && pRule->maxRange != 0xffff)
			{


				float distance = (attackData.m_pAttackerCharacter->Mtx_GetPosition() - pDefender->Mtx_GetPosition()).Length();
				if (distance < pRule->minRange || distance > pRule->maxRange)
					continue;
			}

			if (attackData.m_pAttackerCharacter && pDefender && (pRule->attackerAngleMin != 65535.0f || pRule->attackerAngleMax != 65535.0f))
			{
				TVector toAttacker = (attackData.m_pAttackerCharacter->Mtx_GetPosition() - pDefender->Mtx_GetPosition()).Normal();
				float cosAngle = pDefender->Mtx_GetWorld().rz ^ toAttacker;
				TVector side = pDefender->Mtx_GetWorld().rz % toAttacker;


				float angle = 0.0f;
				if ((side ^ TVector(pDefender->GetAI()->GetOrientationPlane().n)) > 0.0f)
					angle = acosf(MathRange(cosAngle, -1.0f, 1.0f)) * 57.29578f;
				else
					angle = -acosf(MathRange(cosAngle, -1.0f, 1.0f)) * 57.29578f;

				if ((pRule->attackerAngleMin != 65535.0f && angle < pRule->attackerAngleMin) || (pRule->attackerAngleMax != 65535.0f && angle > pRule->attackerAngleMax))
					continue;
			}





			if (pRule->flagConditions)
			{



				int oldDamage = dst.defender.damage;
				pRule->SetDamage(dst.defender.damage);

				ICharacter* pDefendingCharacter = attackData.m_pDefender;
				if (attackInfo)
				{
					TImmunityEntry* pImmunity = pDefendingCharacter->Immunity_Check(attackInfo->powerLevel, attackInfo->rankFlags, pAttacker);
					if (pImmunity)
						dst.defender.damage = (int)(dst.defender.damage * pImmunity->m_immunityDamagePercent);
				}

				dst.defender.damage = (int)(dst.defender.damage * pDefendingCharacter->pState->pLocals->damageScale);







				bool bConditionsMet = attackInfo ? aCondChecker.Check(attackInfo, pRule, testHitLocation) : FALSE;

				dst.defender.damage = oldDamage;
				if (!bConditionsMet)
					continue;
			}
			if (dst.defender.damage < 0)
			{
				pRule->SetDamage(dst.defender.damage);
				pRule->SetDamageTicks(dst.defender.damageTicks);




				TGO::GetDetailedReaction().damage = (float)dst.defender.damage;
				TGO::GetDetailedReaction().damage_table = this;
			}
			if (tableType != 1 && !pRule->flagCategory.IsSet(_sqcat_knockdown, _sqcat_knockedfacedown) && attackData.m_pDefender && attackData.m_pDefender->pState->IsCurCategory(_sqcat_knockdown, _sqcat_knockedfacedown))
				continue;





			if (dst.effect.IsEmpty() && pRule->tbl_effect)
			{
				dst.effect = TIDString(Get_String(pRule->tbl_effect));

				TGO::GetDetailedReaction().effect = dst.effect;
				TGO::GetDetailedReaction().effect_table = this;
			}



			if (dst.woundDamageType.IsEmpty() && pRule->tbl_woundDamageType)
			{
				dst.woundDamageType = TIDString(Get_String(pRule->tbl_woundDamageType));

				TGO::GetDetailedReaction().woundDamageType = dst.woundDamageType;
				TGO::GetDetailedReaction().effect_woundDamageType = this;
			}



			if (dst.strCharacterSkinDamageType.IsEmpty() && pRule->tbl_characterSkinDamageType)
			{
				dst.strCharacterSkinDamageType = Get_String(pRule->tbl_characterSkinDamageType);

				TGO::GetDetailedReaction().strCharacterSkinDamageType = dst.strCharacterSkinDamageType;
				TGO::GetDetailedReaction().characterSkinDamageType_table = this;
			}



			if (pRule->tbl_sound == 0xffff)
			{

				TGO::GetDetailedReaction().sound = "Cleared";
				TGO::GetDetailedReaction().sound_table = this;
				TGO::GetDetailedReaction().soundVolume = 0.0f;

				dst.cueName.Empty();
			}
			else if (dst.cueName.IsEmpty() && pRule->tbl_sound && pRule->tbl_sound < dSound.Length())
			{
				dst.cueName = dSound[pRule->tbl_sound];




				dst.soundVolume = pRule->tbl_soundVolume / 65535.0f;
				dst.pitchVariation = pRule->tbl_pitchVariation;
				dst.pitch = pRule->tbl_pitch;




				TGO::GetDetailedReaction().sound = "Sound Played";

				TGO::GetDetailedReaction().soundVolume = dst.soundVolume;

				TGO::GetDetailedReaction().sound_table = this;
			}




			if (dst.defender.reaction.IsEmpty())
			{
				dst.defender.reaction = Get_String(pRule->tbl_reaction);



				TGO::GetDetailedReaction().reaction = dst.defender.reaction;
				TGO::GetDetailedReaction().reaction_table = this;
			}


			if (dst.defender.homing.nTicks == 0xff)
			{


				if (pRule->homing.nTicks != 0xff)
				{
					dst.defender.homing.nTicks = pRule->homing.nTicks;
					TGO::GetDetailedReaction().homingTicks = dst.defender.homing.nTicks;
					TGO::GetDetailedReaction().homingTicks_table = this;
				}

				if (pRule->homing.offset != 0xff)
				{
					dst.defender.homing.offset = pRule->homing.offset;

					TGO::GetDetailedReaction().homingOffset = dst.defender.homing.offset * 360 / 256;
					TGO::GetDetailedReaction().homingOffset_table = this;
				}
			}
			if (pRule->momentumData.bSpecified)
			{



				dst.defender.momentumData.x = pRule->momentumData.x;

				dst.defender.momentumData.y = pRule->momentumData.y;

				dst.defender.momentumData.z = pRule->momentumData.z;
				dst.defender.momentumData.bSpecified = pRule->momentumData.bSpecified;




				TGO::GetDetailedReaction().momentumVector.Set(pRule->momentumData.x, pRule->momentumData.y, pRule->momentumData.z);

				TGO::GetDetailedReaction().momentum_table = this;
			}
			if (pRule->fTimings & 2)
			{




				dst.defender.timingLengthMod = pRule->timingLengthMod;

				TGO::GetDetailedReaction().lengthMod = dst.defender.timingLengthMod;

				TGO::GetDetailedReaction().lengthMod_table = this;
			}




			if (pRule->fTimings & 2)
			{
				dst.defender.timingLengthMod2 = pRule->timingLengthMod2;

				TGO::GetDetailedReaction().lengthModBlock = dst.defender.timingLengthMod2;
				TGO::GetDetailedReaction().lengthModBlock_table = this;
			}

			if (pRule->tween != LONG_UNSET)
			{
				dst.defender.tween = pRule->tween;
				TGO::GetDetailedReaction().tween = dst.defender.tween;
				TGO::GetDetailedReaction().tween_table = this;
			}
			if (pRule->skip != LONG_UNSET)
			{
				dst.defender.skip = pRule->skip;
				TGO::GetDetailedReaction().skip = dst.defender.skip;
				TGO::GetDetailedReaction().skip_table = this;
			}
			dst.defender.blendWeight = pRule->blendWeight;
			dst.attacker.blendWeight = pRule->blendWeightAttacker;
			if (dst.attacker.reaction.IsEmpty())
			{
				dst.attacker.reaction = Get_String(pRule->tbl_reactionAttacker);
				TGO::GetDetailedReaction().reactionAttacker = dst.attacker.reaction;
				TGO::GetDetailedReaction().reactionAttacker_table = this;
			}

			if (dst.attacker.damage < 0 && (pRule->fDamage & 2))
			{
				dst.attacker.damage = pRule->damageAttacker;
				TGO::GetDetailedReaction().damageAttacker = dst.attacker.damage;
				TGO::GetDetailedReaction().damageAttacker_table = this;
			}

			if (pRule->tweenAttacker != LONG_UNSET && dst.attacker.tween < 0)
			{
				dst.attacker.tween = pRule->tweenAttacker;
				TGO::GetDetailedReaction().tweenAttacker = dst.attacker.tween;
				TGO::GetDetailedReaction().tweenAttacker_table = this;
			}

			if (pRule->skipAttacker != LONG_UNSET && dst.attacker.skip < 0)
			{
				dst.attacker.skip = pRule->skipAttacker;
				TGO::GetDetailedReaction().skipAttacker = dst.attacker.skip;
				TGO::GetDetailedReaction().skipAttacker_table = this;
			}






			return true;
		}
	}


	return false;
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

bool TReactionTable::ReCache(const char* baseFilename) // FUNCTION: SHH 0x107070c0
{
	TReactionTable* pTable = NULL;
	for (TReactionTable* pScan = g_pReactionTableList; pScan; pScan = pScan->pNext)
	{
		if (EqualsI(pScan->pLockInfo->lockName, baseFilename))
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

	if (!IEngine()->pRes->QueryResourceExists(fullPath, RESOURCETYPE_CSVFILE))
	{
		sprintf(g_szBuffer, "Couldn't open character table file '%s'", fullPath);
		Abort(g_szBuffer);
		TGO::UIMessage(g_szBuffer, false, 5.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return false;
	}

	IEngine()->Res()->BeginDebugLock();
	TReactionTable* pData = LoadReactions(fullPath, pTable->tableType);
	IEngine()->Res()->EndDebugLock();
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

TReactionTable* TReactionTable::Cache(const char* baseFilename, int tableType) // FUNCTION: SHH 0x10707530
{
	if (!baseFilename)
		return NULL;
	char szFilename[256];
	StrCpy(szFilename, "Meshes\\Chars\\Common\\");
	StrCat(szFilename, baseFilename);
	StrCat(szFilename, ".csv");

	for (TReactionTable* pTable = g_pReactionTableList; pTable; pTable = pTable->pNext)
	{
		if (EqualsI(pTable->pLockInfo->lockName, baseFilename))
		{
			pTable->pLockInfo->lockCount++;
			return pTable;
		}
	}

	if (!IEngine()->pRes->QueryResourceExists(szFilename, RESOURCETYPE_CSVFILE))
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




























































































































inline reaction::TStringArray::TStringArray() : pStrTable(0) // FUNCTION: SHH 0x1070f3d0
{
}
inline reaction::TStringArray::~TStringArray() // FUNCTION: SHH 0x1070f400
{
	delete pStrTable;
}
inline void reaction::TStringArray::InitializeFromDelimitedData(const char* pInput, char* delimiter) // FUNCTION: SHH 0x1070f490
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
		nBytes += StrLen(dEntry[i]) + 1;


	pStrTable = new TStrTable(nBytes, 64);
	for (int i = 0; i < dEntry.Length(); i++)
	{
		unsigned short idx = pStrTable->Insert(dEntry[i], false);
		dEntry[i] = (*pStrTable)[idx];
	}
}
inline void reaction::TStringArray::RemoveChar(char ch, int index) // FUNCTION: SHH 0x1070f6d0
{
	MustOwnData();
	for (int i = 0; i < dEntry.Length(); ++i)
	{
		if (index >= 0 && i != index)
			continue;
		char* read = const_cast<char*>(dEntry.At(i));
		char* write = const_cast<char*>(dEntry.At(i));
		while (*read)
		{
			if (*read == ch)
			{
				++read;
				continue;
			}
			*write++ = *read++;
		}
		if (write != read)
			*write = *read;
	}
}

TSubtable_Rule::TSubtable_Rule() // FUNCTION: SHH 0x1070f9b0
{
	attackPowerLevel = 0;
	attackRankFlags = 0;
	momentumX = momentumY = momentumZ = 0;
	timingLengthMod = 0; timingLengthMod2 = 0;
	tween = tweenAttacker = skip = skipAttacker = 0;
	blendWeight = blendWeightAttacker = 0.0f;
	damage = damageAttacker = damageTicks = 0;
	flagConditions = 0;
	homingTicks = homingOffset = 0;
	soundVolume = 0.0f;
	pitch = 1.0f;
	pitchVariation = 0.0f;
	minRange = 0xffff; maxRange = 0xffff;
	attackerAngleMin = 65535.0f; attackerAngleMax = 65535.0f;
}
TSubtable::TSubtable() : defaultHandler(false) {} // FUNCTION: SHH 0x1070feb0
inline TSubtable::~TSubtable() { ClearAndDelete(dMove); ClearAndDelete(dRule); } // FUNCTION: SHH 0x1070ff20

static void GetIntPair(int* p1, int* p2, const char* sourceIn) // FUNCTION: SHH 0x1070c870 static GetIntPair
{
	*p1 = *p2 = LONG_UNSET;
	if (sourceIn[0])
	{
		int array[2];
		int count = TOpCharArray::GetCommaDelimitedNumberArray(sourceIn, array, 2);
		if (count)
		{
			*p1 = array[0];

			ASSERT(((*p1) != LONG_UNSET) && ((*p1) != SHORT_UNSET));
			if (count > 1)
			{
				*p2 = array[1];

				ASSERT(((*p2) != LONG_UNSET) && ((*p2) != SHORT_UNSET));
			}
		}
	}
}
static void GetFloatPair(float* p1, float* p2, const char* sourceIn) // FUNCTION: SHH 0x1070c950 static GetFloatPair
{
	*p1 = *p2 = 0.0f;
	if (sourceIn[0])
	{
		float array[2];
		int count = TOpCharArray::GetCommaDelimitedFloatArray(sourceIn, array, 2);
		if (count)
		{
			*p1 = array[0];
			if (count > 1)
			{
				*p2 = array[1];
			}
		}
	}
}
static bool GetIntMomentum(int* x, int* y, int* z, const char* sourceIn) // FUNCTION: SHH 0x1070c9c0 static GetIntMomentum
{
	*x = *y = *z = 0;
	if (sourceIn[0])
	{
		int array[3];
		int count = TOpCharArray::GetCommaDelimitedNumberArray(sourceIn, array, 3);
		if (count >= 3)
		{
			*x = array[0];
			*y = array[1];
			*z = array[2];
		}
		else if (count == 2)
		{
			*x = array[0];
			*z = array[1];
		}
		else
		{
			*z = array[0];
		}
		return true;
	}
	else
		return false;
}
static void GetIntTriplet(int* x, int* y, int* z, const char* sourceIn) // FUNCTION: SHH 0x1070ca50 static GetIntTriplet
{
	*x = *y = *z = LONG_UNSET;
	if (sourceIn[0])
	{
		int array[3];
		int count = TOpCharArray::GetCommaDelimitedNumberArray(sourceIn, array, 3);
		if (count > 2)
		{
			*z = array[2];








			ASSERT(((*z) != LONG_UNSET) && ((*z) != SHORT_UNSET));
		}
		if (count > 1)
		{
			*y = array[1];
			ASSERT(((*y) != LONG_UNSET) && ((*y) != SHORT_UNSET));
		}
		if (count)
		{
			*x = array[0];
			ASSERT(((*x) != LONG_UNSET) && ((*x) != SHORT_UNSET));
		}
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

TReactionTable* TReactionTable::LoadReactions(const TString& baseFilename, int tableType) // STUB: SHH 0x10707a70 // code-exact, frame 7668 = retail with dEntry[i] on line 1313; 36 slot rows differ: the three InitializeFromDelimitedData trials reserve 4 bytes less than retail's and the later dEntry[...] sites 4 more (no single [] / At toggle improves)
{















	TTimerManager::PushTimer(__FILE__, __LINE__, "ReactionTableLoadReactions");
	TCSVTable csv;
	TCSVStringTable stringTable;
	TCSVStringTable soundTable;
	if (!csv.LoadTable(baseFilename))
	{
		sprintf(g_szBuffer, "Unable to load character table %s", *baseFilename);
		TGO::UIMessage(g_szBuffer, true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);




		TTimerManager::PopTimer(__FILE__, __LINE__);
		return 0;
	}
	short dtbl_classes[64];
	MemSet(dtbl_classes, 0, sizeof(dtbl_classes));
	int ntbl_classes = 0;
	TArray<TString> dUnrecognizedCategory;
	TArray<TSubtable*> dSubtable;
	TString lastReactionName;
	bool bOpenedReaction = false;
	TArray<const char*> dDelimited;
	int i;

	while (csv.SeekTo("REACTION"))
	{
		bOpenedReaction = false;
		TSubtable* pTable = new TSubtable();
		bool addingRules = false;
		reaction::TStringArray array;
		unsigned int count = 0;
		int tableEntry_ColumnIndices[TABLEENTRY_number_of_enums];
		for (int ii = 0; ii < TABLEENTRY_number_of_enums; ii++)
			tableEntry_ColumnIndices[ii] = TABLEENTRY_NOT_USED;

		switch (tableType)
		{
		case 1:
			tableEntry_ColumnIndices[TABLEENTRY_LEVEL] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_LOCATION] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_CATEGORY] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_CONDITIONS] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_REACTION] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_REACTIONATTACKER] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_MOMENTUM] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_TIMINGS] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_TWEEN] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_SKIP] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_HOMING] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_DAMAGE] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_SOUND] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_EFFECT] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_WOUNDDAMAGETYPE] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_SKINDAMAGE] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_RANGE] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_BLENDWEIGHT] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_ATTACKER_CATEGORY] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_ATTACKER] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_ATTACKER_ANGLE_RANGE] = TABLEENTRY_IS_OPTIONAL;
			break;
		case 2:
			tableEntry_ColumnIndices[TABLEENTRY_ATTACKER] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_DEFENDER] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_LOCATION] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_CATEGORY] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_CONDITIONS] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_REACTION] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_REACTIONATTACKER] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_MOMENTUM] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_TIMINGS] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_TWEEN] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_SKIP] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_HOMING] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_DAMAGE] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_SOUND] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_EFFECT] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_WOUNDDAMAGETYPE] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_SKINDAMAGE] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_BLENDWEIGHT] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_ATTACKER_CATEGORY] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_ATTACKER_ANGLE_RANGE] = TABLEENTRY_IS_OPTIONAL;
			break;
		case 0:
			tableEntry_ColumnIndices[TABLEENTRY_ATTACKER] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_MOVE] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_DEFENDER] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_LOCATION] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_CATEGORY] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_CONDITIONS] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_REACTION] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_REACTIONATTACKER] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_MOMENTUM] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_TIMINGS] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_TWEEN] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_SKIP] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_HOMING] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_DAMAGE] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_SOUND] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_EFFECT] = TABLEENTRY_IS_MANDATORY;
			tableEntry_ColumnIndices[TABLEENTRY_WOUNDDAMAGETYPE] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_SKINDAMAGE] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_RANGE] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_BLENDWEIGHT] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_ATTACKER_CATEGORY] = TABLEENTRY_IS_OPTIONAL;
			tableEntry_ColumnIndices[TABLEENTRY_ATTACKER_ANGLE_RANGE] = TABLEENTRY_IS_OPTIONAL;
			break;
		}

		for (;;)
		{
			if (count++ > 20000)
			{
				Abort(TErrorString("Possible infinite loop in LoadReactions\nDid you run DirScan? (%s)", *baseFilename));
			}
			array.dEntry.Clear();
			csv.ReadRow(array.dEntry);

			bool bLineWithData = false;
			for (i = 0; i < array.dEntry.Length(); i++)
			{
				if (array.dEntry[i][0])
				{
					bLineWithData = true;
					break;
				}
			}
			if (!bLineWithData)
				continue;

			for (i = 0; i < array.dEntry.Length(); i++)
			{
				if (array.dEntry[i][0] == '!' && array.dEntry[i][1] == 0)
					array.dEntry[i] = "";
				array.RemoveChar(' ', i);
			}

			if (StrICmp(array.dEntry[0], "END") == 0)
				break;

			if (StrICmp(array.dEntry[0], "REACTION") == 0)
			{
				if (!bOpenedReaction)
				{
					bOpenedReaction = true;
				}
				else
				{
					if (lastReactionName.IsEmpty())
					{





















						ASSERTMSG(FALSE, TErrorString("You forgot to END a reaction or table %s got REACTION in unexpected place.", *baseFilename));
					}
					else
					{
						ASSERTMSG(FALSE, TErrorString("You forgot to END reaction: %s in table: %s", *lastReactionName, *baseFilename));
					}
					break;
				}
			}

			if (StrNCmp(array.dEntry[0], "//", 2) == 0)
				continue;

			if (addingRules)
			{
				TSubtable_Rule* pRule = new TSubtable_Rule();
				pTable->dRule.Add(pRule);

				for (int iInputColumn = 0; iInputColumn < array.dEntry.Length(); iInputColumn++)
				{
					if (tableEntry_ColumnIndices[TABLEENTRY_MOVE] == iInputColumn)
					{
						const char* pScanStringDelimited = array.dEntry.At(iInputColumn);
						int nString = TOpCharArray::GetDelimited_Count(pScanStringDelimited, ",");
						char readString[256];
						if (pTable->defaultHandler)
						{
							for (i = 0; i < nString; i++)
							{
								TOpCharArray::GetDelimited_Value(readString, pScanStringDelimited, ",", 256);




								ASSERT(readString[0]);
								if (readString[0] == '!' && readString[1] == 0)
									break;
								pRule->dMove.Add(stringTable.Insert(readString, true));
							}
						}
						else
						{
							for (i = 0; i < nString; i++)
							{
								TOpCharArray::GetDelimited_Value(readString, pScanStringDelimited, ",", 256);


								ASSERT(readString[0]);
								if (readString[0] == '!' && readString[1] == 0)
									break;
								int idx = AToI(readString);
								bool found = false;
								for (int j = 0; j < pTable->dMove.Length(); j++)
								{
									if (pTable->dMove[j]->index == idx)
									{
										found = true;
										pRule->dMove.Add(pTable->dMove[j]->stringIndex);
										break;
									}
								}
								if (!found)
								{
									sprintf(g_szBuffer, "<Reaction table %s, line %d> Contains rule with move index %d, which is not defined for this table", *baseFilename, csv.GetLineNumber(), idx);
									TGO::UIMessage(g_szBuffer, true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
								}
							}
						}
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_LEVEL] == iInputColumn)
					{
						const char* pScanStringDelimited = array.dEntry.At(iInputColumn);
						int nString = TOpCharArray::GetDelimited_Count(pScanStringDelimited, ",");
						char readString[256];
						pRule->attackPowerLevel = 0;
						if (nString == 0)
						{
							pRule->attackPowerLevel = 0xFFFFFFFF;
						}
						else
						{
							int countPowerLevels = 0;
							for (i = 0; i < nString; i++)
							{
								TOpCharArray::GetDelimited_Value(readString, pScanStringDelimited, ",", 256);
								if (StrICmp(readString, "default") == 0)
								{
									pRule->attackPowerLevel = 1;
								}
								else
								{
									int idx = AToI(readString);
									if (idx < 1 || idx >= 255)
									{
										int rankIndex = TGCoreInterface::GetGCoreInterface()->ConvertStringToRank(readString);
										if (rankIndex < 0 || rankIndex >= 32)
										{
											sprintf(g_szBuffer, "<Reaction table %s, line %d> Contains move level %d, which is not within the range 1 to %d", *baseFilename, csv.GetLineNumber(), idx, 255);
											TGO::UIMessage(g_szBuffer, true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
										}
										else
										{
											pRule->attackRankFlags |= (1 << rankIndex);
										}
									}
									else
									{
										countPowerLevels++;
										pRule->attackPowerLevel |= (1 << idx);
									}
								}
							}
							if (countPowerLevels == 0 && pRule->attackRankFlags != 0)
								pRule->attackPowerLevel = 0xFFFFFFFF;
						}
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_ATTACKER] == iInputColumn)
					{
						pRule->dAttacker.InitializeFromDelimitedData(array.dEntry[iInputColumn], ",");
						pRule->dAttacker.RemoveChar(' ', -1);
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_DEFENDER] == iInputColumn)
					{
						pRule->dClass.InitializeFromDelimitedData(array.dEntry[iInputColumn], ",");
						pRule->dClass.RemoveChar(' ', -1);
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_LOCATION] == iInputColumn)
					{
						pRule->dLocation.InitializeFromDelimitedData(array.dEntry[iInputColumn], ",");
						pRule->dLocation.RemoveChar(' ', -1);
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_CATEGORY] == iInputColumn)
					{
						if (StrLen(array.dEntry[iInputColumn]))
						{
							char buffer[256];
							StrCpy(buffer, array.dEntry[iInputColumn]);
							TOpCharArray::RemoveCharacter(buffer, ' ');
							const char* pScan = buffer;
							int nString = TOpCharArray::GetDelimited_Count(pScan, ",");
							for (int i = 0; i < nString; i++)
							{
								char myString[256];
								TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
								if (myString[0] == '!' && myString[1])
								{
									unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString + 1);
									if (value)
									{
										pRule->flagNotCategory.Set(value);
									}
									else
									{
										bool found = false;
										for (int j = 0; j < dUnrecognizedCategory.Length(); j++)
										{
											if (StrICmp(*dUnrecognizedCategory[j], myString) == 0)
												break;
										}
										if (!found)
											dUnrecognizedCategory.Add(TString("%s", myString));
									}
								}
								else
								{
									unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString);
									if (value)
									{
										pRule->flagCategory.Set(value);
									}
									else
									{
										bool found = false;
										for (int j = 0; j < dUnrecognizedCategory.Length(); j++)
										{
											if (StrICmp(*dUnrecognizedCategory[j], myString) == 0)
												break;
										}
										if (!found)
											dUnrecognizedCategory.Add(TString("%s", myString));
									}
								}
							}
						}
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_CONDITIONS] == iInputColumn)
					{
						if (StrLen(array.dEntry[iInputColumn]))
						{
							char buffer[256];
							StrCpy(buffer, array.dEntry[iInputColumn]);
							TOpCharArray::RemoveCharacter(buffer, ' ');
							int nString = TOpCharArray::GetDelimited_Count(buffer, ",");
							const char* pScanString = buffer;
							for (int i = 0; i < nString; i++)
							{
								char myString[256];
								TOpCharArray::GetDelimited_Value(myString, pScanString, ",", 256);
								unsigned int value = MoveCondition_Get(myString);
								if (value)
								{
									pRule->flagConditions |= value;
								}
								else
								{
									bool found = false;
									for (int j = 0; j < dUnrecognizedCategory.Length(); j++)
									{
										if (StrICmp(*dUnrecognizedCategory[j], myString) == 0)
											break;
									}
									if (!found)
										dUnrecognizedCategory.Add(TString("%s", myString));
								}
							}
						}
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_REACTION] == iInputColumn)
					{
						pRule->reaction = array.dEntry[iInputColumn];
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_REACTIONATTACKER] == iInputColumn)
					{
						pRule->reactionAttacker = array.dEntry[iInputColumn];
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_MOMENTUM] == iInputColumn)
					{
						pRule->bMomentumSpecified = GetIntMomentum(&pRule->momentumX, &pRule->momentumY, &pRule->momentumZ, array.dEntry[iInputColumn]);
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_HOMING] == iInputColumn)
					{
						GetIntTriplet(&pRule->homingTicks, &pRule->tempDummy, &pRule->homingOffset, array.dEntry[iInputColumn]);
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_TIMINGS] == iInputColumn)
					{
						GetIntPair(&pRule->timingLengthMod, &pRule->timingLengthMod2, array.dEntry[iInputColumn]);
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_TWEEN] == iInputColumn)
					{
						GetIntPair(&pRule->tween, &pRule->tweenAttacker, array.dEntry[iInputColumn]);
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_SKIP] == iInputColumn)
					{
						GetIntPair(&pRule->skip, &pRule->skipAttacker, array.dEntry[iInputColumn]);
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_BLENDWEIGHT] == iInputColumn)
					{
						GetFloatPair(&pRule->blendWeight, &pRule->blendWeightAttacker, array.dEntry[iInputColumn]);
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_ATTACKER_CATEGORY] == iInputColumn)
					{
						if (StrLen(array.dEntry[iInputColumn]))
						{
							char buffer[256];
							StrCpy(buffer, array.dEntry[iInputColumn]);
							TOpCharArray::RemoveCharacter(buffer, ' ');
							const char* pScan = buffer;
							int nString = TOpCharArray::GetDelimited_Count(pScan, ",");
							for (int i = 0; i < nString; i++)
							{
								char myString[256];
								TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
								if (myString[0] == '!' && myString[1])
								{
									unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString + 1);
									if (value)
									{
										pRule->attackerNotCategory.Set(value);
									}
									else
									{
										bool found = false;
										for (int j = 0; j < dUnrecognizedCategory.Length(); j++)
										{
											if (StrICmp(*dUnrecognizedCategory[j], myString) == 0)
												break;
										}
										if (!found)
											dUnrecognizedCategory.Add(TString("%s", myString));
									}
								}
								else
								{
									unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString);
									if (value)
									{
										pRule->attackerCategory.Set(value);
									}
									else
									{
										bool found = false;
										for (int j = 0; j < dUnrecognizedCategory.Length(); j++)
										{
											if (StrICmp(*dUnrecognizedCategory[j], myString) == 0)
												break;
										}
										if (!found)
											dUnrecognizedCategory.Add(TString("%s", myString));
									}
								}
							}
						}
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_DAMAGE] == iInputColumn)
					{
						TString error;
						short damage = -1;
						short damageTicks = -1;
						short damageAttacker = -1;
						short temp;
						reaction::TStringArray stringList;
						bool percentage = false;
						if (StrChr(array.dEntry[iInputColumn], '%'))
						{
							percentage = true;
							int len = StrLen(array.dEntry[iInputColumn]);










							ASSERT(len < 1024);
							char buffer[1024];
							StrCpy(buffer, array.dEntry[iInputColumn]);
							TOpCharArray::RemoveCharacter(buffer, '%');
							stringList.InitializeFromDelimitedData(buffer, ",");
						}
						else
							stringList.InitializeFromDelimitedData(array.dEntry[iInputColumn], ",");
						if (!ReadDamage(stringList.dEntry, damage, damageTicks, damageAttacker, temp, error))


							ASSERTMSG(FALSE, TErrorString("Reaction %s has error: %s", lastReactionName.GetBufPtr() ? lastReactionName.GetBufPtr() : "", *error));
						if (damage >= 0)
							pRule->damage = percentage ? (-damage - 1) : damage;
						else
							pRule->damage = LONG_UNSET;
						if (damageTicks >= 0)
							pRule->damageTicks = damageTicks;
						else
							pRule->damageTicks = LONG_UNSET;
						if (damageAttacker >= 0)
							pRule->damageAttacker = damageAttacker;
						else
							pRule->damageAttacker = LONG_UNSET;
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_SOUND] == iInputColumn)
					{
						int nString = TOpCharArray::GetDelimited_Count(array.dEntry[iInputColumn], ",");
						const char* pScan = array.dEntry.At(iInputColumn);
						char myString[256];
						if (nString >= 1)
						{
							TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
							pRule->sound.Set("%s", myString);
							if (nString >= 2)
							{
								TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
								pRule->soundVolume = AToF(myString);
								if (nString >= 3)
								{
									TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
									pRule->pitch = AToF(myString);
									if (nString >= 3)
									{
										TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
										pRule->pitchVariation = AToF(myString);
									}
								}
							}
						}
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_EFFECT] == iInputColumn)
					{
						pRule->effect = array.dEntry[iInputColumn];
						if (!pRule->effect.IsEmpty() && StrICmp(*pRule->effect, "NULL") != 0)
						{
							if (!IFXHandleManager::PreCacheEffect(TIDString(pRule->effect)))
								Warning(WARNING_FXArt, TString("Reaction tables: Could not precache effect %s!", *pRule->effect));
						}
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_WOUNDDAMAGETYPE] == iInputColumn)
					{
						pRule->woundDamageType = array.dEntry[iInputColumn];
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_SKINDAMAGE] == iInputColumn)
					{
						pRule->characterSkinDamageType = array.dEntry[iInputColumn];
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_RANGE] == iInputColumn)
					{
						int a, b;
						GetIntPair(&a, &b, array.dEntry[iInputColumn]);
						if (a != LONG_UNSET)
						{
							if (b != LONG_UNSET)
							{
								a = (unsigned short)Constrain(a, 0, 30000, "Min Range");
								b = (unsigned short)Constrain(b, 0, 30000, "Max Range");
								pRule->minRange = (unsigned short)a;
								pRule->maxRange = (unsigned short)b;
							}
							else
							{
								a = (unsigned short)Constrain(a, 0, 30000, "Max Range");
								pRule->minRange = 0;
								pRule->maxRange = (unsigned short)a;
							}
						}
					}
					else if (tableEntry_ColumnIndices[TABLEENTRY_ATTACKER_ANGLE_RANGE] == iInputColumn)
					{
						int min, max;
						GetIntPair(&min, &max, array.dEntry[iInputColumn]);
						if (min != LONG_UNSET)
							pRule->attackerAngleMin = (float)min;
						if (max != LONG_UNSET)
							pRule->attackerAngleMax = (float)max;
					}
				}

				pRule->timingLengthMod = Constrain(pRule->timingLengthMod, -127, 127, "LengthMod");
				pRule->timingLengthMod2 = Constrain(pRule->timingLengthMod2, -127, 127, "LengthMod2");
				pRule->damage = Constrain(pRule->damage, -32000, 32000, "Damage");
				pRule->damageTicks = Constrain(pRule->damageTicks, 0, 32000, "Damage Time");
				pRule->damageAttacker = Constrain(pRule->damageAttacker, -32000, 32000, "DamageAttacker");
				pRule->momentumX = Constrain(pRule->momentumX, -32000, 32000, "MomentumX");
				pRule->momentumY = Constrain(pRule->momentumY, -32000, 32000, "MomentumY");
				pRule->momentumZ = Constrain(pRule->momentumZ, -32000, 32000, "MomentumZ");
				pRule->tween = Constrain(pRule->tween, 0, 255, "Tween");
				pRule->tweenAttacker = Constrain(pRule->tweenAttacker, 0, 255, "TweenAttacker");
				pRule->skip = Constrain(pRule->skip, 0, 255, "Skip");
				pRule->skipAttacker = Constrain(pRule->skipAttacker, 0, 255, "SkipAttacker");
				pRule->homingTicks = Constrain(pRule->homingTicks, 0, 255, "HomingTicks");
				pRule->homingOffset = Constrain(pRule->homingOffset, -180, 180, "HomingOffset");

				TReactionRule& rule = pRule->rule;
				if (pRule == pTable->dRule[0])
				{
					MemSet(&rule, 0, sizeof(TReactionRule));
					if (pRule->reaction.Length())
						rule.tbl_reaction = stringTable.Insert(pRule->reaction, false);
					if (pRule->reactionAttacker.Length())
						rule.tbl_reactionAttacker = stringTable.Insert(pRule->reactionAttacker, false);
					GetSoundEntry(pRule, rule, baseFilename, csv, soundTable);
					if (pRule->effect.Length())
					{
						rule.tbl_effect = stringTable.Insert(pRule->effect, true);
						if (!IFXHandleManager::PreCacheEffect(TIDString(pRule->effect)))
							Warning(WARNING_FXArt, TString("Reaction tables: Could not precache effect %s!", *pRule->effect));
					}
					if (pRule->woundDamageType.Length())
						rule.tbl_woundDamageType = stringTable.Insert(pRule->woundDamageType, true);
					if (pRule->characterSkinDamageType.Length())
						rule.tbl_characterSkinDamageType = stringTable.Insert(pRule->characterSkinDamageType, true);
					rule.flagAttackPowerLevel = (unsigned short)pRule->attackPowerLevel;
					rule.flagAttackRankFlags = pRule->attackRankFlags;
					rule.flagCategory = pRule->flagCategory;
					rule.flagNotCategory = pRule->flagNotCategory;
					rule.attackerCategory = pRule->attackerCategory;
					rule.attackerNotCategory = pRule->attackerNotCategory;
					rule.flagConditions = pRule->flagConditions;
					if (pRule->damage != LONG_UNSET)
					{
						rule.fDamage |= 1;
						rule.damage = (short)pRule->damage;
					}
					if (pRule->damageAttacker != LONG_UNSET)
					{
						rule.fDamage |= 2;
						rule.damage = (short)pRule->damageAttacker; // BUG: original writes rule.damage instead of rule.damageAttacker
					}
					if (pRule->damageTicks != LONG_UNSET)
					{
						rule.fDamage |= 4;
						rule.damageTicks = (short)pRule->damageTicks;
					}
					if (pRule->bMomentumSpecified)
					{
						rule.momentumData.bSpecified = 1;
						rule.momentumData.x = (short)pRule->momentumX;
						rule.momentumData.y = (short)pRule->momentumY;
						rule.momentumData.z = (short)pRule->momentumZ;
					}
					if (pRule->timingLengthMod != LONG_UNSET)
					{
						rule.fTimings |= 2;
						rule.timingLengthMod = (signed char)pRule->timingLengthMod;
						rule.timingLengthMod2 = (signed char)pRule->timingLengthMod2;
					}
					if (pRule->tween != LONG_UNSET)
						rule.tween = (unsigned char)pRule->tween;
					if (pRule->tweenAttacker != LONG_UNSET)
						rule.tweenAttacker = (unsigned char)pRule->tweenAttacker;
					if (pRule->skip != LONG_UNSET)
						rule.skip = (unsigned char)pRule->skip;
					if (pRule->skipAttacker != LONG_UNSET)
						rule.skipAttacker = (unsigned char)pRule->skipAttacker;
					rule.blendWeight = pRule->blendWeight;
					rule.blendWeightAttacker = pRule->blendWeightAttacker;
					if (pRule->homingTicks != LONG_UNSET)
						rule.homing.nTicks = (unsigned char)pRule->homingTicks;
					else
						rule.homing.nTicks = 0xFF;
					if (pRule->homingOffset != LONG_UNSET)
					{
						rule.homing.offset = DegreesToByte(pRule->homingOffset);





					}
					else
						rule.homing.offset = 0xFF;
					rule.minRange = pRule->minRange;
					rule.maxRange = pRule->maxRange;
					rule.attackerAngleMin = pRule->attackerAngleMin;
					rule.attackerAngleMax = pRule->attackerAngleMax;
























































					ASSERT(rule.minRange == 0xFFFF);
				}
				else
				{
					rule = pTable->dRule[0]->rule;
					if (pRule->reaction.Length())
						rule.tbl_reaction = stringTable.Insert(pRule->reaction, false);
					if (pRule->reactionAttacker.Length())
						rule.tbl_reactionAttacker = stringTable.Insert(pRule->reactionAttacker, false);
					GetSoundEntry(pRule, rule, baseFilename, csv, soundTable);
					if (!pRule->effect.IsEmpty() && StrICmp(*pRule->effect, "NULL") != 0)
					{
						rule.tbl_effect = stringTable.Insert(pRule->effect, true);
						if (!IFXHandleManager::PreCacheEffect(TIDString(pRule->effect)))
							Warning(WARNING_FXArt, TString("Reaction tables: Could not precache effect %s!", *pRule->effect));
					}
					if (!pRule->woundDamageType.IsEmpty() && StrICmp(*pRule->woundDamageType, "NULL") != 0)
						rule.tbl_woundDamageType = stringTable.Insert(pRule->woundDamageType, true);
					if (pRule->characterSkinDamageType.Length())
						rule.tbl_characterSkinDamageType = stringTable.Insert(pRule->characterSkinDamageType, true);
					if (true)
					{
						rule.flagAttackPowerLevel = (unsigned short)pRule->attackPowerLevel;
						rule.flagAttackRankFlags = (unsigned short)pRule->attackRankFlags;
					}
					if (true)
					{
						rule.flagCategory = pRule->flagCategory;
						rule.flagNotCategory = pRule->flagNotCategory;
					}
					if (true)
					{
						rule.attackerCategory = pRule->attackerCategory;
						rule.attackerNotCategory = pRule->attackerNotCategory;
					}
					if (true)
					{
						rule.flagConditions = pRule->flagConditions;
					}
					if (pRule->damage != LONG_UNSET)
					{
						rule.fDamage |= 1;
						rule.damage = (short)pRule->damage;
					}
					if (pRule->damageAttacker != LONG_UNSET)
					{
						rule.fDamage |= 2;
						rule.damage = (short)pRule->damageAttacker; // BUG: original writes rule.damage instead of rule.damageAttacker
					}
					if (pRule->damageTicks != LONG_UNSET)
					{
						rule.fDamage |= 4;
						rule.damageTicks = (short)pRule->damageTicks;
					}
					if (pRule->bMomentumSpecified)
					{
						rule.momentumData.bSpecified = 1;
						rule.momentumData.x = (short)pRule->momentumX;
						rule.momentumData.y = (short)pRule->momentumY;
						rule.momentumData.z = (short)pRule->momentumZ;
					}
					if (pRule->timingLengthMod != LONG_UNSET)
					{
						rule.fTimings |= 2;
						rule.timingLengthMod = (signed char)pRule->timingLengthMod;
						rule.timingLengthMod2 = (signed char)pRule->timingLengthMod2;
					}
					rule.maxRange = pRule->maxRange;
					rule.minRange = pRule->minRange;
					rule.attackerAngleMin = pRule->attackerAngleMin;
					rule.attackerAngleMax = pRule->attackerAngleMax;
					if (pRule->tween != LONG_UNSET)
						rule.tween = (unsigned char)pRule->tween;
					if (pRule->tweenAttacker != LONG_UNSET)
						rule.tweenAttacker = (unsigned char)pRule->tweenAttacker;
					if (pRule->skip != LONG_UNSET)
						rule.skip = (unsigned char)pRule->skip;
					if (pRule->skipAttacker != LONG_UNSET)
						rule.skipAttacker = (unsigned char)pRule->skipAttacker;
					if (pRule->homingTicks != LONG_UNSET)
						rule.homing.nTicks = (unsigned char)pRule->homingTicks;
					else
						rule.homing.nTicks = 0xFF;
					if (pRule->homingOffset != LONG_UNSET)
					{
						rule.homing.offset = DegreesToByte(pRule->homingOffset);





					}
					else
						rule.homing.offset = 0xFF;

					if (pRule->dMove.Length() == 0)
					{
						MemSet(&rule.flagMove, -1, sizeof(rule.flagMove));
					}
					else
					{
						for (i = 0; i < pRule->dMove.Length(); i++)
						{
							int j;
							for (j = 0; j < pTable->dMove.Length(); j++)
							{
								if (pTable->dMove[j]->stringIndex == pRule->dMove[i])
									break;
							}



















							ASSERT(j != pTable->dMove.Length());
							rule.flagMove.Set(j);
						}
					}

					if (pRule->dLocation.dEntry.Length() == 0)
					{
						rule.flagLocation = 0xFFFFFFFF;
					}
					else
					{
						for (i = 0; i < pRule->dLocation.dEntry.Length(); i++)
						{
							unsigned int bit = THitLocations::NameToFlag(pRule->dLocation.dEntry[i]);
							if (!bit)
							{
								sprintf(g_szBuffer, "<Reaction table %s, line %d> Contains unrecognized hit location '%s'", *baseFilename, csv.GetLineNumber(), pRule->dLocation.dEntry[i]);
								TGO::UIMessage(g_szBuffer, true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
							}
							else
							{
								rule.flagLocation |= bit;
							}
						}
					}

					for (int pass = 0; pass < 2; pass++)
					{
						unsigned int* pWriteFlags;
						TArray<const char*>* pNames;
						if (pass == 0)
						{
							pWriteFlags = rule.flagAttacker;
							pNames = &pRule->dAttacker.dEntry;
						}
						else
						{
							pWriteFlags = rule.flagDefender;
							pNames = &pRule->dClass.dEntry;
						}
						if (pNames->Length() == 0)
						{
							pWriteFlags[0] = pWriteFlags[1] = 0xFFFFFFFF;
						}
						else
						{
							for (i = 0; i < pNames->Length(); i++)
							{
								const char* cmp = pNames->At(i);
								short index = stringTable.Insert(cmp, true);
								int j;
								for (j = 0; j < ntbl_classes; j++)
								{
									if (dtbl_classes[j] == index)
										break;
								}
								if (j == ntbl_classes)
								{
									if (ntbl_classes == 64)
										Abort(TErrorString("This reaction table has more than %d unique class references!", ntbl_classes));
									dtbl_classes[ntbl_classes] = index;
									ntbl_classes++;
								}
								int varIndex = j >> 5;
								int varShift = j & 31;
								pWriteFlags[varIndex] |= (1 << varShift);
							}
						}
					}
				}
			}
			else
			{
				if (EqualsI(array.dEntry[0], tableEntry_Names[TABLEENTRY_ATTACKER]) || EqualsI(array.dEntry[0], tableEntry_Names[TABLEENTRY_LEVEL]))
				{
					addingRules = true;
					for (int iInputColumn = 0; iInputColumn < array.dEntry.Length(); iInputColumn++)
					{
						bool bColumnEntryMatched = false;
						if (!array.dEntry[iInputColumn][0])
							continue;
						for (int iTableEntry = 0; iTableEntry < TABLEENTRY_number_of_enums; iTableEntry++)
						{
							if (EqualsI(array.dEntry[iInputColumn], tableEntry_Names[iTableEntry]))
							{
								bColumnEntryMatched = true;
								switch (tableEntry_ColumnIndices[iTableEntry])
								{
								case TABLEENTRY_NOT_USED:
									Warning(WARNING_Scripting, TString("Your table %s has columns with label '%s', but they are not used in this type of table (%d)\n", *baseFilename, tableEntry_Names[iTableEntry], tableType));
									break;
								case TABLEENTRY_IS_MANDATORY:
								case TABLEENTRY_IS_OPTIONAL:
									tableEntry_ColumnIndices[iTableEntry] = iInputColumn;
									break;
								default:
									Warning(WARNING_Scripting, TString("Your table %s has columns with label '%s' used more than once, in columns %d and %d\n", *baseFilename, tableEntry_Names[iTableEntry], tableEntry_ColumnIndices[iTableEntry], iInputColumn));
									break;
								}
								break;
							}
						}
						if (!bColumnEntryMatched)
						{
							Warning(WARNING_Scripting, TString("Your table %s has columns with label '%s', but they are not recognized by ReactionSystem.cpp\n", *baseFilename, array.dEntry[iInputColumn]));
						}
					}
					for (int iTableEntry = 0; iTableEntry < TABLEENTRY_number_of_enums; iTableEntry++)
					{




























						ASSERTMSG(tableEntry_ColumnIndices[iTableEntry] != TABLEENTRY_IS_MANDATORY, TErrorString("<Reaction table %s, line %d> Mandatory column field '%s' not found", *baseFilename, csv.GetLineNumber(), tableEntry_Names[iTableEntry]));
					}
				}
				else if (tableType == 0)
				{
					TSubtable_Move* pMove = new TSubtable_Move();
					pMove->name = array.dEntry[1];
					lastReactionName = pMove->name;
					pMove->index = AToI(array.dEntry[2]);
					pMove->stringIndex = stringTable.Insert(pMove->name, false);
					if (pTable->dMove.Length() == 127)
					{
						Abort(TErrorString("<Reaction table> Table has more than %d moves", 127));
					}
					else
					{
						pTable->dMove.Add(pMove);
					}
				}
			}
		}

		if (tableType != 0 || pTable->dMove.Length() > 0)
			dSubtable.Add(pTable);
		else
			delete pTable;
	}

	if (dUnrecognizedCategory.Length())
	{
		TString message("Your table %s contains unrecognized sequence categories:\n", *baseFilename);
		for (int i = 0; i < dUnrecognizedCategory.Length(); i++)
		{
			message.Append(TString("\t%s\n", *dUnrecognizedCategory[i]));
		}
		Warning(WARNING_Scripting, message);
	}

	int nSubtable = 0;
	int nRule = 0;
	for (i = 0; i < dSubtable.Length(); i++)
	{
		nSubtable++;
		nRule += dSubtable[i]->dRule.Length() - 1;
	}

	TReactionTable* pDst = new TReactionTable();
	ASSERT(pDst);
	pDst->tableType = tableType;
	MemCpy(pDst->dtbl_classes, dtbl_classes, ntbl_classes * sizeof(short));
	pDst->dtbl_classes[ntbl_classes] = 0;
	StrCpy(pDst->m_name, *baseFilename);
	pDst->count_string = stringTable.Count();
	pDst->count_sound = soundTable.Count();
	int size = 0;
	size += soundTable.GetCompactedLength();
	size += stringTable.GetCompactedLength();
	pDst->m_TableDataSize = size;
	pDst->m_pTableData = new Byte[pDst->m_TableDataSize];



	ASSERT(pDst->m_pTableData);
	MemSet(pDst->m_pTableData, 0, pDst->m_TableDataSize);
	void* pDstString = pDst->m_pTableData;
	void* pDstSound = (Byte*)pDstString + stringTable.GetCompactedLength();






	ASSERT(( pDst->m_pTableData + pDst->m_TableDataSize ) > (Byte*)pDstString);
	ASSERT(( pDst->m_pTableData + pDst->m_TableDataSize ) > (Byte*)pDstSound);
	ASSERT(( pDst->m_pTableData + pDst->m_TableDataSize ) == (Byte*)pDstSound + soundTable.GetCompactedLength());
	pDst->offset_string = (int)((Byte*)pDstString - pDst->m_pTableData);
	pDst->offset_sound = (int)((Byte*)pDstSound - pDst->m_pTableData);

	int ruleIndex = 0;
	for (i = 0; i < dSubtable.Length(); i++)
	{
		TSubtable* pSrcTable = dSubtable.At(i);
		TReactionSubtable subTable;
		int j;
		for (j = 0; j < pSrcTable->dMove.Length(); j++)
			subTable.dtbl_moveName[j] = (short)pSrcTable->dMove[j]->stringIndex;
		subTable.rule_index = (short)ruleIndex;
		subTable.rule_count = (short)(pSrcTable->dRule.Length() - 1);
		pDst->m_reactionSubtables.Add(subTable);
		for (j = 1; j < pSrcTable->dRule.Length(); j++)
			pDst->m_reactionRules.Add(pSrcTable->dRule[j]->rule);
	}

	stringTable.Compact(pDstString);
	soundTable.Compact(pDstSound);
	ClearAndDelete(dSubtable);
















	TTimerManager::PopTimer(__FILE__, __LINE__);
	return pDst;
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
// FUNCTION: SHH 0x10711ef0 ??1TSubtable_Rule@@QAE@XZ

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
// FUNCTION: SHH 0x10711410 ??$ClearAndDelete@U?$TArray@PAUTSubtable_Rule@@@@@@YAXAAU?$TArray@PAUTSubtable_Rule@@@@@Z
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
// FUNCTION: SHH 0x1070ffb0 ?Unset@?$TBitField@$0GA@@@QAEXI@Z
template void TBitField<96>::Unset(unsigned int);
