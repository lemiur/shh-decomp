#include "StdDynArray.hpp"
#include "TCine_Events.h"
#include "TPropertyDef.h"

struct TCinematic;

// FUNCTION: SHH 0x107b3ce0 ?Add@?$TArray@PAUTCinematic@@@@QAEHABQAUTCinematic@@@Z
// FUNCTION: SHH 0x107b4020 ?Clear@?$TArray@PAUTCinematic@@@@QAEXXZ
// FUNCTION: SHH 0x107b40a0 ?SetLength@?$TArray@PAUTCinematic@@@@QAEXHABQAUTCinematic@@@Z
// FUNCTION: SHH 0x107b41a0 ?At@?$TArray@PAUTCinematic@@@@QBEABQAUTCinematic@@H@Z
// FUNCTION: SHH 0x107b4290 ?Erase@?$TArray@PAUTCinematic@@@@QAEXPAPAUTCinematic@@0@Z
// FUNCTION: SHH 0x107b4370 ?Expand@?$TArray@PAUTCinematic@@@@AAEXH@Z
// FUNCTION: SHH 0x107b4410 ?MoveToNewBuffer@?$TArray@PAUTCinematic@@@@AAEXXZ
// FUNCTION: SHH 0x107b4580 ?SetAllocLength@?$TArray@PAUTCinematic@@@@QAEXH@Z
// FUNCTION: SHH 0x107b4730 ?Allocate@?$TArray@PAUTCinematic@@@@CAPAPAUTCinematic@@H@Z

template int TArray<TCinematic*>::Add(TCinematic* const&);
template void TArray<TCinematic*>::Clear();
template void TArray<TCinematic*>::SetLength(int, TCinematic* const&);
template TCinematic* const& TArray<TCinematic*>::At(int)const ;
template void TArray<TCinematic*>::Erase(TCinematic**, TCinematic**);
template void TArray<TCinematic*>::Expand(int);
template void TArray<TCinematic*>::MoveToNewBuffer();
template void TArray<TCinematic*>::SetAllocLength(int);
template TCinematic** TArray<TCinematic*>::Allocate(int);

// FUNCTION: SHH 0x107b3bc0 ??1?$TPropertyDef@UTCine_Rotation@@UTCine_Orientation@@@@UAE@XZ
template TPropertyDef<TCine_Rotation, TCine_Orientation>::~TPropertyDef();
// FUNCTION: SHH 0x107b3c50 ??1?$TPropertyDef@UTCine_LocalRotation@@UTCine_Orientation@@@@UAE@XZ
template TPropertyDef<TCine_LocalRotation, TCine_Orientation>::~TPropertyDef();
