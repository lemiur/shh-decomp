#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"

struct IAmbushHint;

// FUNCTION: SHH 0x106bc890 ??0?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@QAE@XZ
template TArray<IInstancePtr<IAmbushHint> >::TArray();
// FUNCTION: SHH 0x106bc910 ??1?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAE@XZ
template TArray<IInstancePtr<IAmbushHint> >::~TArray();
// FUNCTION: SHH 0x106bca40 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAmbushHint> >::OnHeapSwitch();
// FUNCTION: SHH 0x106bca80 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAmbushHint> >::OnHeapReset();
// FUNCTION: SHH 0x106bcc80 ?At@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@QAEAAU?$IInstancePtr@UIAmbushHint@@@@H@Z
template IInstancePtr<IAmbushHint>& TArray<IInstancePtr<IAmbushHint> >::At(int);
// FUNCTION: SHH 0x106bcc40 ??_E?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAEPAXI@Z
