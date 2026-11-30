#include "../IInstancePtr.hpp"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "ISectorInfo.h"
#include "IStreamGroup.h"
#include "IEnabler.h"
#include "ILightEffectsManager.h"
#include "IInstance.h"
#include "StdHash.h"
#include "InstanceManager.h"

struct TGMAttachment;
struct TKeyframe;
struct TCinematic;
struct TRndLight;
struct IInstance;
namespace physics { struct TPhantom; }
struct TLightEffectInfo;

// FUNCTION: SHH 0x10346f50 ?InsertAtIndex@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXHABU?$IInstancePtr@UIObject@@@@@Z
// FUNCTION: SHH 0x10347050 ??1?$IInstancePtr@UISectorInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10347060 ??1?$IInstancePtr@UIStreamGroup@@@@QAE@XZ
// FUNCTION: SHH 0x10347070 ??1?$IInstancePtr@UIEnabler@@@@QAE@XZ
// FUNCTION: SHH 0x10347080 ??0?$TArray@UTOverlapData@@@@QAE@XZ
// FUNCTION: SHH 0x10347100 ??1?$TArray@UTOverlapData@@@@UAE@XZ
// FUNCTION: SHH 0x10347210 ?Clear@?$TArray@UTOverlapData@@@@QAEXXZ
// FUNCTION: SHH 0x103472b0 ?OnHeapSwitch@?$TArray@UTOverlapData@@@@UAEXXZ
// FUNCTION: SHH 0x103472f0 ?OnHeapReset@?$TArray@UTOverlapData@@@@UAEXXZ
// FUNCTION: SHH 0x103473d0 ??0?$TArray@UTLightEffectInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10347450 ??1?$TArray@UTLightEffectInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10347570 ?OnHeapSwitch@?$TArray@UTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x103475b0 ?OnHeapReset@?$TArray@UTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x103476a0 ?Add@?$TArray@PAUTGMAttachment@@@@QAEHABQAUTGMAttachment@@@Z
// FUNCTION: SHH 0x10347800 ??1?$TArray@PAUTKeyframe@@@@UAE@XZ
// FUNCTION: SHH 0x103478f0 ?OnHeapSwitch@?$TArray@PAUTKeyframe@@@@UAEXXZ
// FUNCTION: SHH 0x10347930 ?OnHeapReset@?$TArray@PAUTKeyframe@@@@UAEXXZ
// FUNCTION: SHH 0x10347a80 ??0?$TArray@PAUTCinematic@@@@QAE@XZ
// FUNCTION: SHH 0x10347b00 ??1?$TArray@PAUTCinematic@@@@UAE@XZ
// FUNCTION: SHH 0x10347bf0 ?OnHeapSwitch@?$TArray@PAUTCinematic@@@@UAEXXZ
// FUNCTION: SHH 0x10347c30 ?OnHeapReset@?$TArray@PAUTCinematic@@@@UAEXXZ
// FUNCTION: SHH 0x10347cf0 ?Clear@?$TArray@PAUTRndLight@@@@QAEXXZ
// FUNCTION: SHH 0x10348660 ??_G?$TArray@UTOverlapData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103486a0 ??_E?$TArray@UTLightEffectInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103486e0 ??_E?$TArray@PAUTKeyframe@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10348720 ??_G?$TArray@PAUTCinematic@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103491e0 ??0iterator@?$THash@PAUIInstance@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x10349230 ??Eiterator@?$THash@PAUIInstance@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x103492a0 ??Eiterator@?$THash@PAUIInstance@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10349600 ?At@?$TArray@UTLightEffectInfo@@@@QAEAAUTLightEffectInfo@@H@Z
// FUNCTION: SHH 0x103496f0 ?At@?$TArray@PAUTGMAttachment@@@@QAEAAPAUTGMAttachment@@H@Z
// FUNCTION: SHH 0x103497e0 ?Expand@?$TArray@PAUTGMAttachment@@@@AAEXH@Z
// FUNCTION: SHH 0x10349880 ?MoveToNewBuffer@?$TArray@PAUTGMAttachment@@@@AAEXXZ
// FUNCTION: SHH 0x10349930 ?At@?$TArray@PAUTKeyframe@@@@QAEAAPAUTKeyframe@@H@Z
// FUNCTION: SHH 0x10349ae0 ?At@?$TArray@PAUTPhantom@physics@@@@QBEABQAUTPhantom@physics@@H@Z
// FUNCTION: SHH 0x1034adf0 ?Remove@?$TArray@UTLightEffectInfo@@@@QAE_NH@Z
// FUNCTION: SHH 0x1034ae60 ?SetAllocLength@?$TArray@PAUTGMAttachment@@@@QAEXH@Z
// FUNCTION: SHH 0x1034b010 ?Allocate@?$TArray@PAUTGMAttachment@@@@CAPAPAUTGMAttachment@@H@Z
// FUNCTION: SHH 0x1034b0d0 ?Erase@?$TArray@PAUTGMAttachment@@@@QAEXPAPAUTGMAttachment@@0@Z
// FUNCTION: SHH 0x1034b1b0 ?CreateInstance@?$TScriptDefTemplate@UIObject@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1034b330 ?GetTypeInfo@?$TScriptDefTemplate@UIObject@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1034b360 ?CreateDefaultInstance@?$TScriptDefTemplate@UIObject@@@@MAEPAUIInstance@@XZ

template void TArray<IInstancePtr<IObject> >::InsertAtIndex(int, IInstancePtr<IObject> const&);
template IInstancePtr<ISectorInfo>::~IInstancePtr();
template IInstancePtr<IStreamGroup>::~IInstancePtr();
template IInstancePtr<IEnabler>::~IInstancePtr();
template TArray<TOverlapData>::TArray();
template TArray<TOverlapData>::~TArray();
template void TArray<TOverlapData>::Clear();
template void TArray<TOverlapData>::OnHeapSwitch();
template void TArray<TOverlapData>::OnHeapReset();
template TArray<TLightEffectInfo>::TArray();
template TArray<TLightEffectInfo>::~TArray();
template void TArray<TLightEffectInfo>::OnHeapSwitch();
template void TArray<TLightEffectInfo>::OnHeapReset();
template int TArray<TGMAttachment*>::Add(TGMAttachment* const&);
template TArray<TKeyframe*>::~TArray();
template void TArray<TKeyframe*>::OnHeapSwitch();
template void TArray<TKeyframe*>::OnHeapReset();
template TArray<TCinematic*>::TArray();
template TArray<TCinematic*>::~TArray();
template void TArray<TCinematic*>::OnHeapSwitch();
template void TArray<TCinematic*>::OnHeapReset();
template void TArray<TRndLight*>::Clear();
template THash<IInstance*>::iterator::iterator(THash<IInstance*> const*);
template THash<IInstance*>::iterator THash<IInstance*>::iterator::operator++(int);
template THash<IInstance*>::iterator& THash<IInstance*>::iterator::operator++();
template TLightEffectInfo& TArray<TLightEffectInfo>::At(int);
template TGMAttachment*& TArray<TGMAttachment*>::At(int);
template void TArray<TGMAttachment*>::Expand(int);
template void TArray<TGMAttachment*>::MoveToNewBuffer();
template TKeyframe*& TArray<TKeyframe*>::At(int);
template physics::TPhantom* const& TArray<physics::TPhantom*>::At(int)const ;
template bool TArray<TLightEffectInfo>::Remove(int);
template void TArray<TGMAttachment*>::SetAllocLength(int);
template TGMAttachment** TArray<TGMAttachment*>::Allocate(int);
template void TArray<TGMAttachment*>::Erase(TGMAttachment**, TGMAttachment**);
template IInstance* TScriptDefTemplate<IObject>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IObject>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IObject>::CreateDefaultInstance();
