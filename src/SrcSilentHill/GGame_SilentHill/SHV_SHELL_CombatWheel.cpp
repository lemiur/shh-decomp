#include "IWeapon.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdDynArray.hpp"
struct IInvestigationFocusPoint;

// FUNCTION: SHH 0x10d8c600 ??1?$IInstancePtr@UIWeapon@@@@QAE@XZ

template IInstancePtr<IWeapon>::~IInstancePtr();
// FUNCTION: SHH 0x10d8c840 ??1?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAE@XZ
template TArray<IInstancePtr<IInvestigationFocusPoint> >::~TArray();
// FUNCTION: SHH 0x10d8c970 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::OnHeapSwitch();
// FUNCTION: SHH 0x10d8c9b0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::OnHeapReset();
// FUNCTION: SHH 0x10d8cbd0 ??_E?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEPAXI@Z
