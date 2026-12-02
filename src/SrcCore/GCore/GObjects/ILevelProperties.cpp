#include "StdString.h"
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "IStreamGroup.h"
#include "ILevelProperties.h"
#include "StdMemory.h"
#include "InstanceManager.h"

struct TString;
struct TXMLSpecialFX;
struct TXMLEffectsGroup;

// FUNCTION: SHH 0x1035eb60 ?Contains@?$TArray@UTString@@@@QBE_NABUTString@@@Z
// FUNCTION: SHH 0x1035ec00 ??0?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@QAE@XZ
// FUNCTION: SHH 0x1035ec80 ??1?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAE@XZ
// FUNCTION: SHH 0x1035edb0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAEXXZ
// FUNCTION: SHH 0x1035edf0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAEXXZ
// FUNCTION: SHH 0x1035eef0 ??0?$TArray@F@@QAE@XZ
// FUNCTION: SHH 0x1035ef70 ??1?$TArray@F@@UAE@XZ
// FUNCTION: SHH 0x1035f060 ?OnHeapSwitch@?$TArray@F@@UAEXXZ
// FUNCTION: SHH 0x1035f0a0 ?OnHeapReset@?$TArray@F@@UAEXXZ
// FUNCTION: SHH 0x1035f160 ??1?$TArray@PAUTXMLSpecialFX@@@@UAE@XZ
// FUNCTION: SHH 0x1035f250 ?Clear@?$TArray@PAUTXMLSpecialFX@@@@QAEXXZ
// FUNCTION: SHH 0x1035f2d0 ?OnHeapSwitch@?$TArray@PAUTXMLSpecialFX@@@@UAEXXZ
// FUNCTION: SHH 0x1035f310 ?OnHeapReset@?$TArray@PAUTXMLSpecialFX@@@@UAEXXZ
// FUNCTION: SHH 0x1035f3d0 ??0?$TArray@PAUTXMLEffectsGroup@@@@QAE@XZ
// FUNCTION: SHH 0x1035f450 ??1?$TArray@PAUTXMLEffectsGroup@@@@UAE@XZ
// FUNCTION: SHH 0x1035f540 ?Clear@?$TArray@PAUTXMLEffectsGroup@@@@QAEXXZ
// FUNCTION: SHH 0x1035f5c0 ?OnHeapSwitch@?$TArray@PAUTXMLEffectsGroup@@@@UAEXXZ
// FUNCTION: SHH 0x1035f600 ?OnHeapReset@?$TArray@PAUTXMLEffectsGroup@@@@UAEXXZ
// FUNCTION: SHH 0x10360480 ??_E?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103604c0 ??_G?$TArray@F@@UAEPAXI@Z
// FUNCTION: SHH 0x10360500 ??_E?$TArray@PAUTXMLSpecialFX@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10360540 ??_G?$TArray@PAUTXMLEffectsGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10360580 ?At@?$TArray@PAUTXMLSpecialFX@@@@QAEAAPAUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x10360670 ?At@?$TArray@PAUTXMLEffectsGroup@@@@QAEAAPAUTXMLEffectsGroup@@H@Z
// FUNCTION: SHH 0x10361280 ?Add@?$TArray@PAUTXMLEffectsGroup@@@@QAEHABQAUTXMLEffectsGroup@@@Z
// FUNCTION: SHH 0x10361870 ?Reset@?$TArray@PAUTXMLEffectsGroup@@@@QAEXXZ
// FUNCTION: SHH 0x103619b0 ?Erase@?$TArray@PAUTXMLEffectsGroup@@@@QAEXPAPAUTXMLEffectsGroup@@0@Z
// FUNCTION: SHH 0x10361a90 ?Expand@?$TArray@PAUTXMLEffectsGroup@@@@AAEXH@Z
// FUNCTION: SHH 0x10361b30 ?MoveToNewBuffer@?$TArray@PAUTXMLEffectsGroup@@@@AAEXXZ
// FUNCTION: SHH 0x10362280 ??0?$TArray@PAUTXMLSpecialFX@@@@QAE@XZ
// FUNCTION: SHH 0x10371200 ?Add@?$TArray@PAUTXMLSpecialFX@@@@QAEHABQAUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x10371360 ?Expand@?$TArray@PAUTXMLSpecialFX@@@@AAEXH@Z
// FUNCTION: SHH 0x10371400 ?MoveToNewBuffer@?$TArray@PAUTXMLSpecialFX@@@@AAEXXZ
// FUNCTION: SHH 0x103715a0 ?SetAllocLength@?$TArray@PAUTXMLSpecialFX@@@@QAEXH@Z
// FUNCTION: SHH 0x10371750 ?Allocate@?$TArray@PAUTXMLSpecialFX@@@@CAPAPAUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x103717a0 ?SetAllocLength@?$TArray@PAUTXMLEffectsGroup@@@@QAEXH@Z
// FUNCTION: SHH 0x10371950 ?Allocate@?$TArray@PAUTXMLEffectsGroup@@@@CAPAPAUTXMLEffectsGroup@@H@Z
// FUNCTION: SHH 0x103719a0 ??$Add@PBQAUTXMLEffectsGroup@@@?$TArray@PAUTXMLEffectsGroup@@@@QAEXPBQAUTXMLEffectsGroup@@0@Z
// FUNCTION: SHH 0x10371d50 ?Erase@?$TArray@PAUTXMLSpecialFX@@@@QAEXPAPAUTXMLSpecialFX@@0@Z

template bool TArray<TString>::Contains(TString const&)const ;
template TArray<IInstancePtr<IStreamGroup> >::TArray();
template TArray<IInstancePtr<IStreamGroup> >::~TArray();
template void TArray<IInstancePtr<IStreamGroup> >::OnHeapSwitch();
template void TArray<IInstancePtr<IStreamGroup> >::OnHeapReset();
template TArray<short>::TArray();
template TArray<short>::~TArray();
template void TArray<short>::OnHeapSwitch();
template void TArray<short>::OnHeapReset();
template TArray<TXMLSpecialFX*>::~TArray();
template void TArray<TXMLSpecialFX*>::Clear();
template void TArray<TXMLSpecialFX*>::OnHeapSwitch();
template void TArray<TXMLSpecialFX*>::OnHeapReset();
template TArray<TXMLEffectsGroup*>::TArray();
template TArray<TXMLEffectsGroup*>::~TArray();
template void TArray<TXMLEffectsGroup*>::Clear();
template void TArray<TXMLEffectsGroup*>::OnHeapSwitch();
template void TArray<TXMLEffectsGroup*>::OnHeapReset();
template TXMLSpecialFX*& TArray<TXMLSpecialFX*>::At(int);
template TXMLEffectsGroup*& TArray<TXMLEffectsGroup*>::At(int);
template int TArray<TXMLEffectsGroup*>::Add(TXMLEffectsGroup* const&);
template void TArray<TXMLEffectsGroup*>::Reset();
template void TArray<TXMLEffectsGroup*>::Erase(TXMLEffectsGroup**, TXMLEffectsGroup**);
template void TArray<TXMLEffectsGroup*>::Expand(int);
template void TArray<TXMLEffectsGroup*>::MoveToNewBuffer();
template TArray<TXMLSpecialFX*>::TArray();
template int TArray<TXMLSpecialFX*>::Add(TXMLSpecialFX* const&);
template void TArray<TXMLSpecialFX*>::Expand(int);
template void TArray<TXMLSpecialFX*>::MoveToNewBuffer();
template void TArray<TXMLSpecialFX*>::SetAllocLength(int);
template TXMLSpecialFX** TArray<TXMLSpecialFX*>::Allocate(int);
template void TArray<TXMLEffectsGroup*>::SetAllocLength(int);
template TXMLEffectsGroup** TArray<TXMLEffectsGroup*>::Allocate(int);
template void TArray<TXMLEffectsGroup*>::Add<TXMLEffectsGroup* const*>(TXMLEffectsGroup* const*, TXMLEffectsGroup* const*);
INSTANCE_IMPLEMENT(ILevelProperties, IInstance) // FUNCTION: SHH 0x1035c2b0 // FUNCTION: SHH 0x1035c2c0 // STUB: SHH 0x1035c2d0 // FUNCTION: SHH 0x1035c2e0 // FUNCTION: SHH 0x1035c2f0
template void TArray<TXMLSpecialFX*>::Erase(TXMLSpecialFX**, TXMLSpecialFX**);
// FUNCTION: SHH 0x10361920 ?Add@?$TArray@PAUTXMLEffectsGroup@@@@QAEXABU1@@Z
template void TArray<TXMLEffectsGroup*>::Add(TArray<TXMLEffectsGroup*> const&);
// FUNCTION: SHH 0x103611a0 ??4?$TArray@PAUTXMLEffectsGroup@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLEffectsGroup*>& TArray<TXMLEffectsGroup*>::operator=(TArray<TXMLEffectsGroup*> const&);

// STUB: SHH 0x10371ed0 ?Init@?$TPersistentData@UTLevelPropertiesPersistent@@@@SA_NXZ
template bool TPersistentData<TLevelPropertiesPersistent>::Init();
// STUB: SHH 0x10371fb0 ?Deinit@?$TPersistentData@UTLevelPropertiesPersistent@@@@SA_NXZ
template bool TPersistentData<TLevelPropertiesPersistent>::Deinit();
// FUNCTION: SHH 0x10372040 ?CreateInstance@?$TScriptDefTemplate@UILevelProperties@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILevelProperties>::CreateInstance();
// FUNCTION: SHH 0x103721c0 ?GetTypeInfo@?$TScriptDefTemplate@UILevelProperties@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ILevelProperties>::GetTypeInfo();
// STUB: SHH 0x103721f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UILevelProperties@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILevelProperties>::CreateDefaultInstance();













































































































































































































































































































































































































































void ILevelProperties::Segment_SkipDebugDelay() // FUNCTION: SHH 0x1035dc60
{












}





















































TArray<TString>& ILevelProperties::GetXMLEffectsList() // FUNCTION: SHH 0x1035dd70
{
	return TPersistentData<TLevelPropertiesPersistent>::Get_(__FILE__, __LINE__).m_xmlEffectsList;
}
