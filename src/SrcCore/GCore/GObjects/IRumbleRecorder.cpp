#include "StdDynArray.hpp"
#include "IRumbleRecorder.h"
struct TRecordedRumble;

// FUNCTION: SHH 0x1037d340 ?Remove@?$TArray@E@@QAE_NH@Z
// FUNCTION: SHH 0x1037d9c0 ??0?$TArray@E@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1037dd30 ??$Add@PBE@?$TArray@E@@QAEXPBE0@Z

template bool TArray<unsigned char>::Remove(int);
template TArray<unsigned char>::TArray(TArray<unsigned char> const&);
template void TArray<unsigned char>::Add<unsigned char const*>(unsigned char const*, unsigned char const*);
// FUNCTION: SHH 0x1037d3b0 ??0?$TArray@UTRecordedRumble@@@@QAE@XZ
template TArray<TRecordedRumble>::TArray();
// FUNCTION: SHH 0x1037d430 ??1?$TArray@UTRecordedRumble@@@@UAE@XZ
template TArray<TRecordedRumble>::~TArray();
// FUNCTION: SHH 0x1037d550 ?OnHeapSwitch@?$TArray@UTRecordedRumble@@@@UAEXXZ
template void TArray<TRecordedRumble>::OnHeapSwitch();
// FUNCTION: SHH 0x1037d590 ?OnHeapReset@?$TArray@UTRecordedRumble@@@@UAEXXZ
template void TArray<TRecordedRumble>::OnHeapReset();
// FUNCTION: SHH 0x1037d680 ?Add@?$TArray@UTRecordedRumble@@@@QAEHABUTRecordedRumble@@@Z
template int TArray<TRecordedRumble>::Add(TRecordedRumble const&);
// FUNCTION: SHH 0x1037db20 ?At@?$TArray@UTRecordedRumble@@@@QAEAAUTRecordedRumble@@H@Z
template TRecordedRumble& TArray<TRecordedRumble>::At(int);
// FUNCTION: SHH 0x1037dc10 ?Expand@?$TArray@UTRecordedRumble@@@@AAEXH@Z
template void TArray<TRecordedRumble>::Expand(int);
// FUNCTION: SHH 0x1037dcb0 ?MoveToNewBuffer@?$TArray@UTRecordedRumble@@@@AAEXXZ
template void TArray<TRecordedRumble>::MoveToNewBuffer();
// FUNCTION: SHH 0x1037dd70 ?SetAllocLength@?$TArray@UTRecordedRumble@@@@QAEXH@Z
template void TArray<TRecordedRumble>::SetAllocLength(int);
// FUNCTION: SHH 0x1037df20 ?Allocate@?$TArray@UTRecordedRumble@@@@CAPAUTRecordedRumble@@H@Z
template TRecordedRumble* TArray<TRecordedRumble>::Allocate(int);
// FUNCTION: SHH 0x1037e0d0 ?Erase@?$TArray@UTRecordedRumble@@@@QAEXPAUTRecordedRumble@@0@Z
template void TArray<TRecordedRumble>::Erase(TRecordedRumble*, TRecordedRumble*);
// FUNCTION: SHH 0x1037d8d0 ??_E?$TArray@UTRecordedRumble@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1037da90 ?Add@?$TArray@E@@QAEXABU1@@Z
template void TArray<unsigned char>::Add(TArray<unsigned char> const&);
// FUNCTION: SHH 0x1037d270 ??4?$TArray@E@@QAEAAU0@ABU0@@Z
template TArray<unsigned char>& TArray<unsigned char>::operator=(TArray<unsigned char> const&);
