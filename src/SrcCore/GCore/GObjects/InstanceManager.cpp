#include "InstanceManager.h"
#include "StdHash.h"
#include "StdHashString.h"
#include "TProperty.h"
#include "StdContainerManager.h"
#include "StdDynArray.hpp"
#include "InstanceProperties.h"
#include "StdRTTI.h"
#include "../../GMesh/GMMeshSpec.h"
#include "../IInstancePtr.hpp"
#include "IInstance.h"
#include "StdSequenceOptimizers.hpp"

struct TScriptDef;
struct TProperty;
struct TGMMeshSpec;
struct TTypeInfoPrim;
struct TProperty_FlagBit;
struct IInstance;

// FUNCTION: SHH 0x1031c3b0 ?Find@?$THashString@PAUTScriptDef@@$0ON@@@QBEPAUTScriptDef@@PBD@Z
// FUNCTION: SHH 0x1031c8e0 ?Find@?$THashString@PAUTProperty@@$0FOJ@@@QBEPAUTProperty@@PBD@Z
// FUNCTION: SHH 0x1031ccb0 ??_E?$THashString@PAUTScriptDef@@$0ON@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031ccf0 ??1?$THashString@PAUTScriptDef@@$0ON@@@UAE@XZ
// FUNCTION: SHH 0x1031cdb0 ??_E?$THashString@PAUTProperty@@$0FOJ@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031cdf0 ??1?$THashString@PAUTProperty@@$0FOJ@@@UAE@XZ
// FUNCTION: SHH 0x1031ceb0 ?HashKey@?$THashString@PAUTScriptDef@@$0ON@@@QBEIPBD@Z
// FUNCTION: SHH 0x1031cf80 ?Clear@?$THashString@PAUTScriptDef@@$0ON@@@QAEXXZ
// FUNCTION: SHH 0x1031d0d0 ?HashKey@?$THashString@PAUTProperty@@$0FOJ@@@QBEIPBD@Z
// FUNCTION: SHH 0x1031d1a0 ?Clear@?$THashString@PAUTProperty@@$0FOJ@@@QAEXXZ
// FUNCTION: SHH 0x1031d2f0 ??1?$THashAllocator@PAUTScriptDef@@@@QAE@XZ
// FUNCTION: SHH 0x1031d410 ??1?$THashAllocator@PAUTProperty@@@@QAE@XZ
// FUNCTION: SHH 0x1031d530 ?Free@?$THashAllocator@PAUTScriptDef@@@@QAEPAU?$THashNode@PAUTScriptDef@@@@PAU2@@Z
// FUNCTION: SHH 0x1031d7b0 ?Free@?$THashAllocator@PAUTProperty@@@@QAEPAU?$THashNode@PAUTProperty@@@@PAU2@@Z
// FUNCTION: SHH 0x1031da30 ?Reset@?$TArray@PAUTProperty@@@@QAEXXZ
// FUNCTION: SHH 0x1031dae0 ??0?$TArray@UTPropertyInstanceInfo@@@@QAE@XZ
// FUNCTION: SHH 0x1031db60 ??1?$TArray@UTPropertyInstanceInfo@@@@UAE@XZ
// FUNCTION: SHH 0x1031dc70 ?Reset@?$TArray@UTPropertyInstanceInfo@@@@QAEXXZ
// FUNCTION: SHH 0x1031dd40 ?OnHeapSwitch@?$TArray@UTPropertyInstanceInfo@@@@UAEXXZ
// FUNCTION: SHH 0x1031dd80 ?OnHeapReset@?$TArray@UTPropertyInstanceInfo@@@@UAEXXZ
// FUNCTION: SHH 0x1031de60 ??0?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAE@XZ
// FUNCTION: SHH 0x1031dee0 ??1?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAE@XZ
// FUNCTION: SHH 0x1031e000 ?OnHeapSwitch@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAEXXZ
// FUNCTION: SHH 0x1031e040 ?OnHeapReset@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAEXXZ
// FUNCTION: SHH 0x1031e130 ?Remove@?$TArray@UTTypeInfoPrim@@@@QAE_NH@Z
// FUNCTION: SHH 0x1031e280 ?Sort@?$TArray@PAUTScriptDef@@@@QAEXP6AHPBQAUTScriptDef@@0@Z@Z
// FUNCTION: SHH 0x1031e670 ?Add@?$TArray@UTGMMeshSpec@@@@QAEHABUTGMMeshSpec@@@Z
// FUNCTION: SHH 0x1031e8a0 ?Remove@?$TArray@UTGMMeshSpec@@@@QAE_NH@Z
// FUNCTION: SHH 0x1031eab0 ?Remove@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAE_NH@Z
// FUNCTION: SHH 0x1031f010 ??_G?$TArray@UTPropertyInstanceInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031f090 ??0iterator@?$THash@PAUTScriptDef@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x1031f0e0 ??Eiterator@?$THash@PAUTScriptDef@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x1031f150 ??Eiterator@?$THash@PAUTScriptDef@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1031f220 ?SetLength@?$TArray@UTTypeInfoPrim@@@@QAEXHABUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1031f360 ?At@?$TArray@UTTypeInfoPrim@@@@QAEAAUTTypeInfoPrim@@H@Z
// FUNCTION: SHH 0x1031f450 ?At@?$TArray@PAUTProperty_FlagBit@@@@QAEAAPAUTProperty_FlagBit@@H@Z
// FUNCTION: SHH 0x1031f540 ?Reset@?$TArray@PAUTScriptDef@@@@QAEXXZ
// FUNCTION: SHH 0x1031f680 ?Sort@?$TArray@PAUTScriptDef@@@@QAEXHHP6AHPBQAUTScriptDef@@0@Z@Z
// FUNCTION: SHH 0x1031f790 ?SetDivisor@?$THash@PAUTScriptDef@@@@QAEXI@Z
// FUNCTION: SHH 0x1031fab0 ?SetLength@?$TArray@UTGMMeshSpec@@@@QAEXHABUTGMMeshSpec@@@Z
// FUNCTION: SHH 0x1031fbf0 ?At@?$TArray@UTGMMeshSpec@@@@QAEAAUTGMMeshSpec@@H@Z
// FUNCTION: SHH 0x1031fdd0 ?Expand@?$TArray@UTGMMeshSpec@@@@AAEXH@Z
// FUNCTION: SHH 0x1031fe70 ?MoveToNewBuffer@?$TArray@UTGMMeshSpec@@@@AAEXXZ
// FUNCTION: SHH 0x1031fef0 ??$Destroy@PAUTGMMeshSpec@@@opt@@YAXPAUTGMMeshSpec@@0@Z
// FUNCTION: SHH 0x1031ff90 ?At@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEAAU?$IInstancePtr@UIInstance@@@@H@Z
// FUNCTION: SHH 0x10320080 ?Erase@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEXPAU?$IInstancePtr@UIInstance@@@@0@Z
// FUNCTION: SHH 0x103201a0 ?Expand@?$TArray@U?$IInstancePtr@UIInstance@@@@@@AAEXH@Z
// FUNCTION: SHH 0x103204a0 ??$Add@PBQAUTScriptDef@@@?$TArray@PAUTScriptDef@@@@QAEXPBQAUTScriptDef@@0@Z
// FUNCTION: SHH 0x103204e0 ?Clear@?$THash@PAUTScriptDef@@@@QAEXXZ
// FUNCTION: SHH 0x10320730 ?Allocate@?$TArray@UTGMMeshSpec@@@@CAPAUTGMMeshSpec@@H@Z
// FUNCTION: SHH 0x10320a10 ?Allocate@?$TArray@U?$IInstancePtr@UIInstance@@@@@@CAPAU?$IInstancePtr@UIInstance@@@@H@Z
// FUNCTION: SHH 0x10320a60 ?FreeNode@?$THash@PAUTScriptDef@@@@IAEXPAUTHashNode@1@@Z

template TScriptDef* THashString<TScriptDef*, 237>::Find(char const*)const ;
template TProperty* THashString<TProperty*, 1513>::Find(char const*)const ;
template THashString<TScriptDef*, 237>::~THashString();
template THashString<TProperty*, 1513>::~THashString();
template unsigned int THashString<TScriptDef*, 237>::HashKey(char const*)const ;
template void THashString<TScriptDef*, 237>::Clear();
template unsigned int THashString<TProperty*, 1513>::HashKey(char const*)const ;
template void THashString<TProperty*, 1513>::Clear();
template THashAllocator<TScriptDef*>::~THashAllocator();
template THashAllocator<TProperty*>::~THashAllocator();
template THashNode<TScriptDef*>* THashAllocator<TScriptDef*>::Free(THashNode<TScriptDef*>*);
template THashNode<TProperty*>* THashAllocator<TProperty*>::Free(THashNode<TProperty*>*);
template void TArray<TProperty*>::Reset();
template TArray<TPropertyInstanceInfo>::TArray();
template TArray<TPropertyInstanceInfo>::~TArray();
template void TArray<TPropertyInstanceInfo>::Reset();
template void TArray<TPropertyInstanceInfo>::OnHeapSwitch();
template void TArray<TPropertyInstanceInfo>::OnHeapReset();
template TArray<InstanceTemplates::TXMLPropertyTemplate>::TArray();
template TArray<InstanceTemplates::TXMLPropertyTemplate>::~TArray();
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::OnHeapSwitch();
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::OnHeapReset();
template bool TArray<TTypeInfoPrim>::Remove(int);
template void TArray<TScriptDef*>::Sort(int (__cdecl*)(TScriptDef* const*, TScriptDef* const*));
template int TArray<TGMMeshSpec>::Add(TGMMeshSpec const&);
template bool TArray<TGMMeshSpec>::Remove(int);
template bool TArray<IInstancePtr<IInstance> >::Remove(int);
template THash<TScriptDef*>::iterator::iterator(THash<TScriptDef*> const*);
template THash<TScriptDef*>::iterator THash<TScriptDef*>::iterator::operator++(int);
template THash<TScriptDef*>::iterator& THash<TScriptDef*>::iterator::operator++();
template void TArray<TTypeInfoPrim>::SetLength(int, TTypeInfoPrim const&);
template TTypeInfoPrim& TArray<TTypeInfoPrim>::At(int);
template TProperty_FlagBit*& TArray<TProperty_FlagBit*>::At(int);
template void TArray<TScriptDef*>::Reset();
template void TArray<TScriptDef*>::Sort(int, int, int (__cdecl*)(TScriptDef* const*, TScriptDef* const*));
template void THash<TScriptDef*>::SetDivisor(unsigned int);
template void TArray<TGMMeshSpec>::SetLength(int, TGMMeshSpec const&);
template TGMMeshSpec& TArray<TGMMeshSpec>::At(int);
template void TArray<TGMMeshSpec>::Expand(int);
template void TArray<TGMMeshSpec>::MoveToNewBuffer();
template void opt::Destroy<TGMMeshSpec*>(TGMMeshSpec*, TGMMeshSpec*);
template IInstancePtr<IInstance>& TArray<IInstancePtr<IInstance> >::At(int);
template void TArray<IInstancePtr<IInstance> >::Erase(IInstancePtr<IInstance>*, IInstancePtr<IInstance>*);
template void TArray<IInstancePtr<IInstance> >::Expand(int);
template void TArray<TScriptDef*>::Add<TScriptDef* const*>(TScriptDef* const*, TScriptDef* const*);
template void THash<TScriptDef*>::Clear();
template TGMMeshSpec* TArray<TGMMeshSpec>::Allocate(int);
template IInstancePtr<IInstance>* TArray<IInstancePtr<IInstance> >::Allocate(int);
template void THash<TScriptDef*>::FreeNode(THash<TScriptDef*>::THashNode*);
// FUNCTION: SHH 0x1031f050 ??_E?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1031f5f0 ?Add@?$TArray@PAUTScriptDef@@@@QAEXABU1@@Z
template void TArray<TScriptDef*>::Add(TArray<TScriptDef*> const&);
// FUNCTION: SHH 0x1031e1a0 ??4?$TArray@PAUTScriptDef@@@@QAEAAU0@ABU0@@Z
template TArray<TScriptDef*>& TArray<TScriptDef*>::operator=(TArray<TScriptDef*> const&);

// FUNCTION: SHH 0x1031e910 ?Add@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEHABU?$IInstancePtr@UIInstance@@@@@Z
template int TArray<IInstancePtr<IInstance> >::Add(IInstancePtr<IInstance> const&);
// FUNCTION: SHH 0x1031fce0 ?Erase@?$TArray@UTGMMeshSpec@@@@QAEXPAUTGMMeshSpec@@0@Z
template void TArray<TGMMeshSpec>::Erase(TGMMeshSpec*, TGMMeshSpec*);
// FUNCTION: SHH 0x10320240 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInstance@@@@@@AAEXXZ
template void TArray<IInstancePtr<IInstance> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10320840 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInstance@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IInstance> >::SetAllocLength(int);
// FUNCTION: SHH 0x10320af0 ??$Move@PAU?$IInstancePtr@UIInstance@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInstance@@@@00@Z
template void opt::Move<IInstancePtr<IInstance>*, IInstancePtr<IInstance>*>(IInstancePtr<IInstance>*, IInstancePtr<IInstance>*, IInstancePtr<IInstance>*);

// FUNCTION: SHH 0x1031e2b0 ??0?$THash@PAUTScriptDef@@@@QAE@I@Z
template THash<TScriptDef*>::THash(unsigned int);
