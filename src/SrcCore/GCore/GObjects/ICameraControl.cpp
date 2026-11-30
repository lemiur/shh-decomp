#include "StdDynArray.hpp"
#include "StdFileName.h"
#include "../IInstancePtr.hpp"

struct ICameraControl;
struct TCameraControlComponentBase;
struct TFileName;
struct IScreenShake;

// FUNCTION: SHH 0x104a1a80 ??0?$TArray@PAUICameraControl@@@@QAE@XZ
// FUNCTION: SHH 0x104a1b00 ??1?$TArray@PAUICameraControl@@@@UAE@XZ
// FUNCTION: SHH 0x104a1bf0 ?Clear@?$TArray@PAUICameraControl@@@@QAEXXZ
// FUNCTION: SHH 0x104a1c70 ?OnHeapSwitch@?$TArray@PAUICameraControl@@@@UAEXXZ
// FUNCTION: SHH 0x104a1cb0 ?OnHeapReset@?$TArray@PAUICameraControl@@@@UAEXXZ
// FUNCTION: SHH 0x104a1d70 ?Add@?$TArray@PAUICameraControl@@@@QAEHABQAUICameraControl@@@Z
// FUNCTION: SHH 0x104a2650 ?Add@?$TArray@PAUTCameraControlComponentBase@@@@QAEHABQAUTCameraControlComponentBase@@@Z
// FUNCTION: SHH 0x104a3bb0 ??_E?$TArray@PAUICameraControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104a4b20 ?At@?$TArray@PAUICameraControl@@@@QAEAAPAUICameraControl@@H@Z
// FUNCTION: SHH 0x104a4c10 ?Remove@?$TArray@PAUICameraControl@@@@QAE_NH@Z
// FUNCTION: SHH 0x104a4c80 ?Idx@?$TArray@PAUICameraControl@@@@QBEHABQAUICameraControl@@@Z
// FUNCTION: SHH 0x104a4ce0 ?Expand@?$TArray@PAUICameraControl@@@@AAEXH@Z
// FUNCTION: SHH 0x104a4d80 ?MoveToNewBuffer@?$TArray@PAUICameraControl@@@@AAEXXZ
// FUNCTION: SHH 0x104a5260 ?Clear@?$TArray@PAUTCameraControlComponentBase@@@@QAEXXZ
// FUNCTION: SHH 0x104a52e0 ?Expand@?$TArray@PAUTCameraControlComponentBase@@@@AAEXH@Z
// FUNCTION: SHH 0x104a5380 ?MoveToNewBuffer@?$TArray@PAUTCameraControlComponentBase@@@@AAEXXZ
// FUNCTION: SHH 0x104a58a0 ?Expand@?$TArray@UTFileName@@@@AAEXH@Z
// FUNCTION: SHH 0x104a71e0 ?Erase@?$TArray@PAUICameraControl@@@@QAEXPAPAUICameraControl@@0@Z
// FUNCTION: SHH 0x104a72c0 ?SetAllocLength@?$TArray@PAUICameraControl@@@@QAEXH@Z
// FUNCTION: SHH 0x104a7470 ?Allocate@?$TArray@PAUICameraControl@@@@CAPAPAUICameraControl@@H@Z
// FUNCTION: SHH 0x104a7900 ?SetAllocLength@?$TArray@PAUTCameraControlComponentBase@@@@QAEXH@Z
// FUNCTION: SHH 0x104a7ab0 ?Allocate@?$TArray@PAUTCameraControlComponentBase@@@@CAPAPAUTCameraControlComponentBase@@H@Z
// FUNCTION: SHH 0x104a7dc0 ?Allocate@?$TArray@UTFileName@@@@CAPAUTFileName@@H@Z
// FUNCTION: SHH 0x104a9570 ?Reset@?$TArray@PAUTCameraControlComponentBase@@@@QAEXXZ
// FUNCTION: SHH 0x104a96b0 ?Erase@?$TArray@PAUTCameraControlComponentBase@@@@QAEXPAPAUTCameraControlComponentBase@@0@Z
// FUNCTION: SHH 0x104a9a00 ?Erase@?$TArray@UTFileName@@@@QAEXPAUTFileName@@0@Z
// FUNCTION: SHH 0x104a9f30 ??$Add@PBQAUTCameraControlComponentBase@@@?$TArray@PAUTCameraControlComponentBase@@@@QAEXPBQAUTCameraControlComponentBase@@0@Z

template TArray<ICameraControl*>::TArray();
template TArray<ICameraControl*>::~TArray();
template void TArray<ICameraControl*>::Clear();
template void TArray<ICameraControl*>::OnHeapSwitch();
template void TArray<ICameraControl*>::OnHeapReset();
template int TArray<ICameraControl*>::Add(ICameraControl* const&);
template int TArray<TCameraControlComponentBase*>::Add(TCameraControlComponentBase* const&);
template ICameraControl*& TArray<ICameraControl*>::At(int);
template bool TArray<ICameraControl*>::Remove(int);
template int TArray<ICameraControl*>::Idx(ICameraControl* const&)const ;
template void TArray<ICameraControl*>::Expand(int);
template void TArray<ICameraControl*>::MoveToNewBuffer();
template void TArray<TCameraControlComponentBase*>::Clear();
template void TArray<TCameraControlComponentBase*>::Expand(int);
template void TArray<TCameraControlComponentBase*>::MoveToNewBuffer();
template void TArray<TFileName>::Expand(int);
template void TArray<ICameraControl*>::Erase(ICameraControl**, ICameraControl**);
template void TArray<ICameraControl*>::SetAllocLength(int);
template ICameraControl** TArray<ICameraControl*>::Allocate(int);
template void TArray<TCameraControlComponentBase*>::SetAllocLength(int);
template TCameraControlComponentBase** TArray<TCameraControlComponentBase*>::Allocate(int);
template TFileName* TArray<TFileName>::Allocate(int);
template void TArray<TCameraControlComponentBase*>::Reset();
template void TArray<TCameraControlComponentBase*>::Erase(TCameraControlComponentBase**, TCameraControlComponentBase**);
template void TArray<TFileName>::Erase(TFileName*, TFileName*);
template void TArray<TCameraControlComponentBase*>::Add<TCameraControlComponentBase* const*>(TCameraControlComponentBase* const*, TCameraControlComponentBase* const*);
// FUNCTION: SHH 0x104a0bb0 ??0?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAE@XZ
template TArray<IInstancePtr<IScreenShake> >::TArray();
// FUNCTION: SHH 0x104a0c30 ??1?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAE@XZ
template TArray<IInstancePtr<IScreenShake> >::~TArray();
// FUNCTION: SHH 0x104a0d60 ?Reset@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXXZ
template void TArray<IInstancePtr<IScreenShake> >::Reset();
// FUNCTION: SHH 0x104a0e50 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEXXZ
template void TArray<IInstancePtr<IScreenShake> >::OnHeapSwitch();
// FUNCTION: SHH 0x104a0e90 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEXXZ
template void TArray<IInstancePtr<IScreenShake> >::OnHeapReset();
// FUNCTION: SHH 0x104a2890 ??1?$IInstancePtr@UIScreenShake@@@@QAE@XZ
template IInstancePtr<IScreenShake>::~IInstancePtr();
// FUNCTION: SHH 0x104a41f0 ?At@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEAAU?$IInstancePtr@UIScreenShake@@@@H@Z
template IInstancePtr<IScreenShake>& TArray<IInstancePtr<IScreenShake> >::At(int);
// FUNCTION: SHH 0x104a42e0 ?Remove@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAE_NH@Z
template bool TArray<IInstancePtr<IScreenShake> >::Remove(int);
// FUNCTION: SHH 0x104a43e0 ?Expand@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IScreenShake> >::Expand(int);
// FUNCTION: SHH 0x104a6c30 ?Erase@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXPAU?$IInstancePtr@UIScreenShake@@@@0@Z
template void TArray<IInstancePtr<IScreenShake> >::Erase(IInstancePtr<IScreenShake>*, IInstancePtr<IScreenShake>*);
// FUNCTION: SHH 0x104a6f20 ?Allocate@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@CAPAU?$IInstancePtr@UIScreenShake@@@@H@Z
template IInstancePtr<IScreenShake>* TArray<IInstancePtr<IScreenShake> >::Allocate(int);
// FUNCTION: SHH 0x104a3b30 ??_G?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104a9620 ?Add@?$TArray@PAUTCameraControlComponentBase@@@@QAEXABU1@@Z
template void TArray<TCameraControlComponentBase*>::Add(TArray<TCameraControlComponentBase*> const&);
// FUNCTION: SHH 0x104a7820 ??4?$TArray@PAUTCameraControlComponentBase@@@@QAEAAU0@ABU0@@Z
template TArray<TCameraControlComponentBase*>& TArray<TCameraControlComponentBase*>::operator=(TArray<TCameraControlComponentBase*> const&);
