#include "TWeaponProjectile.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripSupport.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"

namespace physics { struct TCollisionRep; }

// FUNCTION: SHH 0x104ce080 ??1?$TArray@UTStripFXSineWave@@@@UAE@XZ
// FUNCTION: SHH 0x104ce190 ?OnHeapSwitch@?$TArray@UTStripFXSineWave@@@@UAEXXZ
// FUNCTION: SHH 0x104ce1d0 ?OnHeapReset@?$TArray@UTStripFXSineWave@@@@UAEXXZ
// FUNCTION: SHH 0x104ce2b0 ??1?$TArray@U?$TResource@UTRndTexture@@@@@@UAE@XZ
// FUNCTION: SHH 0x104ce3c0 ?OnHeapSwitch@?$TArray@U?$TResource@UTRndTexture@@@@@@UAEXXZ
// FUNCTION: SHH 0x104ce400 ?OnHeapReset@?$TArray@U?$TResource@UTRndTexture@@@@@@UAEXXZ
// FUNCTION: SHH 0x104ceb00 ?Add@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAEHABQBUTBound@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x104cec60 ??0?$TArray@PAUTCollisionRep@physics@@@@QAE@XZ
// FUNCTION: SHH 0x104cece0 ??1?$TArray@PAUTCollisionRep@physics@@@@UAE@XZ
// FUNCTION: SHH 0x104cedd0 ?OnHeapSwitch@?$TArray@PAUTCollisionRep@physics@@@@UAEXXZ
// FUNCTION: SHH 0x104cee10 ?OnHeapReset@?$TArray@PAUTCollisionRep@physics@@@@UAEXXZ
// FUNCTION: SHH 0x104cf990 ??_E?$TArray@UTStripFXSineWave@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104cf9d0 ??_E?$TArray@U?$TResource@UTRndTexture@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104cfad0 ?At@?$TArray@UTSphere@TMeshBoundInfo@@@@QBEABUTSphere@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cfbc0 ?At@?$TArray@UTCylinder@TMeshBoundInfo@@@@QBEABUTCylinder@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cfcb0 ?At@?$TArray@UTBox@TMeshBoundInfo@@@@QBEABUTBox@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cfda0 ?At@?$TArray@UTCapsule@TMeshBoundInfo@@@@QBEABUTCapsule@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cfe90 ?At@?$TArray@UTMesh@TMeshBoundInfo@@@@QBEABUTMesh@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cff90 ?At@?$TArray@UTHull@TMeshBoundInfo@@@@QBEABUTHull@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104d0410 ?Expand@?$TArray@PBUTBound@TMeshBoundInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x104d04b0 ?MoveToNewBuffer@?$TArray@PBUTBound@TMeshBoundInfo@@@@AAEXXZ
// FUNCTION: SHH 0x104d0560 ?At@?$TArray@PAUTCollisionRep@physics@@@@QAEAAPAUTCollisionRep@physics@@H@Z
// FUNCTION: SHH 0x104d1e00 ?SetAllocLength@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x104d1fb0 ?Allocate@?$TArray@PBUTBound@TMeshBoundInfo@@@@CAPAPBUTBound@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104d2650 ?Erase@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAEXPAPBUTBound@TMeshBoundInfo@@0@Z

template TArray<TStripFXSineWave>::~TArray();
template void TArray<TStripFXSineWave>::OnHeapSwitch();
template void TArray<TStripFXSineWave>::OnHeapReset();
template TArray<TResource<TRndTexture> >::~TArray();
template void TArray<TResource<TRndTexture> >::OnHeapSwitch();
template void TArray<TResource<TRndTexture> >::OnHeapReset();
template int TArray<TMeshBoundInfo::TBound const*>::Add(TMeshBoundInfo::TBound const* const&);
template TArray<physics::TCollisionRep*>::TArray();
template TArray<physics::TCollisionRep*>::~TArray();
template void TArray<physics::TCollisionRep*>::OnHeapSwitch();
template void TArray<physics::TCollisionRep*>::OnHeapReset();
template TMeshBoundInfo::TSphere const& TArray<TMeshBoundInfo::TSphere>::At(int)const ;
template TMeshBoundInfo::TCylinder const& TArray<TMeshBoundInfo::TCylinder>::At(int)const ;
template TMeshBoundInfo::TBox const& TArray<TMeshBoundInfo::TBox>::At(int)const ;
template TMeshBoundInfo::TCapsule const& TArray<TMeshBoundInfo::TCapsule>::At(int)const ;
template TMeshBoundInfo::TMesh const& TArray<TMeshBoundInfo::TMesh>::At(int)const ;
template TMeshBoundInfo::THull const& TArray<TMeshBoundInfo::THull>::At(int)const ;
template void TArray<TMeshBoundInfo::TBound const*>::Expand(int);
template void TArray<TMeshBoundInfo::TBound const*>::MoveToNewBuffer();
template physics::TCollisionRep*& TArray<physics::TCollisionRep*>::At(int);
template void TArray<TMeshBoundInfo::TBound const*>::SetAllocLength(int);
template TMeshBoundInfo::TBound const** TArray<TMeshBoundInfo::TBound const*>::Allocate(int);
template void TArray<TMeshBoundInfo::TBound const*>::Erase(TMeshBoundInfo::TBound const**, TMeshBoundInfo::TBound const**);
// FUNCTION: SHH 0x104cfa90 ??_E?$TArray@PAUTCollisionRep@physics@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ce4e0 ??0?$TArray@UTRoundRangeInformation@@@@QAE@XZ
template TArray<TRoundRangeInformation>::TArray();
// FUNCTION: SHH 0x104ce560 ??1?$TArray@UTRoundRangeInformation@@@@UAE@XZ
template TArray<TRoundRangeInformation>::~TArray();
// FUNCTION: SHH 0x104ce670 ?OnHeapSwitch@?$TArray@UTRoundRangeInformation@@@@UAEXXZ
template void TArray<TRoundRangeInformation>::OnHeapSwitch();
// FUNCTION: SHH 0x104ce6b0 ?OnHeapReset@?$TArray@UTRoundRangeInformation@@@@UAEXXZ
template void TArray<TRoundRangeInformation>::OnHeapReset();
// FUNCTION: SHH 0x104d0080 ?At@?$TArray@UTRoundRangeInformation@@@@QBEABUTRoundRangeInformation@@H@Z
template TRoundRangeInformation const& TArray<TRoundRangeInformation>::At(int)const ;
// STUB: SHH 0x104d0650 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z
// blocked: TXMLPropertyTextStreamReader::XML_ElementList<TRoundRangeInformation> at 49.8% (255 vs 287 bytes)
template void TXMLPropertyTextStreamReader::XML_ElementList<TRoundRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TRoundRangeInformation>&, int);
// STUB: SHH 0x104d07c0 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z
// blocked: TXMLPropertyBinaryStreamReader::XML_ElementList<TRoundRangeInformation> at 40.2% (160 vs 194 bytes)
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TRoundRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104d08c0 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TRoundRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104d1cf0 ?SetLength@?$TArray@UTRoundRangeInformation@@@@QAEXHABUTRoundRangeInformation@@@Z
template void TArray<TRoundRangeInformation>::SetLength(int, TRoundRangeInformation const&);
// FUNCTION: SHH 0x104d2000 ?At@?$TArray@UTRoundRangeInformation@@@@QAEAAUTRoundRangeInformation@@H@Z
template TRoundRangeInformation& TArray<TRoundRangeInformation>::At(int);
// FUNCTION: SHH 0x104d20f0 ?Add@?$TArray@UTRoundRangeInformation@@@@QAEHABUTRoundRangeInformation@@@Z
template int TArray<TRoundRangeInformation>::Add(TRoundRangeInformation const&);
// FUNCTION: SHH 0x104d2260 ?Erase@?$TArray@UTRoundRangeInformation@@@@QAEXPAUTRoundRangeInformation@@0@Z
template void TArray<TRoundRangeInformation>::Erase(TRoundRangeInformation*, TRoundRangeInformation*);
// FUNCTION: SHH 0x104d2370 ?SetAllocLength@?$TArray@UTRoundRangeInformation@@@@QAEXH@Z
template void TArray<TRoundRangeInformation>::SetAllocLength(int);
// FUNCTION: SHH 0x104d25b0 ?Expand@?$TArray@UTRoundRangeInformation@@@@AAEXH@Z
template void TArray<TRoundRangeInformation>::Expand(int);
// FUNCTION: SHH 0x104d2730 ?Allocate@?$TArray@UTRoundRangeInformation@@@@CAPAUTRoundRangeInformation@@H@Z
template TRoundRangeInformation* TArray<TRoundRangeInformation>::Allocate(int);
// FUNCTION: SHH 0x104d2780 ?MoveToNewBuffer@?$TArray@UTRoundRangeInformation@@@@AAEXXZ
template void TArray<TRoundRangeInformation>::MoveToNewBuffer();
// FUNCTION: SHH 0x104cfa10 ??_G?$TArray@UTRoundRangeInformation@@@@UAEPAXI@Z
