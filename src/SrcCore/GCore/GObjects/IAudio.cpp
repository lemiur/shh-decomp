#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

struct IAudioBound;

// FUNCTION: SHH 0x104b4250 ??0?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAE@XZ
template TArray<IInstancePtr<IAudioBound> >::TArray();
// FUNCTION: SHH 0x104b42d0 ??1?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@UAE@XZ
template TArray<IInstancePtr<IAudioBound> >::~TArray();
// FUNCTION: SHH 0x104b4400 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAudioBound> >::OnHeapSwitch();
// FUNCTION: SHH 0x104b4440 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAudioBound> >::OnHeapReset();
// FUNCTION: SHH 0x104b46e0 ??1?$IInstancePtr@UIAudioBound@@@@QAE@XZ
template IInstancePtr<IAudioBound>::~IInstancePtr();
// FUNCTION: SHH 0x104b47a0 ?At@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAEAAU?$IInstancePtr@UIAudioBound@@@@H@Z
template IInstancePtr<IAudioBound>& TArray<IInstancePtr<IAudioBound> >::At(int);
// FUNCTION: SHH 0x104b4890 ?Expand@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IAudioBound> >::Expand(int);
// FUNCTION: SHH 0x104b4be0 ?Allocate@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@CAPAU?$IInstancePtr@UIAudioBound@@@@H@Z
template IInstancePtr<IAudioBound>* TArray<IInstancePtr<IAudioBound> >::Allocate(int);
// FUNCTION: SHH 0x104b4c30 ?Erase@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAEXPAU?$IInstancePtr@UIAudioBound@@@@0@Z
template void TArray<IInstancePtr<IAudioBound> >::Erase(IInstancePtr<IAudioBound>*, IInstancePtr<IAudioBound>*);
// FUNCTION: SHH 0x104b4760 ??_E?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104b4540 ?Add@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAEHABU?$IInstancePtr@UIAudioBound@@@@@Z
template int TArray<IInstancePtr<IAudioBound> >::Add(IInstancePtr<IAudioBound> const&);
// FUNCTION: SHH 0x104b4930 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@AAEXXZ
template void TArray<IInstancePtr<IAudioBound> >::MoveToNewBuffer();
// FUNCTION: SHH 0x104b4a10 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IAudioBound> >::SetAllocLength(int);
// FUNCTION: SHH 0x104b4d50 ??$Move@PAU?$IInstancePtr@UIAudioBound@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIAudioBound@@@@00@Z
template void opt::Move<IInstancePtr<IAudioBound>*, IInstancePtr<IAudioBound>*>(IInstancePtr<IAudioBound>*, IInstancePtr<IAudioBound>*, IInstancePtr<IAudioBound>*);
