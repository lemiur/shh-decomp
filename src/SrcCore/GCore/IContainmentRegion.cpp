#include "IContainmentRegion.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "GO.h"
#include "AIBrain.h"
#include "GObjects/AI.h"
#include "StdArchive.h"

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

IContainmentRegion::IContainmentRegion() // FUNCTION: SHH 0x106bf0d0
	: m_bIgnoreAfterCombat(false), m_bFirstTick(true), m_bEnableInitially(true),
	  m_bContainSenses(true), m_bSelectRandomHint(true)
{
	m_eBoundType = HINTBOUND_Box;
	m_fWidth = 180.0f;
	m_fHeight = 180.0f;
	m_fDepth = 180.0f;
	m_fOffset = 72.0f;
	m_bObeyFacing = false;
	m_bEnabled = false;
	m_eHintType = HINTTYPE_ContainmentRegion;
	m_eUrgency = MOVEURGENCY_Run;
	m_taskFlags |= TASKFLAG_CancelIfAttacked | TASKFLAG_CancelIfEnemyDetected;
}

IContainmentRegion::~IContainmentRegion() // FUNCTION: SHH 0x106bf210
{
}

bool IContainmentRegion::Init() // STUB: SHH 0x106bf280
{
	return false;
}

void IContainmentRegion::InitInLevel() // FUNCTION: SHH 0x106bf3f0
{
	Parent::InitInLevel();
	if (m_bEnableInitially || m_bEnabled)
		Trigger();
}

bool IContainmentRegion::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x106bf430
{
	if (!Parent::SerializePersistentData(aArchive))
		return false;

	aArchive << m_bEnabled;
	return aArchive.errorMessage == 0;
}

void IContainmentRegion::Trigger() // FUNCTION: SHH 0x106bf480
{
	if (Ghosted())
		UnGhost();
	m_bEnabled = true;
	SetEnabledForCharacters(IsEnabled());
}

void IContainmentRegion::UnTrigger() // FUNCTION: SHH 0x106bf4e0
{
	m_bEnabled = false;
	SetEnabledForCharacters(IsEnabled());
}

void IContainmentRegion::TriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf510
{
	m_bEnabled = true;
	pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(this);
}

void IContainmentRegion::UnTriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf550
{
	m_bEnabled = false;
	pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(0);
}

void IContainmentRegion::AssignCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf590
{
	if (!pCharacter)
		return;

	unsigned int hCharacter = pCharacter->GetID();
	if (!m_dCharactersUsingNode.Contains(hCharacter))
		m_dCharactersUsingNode.Add(hCharacter);
}

void IContainmentRegion::UnclaimHint(TAI* pAI) // FUNCTION: SHH 0x106bf5f0
{
}

void IContainmentRegion::SetEnabledForCharacters(bool bEnabled) // STUB: SHH 0x106bf600
{
}

bool IContainmentRegion::ValidForCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf700
{
	return Parent::ValidForCharacter(pCharacter);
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

IAIHint* IContainmentRegion::SelectDelegateHint(TAI* pAI, const TVector* pAttractPos, const TVector* pRepelPos, bool bClaimAutomatically) // FUNCTION: SHH 0x106bfb40
{
	IAIHint* pHint = GetCurrentlySelectedDelegate(pAI);
	if (!pHint)
	{
		if (SelectHintRandomly())
			ShuffleHintList();
		pHint = GetFirstValidDelegate(pAI, bClaimAutomatically);
	}
	return pHint;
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

// FUNCTION: SHH 0x106c0630 ?Contains@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QBE_NABU?$IInstancePtr@UIAIHint@@@@@Z
template bool TArray<IInstancePtr<IAIHint> >::Contains(IInstancePtr<IAIHint> const&) const;
