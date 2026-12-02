#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/Engine/eGraphics/material/RndMaterial.h"
#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "IObject.h"
#include "ILightEffectsManager.h"
#include "GameDecalManager.h"
#include "StdSequenceOptimizers.hpp"

struct TDecalSurfaceParams;
struct TDecalTemplate;
struct TXMLPropAttrLink;
struct TOverlapData;
struct TLightEffectInfo;
struct IObject;

// FUNCTION: SHH 0x101b1c70 ??0?$TArray@U?$TResource@UTRndMaterial@@@@@@QAE@XZ
template TArray<TResource<TRndMaterial> >::TArray();
// FUNCTION: SHH 0x101b1cf0 ??1?$TArray@U?$TResource@UTRndMaterial@@@@@@UAE@XZ
template TArray<TResource<TRndMaterial> >::~TArray();
// FUNCTION: SHH 0x101b1e00 ?Clear@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXXZ
template void TArray<TResource<TRndMaterial> >::Clear();
// FUNCTION: SHH 0x101b1ea0 ?OnHeapSwitch@?$TArray@U?$TResource@UTRndMaterial@@@@@@UAEXXZ
template void TArray<TResource<TRndMaterial> >::OnHeapSwitch();
// FUNCTION: SHH 0x101b1ee0 ?OnHeapReset@?$TArray@U?$TResource@UTRndMaterial@@@@@@UAEXXZ
template void TArray<TResource<TRndMaterial> >::OnHeapReset();
// FUNCTION: SHH 0x101b1fc0 ?Add@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEHABU?$TResource@UTRndMaterial@@@@@Z
template int TArray<TResource<TRndMaterial> >::Add(TResource<TRndMaterial> const&);
// FUNCTION: SHH 0x101b2110 ??0?$TArray@PAUTDecalSurfaceParams@@@@QAE@XZ
template TArray<TDecalSurfaceParams*>::TArray();
// FUNCTION: SHH 0x101b2190 ??1?$TArray@PAUTDecalSurfaceParams@@@@UAE@XZ
template TArray<TDecalSurfaceParams*>::~TArray();
// FUNCTION: SHH 0x101b2280 ?OnHeapSwitch@?$TArray@PAUTDecalSurfaceParams@@@@UAEXXZ
template void TArray<TDecalSurfaceParams*>::OnHeapSwitch();
// FUNCTION: SHH 0x101b22c0 ?OnHeapReset@?$TArray@PAUTDecalSurfaceParams@@@@UAEXXZ
template void TArray<TDecalSurfaceParams*>::OnHeapReset();
// FUNCTION: SHH 0x101b2380 ??0?$TArray@PAUTDecalTemplate@@@@QAE@XZ
template TArray<TDecalTemplate*>::TArray();
// FUNCTION: SHH 0x101b2400 ??1?$TArray@PAUTDecalTemplate@@@@UAE@XZ
template TArray<TDecalTemplate*>::~TArray();
// FUNCTION: SHH 0x101b24f0 ?OnHeapSwitch@?$TArray@PAUTDecalTemplate@@@@UAEXXZ
template void TArray<TDecalTemplate*>::OnHeapSwitch();
// FUNCTION: SHH 0x101b2530 ?OnHeapReset@?$TArray@PAUTDecalTemplate@@@@UAEXXZ
template void TArray<TDecalTemplate*>::OnHeapReset();
// FUNCTION: SHH 0x101b4800 ?At@?$TArray@U?$TResource@UTRndMaterial@@@@@@QBEABU?$TResource@UTRndMaterial@@@@H@Z
template TResource<TRndMaterial> const& TArray<TResource<TRndMaterial> >::At(int)const ;
// FUNCTION: SHH 0x101b48f0 ?Expand@?$TArray@U?$TResource@UTRndMaterial@@@@@@AAEXH@Z
template void TArray<TResource<TRndMaterial> >::Expand(int);
// FUNCTION: SHH 0x101b4990 ?MoveToNewBuffer@?$TArray@U?$TResource@UTRndMaterial@@@@@@AAEXXZ
template void TArray<TResource<TRndMaterial> >::MoveToNewBuffer();
// FUNCTION: SHH 0x101b4a60 ?At@?$TArray@PAUTDecalSurfaceParams@@@@QAEAAPAUTDecalSurfaceParams@@H@Z
template TDecalSurfaceParams*& TArray<TDecalSurfaceParams*>::At(int);
// FUNCTION: SHH 0x101b4b50 ?Clear@?$TArray@PAUTDecalTemplate@@@@QAEXXZ
template void TArray<TDecalTemplate*>::Clear();
// FUNCTION: SHH 0x101b4bd0 ?At@?$TArray@PAUTDecalTemplate@@@@QAEAAPAUTDecalTemplate@@H@Z
template TDecalTemplate*& TArray<TDecalTemplate*>::At(int);
// FUNCTION: SHH 0x101b5370 ??0?$TArray@PAUTXMLPropAttrLink@@@@QAE@XZ
template TArray<TXMLPropAttrLink*>::TArray();
// FUNCTION: SHH 0x101b53f0 ??1?$TArray@PAUTXMLPropAttrLink@@@@UAE@XZ
template TArray<TXMLPropAttrLink*>::~TArray();
// FUNCTION: SHH 0x101b54e0 ?OnHeapSwitch@?$TArray@PAUTXMLPropAttrLink@@@@UAEXXZ
template void TArray<TXMLPropAttrLink*>::OnHeapSwitch();
// FUNCTION: SHH 0x101b5520 ?OnHeapReset@?$TArray@PAUTXMLPropAttrLink@@@@UAEXXZ
template void TArray<TXMLPropAttrLink*>::OnHeapReset();
// FUNCTION: SHH 0x101b8230 ??$Add@PBU?$IInstancePtr@UIObject@@@@@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXPBU?$IInstancePtr@UIObject@@@@0@Z
template void TArray<IInstancePtr<IObject> >::Add<IInstancePtr<IObject> const*>(IInstancePtr<IObject> const*, IInstancePtr<IObject> const*);
// FUNCTION: SHH 0x101b8410 ??1?$IInstancePtr@UIObject@@@@QAE@XZ
template IInstancePtr<IObject>::~IInstancePtr();
// FUNCTION: SHH 0x101b8b60 ?Add@?$TArray@PAUTXMLPropAttrLink@@@@QAEHABQAUTXMLPropAttrLink@@@Z
template int TArray<TXMLPropAttrLink*>::Add(TXMLPropAttrLink* const&);
// FUNCTION: SHH 0x101b8cc0 ?Expand@?$TArray@PAUTXMLPropAttrLink@@@@AAEXH@Z
template void TArray<TXMLPropAttrLink*>::Expand(int);
// FUNCTION: SHH 0x101b8d60 ?MoveToNewBuffer@?$TArray@PAUTXMLPropAttrLink@@@@AAEXXZ
template void TArray<TXMLPropAttrLink*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101b8e10 ?SetAllocLength@?$TArray@PAUTXMLPropAttrLink@@@@QAEXH@Z
template void TArray<TXMLPropAttrLink*>::SetAllocLength(int);
// FUNCTION: SHH 0x101b8fc0 ?Allocate@?$TArray@PAUTXMLPropAttrLink@@@@CAPAPAUTXMLPropAttrLink@@H@Z
template TXMLPropAttrLink** TArray<TXMLPropAttrLink*>::Allocate(int);
// FUNCTION: SHH 0x101b9010 ?SetAllocLength@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXH@Z
template void TArray<TResource<TRndMaterial> >::SetAllocLength(int);
// FUNCTION: SHH 0x101b9230 ?Allocate@?$TArray@U?$TResource@UTRndMaterial@@@@@@CAPAU?$TResource@UTRndMaterial@@@@H@Z
template TResource<TRndMaterial>* TArray<TResource<TRndMaterial> >::Allocate(int);
// FUNCTION: SHH 0x101b9280 ?Add@?$TArray@PAUTDecalSurfaceParams@@@@QAEHABQAUTDecalSurfaceParams@@@Z
template int TArray<TDecalSurfaceParams*>::Add(TDecalSurfaceParams* const&);
// FUNCTION: SHH 0x101b94c0 ?Add@?$TArray@PAUTDecalTemplate@@@@QAEHABQAUTDecalTemplate@@@Z
template int TArray<TDecalTemplate*>::Add(TDecalTemplate* const&);
// FUNCTION: SHH 0x101ba4a0 ?Reset@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXXZ
template void TArray<IInstancePtr<IObject> >::Reset();
// FUNCTION: SHH 0x101ba590 ?Erase@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXPAU?$IInstancePtr@UIObject@@@@0@Z
template void TArray<IInstancePtr<IObject> >::Erase(IInstancePtr<IObject>*, IInstancePtr<IObject>*);
// FUNCTION: SHH 0x101ba6b0 ?Expand@?$TArray@U?$IInstancePtr@UIObject@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IObject> >::Expand(int);
// FUNCTION: SHH 0x101ba750 ?Allocate@?$TArray@U?$IInstancePtr@UIObject@@@@@@CAPAU?$IInstancePtr@UIObject@@@@H@Z
template IInstancePtr<IObject>* TArray<IInstancePtr<IObject> >::Allocate(int);
// FUNCTION: SHH 0x101ba920 ?Reset@?$TArray@UTOverlapData@@@@QAEXXZ
template void TArray<TOverlapData>::Reset();
// FUNCTION: SHH 0x101baa80 ?Add@?$TArray@UTOverlapData@@@@QAEHABUTOverlapData@@@Z
template int TArray<TOverlapData>::Add(TOverlapData const&);
// FUNCTION: SHH 0x101babf0 ?Erase@?$TArray@UTOverlapData@@@@QAEXPAUTOverlapData@@0@Z
template void TArray<TOverlapData>::Erase(TOverlapData*, TOverlapData*);
// FUNCTION: SHH 0x101bad00 ?Reset@?$TArray@UTLightEffectInfo@@@@QAEXXZ
template void TArray<TLightEffectInfo>::Reset();
// FUNCTION: SHH 0x101baf00 ?Add@?$TArray@UTLightEffectInfo@@@@QAEHABUTLightEffectInfo@@@Z
template int TArray<TLightEffectInfo>::Add(TLightEffectInfo const&);
// FUNCTION: SHH 0x101bb1f0 ?Erase@?$TArray@UTLightEffectInfo@@@@QAEXPAUTLightEffectInfo@@0@Z
template void TArray<TLightEffectInfo>::Erase(TLightEffectInfo*, TLightEffectInfo*);
// FUNCTION: SHH 0x101bb310 ?Erase@?$TArray@PAUTXMLPropAttrLink@@@@QAEXPAPAUTXMLPropAttrLink@@0@Z
template void TArray<TXMLPropAttrLink*>::Erase(TXMLPropAttrLink**, TXMLPropAttrLink**);
// FUNCTION: SHH 0x101bb3f0 ?Erase@?$TArray@U?$TResource@UTRndMaterial@@@@@@QAEXPAU?$TResource@UTRndMaterial@@@@0@Z
template void TArray<TResource<TRndMaterial> >::Erase(TResource<TRndMaterial>*, TResource<TRndMaterial>*);
// FUNCTION: SHH 0x101bb4f0 ?Expand@?$TArray@PAUTDecalSurfaceParams@@@@AAEXH@Z
template void TArray<TDecalSurfaceParams*>::Expand(int);
// FUNCTION: SHH 0x101bb590 ?MoveToNewBuffer@?$TArray@PAUTDecalSurfaceParams@@@@AAEXXZ
template void TArray<TDecalSurfaceParams*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101bb640 ?Reset@?$TArray@PAUTDecalTemplate@@@@QAEXXZ
template void TArray<TDecalTemplate*>::Reset();
// FUNCTION: SHH 0x101bb780 ?Erase@?$TArray@PAUTDecalTemplate@@@@QAEXPAPAUTDecalTemplate@@0@Z
template void TArray<TDecalTemplate*>::Erase(TDecalTemplate**, TDecalTemplate**);
// FUNCTION: SHH 0x101bb860 ?Expand@?$TArray@PAUTDecalTemplate@@@@AAEXH@Z
template void TArray<TDecalTemplate*>::Expand(int);
// FUNCTION: SHH 0x101bb900 ?MoveToNewBuffer@?$TArray@PAUTDecalTemplate@@@@AAEXXZ
template void TArray<TDecalTemplate*>::MoveToNewBuffer();
// FUNCTION: SHH 0x101bc1e0 ?Expand@?$TArray@UTOverlapData@@@@AAEXH@Z
template void TArray<TOverlapData>::Expand(int);
// FUNCTION: SHH 0x101bc280 ?MoveToNewBuffer@?$TArray@UTOverlapData@@@@AAEXXZ
template void TArray<TOverlapData>::MoveToNewBuffer();
// FUNCTION: SHH 0x101bc360 ??$Add@PBUTOverlapData@@@?$TArray@UTOverlapData@@@@QAEXPBUTOverlapData@@0@Z
template void TArray<TOverlapData>::Add<TOverlapData const*>(TOverlapData const*, TOverlapData const*);
// FUNCTION: SHH 0x101bc3a0 ?Expand@?$TArray@UTLightEffectInfo@@@@AAEXH@Z
template void TArray<TLightEffectInfo>::Expand(int);
// FUNCTION: SHH 0x101bc4c0 ??$Add@PBUTLightEffectInfo@@@?$TArray@UTLightEffectInfo@@@@QAEXPBUTLightEffectInfo@@0@Z
template void TArray<TLightEffectInfo>::Add<TLightEffectInfo const*>(TLightEffectInfo const*, TLightEffectInfo const*);
// FUNCTION: SHH 0x101bc500 ?SetAllocLength@?$TArray@PAUTDecalSurfaceParams@@@@QAEXH@Z
template void TArray<TDecalSurfaceParams*>::SetAllocLength(int);
// FUNCTION: SHH 0x101bc6b0 ?Allocate@?$TArray@PAUTDecalSurfaceParams@@@@CAPAPAUTDecalSurfaceParams@@H@Z
template TDecalSurfaceParams** TArray<TDecalSurfaceParams*>::Allocate(int);
// FUNCTION: SHH 0x101bc700 ?SetAllocLength@?$TArray@PAUTDecalTemplate@@@@QAEXH@Z
template void TArray<TDecalTemplate*>::SetAllocLength(int);
// FUNCTION: SHH 0x101bc8b0 ?Allocate@?$TArray@PAUTDecalTemplate@@@@CAPAPAUTDecalTemplate@@H@Z
template TDecalTemplate** TArray<TDecalTemplate*>::Allocate(int);
// FUNCTION: SHH 0x101bc900 ??$Add@PBQAUTDecalTemplate@@@?$TArray@PAUTDecalTemplate@@@@QAEXPBQAUTDecalTemplate@@0@Z
template void TArray<TDecalTemplate*>::Add<TDecalTemplate* const*>(TDecalTemplate* const*, TDecalTemplate* const*);
// FUNCTION: SHH 0x101bcd40 ?SetAllocLength@?$TArray@UTOverlapData@@@@QAEXH@Z
template void TArray<TOverlapData>::SetAllocLength(int);
// FUNCTION: SHH 0x101bcf80 ?Allocate@?$TArray@UTOverlapData@@@@CAPAUTOverlapData@@H@Z
template TOverlapData* TArray<TOverlapData>::Allocate(int);
// FUNCTION: SHH 0x101bd130 ?Allocate@?$TArray@UTLightEffectInfo@@@@CAPAUTLightEffectInfo@@H@Z
template TLightEffectInfo* TArray<TLightEffectInfo>::Allocate(int);
// FUNCTION: SHH 0x101bd240 ?Erase@?$TArray@PAUTDecalSurfaceParams@@@@QAEXPAPAUTDecalSurfaceParams@@0@Z
template void TArray<TDecalSurfaceParams*>::Erase(TDecalSurfaceParams**, TDecalSurfaceParams**);
// FUNCTION: SHH 0x101b4450 ??_G?$TArray@U?$TResource@UTRndMaterial@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101b4490 ??_G?$TArray@PAUTDecalSurfaceParams@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101b44d0 ??_G?$TArray@PAUTDecalTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101b55e0 ??_G?$TArray@PAUTXMLPropAttrLink@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101b4230 ??$ClearAndDelete@U?$TArray@PAUTDecalTemplate@@@@@@YAXAAU?$TArray@PAUTDecalTemplate@@@@@Z
template void ClearAndDelete<TArray<TDecalTemplate*> >(TArray<TDecalTemplate*>&);
// FUNCTION: SHH 0x101b81a0 ?Add@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IObject> >::Add(TArray<IInstancePtr<IObject> > const&);
// FUNCTION: SHH 0x101ba9f0 ?Add@?$TArray@UTOverlapData@@@@QAEXABU1@@Z
template void TArray<TOverlapData>::Add(TArray<TOverlapData> const&);
// FUNCTION: SHH 0x101bae70 ?Add@?$TArray@UTLightEffectInfo@@@@QAEXABU1@@Z
template void TArray<TLightEffectInfo>::Add(TArray<TLightEffectInfo> const&);
// FUNCTION: SHH 0x101bb6f0 ?Add@?$TArray@PAUTDecalTemplate@@@@QAEXABU1@@Z
template void TArray<TDecalTemplate*>::Add(TArray<TDecalTemplate*> const&);
// FUNCTION: SHH 0x101b80c0 ??4?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IObject> >& TArray<IInstancePtr<IObject> >::operator=(TArray<IInstancePtr<IObject> > const&);
// FUNCTION: SHH 0x101b85f0 ??4?$TArray@UTOverlapData@@@@QAEAAU0@ABU0@@Z
template TArray<TOverlapData>& TArray<TOverlapData>::operator=(TArray<TOverlapData> const&);
// FUNCTION: SHH 0x101b86d0 ??4?$TArray@UTLightEffectInfo@@@@QAEAAU0@ABU0@@Z
template TArray<TLightEffectInfo>& TArray<TLightEffectInfo>::operator=(TArray<TLightEffectInfo> const&);
// FUNCTION: SHH 0x101b93e0 ??4?$TArray@PAUTDecalTemplate@@@@QAEAAU0@ABU0@@Z
template TArray<TDecalTemplate*>& TArray<TDecalTemplate*>::operator=(TArray<TDecalTemplate*> const&);

// FUNCTION: SHH 0x101b8270 ?Add@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEHABU?$IInstancePtr@UIObject@@@@@Z
template int TArray<IInstancePtr<IObject> >::Add(IInstancePtr<IObject> const&);
// FUNCTION: SHH 0x101b8420 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IObject> >::SetAllocLength(int);
// FUNCTION: SHH 0x101ba7a0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIObject@@@@@@AAEXXZ
template void TArray<IInstancePtr<IObject> >::MoveToNewBuffer();
// FUNCTION: SHH 0x101ba880 ??$Move@PAU?$IInstancePtr@UIObject@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIObject@@@@00@Z
template void opt::Move<IInstancePtr<IObject>*, IInstancePtr<IObject>*>(IInstancePtr<IObject>*, IInstancePtr<IObject>*, IInstancePtr<IObject>*);
// FUNCTION: SHH 0x101bc440 ?MoveToNewBuffer@?$TArray@UTLightEffectInfo@@@@AAEXXZ
template void TArray<TLightEffectInfo>::MoveToNewBuffer();
