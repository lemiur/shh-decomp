// include: c:\slayer\PC
#include <Slayer\standard\TPropertySystem.h>
#include "SrcCore/GCore/GObjects/InstanceManager.h"
#include "SHV_ISilentHillQuickInventoryBound.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
struct TArchive;
struct TProperty;
struct TRTTI;
#include "GO.h"
#include "GOTypes.h"
#include "TWeaponManager.h"
#include "IWeapon.h"
#include "TInstRenderData.h"








TQuickInventoryBoundData::TQuickInventoryBoundData() // FUNCTION: SHH 0x10d57740
{
}


TQuickInventoryBoundData::~TQuickInventoryBoundData() // FUNCTION: SHH 0x10d57790
{
}


void TQuickInventoryBoundData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d577e0
{
	if (TGO::RunningEditor())
	{
		pScriptDef->Prop_AddDynDrpStr("Usable Pickup Name", m_usablePickupName, 0, TWeaponManager::GetInstance()->GetAllWeaponsList())->SetHelpText("The name of the item that can be used.");
	}
	else
	{
		pScriptDef->Prop_AddStr("Usable Pickup Name", m_usablePickupName, 0);
	}




	pScriptDef->Prop_AddInstPtr("Trigger On Use", m_pTriggerOnUse, 0)->SetHelpText("The object to trigger when the player uses the correct item.");
}


// GLOBAL: SHH 0x11de9dd0
ISilentHillQuickInventoryBound* ISilentHillQuickInventoryBound::s_pActiveBound;
INSTANCE_IMPLEMENT(ISilentHillQuickInventoryBound, IBound) // FUNCTION: SHH 0x10d57880 // FUNCTION: SHH 0x10d57890 // FUNCTION: SHH 0x10d578a0 // FUNCTION: SHH 0x10d578b0 // FUNCTION: SHH 0x10d578c0



bool ISilentHillQuickInventoryBound::CanUseItemNow() // FUNCTION: SHH 0x10d57900
{
	return s_pActiveBound != 0;
}

bool ISilentHillQuickInventoryBound::UseItem(IWeapon* pWeapon) // FUNCTION: SHH 0x10d57920
{
	if (!s_pActiveBound)
		return false;

	if (!pWeapon)
		return false;

	for (int i = 0; i < s_pActiveBound->m_dUsablePickupList.Length(); ++i)
	{
		if (!pWeapon->GetName())
			continue;

		if (!s_pActiveBound->m_dUsablePickupList[i].Length())
			continue;

		if (StrICmp(pWeapon->GetName(), *s_pActiveBound->m_dUsablePickupList[i]) == 0)
		{
			if (s_pActiveBound->m_pTriggerOnSuccess)
				GlobalSendTrigger(s_pActiveBound->m_pTriggerOnSuccess, false, false, false, 0, false);

			return true;
		}
	}

	for (int i = 0; i < s_pActiveBound->m_dBoundData.Length(); ++i)
	{
		if (!pWeapon->GetName())
			continue;

		if (!s_pActiveBound->m_dBoundData[i].m_usablePickupName.Length())
			continue;

		if (StrICmp(pWeapon->GetName(), *s_pActiveBound->m_dBoundData[i].m_usablePickupName) == 0)
		{
			if (s_pActiveBound->m_dBoundData[i].m_pTriggerOnUse.GetPtr())
				GlobalSendTrigger(s_pActiveBound->m_dBoundData[i].m_pTriggerOnUse.GetPtr(), false, false, false, 0, false);

			return true;
		}
	}

	return false;
}

ISilentHillQuickInventoryBound::ISilentHillQuickInventoryBound() // FUNCTION: SHH 0x10d57b90
{
}


bool ISilentHillQuickInventoryBound::Init() // FUNCTION: SHH 0x10d57c30
{
	if (!IBound::Init())
		return false;

	if (m_usablePickup.Length() && !m_dUsablePickupList.Contains(m_usablePickup))
		m_dUsablePickupList.Add(m_usablePickup);

	return true;
}



void ISilentHillQuickInventoryBound::Object_Remove() // FUNCTION: SHH 0x10d57ca0
{
	IObject::Object_Remove();

	if (s_pActiveBound == this)
		s_pActiveBound = 0;
}



void ISilentHillQuickInventoryBound::Prop_Serialize() // FUNCTION: SHH 0x10d57cd0
{
	IBound::Prop_Serialize();

	if (TGO::RunningEditor())
	{
		GetClassScriptDef()->Prop_AddDynDrpStr("Usable Pickup", m_usablePickup, 0, TWeaponManager::GetInstance()->GetAllWeaponsList())->SetHelpText("The name of the item that can be used.");
		GetClassScriptDef()->Prop_AddDynDrpStrList("Usable Pickup List", m_dUsablePickupList, 16, 0, TWeaponManager::GetInstance()->GetAllWeaponsList())->SetHelpText("The list of items that can be used.");
	}
	else
	{
		GetClassScriptDef()->Prop_AddStr("Usable Pickup", m_usablePickup, 0);
		GetClassScriptDef()->Prop_AddStrList("Usable Pickup List", m_dUsablePickupList, 16, 0);
	}







	GetClassScriptDef()->Prop_AddGrpList_("Bound Data List", m_dBoundData, 16, 0, __FILE__, __LINE__)->SetHelpText("A list of usable pickups linked to the objects they trigger when used. If you use this you don't need to use the 'Usable Pickup' or 'Usable Pickup List' fields.");

	GetClassScriptDef()->Prop_AddInstPtr("Trigger On Success", m_pTriggerOnSuccess, 0)->SetHelpText("The object to trigger when the player uses the correct item.");
}

void ISilentHillQuickInventoryBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10d57e70
{
	IBound::SlayEd_QueryDrawInfo(dList);

	if (m_pTriggerOnSuccess.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(this, m_pTriggerOnSuccess, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
	}
}

void ISilentHillQuickInventoryBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10d57ff0
{
	IBound::Event_Touch(params);

	if (params.m_pObject != TGO::GetPlayer())
		return;

	s_pActiveBound = this;
}

void ISilentHillQuickInventoryBound::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10d58020
{
	IBound::Event_UnTouch(params);

	if (params.m_pObject != TGO::GetPlayer())
		return;

	s_pActiveBound = 0;
}



// FUNCTION: SHH 0x10d58560 ??0?$TArray@UTQuickInventoryBoundData@@@@QAE@XZ
template TArray<TQuickInventoryBoundData>::TArray();
// FUNCTION: SHH 0x10d585e0 ??1?$TArray@UTQuickInventoryBoundData@@@@UAE@XZ
template TArray<TQuickInventoryBoundData>::~TArray();
// FUNCTION: SHH 0x10d586e0 ?OnHeapSwitch@?$TArray@UTQuickInventoryBoundData@@@@UAEXXZ
template void TArray<TQuickInventoryBoundData>::OnHeapSwitch();
// FUNCTION: SHH 0x10d58720 ?OnHeapReset@?$TArray@UTQuickInventoryBoundData@@@@UAEXXZ
template void TArray<TQuickInventoryBoundData>::OnHeapReset();
// FUNCTION: SHH 0x10d58830 ?At@?$TArray@UTQuickInventoryBoundData@@@@QAEAAUTQuickInventoryBoundData@@H@Z
template TQuickInventoryBoundData& TArray<TQuickInventoryBoundData>::At(int);
// FUNCTION: SHH 0x10d58920 ??$Destroy@PAUTQuickInventoryBoundData@@@opt@@YAXPAUTQuickInventoryBoundData@@0@Z
template void opt::Destroy<TQuickInventoryBoundData*>(TQuickInventoryBoundData*, TQuickInventoryBoundData*);
// FUNCTION: SHH 0x10d59b60 ?Remove@?$TArray@UTQuickInventoryBoundData@@@@QAE_NH@Z
template bool TArray<TQuickInventoryBoundData>::Remove(int);
// FUNCTION: SHH 0x10d59c40 ?Erase@?$TArray@UTQuickInventoryBoundData@@@@QAEXPAUTQuickInventoryBoundData@@0@Z
template void TArray<TQuickInventoryBoundData>::Erase(TQuickInventoryBoundData*, TQuickInventoryBoundData*);
// FUNCTION: SHH 0x10d59d30 ?Expand@?$TArray@UTQuickInventoryBoundData@@@@AAEXH@Z
template void TArray<TQuickInventoryBoundData>::Expand(int);
// FUNCTION: SHH 0x10d59dd0 ?MoveToNewBuffer@?$TArray@UTQuickInventoryBoundData@@@@AAEXXZ
template void TArray<TQuickInventoryBoundData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d59e50 ?SetAllocLength@?$TArray@UTQuickInventoryBoundData@@@@QAEXH@Z
template void TArray<TQuickInventoryBoundData>::SetAllocLength(int);
// FUNCTION: SHH 0x10d59fc0 ?Allocate@?$TArray@UTQuickInventoryBoundData@@@@CAPAUTQuickInventoryBoundData@@H@Z
template TQuickInventoryBoundData* TArray<TQuickInventoryBoundData>::Allocate(int);
// FUNCTION: SHH 0x10d587f0 ??_E?$TArray@UTQuickInventoryBoundData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d58c90 ??1?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAE@XZ
template TProperty_GroupList<TQuickInventoryBoundData>::~TProperty_GroupList();
// FUNCTION: SHH 0x10d58cb0 ?GetTypeInfo@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TQuickInventoryBoundData>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10d58ce0 ?IsTypeOf@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TQuickInventoryBoundData>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10d58d60 ?GetParentTypeInfo@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TQuickInventoryBoundData>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10d58d90 ?GetTypeName@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAEPBDXZ
template char const* TProperty_GroupList<TQuickInventoryBoundData>::GetTypeName();
// FUNCTION: SHH 0x10d58db0 ?NewProperty@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TQuickInventoryBoundData>::NewProperty()const ;
// FUNCTION: SHH 0x10d58e90 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TQuickInventoryBoundData>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10d58ec0 ?GetValue@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBEPAUTQuickInventoryBoundData@@QAXF@Z
template TQuickInventoryBoundData* TProperty_GroupList<TQuickInventoryBoundData>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10d58f60 ?SetValue@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAEXPAXABQAUTQuickInventoryBoundData@@F@Z
template void TProperty_GroupList<TQuickInventoryBoundData>::SetValue(void*, TQuickInventoryBoundData* const&, short);
// FUNCTION: SHH 0x10d59060 ?SerializeList@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TQuickInventoryBoundData>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10d59190 ?SerializeItem@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TQuickInventoryBoundData>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d591f0 ?ConstrainItem@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@MAEXPAXF@Z
template void TProperty_GroupList<TQuickInventoryBoundData>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10d59230 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::NewProperty()const ;
// FUNCTION: SHH 0x10d592e0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10d593a0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10d593e0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10d59420 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10d59480 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d59500 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::Constrain(void*, short);
// FUNCTION: SHH 0x10d595b0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTQuickInventoryBoundData@@@@QAX@Z
template TArray<TQuickInventoryBoundData>& TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10d59610 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTQuickInventoryBoundData@@QAXF@Z
template TQuickInventoryBoundData& TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10d596d0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10d59bd0 ??$rtti_cast@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@@@YAPAU?$TProperty_GroupList@UTQuickInventoryBoundData@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TQuickInventoryBoundData>* rtti_cast<TProperty_GroupList<TQuickInventoryBoundData> >(TRTTI*);
// FUNCTION: SHH 0x10d59750 ??_E?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d597d0 ?SetLength@?$TArray@UTQuickInventoryBoundData@@@@QAEXHABUTQuickInventoryBoundData@@@Z
template void TArray<TQuickInventoryBoundData>::SetLength(int, TQuickInventoryBoundData const&);
// FUNCTION: SHH 0x10d59940 ?Add@?$TArray@UTQuickInventoryBoundData@@@@QAEHABUTQuickInventoryBoundData@@@Z
template int TArray<TQuickInventoryBoundData>::Add(TQuickInventoryBoundData const&);

// FUNCTION: SHH 0x10d58460 ??_EISilentHillQuickInventoryBound@@UAEPAXI@Z
// FUNCTION: SHH 0x10d584c0 ??1ISilentHillQuickInventoryBound@@UAE@XZ
// FUNCTION: SHH 0x10d5a530 ??_G?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d5a1e0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillQuickInventoryBound>::CreateInstance();
// FUNCTION: SHH 0x10d5a360 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillQuickInventoryBound>::GetTypeInfo();
// FUNCTION: SHH 0x10d5a390 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillQuickInventoryBound@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillQuickInventoryBound>::CreateDefaultInstance();

// Compiler-generated in this object:
// FUNCTION: SHH 0x10d584a0 ??1IBound@@UAE@XZ
// FUNCTION: SHH 0x10d59790 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z

// Template instances and helpers emitted by this object:
// FUNCTION: SHH 0x10d58370 ?IsTypeOf@IBound@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10d5a010 ??$UninitializedCopy@PAUTQuickInventoryBoundData@@PAU1@@opt@@YAXPAUTQuickInventoryBoundData@@00@Z
// FUNCTION: SHH 0x10d5a0f0 ??$MoveOpt@PAUTQuickInventoryBoundData@@PAU1@@detail@opt@@YAXPAUTQuickInventoryBoundData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10d58980 ??$Prop_AddGrpList__@UTQuickInventoryBoundData@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTQuickInventoryBoundData@@@@FG0H@Z
