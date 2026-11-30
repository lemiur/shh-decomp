#include "StdDynArray.hpp"

struct T_Keyframe;
struct TCine_Event;
struct TCineList;

// FUNCTION: SHH 0x107afef0 ??0?$TArray@PAUTCine_Event@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x107affc0 ?SetLength@?$TArray@PAUTCine_Event@@@@QAEXHABQAUTCine_Event@@@Z
// FUNCTION: SHH 0x107b00c0 ??0?$TArray@PAUTCineList@@@@QAE@XZ
// FUNCTION: SHH 0x107b0140 ??1?$TArray@PAUTCineList@@@@UAE@XZ
// FUNCTION: SHH 0x107b0230 ?OnHeapSwitch@?$TArray@PAUTCineList@@@@UAEXXZ
// FUNCTION: SHH 0x107b0270 ?OnHeapReset@?$TArray@PAUTCineList@@@@UAEXXZ
// FUNCTION: SHH 0x107b0330 ?Add@?$TArray@PAUTCineList@@@@QAEHABQAUTCineList@@@Z
// FUNCTION: SHH 0x107b0490 ?Remove@?$TArray@PAUTCineList@@@@QAE_NH@Z
// FUNCTION: SHH 0x107b0500 ??_E?$TArray@PAUTCineList@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107b0540 ?Reset@?$TArray@PAUT_Keyframe@@@@QAEXXZ
// FUNCTION: SHH 0x107b0840 ?At@?$TArray@PAUTCineList@@@@QAEAAPAUTCineList@@H@Z
// FUNCTION: SHH 0x107b0930 ?At@?$TArray@PAUTCineList@@@@QBEABQAUTCineList@@H@Z
// FUNCTION: SHH 0x107b0a20 ?Erase@?$TArray@PAUTCineList@@@@QAEXPAPAUTCineList@@0@Z
// FUNCTION: SHH 0x107b0b00 ?Expand@?$TArray@PAUTCineList@@@@AAEXH@Z
// FUNCTION: SHH 0x107b0ba0 ?MoveToNewBuffer@?$TArray@PAUTCineList@@@@AAEXXZ
// FUNCTION: SHH 0x107b0c50 ??$Add@PBQAUT_Keyframe@@@?$TArray@PAUT_Keyframe@@@@QAEXPBQAUT_Keyframe@@0@Z
// FUNCTION: SHH 0x107b0c90 ??$Add@PBQAUTCine_Event@@@?$TArray@PAUTCine_Event@@@@QAEXPBQAUTCine_Event@@0@Z
// FUNCTION: SHH 0x107b0cd0 ?SetAllocLength@?$TArray@PAUTCineList@@@@QAEXH@Z
// FUNCTION: SHH 0x107b0e80 ?Allocate@?$TArray@PAUTCineList@@@@CAPAPAUTCineList@@H@Z

template TArray<TCine_Event*>::TArray(TArray<TCine_Event*> const&);
template void TArray<TCine_Event*>::SetLength(int, TCine_Event* const&);
template TArray<TCineList*>::TArray();
template TArray<TCineList*>::~TArray();
template void TArray<TCineList*>::OnHeapSwitch();
template void TArray<TCineList*>::OnHeapReset();
template int TArray<TCineList*>::Add(TCineList* const&);
template bool TArray<TCineList*>::Remove(int);
template void TArray<T_Keyframe*>::Reset();
template TCineList*& TArray<TCineList*>::At(int);
template TCineList* const& TArray<TCineList*>::At(int)const ;
template void TArray<TCineList*>::Erase(TCineList**, TCineList**);
template void TArray<TCineList*>::Expand(int);
template void TArray<TCineList*>::MoveToNewBuffer();
template void TArray<T_Keyframe*>::Add<T_Keyframe* const*>(T_Keyframe* const*, T_Keyframe* const*);
template void TArray<TCine_Event*>::Add<TCine_Event* const*>(TCine_Event* const*, TCine_Event* const*);
template void TArray<TCineList*>::SetAllocLength(int);
template TCineList** TArray<TCineList*>::Allocate(int);
// FUNCTION: SHH 0x107b05f0 ?Add@?$TArray@PAUT_Keyframe@@@@QAEXABU1@@Z
template void TArray<T_Keyframe*>::Add(TArray<T_Keyframe*> const&);
// FUNCTION: SHH 0x107b07b0 ?Add@?$TArray@PAUTCine_Event@@@@QAEXABU1@@Z
template void TArray<TCine_Event*>::Add(TArray<TCine_Event*> const&);
// FUNCTION: SHH 0x107af960 ??4?$TArray@PAUT_Keyframe@@@@QAEAAU0@ABU0@@Z
template TArray<T_Keyframe*>& TArray<T_Keyframe*>::operator=(TArray<T_Keyframe*> const&);
