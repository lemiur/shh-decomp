#include "StdRTTI.h"
#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "IObject.h"

struct TInstRenderData;
struct TInstHandleData;
struct TTypeInfoPrim;

// FUNCTION: SHH 0x10221f10 ??0?$TArray@UTTypeInfoPrim@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10221fe0 ??0?$TArray@PAUTInstRenderData@@@@QAE@XZ
// FUNCTION: SHH 0x10222060 ??1?$TArray@PAUTInstRenderData@@@@UAE@XZ
// FUNCTION: SHH 0x10222150 ?OnHeapSwitch@?$TArray@PAUTInstRenderData@@@@UAEXXZ
// FUNCTION: SHH 0x10222190 ?OnHeapReset@?$TArray@PAUTInstRenderData@@@@UAEXXZ
// FUNCTION: SHH 0x10222250 ??0?$TArray@PAUTInstHandleData@@@@QAE@XZ
// FUNCTION: SHH 0x102222d0 ??1?$TArray@PAUTInstHandleData@@@@UAE@XZ
// FUNCTION: SHH 0x102223c0 ?OnHeapSwitch@?$TArray@PAUTInstHandleData@@@@UAEXXZ
// FUNCTION: SHH 0x10222400 ?OnHeapReset@?$TArray@PAUTInstHandleData@@@@UAEXXZ
// FUNCTION: SHH 0x102224c0 ?Add@?$TArray@PAUTInstHandleData@@@@QAEHABQAUTInstHandleData@@@Z
// FUNCTION: SHH 0x10222850 ??_G?$TArray@PAUTInstRenderData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10222890 ??_E?$TArray@PAUTInstHandleData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102228d0 ?At@?$TArray@U?$IInstancePtr@UIObject@@@@@@QBEABU?$IInstancePtr@UIObject@@@@H@Z
// FUNCTION: SHH 0x102229c0 ?At@?$TArray@UTTypeInfoPrim@@@@QBEABUTTypeInfoPrim@@H@Z
// FUNCTION: SHH 0x10222b40 ?At@?$TArray@PAUTInstRenderData@@@@QAEAAPAUTInstRenderData@@H@Z
// FUNCTION: SHH 0x10222c30 ?At@?$TArray@PAUTInstHandleData@@@@QAEAAPAUTInstHandleData@@H@Z
// FUNCTION: SHH 0x10222d20 ?Expand@?$TArray@PAUTInstHandleData@@@@AAEXH@Z
// FUNCTION: SHH 0x10222dc0 ?MoveToNewBuffer@?$TArray@PAUTInstHandleData@@@@AAEXXZ
// FUNCTION: SHH 0x10222e70 ??$Add@PBUTTypeInfoPrim@@@?$TArray@UTTypeInfoPrim@@@@QAEXPBUTTypeInfoPrim@@0@Z
// FUNCTION: SHH 0x10222eb0 ?SetAllocLength@?$TArray@PAUTInstHandleData@@@@QAEXH@Z
// FUNCTION: SHH 0x10223060 ?Allocate@?$TArray@PAUTInstHandleData@@@@CAPAPAUTInstHandleData@@H@Z
// FUNCTION: SHH 0x102230b0 ?Erase@?$TArray@PAUTInstHandleData@@@@QAEXPAPAUTInstHandleData@@0@Z

template TArray<TTypeInfoPrim>::TArray(TArray<TTypeInfoPrim> const&);
template TArray<TInstRenderData*>::TArray();
template TArray<TInstRenderData*>::~TArray();
template void TArray<TInstRenderData*>::OnHeapSwitch();
template void TArray<TInstRenderData*>::OnHeapReset();
template TArray<TInstHandleData*>::TArray();
template TArray<TInstHandleData*>::~TArray();
template void TArray<TInstHandleData*>::OnHeapSwitch();
template void TArray<TInstHandleData*>::OnHeapReset();
template int TArray<TInstHandleData*>::Add(TInstHandleData* const&);
template IInstancePtr<IObject> const& TArray<IInstancePtr<IObject> >::At(int)const ;
template TTypeInfoPrim const& TArray<TTypeInfoPrim>::At(int)const ;
template TInstRenderData*& TArray<TInstRenderData*>::At(int);
template TInstHandleData*& TArray<TInstHandleData*>::At(int);
template void TArray<TInstHandleData*>::Expand(int);
template void TArray<TInstHandleData*>::MoveToNewBuffer();
template void TArray<TTypeInfoPrim>::Add<TTypeInfoPrim const*>(TTypeInfoPrim const*, TTypeInfoPrim const*);
template void TArray<TInstHandleData*>::SetAllocLength(int);
template TInstHandleData** TArray<TInstHandleData*>::Allocate(int);
template void TArray<TInstHandleData*>::Erase(TInstHandleData**, TInstHandleData**);
// FUNCTION: SHH 0x10222ab0 ?Add@?$TArray@UTTypeInfoPrim@@@@QAEXABU1@@Z
template void TArray<TTypeInfoPrim>::Add(TArray<TTypeInfoPrim> const&);
