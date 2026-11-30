#include "StdDynArray.hpp"

namespace _UI { struct TUIInputTrigger; }
namespace _UI { struct TUIStreamingScreenItem; }

// FUNCTION: SHH 0x107f8f80 ??0?$TArray@PAUTUIInputTrigger@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107f9000 ??1?$TArray@PAUTUIInputTrigger@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107f90f0 ?OnHeapSwitch@?$TArray@PAUTUIInputTrigger@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107f9130 ?OnHeapReset@?$TArray@PAUTUIInputTrigger@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107f91f0 ??0?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107f9270 ??1?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107f9360 ?OnHeapSwitch@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107f93a0 ?OnHeapReset@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107f9460 ?Add@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEHABQAUTUIStreamingScreenItem@_UI@@@Z
// FUNCTION: SHH 0x107f9a90 ?Clear@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107f9b10 ?At@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEAAPAUTUIInputTrigger@_UI@@H@Z
// FUNCTION: SHH 0x107f9c00 ?At@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEAAPAUTUIStreamingScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x107f9cf0 ?Expand@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107f9d90 ?MoveToNewBuffer@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107fa380 ?Add@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEHABQAUTUIInputTrigger@_UI@@@Z
// FUNCTION: SHH 0x107fa4e0 ?SetAllocLength@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107fa690 ?Allocate@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@CAPAPAUTUIStreamingScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x107fa6e0 ?Expand@?$TArray@PAUTUIInputTrigger@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107fa780 ?MoveToNewBuffer@?$TArray@PAUTUIInputTrigger@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107fa830 ?Erase@?$TArray@PAUTUIStreamingScreenItem@_UI@@@@QAEXPAPAUTUIStreamingScreenItem@_UI@@0@Z
// FUNCTION: SHH 0x107fa910 ?SetAllocLength@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107faac0 ?Allocate@?$TArray@PAUTUIInputTrigger@_UI@@@@CAPAPAUTUIInputTrigger@_UI@@H@Z
// FUNCTION: SHH 0x107fab10 ?Erase@?$TArray@PAUTUIInputTrigger@_UI@@@@QAEXPAPAUTUIInputTrigger@_UI@@0@Z

template TArray<_UI::TUIInputTrigger*>::TArray();
template TArray<_UI::TUIInputTrigger*>::~TArray();
template void TArray<_UI::TUIInputTrigger*>::OnHeapSwitch();
template void TArray<_UI::TUIInputTrigger*>::OnHeapReset();
template TArray<_UI::TUIStreamingScreenItem*>::TArray();
template TArray<_UI::TUIStreamingScreenItem*>::~TArray();
template void TArray<_UI::TUIStreamingScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUIStreamingScreenItem*>::OnHeapReset();
template int TArray<_UI::TUIStreamingScreenItem*>::Add(_UI::TUIStreamingScreenItem* const&);
template void TArray<_UI::TUIInputTrigger*>::Clear();
template _UI::TUIInputTrigger*& TArray<_UI::TUIInputTrigger*>::At(int);
template _UI::TUIStreamingScreenItem*& TArray<_UI::TUIStreamingScreenItem*>::At(int);
template void TArray<_UI::TUIStreamingScreenItem*>::Expand(int);
template void TArray<_UI::TUIStreamingScreenItem*>::MoveToNewBuffer();
template int TArray<_UI::TUIInputTrigger*>::Add(_UI::TUIInputTrigger* const&);
template void TArray<_UI::TUIStreamingScreenItem*>::SetAllocLength(int);
template _UI::TUIStreamingScreenItem** TArray<_UI::TUIStreamingScreenItem*>::Allocate(int);
template void TArray<_UI::TUIInputTrigger*>::Expand(int);
template void TArray<_UI::TUIInputTrigger*>::MoveToNewBuffer();
template void TArray<_UI::TUIStreamingScreenItem*>::Erase(_UI::TUIStreamingScreenItem**, _UI::TUIStreamingScreenItem**);
template void TArray<_UI::TUIInputTrigger*>::SetAllocLength(int);
template _UI::TUIInputTrigger** TArray<_UI::TUIInputTrigger*>::Allocate(int);
template void TArray<_UI::TUIInputTrigger*>::Erase(_UI::TUIInputTrigger**, _UI::TUIInputTrigger**);
// FUNCTION: SHH 0x107f9a10 ??_E?$TArray@PAUTUIInputTrigger@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107f9a50 ??_G?$TArray@PAUTUIStreamingScreenItem@_UI@@@@UAEPAXI@Z
