#include "IContainmentRegion.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "GO.h"
#include "AIBrain.h"
#include "AI.h"
#include "StdArchive.h"
#include "AIAttributes.h"
#include "GObjects/TInstRenderData.h"

// macro expansion (lines 28-28): IContainmentRegion::GetClassScriptDef, IContainmentRegion::GetScriptDef, IContainmentRegion::GetScriptSize, IContainmentRegion::GetScriptName, IContainmentRegion::GetSingleton
INSTANCE_IMPLEMENT(IContainmentRegion, IAIHintRegion) // FUNCTION: SHH 0x106bf020 // FUNCTION: SHH 0x106bf030 // FUNCTION: SHH 0x106bf040 // FUNCTION: SHH 0x106bf050 // FUNCTION: SHH 0x106bf060
// Compares hints by their random number, so that sorting puts them in random order.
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
// Starts as a 180-unit box that is enabled with the level and offers its hints in random order.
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
// Nothing to release beyond the members.
IContainmentRegion::~IContainmentRegion() // FUNCTION: SHH 0x106bf210
{
}
// Registers the assigned characters as users. Warns the level designer if the region has no hints.
bool IContainmentRegion::Init() // FUNCTION: SHH 0x106bf280
{
	if (!Parent::Init())
		return false;
	if (m_dHintList.Length() == 0)
		Warning(WARNING_LevelDesign, TString("Containment regions require delegates, but region %d has no assigned hints.", GetID()));
	for (unsigned int i = 0; i < m_dAssignedChars.Length(); i++)
		m_dCharactersUsingNode.Add(m_dAssignedChars[i]->GetID());
	return true;
}
// Enables the region when the level starts, if it is set to do so or is already marked as enabled.
void IContainmentRegion::InitInLevel() // FUNCTION: SHH 0x106bf3f0
{
	Parent::InitInLevel();
	if (m_bEnableInitially || m_bEnabled)
		Trigger();
}
// Stores or restores whether the region is enabled. Returns false on an archive error.
bool IContainmentRegion::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x106bf430
{
	if (!Parent::SerializePersistentData(aArchive))
		return false;

	aArchive << m_bEnabled;
	return aArchive.errorMessage == 0;
}
// Enables the region for all characters assigned to it. Also brings the region back if it is ghosted.
void IContainmentRegion::Trigger() // FUNCTION: SHH 0x106bf480
{
	if (Ghosted())
		UnGhost();
	m_bEnabled = true;
	SetEnabledForCharacters(IsEnabled());
}
// Disables the region, which frees all characters assigned to it.
void IContainmentRegion::UnTrigger() // FUNCTION: SHH 0x106bf4e0
{
	m_bEnabled = false;
	SetEnabledForCharacters(IsEnabled());
}
// Marks the region as enabled and confines this character to it, without adding him to its users.
void IContainmentRegion::TriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf510
{
	m_bEnabled = true;
	pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(this);
}
// Frees this character and marks the region as disabled. Other characters stay confined.
void IContainmentRegion::UnTriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf550
{
	m_bEnabled = false;
	pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(0);
}
// Adds a character to the users. He is not confined until the region is enabled the next time.
void IContainmentRegion::AssignCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf590
{
	if (!pCharacter)
		return;

	unsigned int hCharacter = pCharacter->GetID();
	if (!m_dCharactersUsingNode.Contains(hCharacter))
		m_dCharactersUsingNode.Add(hCharacter);
}
// Does nothing, so a character stays assigned to the region.
void IContainmentRegion::UnclaimHint(TAI* pAI) // FUNCTION: SHH 0x106bf5f0
{
}
// Confines all users to the region or frees them. Users that no longer exist are taken off the list.
void IContainmentRegion::SetEnabledForCharacters(bool bEnabled) // FUNCTION: SHH 0x106bf600
{
	for (int i = m_dCharactersUsingNode.Length() - 1; i >= 0; i--)
	{
		ICharacter* pCharacter = (ICharacter*)TGO::GetObject(m_dCharactersUsingNode[i], false);
		if (!pCharacter || !pCharacter->GetAI() || !pCharacter->GetAI()->GetBrain())
		{
			m_dCharactersUsingNode.Remove(i);
			continue;
		}
		if (bEnabled)
			pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(this);
		else
			pCharacter->GetAI()->GetBrain()->Set_ContainmentRegion(0);
	}
}
// Applies the same rules as every AI hint.
bool IContainmentRegion::ValidForCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106bf700
{
	return Parent::ValidForCharacter(pCharacter);
}
// Frees an AI that got into a fight, if the region or the AI's attributes ask for it.
void IContainmentRegion::NotifyAIInCombat(TAI* pAI) // FUNCTION: SHH 0x106bf720
{
	if (!pAI)
		return;
	if (pAI->GetAttributes()->Get_BreakFromRegionAfterCombat() || m_bIgnoreAfterCombat)
	{
		int index = 0;
		for (unsigned int* it = m_dCharactersUsingNode.Begin(); it != m_dCharactersUsingNode.End(); it++)
		{
			ICharacter* pCharacter = (ICharacter*)TGO::GetObject(*it, false);
			if (pCharacter && pCharacter->GetAI() == pAI)
			{
				pAI->GetBrain()->Set_ContainmentRegion(0);
				m_dCharactersUsingNode.Erase(it);
				return;
			}
		}
	}
}
// Puts the region's hints into a new random order.
void IContainmentRegion::ShuffleHintList() // FUNCTION: SHH 0x106bf810
{
	TArray<THintSortInfo> dSortList;
	for (unsigned int i = 0, count = m_dHintList.Length(); i < count; i++)
	{
		THintSortInfo info;
		info.fRandValue = TGO::Rand(1.0f);
		info.pHint = m_dHintList[i];
		dSortList.Add(info);
	}
	dSortList.Sort(ShuffleHints);
	m_dHintList.Clear();
	for (unsigned int j = 0, count = dSortList.Length(); j < count; j++)
		m_dHintList.Add(dSortList[j].pHint);
}
// Returns the region's hint that the AI is heading for or using, or NULL if it has none of them.
IAIHint* IContainmentRegion::GetCurrentlySelectedDelegate(TAI* pAI) // FUNCTION: SHH 0x106bf990
{
	IAIHint* pDelegate = pAI->GetBrain()->Get_DestinationHint();
	if (!pDelegate)
		pDelegate = pAI->GetCurrentHint(false);
	bool bInList = m_dHintList.Contains(pDelegate);
	if (bInList)
		return pDelegate;
	return 0;
}
// Returns the first hint in the list that lies inside the region and suits the AI, or NULL.
IAIHint* IContainmentRegion::GetFirstValidDelegate(TAI* pAI, bool bClaimAutomatically) // FUNCTION: SHH 0x106bfa50
{
	TArray<IInstancePtr<IAIHint> >& dHints = m_dHintList;
	for (unsigned int i = 0; i < dHints.Length(); i++)
	{
		IAIHint* pHint = dHints[i];
		if (pHint && PointInRegion(pHint->GetHintUsePosition(pAI), 6.0f) && pHint->IsTacticallyValid(pAI, 0, 0, TACTICS_Standard))
		{
			if (bClaimAutomatically && !pHint->ClaimHint(pAI))
				continue;
			return pHint;
		}
	}
	return 0;
}
// Returns the hint of this region that the AI already has, or else picks one. Ignores both positions.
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
// Does nothing.
void IContainmentRegion::Script_Setup() // FUNCTION: SHH 0x106bfba0
{
}
// Exposes the assigned characters, the hints to choose from, and when and how the region confines.
void IContainmentRegion::Prop_Serialize() // FUNCTION: SHH 0x106bfbb0
{
	Parent::Prop_Serialize();

	TProperty* pProp1 = GetClassScriptDef()->Prop_AddInstPtrList("Assigned Characters", m_dAssignedChars, 256, 0);
	pProp1->SetHelpText("The characters to contain within this region once it's enabled.");
	pProp1->nSlayEdPropType = 2;

	TProperty* pProp2 = GetClassScriptDef()->Prop_AddBool("Ignore After Combat", m_bIgnoreAfterCombat, 0);
	pProp2->SetHelpText("If TRUE, AIs will no longer use this cover region after they've engaged in combat.");

	TProperty* pProp3 = GetClassScriptDef()->Prop_AddBool("Select Hint Randomly", m_bSelectRandomHint, 0);
	pProp3->SetHelpText("If True, AIs will select from \"Hints List\" randomly.  If False, hints will be selected in order.");

	TProperty* pProp4 = GetClassScriptDef()->Prop_AddBool("Enable On Startup", m_bEnableInitially, 0);
	pProp3->SetHelpText("If True, Assigned AIs will be contained on level startup."); // BUG: Retail sets help text on the previous property.

	TProperty* pProp5 = GetClassScriptDef()->Prop_AddInstPtrList("Delegate Hints", m_dHintList, 256, 0);
	pProp5->SetHelpText("A list of hints from which AIs will select randomly when entering the region.");
	pProp5->nSlayEdPropType = 2;

	TProperty* pProp6 = GetClassScriptDef()->Prop_AddBool("Contain Senses", m_bContainSenses, 0);
	pProp6->SetHelpText("When Set, characters will be unaware of stimuli outside their current containment region.");
}
// Links the region to its hints and characters in the editor. The character loop uses the wrong count.
void IContainmentRegion::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106bfd50
{
	for (unsigned int i = 0; i < m_dHintList.Length(); i++)
	{
		dList.Add(new TInstRenderDataLink(this, m_dHintList[i], TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
	for (unsigned int i = 0; i < m_dCharactersUsingNode.Length(); i++) // BUG: Retail iterates to m_dCharactersUsingNode.Length() while indexing m_dAssignedChars.
	{
		dList.Add(new TInstRenderDataLink(this, m_dAssignedChars[i], TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
	Parent::SlayEd_QueryDrawInfo(dList);
}
// Uses its own containment region icon in the editor.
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















// FUNCTION: SHH 0x106c0630 ?Contains@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QBE_NABU?$IInstancePtr@UIAIHint@@@@@Z

