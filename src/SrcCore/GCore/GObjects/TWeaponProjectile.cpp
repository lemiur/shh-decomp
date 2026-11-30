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
