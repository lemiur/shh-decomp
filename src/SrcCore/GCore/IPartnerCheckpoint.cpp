#include "IAIHint.h"

















struct TSortHintsDistance
{
	TSortHintsDistance(TAI* pAI, const TVector& location);
	bool operator()(IInstancePtr<IAIHint>& pHint1, IInstancePtr<IAIHint>& pHint2);

	TAI* pAI;
	TVector location;
};


inline TSortHintsDistance::TSortHintsDistance(TAI* pAI, const TVector& location) : pAI(pAI), location(location) {}

bool TSortHintsDistance::operator()(IInstancePtr<IAIHint>& pHint1, IInstancePtr<IAIHint>& pHint2) // STUB: SHH 0x106c9c10 // TVector::Length expands inline here but retail calls it out of line.
{
	float fDistance1 = (location - pHint1->GetHintUsePosition(pAI)).Length();
	float fDistance2 = (location - pHint2->GetHintUsePosition(pAI)).Length();

	return fDistance1 < fDistance2;
}

// STUB: SHH 0x106c8cb0 ?GetClassScriptDef@IPartnerCheckpoint@@SAPAUTScriptDef@@XZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8cc0 ?GetScriptDef@IPartnerCheckpoint@@UAEPAUTScriptDef@@XZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8cd0 ?GetScriptSize@IPartnerCheckpoint@@UAEIXZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8ce0 ?GetScriptName@IPartnerCheckpoint@@UBEPBDXZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8cf0 ?GetSingleton@IPartnerCheckpoint@@SAPAUIInstance@@XZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8d30 ??0IPartnerCheckpoint@@QAE@XZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8dc0 ?Init@IPartnerCheckpoint@@UAE_NXZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8e10 ?Prop_Serialize@IPartnerCheckpoint@@UAEXXZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8ec0 ?SlayEd_QueryDrawInfo@IPartnerCheckpoint@@UAEXAAU?$TArray@PAUTInstRenderData@@@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8ee0 ?SlayEd_QueryDrawSpriteID@IPartnerCheckpoint@@UAEPBDXZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8ef0 ?SortHintsByClosestDistance@IPartnerCheckpoint@@IAEXPAUTAI@@ABUTVector@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c8f90 ?SelectDelegateHint@IPartnerCheckpoint@@UAEPAUIAIHint@@PAUTAI@@PBUTVector@@1_N@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c91a0 ?GetTypeInfo@IPartnerCheckpoint@@UBE?AUTTypeInfoPrim@@XZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c91d0 ?IsTypeOf@IPartnerCheckpoint@@UBE_NUTTypeInfoPrim@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c9270 ?GetParentTypeInfo@IPartnerCheckpoint@@UBE?AUTTypeInfoPrim@@XZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c92a0 ?GetTypeName@IPartnerCheckpoint@@UAEPBDXZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c92c0 ?IsEditorType@IPartnerCheckpoint@@UBE_NXZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c92d0 ??_GIPartnerCheckpoint@@UAEPAXI@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c9310 ??$Sort@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@Std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c9390 ??$sort@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // VC8 rejects explicit by-value instantiation with the aligned distance comparator.
// STUB: SHH 0x106c9420 ??$_Sort@PAU?$IInstancePtr@UIAIHint@@@@HUTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0HUTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c97e0 ??$_Unguarded_partition@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YA?AU?$pair@PAU?$IInstancePtr@UIAIHint@@@@PAU1@@0@PAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c9d10 ??$make_heap@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c9db0 ??$sort_heap@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106c9e40 ??$_Insertion_sort@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106ca070 ??$_Median@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@00UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106ca390 ??$_Make_heap@PAU?$IInstancePtr@UIAIHint@@@@HU1@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@PAH0@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106ca480 ??$_Sort_heap@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106ca520 ??$_Med3@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@00UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106ca600 ??$swap@U?$IInstancePtr@UIAIHint@@@@@std@@YAXAAU?$IInstancePtr@UIAIHint@@@@0@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106ca630 ??$_Adjust_heap@PAU?$IInstancePtr@UIAIHint@@@@HU1@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@HHU1@UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106ca890 ??$pop_heap@PAU?$IInstancePtr@UIAIHint@@@@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106ca930 ??$_Pop_heap_0@PAU?$IInstancePtr@UIAIHint@@@@U1@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@0UTSortHintsDistance@@0@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106ca9e0 ??$_Rotate@PAU?$IInstancePtr@UIAIHint@@@@HU1@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@00PAH0@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106cab40 ??$_Pop_heap@PAU?$IInstancePtr@UIAIHint@@@@HU1@UTSortHintsDistance@@@std@@YAXPAU?$IInstancePtr@UIAIHint@@@@00U1@UTSortHintsDistance@@PAH@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106cac30 ?CreateInstance@?$TScriptDefTemplate@UIPartnerCheckpoint@@@@UAEPAUIInstance@@XZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106cadb0 ?GetTypeInfo@?$TScriptDefTemplate@UIPartnerCheckpoint@@@@UAE?AUTTypeInfoPrim@@XZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106cade0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPartnerCheckpoint@@@@MAEPAUIInstance@@XZ // IContainmentRegion.h is absent from this checkout and owned by another lane.
// STUB: SHH 0x106caf80 ??_E?$TScriptDefTemplate@UIPartnerCheckpoint@@@@UAEPAXI@Z // IContainmentRegion.h is absent from this checkout and owned by another lane.
