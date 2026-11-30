#include "StdDynArray.hpp"

struct IAudio;
struct GSound;

// FUNCTION: SHH 0x104b71f0 ??0?$TArray@PAUIAudio@@@@QAE@XZ
// FUNCTION: SHH 0x104b7270 ??1?$TArray@PAUIAudio@@@@UAE@XZ
// FUNCTION: SHH 0x104b7360 ?OnHeapSwitch@?$TArray@PAUIAudio@@@@UAEXXZ
// FUNCTION: SHH 0x104b73a0 ?OnHeapReset@?$TArray@PAUIAudio@@@@UAEXXZ
// FUNCTION: SHH 0x104b7460 ?Add@?$TArray@PAUIAudio@@@@QAEHABQAUIAudio@@@Z
// FUNCTION: SHH 0x104b75c0 ?Remove@?$TArray@PAUIAudio@@@@QAE_NH@Z
// FUNCTION: SHH 0x104b7630 ?FindItem@?$TArray@PAUIAudio@@@@QBE_NABQAUIAudio@@AAH@Z
// FUNCTION: SHH 0x104b76a0 ??0?$TArray@PAUGSound@@@@QAE@XZ
// FUNCTION: SHH 0x104b7720 ?OnHeapSwitch@?$TArray@PAUGSound@@@@UAEXXZ
// FUNCTION: SHH 0x104b7760 ?OnHeapReset@?$TArray@PAUGSound@@@@UAEXXZ
// FUNCTION: SHH 0x104b7820 ?Add@?$TArray@PAUGSound@@@@QAEHABQAUGSound@@@Z
// FUNCTION: SHH 0x104b7980 ?Remove@?$TArray@PAUGSound@@@@QAE_NH@Z
// FUNCTION: SHH 0x104b79f0 ?FindItem@?$TArray@PAUGSound@@@@QBE_NABQAUGSound@@AAH@Z
// FUNCTION: SHH 0x104b7a60 ??_E?$TArray@PAUIAudio@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104b7aa0 ??_G?$TArray@PAUGSound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104b7ae0 ??1?$TArray@PAUGSound@@@@UAE@XZ
// FUNCTION: SHH 0x104b7bd0 ?At@?$TArray@PAUIAudio@@@@QAEAAPAUIAudio@@H@Z
// FUNCTION: SHH 0x104b7cc0 ?Erase@?$TArray@PAUIAudio@@@@QAEXPAPAUIAudio@@0@Z
// FUNCTION: SHH 0x104b7da0 ?Expand@?$TArray@PAUIAudio@@@@AAEXH@Z
// FUNCTION: SHH 0x104b7e40 ?MoveToNewBuffer@?$TArray@PAUIAudio@@@@AAEXXZ
// FUNCTION: SHH 0x104b7ef0 ?At@?$TArray@PAUGSound@@@@QAEAAPAUGSound@@H@Z
// FUNCTION: SHH 0x104b7fe0 ?Erase@?$TArray@PAUGSound@@@@QAEXPAPAUGSound@@0@Z
// FUNCTION: SHH 0x104b80c0 ?Expand@?$TArray@PAUGSound@@@@AAEXH@Z
// FUNCTION: SHH 0x104b8160 ?MoveToNewBuffer@?$TArray@PAUGSound@@@@AAEXXZ
// FUNCTION: SHH 0x104b8210 ?SetAllocLength@?$TArray@PAUIAudio@@@@QAEXH@Z
// FUNCTION: SHH 0x104b83c0 ?Allocate@?$TArray@PAUIAudio@@@@CAPAPAUIAudio@@H@Z
// FUNCTION: SHH 0x104b8410 ?SetAllocLength@?$TArray@PAUGSound@@@@QAEXH@Z
// FUNCTION: SHH 0x104b85c0 ?Allocate@?$TArray@PAUGSound@@@@CAPAPAUGSound@@H@Z

template TArray<IAudio*>::TArray();
template TArray<IAudio*>::~TArray();
template void TArray<IAudio*>::OnHeapSwitch();
template void TArray<IAudio*>::OnHeapReset();
template int TArray<IAudio*>::Add(IAudio* const&);
template bool TArray<IAudio*>::Remove(int);
template bool TArray<IAudio*>::FindItem(IAudio* const&, int&)const ;
template TArray<GSound*>::TArray();
template void TArray<GSound*>::OnHeapSwitch();
template void TArray<GSound*>::OnHeapReset();
template int TArray<GSound*>::Add(GSound* const&);
template bool TArray<GSound*>::Remove(int);
template bool TArray<GSound*>::FindItem(GSound* const&, int&)const ;
template TArray<GSound*>::~TArray();
template IAudio*& TArray<IAudio*>::At(int);
template void TArray<IAudio*>::Erase(IAudio**, IAudio**);
template void TArray<IAudio*>::Expand(int);
template void TArray<IAudio*>::MoveToNewBuffer();
template GSound*& TArray<GSound*>::At(int);
template void TArray<GSound*>::Erase(GSound**, GSound**);
template void TArray<GSound*>::Expand(int);
template void TArray<GSound*>::MoveToNewBuffer();
template void TArray<IAudio*>::SetAllocLength(int);
template IAudio** TArray<IAudio*>::Allocate(int);
template void TArray<GSound*>::SetAllocLength(int);
template GSound** TArray<GSound*>::Allocate(int);
