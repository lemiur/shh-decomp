#include "../IInstancePtr.hpp"
#include "IObject.h"
#include "StdDynArray.hpp"
#include "IEnabler.h"
#include "StdRTTI.h"
#include "StdHash.h"

struct TCine_Event;
struct TRTTI;
struct IObject;

// FUNCTION: SHH 0x1079ce60 ??0?$TArray@PAUTCine_Event@@@@QAE@XZ
// FUNCTION: SHH 0x1079cee0 ??1?$TArray@PAUTCine_Event@@@@UAE@XZ
// FUNCTION: SHH 0x1079cfd0 ?OnHeapSwitch@?$TArray@PAUTCine_Event@@@@UAEXXZ
// FUNCTION: SHH 0x1079d010 ?OnHeapReset@?$TArray@PAUTCine_Event@@@@UAEXXZ
// FUNCTION: SHH 0x1079e030 ??$rtti_cast@UIEnabler@@@@YAPAUIEnabler@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1079e1c0 ??_E?$TArray@PAUTCine_Event@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1079e250 ??Eiterator@?$THash@PAUTCine_Event@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x1079e2c0 ??Eiterator@?$THash@PAUTCine_Event@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1079e390 ?Clear@?$TArray@PAUTCine_Event@@@@QAEXXZ
// FUNCTION: SHH 0x1079e410 ?At@?$TArray@PAUTCine_Event@@@@QAEAAPAUTCine_Event@@H@Z
// FUNCTION: SHH 0x1079e500 ?Add@?$TArray@PAUTCine_Event@@@@QAEHABQAUTCine_Event@@@Z
// FUNCTION: SHH 0x1079ea20 ?Expand@?$TArray@PAUTCine_Event@@@@AAEXH@Z
// FUNCTION: SHH 0x1079eac0 ?MoveToNewBuffer@?$TArray@PAUTCine_Event@@@@AAEXXZ
// FUNCTION: SHH 0x1079ebf0 ?SetAllocLength@?$TArray@PAUTCine_Event@@@@QAEXH@Z
// FUNCTION: SHH 0x1079eda0 ?Allocate@?$TArray@PAUTCine_Event@@@@CAPAPAUTCine_Event@@H@Z
// FUNCTION: SHH 0x1079edf0 ?Erase@?$TArray@PAUTCine_Event@@@@QAEXPAPAUTCine_Event@@0@Z

template TArray<TCine_Event*>::TArray();
template TArray<TCine_Event*>::~TArray();
template void TArray<TCine_Event*>::OnHeapSwitch();
template void TArray<TCine_Event*>::OnHeapReset();
template IEnabler* rtti_cast<IEnabler>(TRTTI*);
template THash<TCine_Event*>::iterator THash<TCine_Event*>::iterator::operator++(int);
template THash<TCine_Event*>::iterator& THash<TCine_Event*>::iterator::operator++();
template void TArray<TCine_Event*>::Clear();
template TCine_Event*& TArray<TCine_Event*>::At(int);
template int TArray<TCine_Event*>::Add(TCine_Event* const&);
template void TArray<TCine_Event*>::Expand(int);
template void TArray<TCine_Event*>::MoveToNewBuffer();
template void TArray<TCine_Event*>::SetAllocLength(int);
template TCine_Event** TArray<TCine_Event*>::Allocate(int);
template void TArray<TCine_Event*>::Erase(TCine_Event**, TCine_Event**);
