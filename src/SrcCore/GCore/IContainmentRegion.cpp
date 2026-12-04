#include "IContainmentRegion.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "GO.h"

// macro expansion (lines 28-28): IContainmentRegion::GetClassScriptDef, IContainmentRegion::GetScriptDef, IContainmentRegion::GetScriptSize, IContainmentRegion::GetScriptName, IContainmentRegion::GetSingleton
INSTANCE_IMPLEMENT(IContainmentRegion, IAIHintRegion) // FUNCTION: SHH 0x106bf020 // FUNCTION: SHH 0x106bf030 // FUNCTION: SHH 0x106bf040 // FUNCTION: SHH 0x106bf050 // FUNCTION: SHH 0x106bf060

int ShuffleHints(const THintSortInfo* pHint1, const THintSortInfo* pHint2) // FUNCTION: SHH 0x106bf0a0
{
	if (pHint1->fRandValue < pHint2->fRandValue)
	{
		return -1;
	}
	else
	{
		return 1;
	}
}

IContainmentRegion::IContainmentRegion() // STUB: SHH 0x106bf0d0
{
}

IContainmentRegion::~IContainmentRegion() // FUNCTION: SHH 0x106bf210
{
}

bool IContainmentRegion::Init() // STUB: SHH 0x106bf280
{
	return false;
}

void IContainmentRegion::InitInLevel() // STUB: SHH 0x106bf3f0
{
}

bool IContainmentRegion::SerializePersistentData(TArchive& aArchive) // STUB: SHH 0x106bf430
{
	return false;
}

void IContainmentRegion::Trigger() // STUB: SHH 0x106bf480
{
}

void IContainmentRegion::UnTrigger() // STUB: SHH 0x106bf4e0
{
}

void IContainmentRegion::TriggerCharacter(ICharacter* pCharacter) // STUB: SHH 0x106bf510
{
}

void IContainmentRegion::UnTriggerCharacter(ICharacter* pCharacter) // STUB: SHH 0x106bf550
{
}

void IContainmentRegion::AssignCharacter(ICharacter* pCharacter) // STUB: SHH 0x106bf590
{
}

void IContainmentRegion::UnclaimHint(TAI* pAI) // FUNCTION: SHH 0x106bf5f0
{
}

void IContainmentRegion::SetEnabledForCharacters(bool bEnabled) // STUB: SHH 0x106bf600
{
}

bool IContainmentRegion::ValidForCharacter(ICharacter* pCharacter) // STUB: SHH 0x106bf700
{
	return false;
}

void IContainmentRegion::NotifyAIInCombat(TAI* pAI) // STUB: SHH 0x106bf720
{
}

void IContainmentRegion::ShuffleHintList() // STUB: SHH 0x106bf810
{
}

IAIHint* IContainmentRegion::GetCurrentlySelectedDelegate(TAI* pAI) // STUB: SHH 0x106bf990
{
	return 0;
}

IAIHint* IContainmentRegion::GetFirstValidDelegate(TAI* pAI, bool bClaimAutomatically) // STUB: SHH 0x106bfa50
{
	return 0;
}

IAIHint* IContainmentRegion::SelectDelegateHint(TAI* pAI, const TVector* pAttractPos, const TVector* pRepelPos, bool bClaimAutomatically) // STUB: SHH 0x106bfb40
{
	return 0;
}

void IContainmentRegion::Script_Setup() // FUNCTION: SHH 0x106bfba0
{
}

void IContainmentRegion::Prop_Serialize() // STUB: SHH 0x106bfbb0
{
}

void IContainmentRegion::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x106bfd50
{
}

const char* IContainmentRegion::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c0090
{
	return "containment_region";
}

// FUNCTION: SHH 0x106c05f0 ??_EIContainmentRegion@@UAEPAXI@Z

// FUNCTION: SHH 0x106c1240 ?CreateInstance@?$TScriptDefTemplate@UIContainmentRegion@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106c13c0 ?GetTypeInfo@?$TScriptDefTemplate@UIContainmentRegion@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106c13f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIContainmentRegion@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106c1590 ??_G?$TScriptDefTemplate@UIContainmentRegion@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106c06c0 ??0?$TArray@UTHintSortInfo@@@@QAE@XZ
// FUNCTION: SHH 0x106c0740 ??1?$TArray@UTHintSortInfo@@@@UAE@XZ
// FUNCTION: SHH 0x106c0850 ?OnHeapSwitch@?$TArray@UTHintSortInfo@@@@UAEXXZ
// FUNCTION: SHH 0x106c0890 ?OnHeapReset@?$TArray@UTHintSortInfo@@@@UAEXXZ
// FUNCTION: SHH 0x106c0970 ?Add@?$TArray@UTHintSortInfo@@@@QAEHABUTHintSortInfo@@@Z
// FUNCTION: SHH 0x106c0ad0 ?Sort@?$TArray@UTHintSortInfo@@@@QAEXP6AHPBUTHintSortInfo@@0@Z@Z
// FUNCTION: SHH 0x106c0b00 ??_G?$TArray@UTHintSortInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c0b40 ?At@?$TArray@UTHintSortInfo@@@@QAEAAUTHintSortInfo@@H@Z
// FUNCTION: SHH 0x106c0c30 ?Sort@?$TArray@UTHintSortInfo@@@@QAEXHHP6AHPBUTHintSortInfo@@0@Z@Z
// FUNCTION: SHH 0x106c0d40 ?Expand@?$TArray@UTHintSortInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x106c0de0 ?MoveToNewBuffer@?$TArray@UTHintSortInfo@@@@AAEXXZ
// FUNCTION: SHH 0x106c0ec0 ?SetAllocLength@?$TArray@UTHintSortInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x106c10f0 ?Allocate@?$TArray@UTHintSortInfo@@@@CAPAUTHintSortInfo@@H@Z
// FUNCTION: SHH 0x106c1140 ?Erase@?$TArray@UTHintSortInfo@@@@QAEXPAUTHintSortInfo@@0@Z

template TArray<THintSortInfo>::TArray();
template TArray<THintSortInfo>::~TArray();
template void TArray<THintSortInfo>::OnHeapSwitch();
template void TArray<THintSortInfo>::OnHeapReset();
template int TArray<THintSortInfo>::Add(THintSortInfo const&);
template void TArray<THintSortInfo>::Sort(int (*)(THintSortInfo const*, THintSortInfo const*));
template THintSortInfo& TArray<THintSortInfo>::At(int);
template void TArray<THintSortInfo>::Sort(int, int, int (*)(THintSortInfo const*, THintSortInfo const*));
template void TArray<THintSortInfo>::Expand(int);
template void TArray<THintSortInfo>::MoveToNewBuffer();
template void TArray<THintSortInfo>::SetAllocLength(int);
template THintSortInfo* TArray<THintSortInfo>::Allocate(int);
template void TArray<THintSortInfo>::Erase(THintSortInfo*, THintSortInfo*);
