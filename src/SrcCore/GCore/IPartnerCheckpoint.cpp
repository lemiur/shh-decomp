#include "IPartnerCheckpoint.h"
#include "GObjects/InstanceManager.h"




















INSTANCE_IMPLEMENT(IPartnerCheckpoint, IContainmentRegion) // FUNCTION: SHH 0x106c8cb0 // FUNCTION: SHH 0x106c8cc0 // FUNCTION: SHH 0x106c8cd0 // FUNCTION: SHH 0x106c8ce0 // FUNCTION: SHH 0x106c8cf0



struct TSortHintsDistance
{
	TSortHintsDistance(TAI* pAI, const TVector& location) : pAI(pAI), location(location) {}
	bool operator()(IInstancePtr<IAIHint>& pHint1, IInstancePtr<IAIHint>& pHint2);

	TAI* pAI;
	TVector location;
};

bool TSortHintsDistance::operator()(IInstancePtr<IAIHint>& pHint1, IInstancePtr<IAIHint>& pHint2) // STUB: SHH 0x106c9c10 // TVector::Length expands here where retail calls the out-of-line copy.
{
	float fDistance1 = (location - pHint1->GetHintUsePosition(pAI)).Length();
	float fDistance2 = (location - pHint2->GetHintUsePosition(pAI)).Length();

	return fDistance1 < fDistance2;
}




IPartnerCheckpoint::IPartnerCheckpoint() // FUNCTION: SHH 0x106c8d30
	: m_bForceContainment(true), m_bAllowRetreat(false), m_bSelectClosestHint(false)
{
	m_bIgnoreAfterCombat = false;
}
bool IPartnerCheckpoint::Init() // FUNCTION: SHH 0x106c8dc0
{
	if (!Parent::Init())
		return false;


	if (Ghosted())
	{
		UnGhost();
	}

	return true;
}


void IPartnerCheckpoint::Prop_Serialize() // FUNCTION: SHH 0x106c8e10
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddBool("Allow Retreat", m_bAllowRetreat, 0)->SetHelpText("If True, AIs will retreat to prior checkpoints to maintain proximity to the leader.");
	GetClassScriptDef()->Prop_AddBool("Force Containment", m_bForceContainment, 0)->SetHelpText("If True, AIs won't venture outside the checkpoint (functions like an IContainmentRegion).");
	GetClassScriptDef()->Prop_AddBool("Select Closest Hint", m_bSelectClosestHint, 0)->SetHelpText("If True, selects the closest delegate to the leader.");
}

void IPartnerCheckpoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x106c8ec0
{
	Parent::SlayEd_QueryDrawInfo(dList);
}

const char* IPartnerCheckpoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c8ee0
{
	return "containment_region";
}

// STUB: SHH 0x106c8ef0 // Needs Std::Sort from StdAlg.h for the distance comparator.




IAIHint* IPartnerCheckpoint::SelectDelegateHint(TAI* pAI, const TVector* pAttractPos, const TVector* pRepelPos, bool bClaimAutomatically) // FUNCTION: SHH 0x106c8f90
{
	IAIHint* pHint = 0;
	if (SelectClosestHint())
	{
		TVector location = pAttractPos ? *pAttractPos : GetHintUsePosition(pAI);

		SortHintsByClosestDistance(pAI, location);

		pHint = GetFirstValidDelegate(pAI, bClaimAutomatically);
	}
	else
	{
		pHint = GetCurrentlySelectedDelegate(pAI);
	}

	if (!pHint)
	{
		if (SelectHintRandomly())
		{
			ShuffleHintList();
		}

		pHint = GetFirstValidDelegate(pAI, bClaimAutomatically);
	}

	return pHint;

}

// FUNCTION: SHH 0x106c92d0 ??_GIPartnerCheckpoint@@UAEPAXI@Z
// STUB: SHH 0x106c9310 ??$Sort@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@Std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106c9390 ??$sort@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // VC8 rejects explicit by-value instantiation with the aligned distance comparator.
// STUB: SHH 0x106c9420 ??$_Sort@PAU?$IInstancePtr@UIAIHint@@@@HUTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0HUTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106c97e0 ??$_Unguarded_partition@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YA?AU?$pair@PAU?$IInstancePtr@UIAIHint@@@@PAU1@@0@PAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106c9d10 ??$make_heap@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106c9db0 ??$sort_heap@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106c9e40 ??$_Insertion_sort@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106ca070 ??$_Median@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@00UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106ca390 ??$_Make_heap@PAU?$IInstancePtr@UIAIHint@@@@HU1@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@PAH0@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106ca480 ??$_Sort_heap@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106ca520 ??$_Med3@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@00UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106ca600 ??$swap@U?$IInstancePtr@UIAIHint@@@@@std@@YAXAAU?$IInstancePtr@UIAIHint@@@@0@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106ca630 ??$_Adjust_heap@PAU?$IInstancePtr@UIAIHint@@@@HU1@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@HHU1@UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106ca890 ??$pop_heap@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106ca930 ??$_Pop_heap_0@PAU?$IInstancePtr@UIAIHint@@@@U1@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@0@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106ca9e0 ??$_Rotate@PAU?$IInstancePtr@UIAIHint@@@@HU1@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@00PAH0@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// STUB: SHH 0x106cab40 ??$_Pop_heap@PAU?$IInstancePtr@UIAIHint@@@@HU1@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@00U1@UTSortHintsDistance@@PAH@Z // Needs the canonical Std::Sort wrapper from StdAlg.h to emit this comparator specialization.
// FUNCTION: SHH 0x106cac30 ?CreateInstance@?$TScriptDefTemplate@UIPartnerCheckpoint@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106cadb0 ?GetTypeInfo@?$TScriptDefTemplate@UIPartnerCheckpoint@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106cade0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPartnerCheckpoint@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106caf80 ??_E?$TScriptDefTemplate@UIPartnerCheckpoint@@@@UAEPAXI@Z
