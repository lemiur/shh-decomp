#include "../../Slayer/standard/TPropertySystem.h"

#include "INavMeshSwitch.h"
#include "GObjects/InstanceManager.h"
#include "GObjects/GO.h"
#include <StdDynArray.hpp>

static const char* s_szFlagOps[3] =
{
	"Set",
	"Unset",
	"Do Nothing"
};







INSTANCE_IMPLEMENT(INavMeshSwitch, IAIHintRegion) // FUNCTION: SHH 0x106c5580 // FUNCTION: SHH 0x106c5590 // FUNCTION: SHH 0x106c55a0 // FUNCTION: SHH 0x106c55b0 // FUNCTION: SHH 0x106c55c0

static TIDString idsNone("<None>");
static TIDString idsEnabled("Enabled");








TArray<TIDString> INavMeshSwitch::s_dFlagNames; // GLOBAL: SHH 0x11a9eb90










INavMeshSwitch::INavMeshSwitch() : m_bTriggerOnStartup(false) // FUNCTION: SHH 0x106c5600 // blocked: IAIHint.h is partial (owned by another lane), so member offsets after IAIHint differ
{
}









void INavMeshSwitch::Trigger() // FUNCTION: SHH 0x106c5680
{
	ApplySwitchEvents(true);
}









void INavMeshSwitch::UnTrigger() // FUNCTION: SHH 0x106c56a0
{
	ApplySwitchEvents(false);
}










void INavMeshSwitch::InitInLevel() // STUB: SHH 0x106c56c0 // blocked: IAIHint.h is partial (owned by another lane) and needs AINavMeshFloodFiller
{
}


















































































void INavMeshSwitch::Prop_Serialize() // STUB: SHH 0x106c5bf0 // blocked: IAIHint.h is partial (owned by another lane), so m_dSwitchEvents and m_bTriggerOnStartup offsets differ
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddGrpList_("Events", m_dSwitchEvents, 256, 0, __FILE__, __LINE__)->SetHelpText("Events to occur when the INavMeshSwitch is Triggered/UnTriggered.")->nSlayEdPropType = 1;
	GetClassScriptDef()->Prop_AddBool("Trigger Events On Startup", m_bTriggerOnStartup, 0)->SetHelpText("Trigger events on level start.");
}














void INavMeshSwitch::ApplySwitchEvents(bool bTriggered) // STUB: SHH 0x106c5ca0 // blocked: IAIHint.h is partial (owned by another lane), so member offsets differ
{
}






























































const char* INavMeshSwitch::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c5e80
{
	return "containment_region";
}









void INavMeshSwitch::SlayEd_Init() // FUNCTION: SHH 0x106c5e90
{
	CacheNavMeshFlags();
}










void INavMeshSwitch::CacheNavMeshFlags() // STUB: SHH 0x106c5eb0 // blocked: IAIHint.h is partial and needs TAIDatabaseMgr (owned by another lane)
{
}



































INavMeshSwitch::TNavMeshSwitchEvent::TNavMeshSwitchEvent() : m_eOpOnTrigger(OP_DoNothing), m_eOpOnUnTrigger(OP_DoNothing), m_nFlagIndex(-1), m_bValid(false) // FUNCTION: SHH 0x106c5f50
{
}









void INavMeshSwitch::TNavMeshSwitchEvent::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106c5fd0
{
	if (m_dFlagNames.Length() == 0)
		m_dFlagNames.Add(idsNone);

	pScriptDef->Prop_AddDataDrpIDStr("Flag Name", m_flagName, 0, m_dFlagNames)->SetHelpText("The flag to be switched on/off based on op.");
	pScriptDef->Prop_AddDrp("On Trigger", m_eOpOnTrigger, 0, s_szFlagOps, 3)->SetHelpText("The effect on the flag when INavMeshSwitch is Triggered.");
	pScriptDef->Prop_AddDrp("On UnTrigger", m_eOpOnUnTrigger, 0, s_szFlagOps, 3)->SetHelpText("The effect on the flag when INavMeshSwitch is UnTriggered.");
	Refresh();
}









bool INavMeshSwitch::TNavMeshSwitchEvent::CacheFlagIndex(const INavMeshSwitch* pParentSwitch, const TArray<TIDString>& dFlags) // STUB: SHH 0x106c60a0 // The flag lookup locals and index comparison still differ.
{
	int nUnused = 0;

	if (m_flagName == idsEnabled)
	{
		m_nFlagIndex = 0x0fffffff;
	}
	else
	{
		for (unsigned int i = 0; i < (unsigned int)dFlags.Length(); i++)
		{
			if (m_flagName == dFlags.At(i))
			{
				m_nFlagIndex = i - 1;
				break;
			}
		}
	}

	if (m_nFlagIndex == -1)
	{
		Warning(WARNING_LevelDesign, TString("INavMeshSwitch %d does not have a valid flag specified.  This event will be ignored.", pParentSwitch->GetID()));
		m_bValid = false;
		return false;
	}

	m_bValid = true;
	return true;
}


















void INavMeshSwitch::TNavMeshSwitchEvent::Refresh() // FUNCTION: SHH 0x106c6300
{
	if (TGO::RunningEditor() && m_dFlagNames.Length() <= 1)
	{
		for (unsigned int i = 0; i < (unsigned int)s_dFlagNames.Length(); i++)
		{
			m_dFlagNames.Add(s_dFlagNames.At(i));
		}
	}
}

// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x106c6810 ??_GINavMeshSwitch@@UAEPAXI@Z // The incomplete IAIHint base shifts the deleting destructor unwind references.
// FUNCTION: SHH 0x106c6a50 ??0?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAE@XZ
template TArray<INavMeshSwitch::TNavMeshSwitchEvent>::TArray();
// FUNCTION: SHH 0x106c6ad0 ??1?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAE@XZ
template TArray<INavMeshSwitch::TNavMeshSwitchEvent>::~TArray();
// FUNCTION: SHH 0x106c6bd0 ?OnHeapSwitch@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEXXZ
template void TArray<INavMeshSwitch::TNavMeshSwitchEvent>::OnHeapSwitch();
// FUNCTION: SHH 0x106c6c10 ?OnHeapReset@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEXXZ
template void TArray<INavMeshSwitch::TNavMeshSwitchEvent>::OnHeapReset();
// FUNCTION: SHH 0x106c6ce0 ??_G?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c6d20 ?At@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEAAUTNavMeshSwitchEvent@INavMeshSwitch@@H@Z
template INavMeshSwitch::TNavMeshSwitchEvent& TArray<INavMeshSwitch::TNavMeshSwitchEvent>::At(int);
// FUNCTION: SHH 0x106c6e10 ??$Destroy@PAUTNavMeshSwitchEvent@INavMeshSwitch@@@opt@@YAXPAUTNavMeshSwitchEvent@INavMeshSwitch@@0@Z
template void opt::Destroy<INavMeshSwitch::TNavMeshSwitchEvent*>(INavMeshSwitch::TNavMeshSwitchEvent*, INavMeshSwitch::TNavMeshSwitchEvent*);
// STUB: SHH 0x106c6ec0 ??$Prop_AddGrpList__@UTNavMeshSwitchEvent@INavMeshSwitch@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@FG0H@Z // The property template embeds a different include path.
// FUNCTION: SHH 0x106c7220 ??1?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAE@XZ
template TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::~TProperty_GroupList();
// FUNCTION: SHH 0x106c7240 ??1TNavMeshSwitchEvent@INavMeshSwitch@@QAE@XZ
// FUNCTION: SHH 0x106c72b0 ?GetTypeInfo@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::GetTypeInfo() const;
// FUNCTION: SHH 0x106c72e0 ?IsTypeOf@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x106c7360 ?GetParentTypeInfo@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x106c7390 ?GetTypeName@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEPBDXZ
template char const* TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::GetTypeName();
// FUNCTION: SHH 0x106c73b0 ?NewProperty@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::NewProperty() const;
// FUNCTION: SHH 0x106c7490 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::GetPropertyDataPtrForItem(void* const, short) const;
// FUNCTION: SHH 0x106c74c0 ?GetValue@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBEPAUTNavMeshSwitchEvent@INavMeshSwitch@@QAXF@Z
template INavMeshSwitch::TNavMeshSwitchEvent* TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::GetValue(void* const, short) const;
// FUNCTION: SHH 0x106c7560 ?SetValue@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEXPAXABQAUTNavMeshSwitchEvent@INavMeshSwitch@@F@Z
template void TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::SetValue(void*, INavMeshSwitch::TNavMeshSwitchEvent* const&, short);
// FUNCTION: SHH 0x106c7660 ?SerializeList@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x106c77a0 ?SerializeItem@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106c7800 ?ConstrainItem@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@MAEXPAXF@Z
template void TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x106c7840 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::NewProperty() const;
// FUNCTION: SHH 0x106c78f0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x106c79c0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x106c7a00 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::GetListLength(void* const) const;
// FUNCTION: SHH 0x106c7a40 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x106c7aa0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106c7b20 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::Constrain(void*, short);
// FUNCTION: SHH 0x106c7bd0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAX@Z
template TArray<INavMeshSwitch::TNavMeshSwitchEvent>& TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::GetList(void* const) const;
// FUNCTION: SHH 0x106c7c30 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTNavMeshSwitchEvent@INavMeshSwitch@@QAXF@Z
template INavMeshSwitch::TNavMeshSwitchEvent& TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::GetData(void* const, short) const;
// FUNCTION: SHH 0x106c7cf0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>, INavMeshSwitch::TNavMeshSwitchEvent, TProperty_GroupInterface, INavMeshSwitch::TNavMeshSwitchEvent*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x106c7d70 ??_E?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c7db0 ??4TNavMeshSwitchEvent@INavMeshSwitch@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x106c7e30 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c7e70 ?SetLength@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEXHABUTNavMeshSwitchEvent@INavMeshSwitch@@@Z
template void TArray<INavMeshSwitch::TNavMeshSwitchEvent>::SetLength(int, INavMeshSwitch::TNavMeshSwitchEvent const&);
// FUNCTION: SHH 0x106c7fb0 ?Add@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEHABUTNavMeshSwitchEvent@INavMeshSwitch@@@Z
template int TArray<INavMeshSwitch::TNavMeshSwitchEvent>::Add(INavMeshSwitch::TNavMeshSwitchEvent const&);
// FUNCTION: SHH 0x106c81f0 ?Remove@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAE_NH@Z
template bool TArray<INavMeshSwitch::TNavMeshSwitchEvent>::Remove(int);
// FUNCTION: SHH 0x106c8260 ??$rtti_cast@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@@@YAPAU?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@PAUTRTTI@@@Z
template TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent>* rtti_cast<TProperty_GroupList<INavMeshSwitch::TNavMeshSwitchEvent> >(TRTTI*);
// FUNCTION: SHH 0x106c82d0 ??0TNavMeshSwitchEvent@INavMeshSwitch@@QAE@ABU01@@Z
// FUNCTION: SHH 0x106c83a0 ?Erase@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEXPAUTNavMeshSwitchEvent@INavMeshSwitch@@0@Z
template void TArray<INavMeshSwitch::TNavMeshSwitchEvent>::Erase(INavMeshSwitch::TNavMeshSwitchEvent*, INavMeshSwitch::TNavMeshSwitchEvent*);
// FUNCTION: SHH 0x106c8480 ?Expand@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@AAEXH@Z
template void TArray<INavMeshSwitch::TNavMeshSwitchEvent>::Expand(int);
// FUNCTION: SHH 0x106c8520 ?MoveToNewBuffer@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@AAEXXZ
template void TArray<INavMeshSwitch::TNavMeshSwitchEvent>::MoveToNewBuffer();
// FUNCTION: SHH 0x106c85a0 ?SetAllocLength@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEXH@Z
template void TArray<INavMeshSwitch::TNavMeshSwitchEvent>::SetAllocLength(int);
// FUNCTION: SHH 0x106c8710 ?Allocate@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@CAPAUTNavMeshSwitchEvent@INavMeshSwitch@@H@Z
template INavMeshSwitch::TNavMeshSwitchEvent* TArray<INavMeshSwitch::TNavMeshSwitchEvent>::Allocate(int);
// FUNCTION: SHH 0x106c8760 ??$UninitializedCopy@PAUTNavMeshSwitchEvent@INavMeshSwitch@@PAU12@@opt@@YAXPAUTNavMeshSwitchEvent@INavMeshSwitch@@00@Z
// FUNCTION: SHH 0x106c8820 ??$MoveOpt@PAUTNavMeshSwitchEvent@INavMeshSwitch@@PAU12@@detail@opt@@YAXPAUTNavMeshSwitchEvent@INavMeshSwitch@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x106c8910 ?CreateInstance@?$TScriptDefTemplate@UINavMeshSwitch@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<INavMeshSwitch>::CreateInstance();
// FUNCTION: SHH 0x106c8a90 ?GetTypeInfo@?$TScriptDefTemplate@UINavMeshSwitch@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<INavMeshSwitch>::GetTypeInfo();
// STUB: SHH 0x106c8ac0 ?CreateDefaultInstance@?$TScriptDefTemplate@UINavMeshSwitch@@@@MAEPAUIInstance@@XZ // The incomplete IAIHint base changes the default allocation size.
template IInstance* TScriptDefTemplate<INavMeshSwitch>::CreateDefaultInstance();
// FUNCTION: SHH 0x106c8c60 ??_G?$TScriptDefTemplate@UINavMeshSwitch@@@@UAEPAXI@Z
