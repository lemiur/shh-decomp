#include "SHV_IInvestigation.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"

struct IInvestigationFocusPoint;
struct IInvestigation;
struct IInvestigationPuzzleController;

// FUNCTION: SHH 0x10e5c5e0 ??0?$TArray@PAUIInvestigationFocusPoint@@@@QAE@XZ
// FUNCTION: SHH 0x10e5c660 ??1?$TArray@PAUIInvestigationFocusPoint@@@@UAE@XZ
// FUNCTION: SHH 0x10e5c750 ?OnHeapSwitch@?$TArray@PAUIInvestigationFocusPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10e5c790 ?OnHeapReset@?$TArray@PAUIInvestigationFocusPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10e5c850 ?Add@?$TArray@PAUIInvestigationFocusPoint@@@@QAEHABQAUIInvestigationFocusPoint@@@Z
// FUNCTION: SHH 0x10e5c9f0 ??_E?$TArray@PAUIInvestigationFocusPoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e5d220 ?At@?$TArray@PAUIInvestigationFocusPoint@@@@QAEAAPAUIInvestigationFocusPoint@@H@Z
// FUNCTION: SHH 0x10e5d310 ?Expand@?$TArray@PAUIInvestigationFocusPoint@@@@AAEXH@Z
// FUNCTION: SHH 0x10e5d3b0 ?MoveToNewBuffer@?$TArray@PAUIInvestigationFocusPoint@@@@AAEXXZ
// FUNCTION: SHH 0x10e5e6c0 ?SetAllocLength@?$TArray@PAUIInvestigationFocusPoint@@@@QAEXH@Z
// FUNCTION: SHH 0x10e5e870 ?Allocate@?$TArray@PAUIInvestigationFocusPoint@@@@CAPAPAUIInvestigationFocusPoint@@H@Z
// FUNCTION: SHH 0x10e5ed60 ?Erase@?$TArray@PAUIInvestigationFocusPoint@@@@QAEXPAPAUIInvestigationFocusPoint@@0@Z

template TArray<IInvestigationFocusPoint*>::TArray();
template TArray<IInvestigationFocusPoint*>::~TArray();
template void TArray<IInvestigationFocusPoint*>::OnHeapSwitch();
template void TArray<IInvestigationFocusPoint*>::OnHeapReset();
template int TArray<IInvestigationFocusPoint*>::Add(IInvestigationFocusPoint* const&);
template IInvestigationFocusPoint*& TArray<IInvestigationFocusPoint*>::At(int);
template void TArray<IInvestigationFocusPoint*>::Expand(int);
template void TArray<IInvestigationFocusPoint*>::MoveToNewBuffer();
template void TArray<IInvestigationFocusPoint*>::SetAllocLength(int);
template IInvestigationFocusPoint** TArray<IInvestigationFocusPoint*>::Allocate(int);
template void TArray<IInvestigationFocusPoint*>::Erase(IInvestigationFocusPoint**, IInvestigationFocusPoint**);
// FUNCTION: SHH 0x10e5bdb0 ??0?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAE@XZ
template TArray<IInstancePtr<IInvestigationFocusPoint> >::TArray();
// FUNCTION: SHH 0x10e5be30 ?Clear@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXXZ
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::Clear();
// FUNCTION: SHH 0x10e5c090 ??1?$IInstancePtr@UIInvestigationFocusPoint@@@@QAE@XZ
template IInstancePtr<IInvestigationFocusPoint>::~IInstancePtr();
// FUNCTION: SHH 0x10e5c0a0 ??1?$IInstancePtr@UIInvestigation@@@@QAE@XZ
template IInstancePtr<IInvestigation>::~IInstancePtr();
// FUNCTION: SHH 0x10e5c450 ??1?$IInstancePtr@UIInvestigationPuzzleController@@@@QAE@XZ
template IInstancePtr<IInvestigationPuzzleController>::~IInstancePtr();
// FUNCTION: SHH 0x10e5ca30 ?At@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEAAU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z
template IInstancePtr<IInvestigationFocusPoint>& TArray<IInstancePtr<IInvestigationFocusPoint> >::At(int);
// FUNCTION: SHH 0x10e5cb20 ?Expand@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::Expand(int);
// FUNCTION: SHH 0x10e5e210 ?Allocate@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@CAPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z
template IInstancePtr<IInvestigationFocusPoint>* TArray<IInstancePtr<IInvestigationFocusPoint> >::Allocate(int);
// FUNCTION: SHH 0x10e5e930 ?Erase@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@0@Z
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::Erase(IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*);

// FUNCTION: SHH 0x10e5bef0 ?Add@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEHABU?$IInstancePtr@UIInvestigationFocusPoint@@@@@Z
template int TArray<IInstancePtr<IInvestigationFocusPoint> >::Add(IInstancePtr<IInvestigationFocusPoint> const&);
// FUNCTION: SHH 0x10e5cbc0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@AAEXXZ
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10e5e040 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::SetAllocLength(int);

// FUNCTION: SHH 0x10e5ea50 ??$Move@PAU?$IInstancePtr@UIInvestigationFocusPoint@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@00@Z
template void opt::Move<IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*>(IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*);

struct TInvestigationAnimationEvent;
struct TArchive;
struct TProperty;
struct TRTTI;
// FUNCTION: SHH 0x10e5c1c0 ??0?$TArray@UTInvestigationAnimationEvent@@@@QAE@XZ
template TArray<TInvestigationAnimationEvent>::TArray();
// FUNCTION: SHH 0x10e5c240 ??1?$TArray@UTInvestigationAnimationEvent@@@@UAE@XZ
template TArray<TInvestigationAnimationEvent>::~TArray();
// FUNCTION: SHH 0x10e5c340 ?OnHeapSwitch@?$TArray@UTInvestigationAnimationEvent@@@@UAEXXZ
template void TArray<TInvestigationAnimationEvent>::OnHeapSwitch();
// FUNCTION: SHH 0x10e5c380 ?OnHeapReset@?$TArray@UTInvestigationAnimationEvent@@@@UAEXXZ
template void TArray<TInvestigationAnimationEvent>::OnHeapReset();
// FUNCTION: SHH 0x10e5cdb0 ?At@?$TArray@UTInvestigationAnimationEvent@@@@QAEAAUTInvestigationAnimationEvent@@H@Z
template TInvestigationAnimationEvent& TArray<TInvestigationAnimationEvent>::At(int);
// FUNCTION: SHH 0x10e5cea0 ??$Destroy@PAUTInvestigationAnimationEvent@@@opt@@YAXPAUTInvestigationAnimationEvent@@0@Z
template void opt::Destroy<TInvestigationAnimationEvent*>(TInvestigationAnimationEvent*, TInvestigationAnimationEvent*);
// FUNCTION: SHH 0x10e5d460 ??1?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAE@XZ
template TProperty_GroupList<TInvestigationAnimationEvent>::~TProperty_GroupList();
// FUNCTION: SHH 0x10e5d510 ?GetTypeInfo@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInvestigationAnimationEvent>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10e5d540 ?IsTypeOf@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TInvestigationAnimationEvent>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10e5d5c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TInvestigationAnimationEvent>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10e5d5f0 ?GetTypeName@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAEPBDXZ
template char const* TProperty_GroupList<TInvestigationAnimationEvent>::GetTypeName();
// FUNCTION: SHH 0x10e5d610 ?NewProperty@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TInvestigationAnimationEvent>::NewProperty()const ;
// FUNCTION: SHH 0x10e5d6f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TInvestigationAnimationEvent>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10e5d720 ?GetValue@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBEPAUTInvestigationAnimationEvent@@QAXF@Z
template TInvestigationAnimationEvent* TProperty_GroupList<TInvestigationAnimationEvent>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10e5d7c0 ?SetValue@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAEXPAXABQAUTInvestigationAnimationEvent@@F@Z
template void TProperty_GroupList<TInvestigationAnimationEvent>::SetValue(void*, TInvestigationAnimationEvent* const&, short);
// FUNCTION: SHH 0x10e5d8d0 ?SerializeList@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TInvestigationAnimationEvent>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10e5da00 ?SerializeItem@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TInvestigationAnimationEvent>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e5da60 ?ConstrainItem@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@MAEXPAXF@Z
template void TProperty_GroupList<TInvestigationAnimationEvent>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10e5daa0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::NewProperty()const ;
// FUNCTION: SHH 0x10e5db50 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10e5dc10 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10e5dc50 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10e5dc90 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10e5dcf0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e5dd70 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::Constrain(void*, short);
// FUNCTION: SHH 0x10e5de20 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTInvestigationAnimationEvent@@@@QAX@Z
template TArray<TInvestigationAnimationEvent>& TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10e5de80 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTInvestigationAnimationEvent@@QAXF@Z
template TInvestigationAnimationEvent& TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10e5df40 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TInvestigationAnimationEvent>, TInvestigationAnimationEvent, TProperty_GroupInterface, TInvestigationAnimationEvent*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10e5e260 ?SetLength@?$TArray@UTInvestigationAnimationEvent@@@@QAEXHABUTInvestigationAnimationEvent@@@Z
template void TArray<TInvestigationAnimationEvent>::SetLength(int, TInvestigationAnimationEvent const&);
// FUNCTION: SHH 0x10e5e3e0 ?Add@?$TArray@UTInvestigationAnimationEvent@@@@QAEHABUTInvestigationAnimationEvent@@@Z
template int TArray<TInvestigationAnimationEvent>::Add(TInvestigationAnimationEvent const&);
// FUNCTION: SHH 0x10e5e650 ?Remove@?$TArray@UTInvestigationAnimationEvent@@@@QAE_NH@Z
template bool TArray<TInvestigationAnimationEvent>::Remove(int);
// FUNCTION: SHH 0x10e5e8c0 ??$rtti_cast@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@@@YAPAU?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TInvestigationAnimationEvent>* rtti_cast<TProperty_GroupList<TInvestigationAnimationEvent> >(TRTTI*);
// FUNCTION: SHH 0x10e5eaf0 ?Erase@?$TArray@UTInvestigationAnimationEvent@@@@QAEXPAUTInvestigationAnimationEvent@@0@Z
template void TArray<TInvestigationAnimationEvent>::Erase(TInvestigationAnimationEvent*, TInvestigationAnimationEvent*);
// FUNCTION: SHH 0x10e5ec00 ?Expand@?$TArray@UTInvestigationAnimationEvent@@@@AAEXH@Z
template void TArray<TInvestigationAnimationEvent>::Expand(int);
// FUNCTION: SHH 0x10e5eca0 ?MoveToNewBuffer@?$TArray@UTInvestigationAnimationEvent@@@@AAEXXZ
template void TArray<TInvestigationAnimationEvent>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e5ee40 ?SetAllocLength@?$TArray@UTInvestigationAnimationEvent@@@@QAEXH@Z
template void TArray<TInvestigationAnimationEvent>::SetAllocLength(int);
// FUNCTION: SHH 0x10e5efe0 ?Allocate@?$TArray@UTInvestigationAnimationEvent@@@@CAPAUTInvestigationAnimationEvent@@H@Z
template TInvestigationAnimationEvent* TArray<TInvestigationAnimationEvent>::Allocate(int);
// FUNCTION: SHH 0x10e5c9b0 ??_E?$TArray@UTInvestigationAnimationEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e5dfc0 ??_E?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAEPAXI@Z

TInvestigationAnimationEvent::TInvestigationAnimationEvent() : m_TweenValue(12.0f), m_LimitToChar("Alex") // FUNCTION: SHH 0x10e59ae0
{
	m_controller.LimitToSpecificCharacter(*m_LimitToChar);
	m_controller.LimitToSpecificAnimations("Alex_Investigation_Enter_");
}

void TInvestigationAnimationEvent::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e59b80
{
	m_controller.Prop_SerializeSequenceController(pScriptDef, "Animation", "m_controller");
	pScriptDef->Prop_AddFlt("Tween", m_TweenValue, 0, -1e38f, 1e38f);
}