#include "SHV_IWaterRippleTrigger.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

struct TWaterRippleParticleData;

// FUNCTION: SHH 0x10e40e20 ??0?$TArray@UTWaterRippleParticleData@@@@QAE@XZ
template TArray<TWaterRippleParticleData>::TArray();
// FUNCTION: SHH 0x10e40ea0 ??1?$TArray@UTWaterRippleParticleData@@@@UAE@XZ
template TArray<TWaterRippleParticleData>::~TArray();
// FUNCTION: SHH 0x10e40fa0 ?OnHeapSwitch@?$TArray@UTWaterRippleParticleData@@@@UAEXXZ
template void TArray<TWaterRippleParticleData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e40fe0 ?OnHeapReset@?$TArray@UTWaterRippleParticleData@@@@UAEXXZ
template void TArray<TWaterRippleParticleData>::OnHeapReset();
// FUNCTION: SHH 0x10e417d0 ?At@?$TArray@UTWaterRippleParticleData@@@@QAEAAUTWaterRippleParticleData@@H@Z
template TWaterRippleParticleData& TArray<TWaterRippleParticleData>::At(int);
// FUNCTION: SHH 0x10e418c0 ?At@?$TArray@UTWaterRippleParticleData@@@@QBEABUTWaterRippleParticleData@@H@Z
template TWaterRippleParticleData const& TArray<TWaterRippleParticleData>::At(int)const ;
// FUNCTION: SHH 0x10e419b0 ??$Destroy@PAUTWaterRippleParticleData@@@opt@@YAXPAUTWaterRippleParticleData@@0@Z
template void opt::Destroy<TWaterRippleParticleData*>(TWaterRippleParticleData*, TWaterRippleParticleData*);
// FUNCTION: SHH 0x10e42d00 ?SetLength@?$TArray@UTWaterRippleParticleData@@@@QAEXHABUTWaterRippleParticleData@@@Z
template void TArray<TWaterRippleParticleData>::SetLength(int, TWaterRippleParticleData const&);
// FUNCTION: SHH 0x10e42e90 ?Add@?$TArray@UTWaterRippleParticleData@@@@QAEHABUTWaterRippleParticleData@@@Z
template int TArray<TWaterRippleParticleData>::Add(TWaterRippleParticleData const&);
// FUNCTION: SHH 0x10e43110 ?Remove@?$TArray@UTWaterRippleParticleData@@@@QAE_NH@Z
template bool TArray<TWaterRippleParticleData>::Remove(int);
// FUNCTION: SHH 0x10e43410 ?Erase@?$TArray@UTWaterRippleParticleData@@@@QAEXPAUTWaterRippleParticleData@@0@Z
template void TArray<TWaterRippleParticleData>::Erase(TWaterRippleParticleData*, TWaterRippleParticleData*);
// FUNCTION: SHH 0x10e43520 ?Expand@?$TArray@UTWaterRippleParticleData@@@@AAEXH@Z
template void TArray<TWaterRippleParticleData>::Expand(int);
// FUNCTION: SHH 0x10e435c0 ?MoveToNewBuffer@?$TArray@UTWaterRippleParticleData@@@@AAEXXZ
template void TArray<TWaterRippleParticleData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e436c0 ?SetAllocLength@?$TArray@UTWaterRippleParticleData@@@@QAEXH@Z
template void TArray<TWaterRippleParticleData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e43830 ?Allocate@?$TArray@UTWaterRippleParticleData@@@@CAPAUTWaterRippleParticleData@@H@Z
template TWaterRippleParticleData* TArray<TWaterRippleParticleData>::Allocate(int);
// FUNCTION: SHH 0x10e41750 ??_E?$TArray@UTWaterRippleParticleData@@@@UAEPAXI@Z
