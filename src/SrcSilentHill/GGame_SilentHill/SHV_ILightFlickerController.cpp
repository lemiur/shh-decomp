#include <standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "SHV_ILightFlickerController.h"
#include "InstanceManager.h"
#include "TProperty.h"
#include "StdSequenceOptimizers.hpp"
#include "../../SrcCore/GCore/GObjects/GOTypes.h"
#include "IDynamicLight.h"
// include: c:\slayer\PC\Slayer












INSTANCE_IMPLEMENT(ILightFlickerController, IEntity) // FUNCTION: SHH 0x10e29240 // FUNCTION: SHH 0x10e29250 // FUNCTION: SHH 0x10e29260 // FUNCTION: SHH 0x10e29270 // FUNCTION: SHH 0x10e29280

ILightFlickerController::ILightFlickerController() // FUNCTION: SHH 0x10e292c0
{
}


ILightFlickerController::~ILightFlickerController() // FUNCTION: SHH 0x10e29320
{
}


bool ILightFlickerController::Init() // STUB: SHH 0x10e29380 // The warning string temporaries and unwind cleanup still differ from retail.
{
	if (m_dFlickeringLights.Length() == 0)
	{
		Warning(WARNING_LevelDesign, TErrorString(TString("ILightFlickerController %d has no attached lights.", GetID())));
		return false;
	}

	return IObject::Init();
}



void ILightFlickerController::InitInLevel() // STUB: SHH 0x10e29470 // The warning string temporaries and light loop still differ from retail.
{
	if (m_dFlickeringLights.Length() == 0)
	{
		Warning(WARNING_LevelDesign, TErrorString(TString("ILightFlickerController %d has no valid attached light.", GetID())));
		return;
	}

	for (unsigned int i = 0; i < static_cast<unsigned int>(m_dFlickeringLights.Length()); ++i)
	{
		m_dFlickeringLights.At(i).InitInLevel(this);
	}
}



void ILightFlickerController::Trigger() // FUNCTION: SHH 0x10e295a0
{
	IEntity::Trigger();
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (unsigned int i = 0; i < static_cast<unsigned int>(m_dFlickeringLights.Length()); ++i)
		m_dFlickeringLights.At(i).Trigger();
}





void ILightFlickerController::UnTrigger() // FUNCTION: SHH 0x10e29610
{
	IEntity::UnTrigger();
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);

	for (unsigned int i = 0; i < static_cast<unsigned int>(m_dFlickeringLights.Length()); ++i)
		m_dFlickeringLights.At(i).UnTrigger();
}





void ILightFlickerController::Tick(const TGTickParams& params) // STUB: SHH 0x10e29680 // The inline length result and the light reference occupy different stack slots.
{
	for (unsigned int i = 0; i < static_cast<unsigned int>(m_dFlickeringLights.Length()); ++i)
	{
		m_dFlickeringLights.At(i).Tick(params.elapsed);

	}
}
void ILightFlickerController::Prop_Serialize() // FUNCTION: SHH 0x10e296e0
{
	IObject::Prop_Serialize();

	TProperty* pProperty = GetClassScriptDef()->Prop_AddGrpList_("Flickering Lights", m_dFlickeringLights, 16, 0, __FILE__, __LINE__);
	pProperty->SetHelpText("Lights controlled by this ILightFlickerController.");
	pProperty->nSlayEdPropType = 2;
}

void ILightFlickerController::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& renderList) // FUNCTION: SHH 0x10e29750
{
	IEntity::SlayEd_QueryDrawInfo(renderList);

	for (int i = 0; i < m_dFlickeringLights.Length(); i++)
		m_dFlickeringLights.At(i).SlayEd_QueryDrawInfo(renderList, this);
}



































































ILightFlickerController::TFlickerPhase::TFlickerPhase() // FUNCTION: SHH 0x10e29d40
	: eType(PHASETYPE_Strobe), fStrobe_LightOnMin(0.01f), fStrobe_LightOnMax(0.1f),
	  fStrobe_LightOffMin(0.01f), fStrobe_LightOffMax(0.1f), fDuration(5.0f)
{
}






ILightFlickerController::TFlickeringLight::TFlickeringLight() // FUNCTION: SHH 0x10e29db0
	: m_iCurrentPhase(-1), m_fTimeInPhase(0.0f), m_flags(FLAG_TriggerOnStartup | FLAG_Loop),
	  m_fStrobeInSubphaseTime(0.0f), m_fStrobeSubphaseDuration(0.0f), m_eStrobeSubphase(None)
{
}

// FUNCTION: SHH 0x10e2af10
// FUNCTION: SHH 0x10e2bd90

// FUNCTION: SHH 0x10e2af50 ??0?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAE@XZ
template TArray<ILightFlickerController::TFlickerPhase>::TArray();
// FUNCTION: SHH 0x10e2afd0 ??1?$TArray@UTFlickerPhase@ILightFlickerController@@@@UAE@XZ
template TArray<ILightFlickerController::TFlickerPhase>::~TArray();
// FUNCTION: SHH 0x10e2b0e0 ?OnHeapSwitch@?$TArray@UTFlickerPhase@ILightFlickerController@@@@UAEXXZ
template void TArray<ILightFlickerController::TFlickerPhase>::OnHeapSwitch();
// FUNCTION: SHH 0x10e2b120 ?OnHeapReset@?$TArray@UTFlickerPhase@ILightFlickerController@@@@UAEXXZ
template void TArray<ILightFlickerController::TFlickerPhase>::OnHeapReset();
// FUNCTION: SHH 0x10e2b200 ??0?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAE@XZ
template TArray<ILightFlickerController::TFlickeringLight>::TArray();
// FUNCTION: SHH 0x10e2b280 ??1?$TArray@UTFlickeringLight@ILightFlickerController@@@@UAE@XZ
template TArray<ILightFlickerController::TFlickeringLight>::~TArray();
// FUNCTION: SHH 0x10e2b380 ?OnHeapSwitch@?$TArray@UTFlickeringLight@ILightFlickerController@@@@UAEXXZ
template void TArray<ILightFlickerController::TFlickeringLight>::OnHeapSwitch();
// FUNCTION: SHH 0x10e2b3c0 ?OnHeapReset@?$TArray@UTFlickeringLight@ILightFlickerController@@@@UAEXXZ
template void TArray<ILightFlickerController::TFlickeringLight>::OnHeapReset();
// FUNCTION: SHH 0x10e2b490 ??_G?$TArray@UTFlickerPhase@ILightFlickerController@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2b4d0 ??_G?$TArray@UTFlickeringLight@ILightFlickerController@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2b510 ?At@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEAAUTFlickerPhase@ILightFlickerController@@H@Z
template ILightFlickerController::TFlickerPhase& TArray<ILightFlickerController::TFlickerPhase>::At(int);
// FUNCTION: SHH 0x10e2b600 ?At@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEAAUTFlickeringLight@ILightFlickerController@@H@Z
template ILightFlickerController::TFlickeringLight& TArray<ILightFlickerController::TFlickeringLight>::At(int);
// FUNCTION: SHH 0x10e2b700 ??$Destroy@PAUTFlickeringLight@ILightFlickerController@@@opt@@YAXPAUTFlickeringLight@ILightFlickerController@@0@Z
template void opt::Destroy<ILightFlickerController::TFlickeringLight*>(ILightFlickerController::TFlickeringLight*, ILightFlickerController::TFlickeringLight*);
// FUNCTION: SHH 0x10e2bd70 ??1?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UAE@XZ
template TProperty_GroupList<ILightFlickerController::TFlickeringLight>::~TProperty_GroupList();
// FUNCTION: SHH 0x10e2be20 ??1?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UAE@XZ
template TProperty_GroupList<ILightFlickerController::TFlickerPhase>::~TProperty_GroupList();
// FUNCTION: SHH 0x10e2be40 ?GetTypeInfo@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ILightFlickerController::TFlickeringLight>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10e2be70 ?IsTypeOf@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ILightFlickerController::TFlickeringLight>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10e2bef0 ?GetParentTypeInfo@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ILightFlickerController::TFlickeringLight>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10e2bf20 ?GetTypeName@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UAEPBDXZ
template char const* TProperty_GroupList<ILightFlickerController::TFlickeringLight>::GetTypeName();
// FUNCTION: SHH 0x10e2bf40 ?NewProperty@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ILightFlickerController::TFlickeringLight>::NewProperty()const ;
// FUNCTION: SHH 0x10e2c020 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ILightFlickerController::TFlickeringLight>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10e2c050 ?GetValue@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBEPAUTFlickeringLight@ILightFlickerController@@QAXF@Z
template ILightFlickerController::TFlickeringLight* TProperty_GroupList<ILightFlickerController::TFlickeringLight>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10e2c0f0 ?SetValue@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UAEXPAXABQAUTFlickeringLight@ILightFlickerController@@F@Z
template void TProperty_GroupList<ILightFlickerController::TFlickeringLight>::SetValue(void*, ILightFlickerController::TFlickeringLight* const&, short);
// FUNCTION: SHH 0x10e2c220 ?SerializeList@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ILightFlickerController::TFlickeringLight>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10e2c380 ?SerializeItem@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ILightFlickerController::TFlickeringLight>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e2c3e0 ?ConstrainItem@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@MAEXPAXF@Z
template void TProperty_GroupList<ILightFlickerController::TFlickeringLight>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10e2c420 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::NewProperty()const ;
// FUNCTION: SHH 0x10e2c4d0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10e2c5c0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10e2c600 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10e2c640 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10e2c6a0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e2c720 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::Constrain(void*, short);
// FUNCTION: SHH 0x10e2c7d0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAX@Z
template TArray<ILightFlickerController::TFlickeringLight>& TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10e2c830 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTFlickeringLight@ILightFlickerController@@QAXF@Z
template ILightFlickerController::TFlickeringLight& TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10e2c8f0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickeringLight>, ILightFlickerController::TFlickeringLight, TProperty_GroupInterface, ILightFlickerController::TFlickeringLight*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10e2c970 ?GetTypeInfo@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ILightFlickerController::TFlickerPhase>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10e2c9a0 ?IsTypeOf@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ILightFlickerController::TFlickerPhase>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10e2ca20 ?GetParentTypeInfo@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ILightFlickerController::TFlickerPhase>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10e2ca50 ?GetTypeName@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UAEPBDXZ
template char const* TProperty_GroupList<ILightFlickerController::TFlickerPhase>::GetTypeName();
// FUNCTION: SHH 0x10e2ca70 ?NewProperty@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ILightFlickerController::TFlickerPhase>::NewProperty()const ;
// FUNCTION: SHH 0x10e2cb50 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ILightFlickerController::TFlickerPhase>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10e2cb80 ?GetValue@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBEPAUTFlickerPhase@ILightFlickerController@@QAXF@Z
template ILightFlickerController::TFlickerPhase* TProperty_GroupList<ILightFlickerController::TFlickerPhase>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10e2cc20 ?SetValue@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UAEXPAXABQAUTFlickerPhase@ILightFlickerController@@F@Z
template void TProperty_GroupList<ILightFlickerController::TFlickerPhase>::SetValue(void*, ILightFlickerController::TFlickerPhase* const&, short);
// FUNCTION: SHH 0x10e2ccb0 ?SerializeList@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ILightFlickerController::TFlickerPhase>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10e2cd90 ?SerializeItem@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ILightFlickerController::TFlickerPhase>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e2cdf0 ?ConstrainItem@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@MAEXPAXF@Z
template void TProperty_GroupList<ILightFlickerController::TFlickerPhase>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10e2ce30 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::NewProperty()const ;
// FUNCTION: SHH 0x10e2cee0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10e2cf50 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10e2cf90 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10e2cfd0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10e2d030 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e2d0b0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::Constrain(void*, short);
// FUNCTION: SHH 0x10e2d160 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAX@Z
template TArray<ILightFlickerController::TFlickerPhase>& TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10e2d1c0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTFlickerPhase@ILightFlickerController@@QAXF@Z
template ILightFlickerController::TFlickerPhase& TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10e2d280 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ILightFlickerController::TFlickerPhase>, ILightFlickerController::TFlickerPhase, TProperty_GroupInterface, ILightFlickerController::TFlickerPhase*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10e2d300 ??_E?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UAEPAXI@Z// FUNCTION: SHH 0x10e2d530 ??4?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEAAU0@ABU0@@Z
template TArray<ILightFlickerController::TFlickerPhase>& TArray<ILightFlickerController::TFlickerPhase>::operator=(TArray<ILightFlickerController::TFlickerPhase> const&);
// FUNCTION: SHH 0x10e2d610 ?SetLength@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXHABUTFlickerPhase@ILightFlickerController@@@Z
template void TArray<ILightFlickerController::TFlickerPhase>::SetLength(int, ILightFlickerController::TFlickerPhase const&);
// FUNCTION: SHH 0x10e2d740 ?Add@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEHABUTFlickerPhase@ILightFlickerController@@@Z
template int TArray<ILightFlickerController::TFlickerPhase>::Add(ILightFlickerController::TFlickerPhase const&);
// FUNCTION: SHH 0x10e2d8f0 ?Remove@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAE_NH@Z
template bool TArray<ILightFlickerController::TFlickerPhase>::Remove(int);
// FUNCTION: SHH 0x10e2d960 ?SetLength@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEXHABUTFlickeringLight@ILightFlickerController@@@Z
template void TArray<ILightFlickerController::TFlickeringLight>::SetLength(int, ILightFlickerController::TFlickeringLight const&);
// FUNCTION: SHH 0x10e2dab0 ?Add@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEHABUTFlickeringLight@ILightFlickerController@@@Z
template int TArray<ILightFlickerController::TFlickeringLight>::Add(ILightFlickerController::TFlickeringLight const&);
// FUNCTION: SHH 0x10e2dd20 ?Remove@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAE_NH@Z
template bool TArray<ILightFlickerController::TFlickeringLight>::Remove(int);
// FUNCTION: SHH 0x10e2dd90 ??$rtti_cast@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@@@YAPAU?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ILightFlickerController::TFlickeringLight>* rtti_cast<TProperty_GroupList<ILightFlickerController::TFlickeringLight> >(TRTTI*);
// FUNCTION: SHH 0x10e2de00 ??$rtti_cast@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@@@YAPAU?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ILightFlickerController::TFlickerPhase>* rtti_cast<TProperty_GroupList<ILightFlickerController::TFlickerPhase> >(TRTTI*);
// FUNCTION: SHH 0x10e2dff0 ??0?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAE@ABU0@@Z
template TArray<ILightFlickerController::TFlickerPhase>::TArray(TArray<ILightFlickerController::TFlickerPhase> const&);
// FUNCTION: SHH 0x10e2e0c0 ?Reset@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXXZ
template void TArray<ILightFlickerController::TFlickerPhase>::Reset();
// FUNCTION: SHH 0x10e2e190 ?Add@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXABU1@@Z
template void TArray<ILightFlickerController::TFlickerPhase>::Add(TArray<ILightFlickerController::TFlickerPhase> const&);
// FUNCTION: SHH 0x10e2e220 ?Erase@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXPAUTFlickerPhase@ILightFlickerController@@0@Z
template void TArray<ILightFlickerController::TFlickerPhase>::Erase(ILightFlickerController::TFlickerPhase*, ILightFlickerController::TFlickerPhase*);
// FUNCTION: SHH 0x10e2e340 ?Expand@?$TArray@UTFlickerPhase@ILightFlickerController@@@@AAEXH@Z
template void TArray<ILightFlickerController::TFlickerPhase>::Expand(int);
// FUNCTION: SHH 0x10e2e3e0 ?MoveToNewBuffer@?$TArray@UTFlickerPhase@ILightFlickerController@@@@AAEXXZ
template void TArray<ILightFlickerController::TFlickerPhase>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e2e4e0 ?Erase@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEXPAUTFlickeringLight@ILightFlickerController@@0@Z
template void TArray<ILightFlickerController::TFlickeringLight>::Erase(ILightFlickerController::TFlickeringLight*, ILightFlickerController::TFlickeringLight*);
// FUNCTION: SHH 0x10e2e5e0 ?Expand@?$TArray@UTFlickeringLight@ILightFlickerController@@@@AAEXH@Z
template void TArray<ILightFlickerController::TFlickeringLight>::Expand(int);
// FUNCTION: SHH 0x10e2e680 ?MoveToNewBuffer@?$TArray@UTFlickeringLight@ILightFlickerController@@@@AAEXXZ
template void TArray<ILightFlickerController::TFlickeringLight>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e2e700 ?SetAllocLength@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXH@Z
template void TArray<ILightFlickerController::TFlickerPhase>::SetAllocLength(int);
// FUNCTION: SHH 0x10e2e970 ?Allocate@?$TArray@UTFlickerPhase@ILightFlickerController@@@@CAPAUTFlickerPhase@ILightFlickerController@@H@Z
template ILightFlickerController::TFlickerPhase* TArray<ILightFlickerController::TFlickerPhase>::Allocate(int);
// FUNCTION: SHH 0x10e2e9c0 ??$Add@PBUTFlickerPhase@ILightFlickerController@@@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXPBUTFlickerPhase@ILightFlickerController@@0@Z
template void TArray<ILightFlickerController::TFlickerPhase>::Add<ILightFlickerController::TFlickerPhase const*>(ILightFlickerController::TFlickerPhase const*, ILightFlickerController::TFlickerPhase const*);
// FUNCTION: SHH 0x10e2ea00 ?SetAllocLength@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEXH@Z
template void TArray<ILightFlickerController::TFlickeringLight>::SetAllocLength(int);
// FUNCTION: SHH 0x10e2eb80 ?Allocate@?$TArray@UTFlickeringLight@ILightFlickerController@@@@CAPAUTFlickeringLight@ILightFlickerController@@H@Z
template ILightFlickerController::TFlickeringLight* TArray<ILightFlickerController::TFlickeringLight>::Allocate(int);
// FUNCTION: SHH 0x10e2ed70 ?CreateInstance@?$TScriptDefTemplate@UILightFlickerController@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILightFlickerController>::CreateInstance();
// FUNCTION: SHH 0x10e2eef0 ?GetTypeInfo@?$TScriptDefTemplate@UILightFlickerController@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ILightFlickerController>::GetTypeInfo();
// FUNCTION: SHH 0x10e2ef20 ?CreateDefaultInstance@?$TScriptDefTemplate@UILightFlickerController@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILightFlickerController>::CreateDefaultInstance();

// Remaining functions owned by this object.




// STUB: SHH 0x10e297c0 ?SlayEd_QueryDrawInfo@TFlickeringLight@ILightFlickerController@@QAEXAAU?$TArray@PAUTInstRenderData@@@@PAU2@@Z // The per-light editor render-data construction is open.
// STUB: SHH 0x10e29b50 ?Prop_Serialize@TFlickerPhase@ILightFlickerController@@QAEXPAUTScriptDef@@@Z // The native property registrations and their group-list call boundaries are open.
// STUB: SHH 0x10e29ea0 ?InitInLevel@TFlickeringLight@ILightFlickerController@@QAEXPAU2@@Z // The initial light binding and startup phase selection are open.


// STUB: SHH 0x10e2a1e0 ?StartPhase@TFlickeringLight@ILightFlickerController@@IAEXI@Z // The strobe and ramp phase initialization paths are open.
// STUB: SHH 0x10e2a370 ?Tick@TFlickeringLight@ILightFlickerController@@QAEXM@Z // The flicker phase transitions and timing are open.
// STUB: SHH 0x10e2a5a0 ?SetLightIntensity@TFlickeringLight@ILightFlickerController@@IAEXM@Z // The instanced-light and raw renderer color update paths are open.
// STUB: SHH 0x10e2a680 ?Prop_Serialize@TFlickeringLight@ILightFlickerController@@QAEXPAUTScriptDef@@@Z // The native property registrations and their group-list call boundaries are open.

// FUNCTION: SHH 0x10e2b760 ??$Prop_AddGrpList__@UTFlickeringLight@ILightFlickerController@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTFlickeringLight@ILightFlickerController@@@@FG0H@Z
// STUB: SHH 0x10e2ba80 ??$Prop_AddGrpList__@UTFlickerPhase@ILightFlickerController@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTFlickerPhase@ILightFlickerController@@@@FG0H@Z // The shared TPropertySystem group-list helper has no recovered body.
// FUNCTION: SHH 0x10e2d340 ??4TFlickeringLight@ILightFlickerController@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10e2d470 ??_G?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2d4b0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2d4f0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2de70 ??0TFlickeringLight@ILightFlickerController@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10e2ebd0 ??$UninitializedCopy@PAUTFlickeringLight@ILightFlickerController@@PAU12@@opt@@YAXPAUTFlickeringLight@ILightFlickerController@@00@Z
// FUNCTION: SHH 0x10e2eca0 ??$MoveOpt@PAUTFlickeringLight@ILightFlickerController@@PAU12@@detail@opt@@YAXPAUTFlickeringLight@ILightFlickerController@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e2f0c0 ??_G?$TScriptDefTemplate@UILightFlickerController@@@@UAEPAXI@Z

































void ILightFlickerController::TFlickeringLight::TControlledLightSimple::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e2a7f0
{
	TProperty* pProperty = 0; // The original initializes and then overwrites this local.
	pProperty = pScriptDef->Prop_AddComp("Light", m_LightName, 0, esctLight)->SetHelpText("Environmental light to control.");
	pProperty = pScriptDef->Prop_AddInstPtr("Instanced Light", m_LightInstance, 0)->SetHelpText("Light instance to control.");
	pProperty->nSlayEdPropType = 2;
}

void ILightFlickerController::TFlickeringLight::UnTrigger() // FUNCTION: SHH 0x10e2a180
{
	if (m_dPhases.Length() == 0)
		return;

	if (m_light.m_LightInstance)
	{
		m_light.m_LightInstance->UnTrigger();
	}
	StartPhase(static_cast<unsigned int>(-1));
}

void ILightFlickerController::TFlickeringLight::Trigger() // FUNCTION: SHH 0x10e2a0f0
{
	if (m_dPhases.Length() == 0)
		return;

	ILightControl::LinkResources(m_light, m_pOwner, false);
	if (m_light.m_LightInstance)
	{
		m_light.m_LightInstance->Trigger();
	}
	if (m_iCurrentPhase < 0)
	{
		StartPhase(0);
	}
}
