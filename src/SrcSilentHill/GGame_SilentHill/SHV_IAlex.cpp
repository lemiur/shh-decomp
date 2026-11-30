#include "StdDynArray.hpp"

struct TRndLight;
struct IPointSpawnPlayer;

// FUNCTION: SHH 0x10cd1a70 ?Contains@?$TArray@PAUTRndLight@@@@QBE_NABQAUTRndLight@@@Z
// FUNCTION: SHH 0x10cd1b60 ??0?$TArray@PAUIPointSpawnPlayer@@@@QAE@XZ
// FUNCTION: SHH 0x10cd1be0 ??1?$TArray@PAUIPointSpawnPlayer@@@@UAE@XZ
// FUNCTION: SHH 0x10cd1cd0 ?OnHeapSwitch@?$TArray@PAUIPointSpawnPlayer@@@@UAEXXZ
// FUNCTION: SHH 0x10cd1d10 ?OnHeapReset@?$TArray@PAUIPointSpawnPlayer@@@@UAEXXZ
// FUNCTION: SHH 0x10cd1f20 ??_G?$TArray@PAUIPointSpawnPlayer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd1fd0 ?At@?$TArray@PAUIPointSpawnPlayer@@@@QAEAAPAUIPointSpawnPlayer@@H@Z

template bool TArray<TRndLight*>::Contains(TRndLight* const&)const ;
template TArray<IPointSpawnPlayer*>::TArray();
template TArray<IPointSpawnPlayer*>::~TArray();
template void TArray<IPointSpawnPlayer*>::OnHeapSwitch();
template void TArray<IPointSpawnPlayer*>::OnHeapReset();
template IPointSpawnPlayer*& TArray<IPointSpawnPlayer*>::At(int);
