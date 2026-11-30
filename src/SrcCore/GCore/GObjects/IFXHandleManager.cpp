#include "StdIDString.hpp"
#include "StdDynArray.hpp"

struct TIDString;
struct TFXHandle;

// FUNCTION: SHH 0x1072dac0 ?Sort@?$TArray@UTIDString@@@@QAEXP6AHPBUTIDString@@0@Z@Z
// FUNCTION: SHH 0x1072daf0 ?Remove@?$TArray@PAUTFXHandle@@@@QAE_NH@Z
// FUNCTION: SHH 0x1072dd20 ?Sort@?$TArray@UTIDString@@@@QAEXHHP6AHPBUTIDString@@0@Z@Z
// FUNCTION: SHH 0x1072de30 ?Idx@?$TArray@PAUTFXHandle@@@@QBEHABQAUTFXHandle@@@Z

template void TArray<TIDString>::Sort(int (__cdecl*)(TIDString const*, TIDString const*));
template bool TArray<TFXHandle*>::Remove(int);
template void TArray<TIDString>::Sort(int, int, int (__cdecl*)(TIDString const*, TIDString const*));
template int TArray<TFXHandle*>::Idx(TFXHandle* const&)const ;
