#include "StdDynArray.hpp"

struct IInvestigationFocusPoint;

// FUNCTION: SHH 0x10e5c5e0 ??0?$TArray@PAUIInvestigationFocusPoint@@@@QAE@XZ
// FUNCTION: SHH 0x10e5c660 ??1?$TArray@PAUIInvestigationFocusPoint@@@@UAE@XZ
// FUNCTION: SHH 0x10e5c750 ?OnHeapSwitch@?$TArray@PAUIInvestigationFocusPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10e5c790 ?OnHeapReset@?$TArray@PAUIInvestigationFocusPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10e5c850 ?Add@?$TArray@PAUIInvestigationFocusPoint@@@@QAEHABQAUIInvestigationFocusPoint@@@Z
// FUNCTION: SHH 0x10e5c9f0 ??_E?$TArray@PAUIInvestigationFocusPoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e5d220 ?At@?$TArray@PAUIInvestigationFocusPoint@@@@QAEAAPAUIInvestigationFocusPoint@@H@Z
// FUNCTION: SHH 0x10e5d310 ?Expand@?$TArray@PAUIInvestigationFocusPoint@@@@AAEXH@Z
// FUNCTION: SHH 0x10e5d3b0 ?MoveToNewBuffer@?$TArray@PAUIInvestigationFocusPoint@@@@AAEXXZ
// FUNCTION: SHH 0x10e5e6c0 ?SetAllocLength@?$TArray@PAUIInvestigationFocusPoint@@@@QAEXH@Z
// FUNCTION: SHH 0x10e5e870 ?Allocate@?$TArray@PAUIInvestigationFocusPoint@@@@CAPAPAUIInvestigationFocusPoint@@H@Z
// FUNCTION: SHH 0x10e5ed60 ?Erase@?$TArray@PAUIInvestigationFocusPoint@@@@QAEXPAPAUIInvestigationFocusPoint@@0@Z

template TArray<IInvestigationFocusPoint*>::TArray();
template TArray<IInvestigationFocusPoint*>::~TArray();
template void TArray<IInvestigationFocusPoint*>::OnHeapSwitch();
template void TArray<IInvestigationFocusPoint*>::OnHeapReset();
template int TArray<IInvestigationFocusPoint*>::Add(IInvestigationFocusPoint* const&);
template IInvestigationFocusPoint*& TArray<IInvestigationFocusPoint*>::At(int);
template void TArray<IInvestigationFocusPoint*>::Expand(int);
template void TArray<IInvestigationFocusPoint*>::MoveToNewBuffer();
template void TArray<IInvestigationFocusPoint*>::SetAllocLength(int);
template IInvestigationFocusPoint** TArray<IInvestigationFocusPoint*>::Allocate(int);
template void TArray<IInvestigationFocusPoint*>::Erase(IInvestigationFocusPoint**, IInvestigationFocusPoint**);
