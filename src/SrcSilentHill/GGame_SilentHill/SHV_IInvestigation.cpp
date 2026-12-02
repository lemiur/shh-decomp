#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdSequenceOptimizers.hpp"

struct IInvestigationFocusPoint;
struct IInvestigation;
struct IInvestigationPuzzleController;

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
// FUNCTION: SHH 0x10e5bdb0 ??0?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAE@XZ
template TArray<IInstancePtr<IInvestigationFocusPoint> >::TArray();
// FUNCTION: SHH 0x10e5be30 ?Clear@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXXZ
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::Clear();
// FUNCTION: SHH 0x10e5c090 ??1?$IInstancePtr@UIInvestigationFocusPoint@@@@QAE@XZ
template IInstancePtr<IInvestigationFocusPoint>::~IInstancePtr();
// FUNCTION: SHH 0x10e5c0a0 ??1?$IInstancePtr@UIInvestigation@@@@QAE@XZ
template IInstancePtr<IInvestigation>::~IInstancePtr();
// FUNCTION: SHH 0x10e5c450 ??1?$IInstancePtr@UIInvestigationPuzzleController@@@@QAE@XZ
template IInstancePtr<IInvestigationPuzzleController>::~IInstancePtr();
// FUNCTION: SHH 0x10e5ca30 ?At@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEAAU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z
template IInstancePtr<IInvestigationFocusPoint>& TArray<IInstancePtr<IInvestigationFocusPoint> >::At(int);
// FUNCTION: SHH 0x10e5cb20 ?Expand@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::Expand(int);
// FUNCTION: SHH 0x10e5e210 ?Allocate@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@CAPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z
template IInstancePtr<IInvestigationFocusPoint>* TArray<IInstancePtr<IInvestigationFocusPoint> >::Allocate(int);
// FUNCTION: SHH 0x10e5e930 ?Erase@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@0@Z
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::Erase(IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*);

// FUNCTION: SHH 0x10e5bef0 ?Add@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEHABU?$IInstancePtr@UIInvestigationFocusPoint@@@@@Z
template int TArray<IInstancePtr<IInvestigationFocusPoint> >::Add(IInstancePtr<IInvestigationFocusPoint> const&);
// FUNCTION: SHH 0x10e5cbc0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@AAEXXZ
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10e5e040 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::SetAllocLength(int);

// FUNCTION: SHH 0x10e5ea50 ??$Move@PAU?$IInstancePtr@UIInvestigationFocusPoint@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@00@Z
template void opt::Move<IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*>(IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*, IInstancePtr<IInvestigationFocusPoint>*);
