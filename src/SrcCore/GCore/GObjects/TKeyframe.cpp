#include "StdDynArray.hpp"

struct T_Keyframe;

// FUNCTION: SHH 0x1032b120 ??0?$TArray@PAUT_Keyframe@@@@QAE@XZ
// FUNCTION: SHH 0x1032b1a0 ??1?$TArray@PAUT_Keyframe@@@@UAE@XZ
// FUNCTION: SHH 0x1032b290 ?OnHeapSwitch@?$TArray@PAUT_Keyframe@@@@UAEXXZ
// FUNCTION: SHH 0x1032b2d0 ?OnHeapReset@?$TArray@PAUT_Keyframe@@@@UAEXXZ
// FUNCTION: SHH 0x1032bcf0 ??_E?$TArray@PAUT_Keyframe@@@@UAEPAXI@Z

template TArray<T_Keyframe*>::TArray();
template TArray<T_Keyframe*>::~TArray();
template void TArray<T_Keyframe*>::OnHeapSwitch();
template void TArray<T_Keyframe*>::OnHeapReset();
