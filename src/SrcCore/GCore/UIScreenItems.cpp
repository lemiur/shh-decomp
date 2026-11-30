#include "StdDynArray.hpp"

namespace _UI { struct TUIControllerComponent; }
namespace _UI { struct TUITextLine; }
namespace _UI { struct TUILightScreenItem; }

// FUNCTION: SHH 0x10805b60 ??0?$TArray@PAUTUIControllerComponent@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10805be0 ??1?$TArray@PAUTUIControllerComponent@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10805cd0 ?OnHeapSwitch@?$TArray@PAUTUIControllerComponent@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10805d10 ?OnHeapReset@?$TArray@PAUTUIControllerComponent@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10805dd0 ?Add@?$TArray@PAUTUIControllerComponent@_UI@@@@QAEHABQAUTUIControllerComponent@_UI@@@Z
// FUNCTION: SHH 0x10805f30 ?Contains@?$TArray@PAUTUIControllerComponent@_UI@@@@QBE_NABQAUTUIControllerComponent@_UI@@@Z
// FUNCTION: SHH 0x10805f90 ??0?$TArray@PAUTUITextLine@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10806010 ??1?$TArray@PAUTUITextLine@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10806100 ?OnHeapSwitch@?$TArray@PAUTUITextLine@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10806140 ?OnHeapReset@?$TArray@PAUTUITextLine@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10806200 ?Add@?$TArray@PAUTUITextLine@_UI@@@@QAEHABQAUTUITextLine@_UI@@@Z
// FUNCTION: SHH 0x10806360 ?Remove@?$TArray@PAUTUITextLine@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x108063d0 ??0?$TArray@PAUTUILightScreenItem@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10806450 ??1?$TArray@PAUTUILightScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10806540 ?OnHeapSwitch@?$TArray@PAUTUILightScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10806580 ?OnHeapReset@?$TArray@PAUTUILightScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10806640 ?Add@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEHABQAUTUILightScreenItem@_UI@@@Z
// FUNCTION: SHH 0x10806b20 ?At@?$TArray@PAUTUIControllerComponent@_UI@@@@QBEABQAUTUIControllerComponent@_UI@@H@Z
// FUNCTION: SHH 0x10806c10 ?Erase@?$TArray@PAUTUIControllerComponent@_UI@@@@QAEXPAPAUTUIControllerComponent@_UI@@0@Z
// FUNCTION: SHH 0x10806cf0 ?Expand@?$TArray@PAUTUIControllerComponent@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10806d90 ?MoveToNewBuffer@?$TArray@PAUTUIControllerComponent@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10806e40 ?Clear@?$TArray@PAUTUITextLine@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10806ec0 ?At@?$TArray@PAUTUITextLine@_UI@@@@QAEAAPAUTUITextLine@_UI@@H@Z
// FUNCTION: SHH 0x10806fb0 ?At@?$TArray@PAUTUITextLine@_UI@@@@QBEABQAUTUITextLine@_UI@@H@Z
// FUNCTION: SHH 0x108070a0 ?Erase@?$TArray@PAUTUITextLine@_UI@@@@QAEXPAPAUTUITextLine@_UI@@0@Z
// FUNCTION: SHH 0x10807180 ?Expand@?$TArray@PAUTUITextLine@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10807220 ?MoveToNewBuffer@?$TArray@PAUTUITextLine@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x108072d0 ?At@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEAAPAUTUILightScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x108073c0 ?Expand@?$TArray@PAUTUILightScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10807460 ?MoveToNewBuffer@?$TArray@PAUTUILightScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10807800 ?SetAllocLength@?$TArray@PAUTUIControllerComponent@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x108079b0 ?Allocate@?$TArray@PAUTUIControllerComponent@_UI@@@@CAPAPAUTUIControllerComponent@_UI@@H@Z
// FUNCTION: SHH 0x10807a00 ?SetAllocLength@?$TArray@PAUTUITextLine@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10807bb0 ?Allocate@?$TArray@PAUTUITextLine@_UI@@@@CAPAPAUTUITextLine@_UI@@H@Z
// FUNCTION: SHH 0x10807c00 ?SetAllocLength@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10807db0 ?Allocate@?$TArray@PAUTUILightScreenItem@_UI@@@@CAPAPAUTUILightScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10807e00 ?Erase@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEXPAPAUTUILightScreenItem@_UI@@0@Z

template TArray<_UI::TUIControllerComponent*>::TArray();
template TArray<_UI::TUIControllerComponent*>::~TArray();
template void TArray<_UI::TUIControllerComponent*>::OnHeapSwitch();
template void TArray<_UI::TUIControllerComponent*>::OnHeapReset();
template int TArray<_UI::TUIControllerComponent*>::Add(_UI::TUIControllerComponent* const&);
template bool TArray<_UI::TUIControllerComponent*>::Contains(_UI::TUIControllerComponent* const&)const ;
template TArray<_UI::TUITextLine*>::TArray();
template TArray<_UI::TUITextLine*>::~TArray();
template void TArray<_UI::TUITextLine*>::OnHeapSwitch();
template void TArray<_UI::TUITextLine*>::OnHeapReset();
template int TArray<_UI::TUITextLine*>::Add(_UI::TUITextLine* const&);
template bool TArray<_UI::TUITextLine*>::Remove(int);
template TArray<_UI::TUILightScreenItem*>::TArray();
template TArray<_UI::TUILightScreenItem*>::~TArray();
template void TArray<_UI::TUILightScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUILightScreenItem*>::OnHeapReset();
template int TArray<_UI::TUILightScreenItem*>::Add(_UI::TUILightScreenItem* const&);
template _UI::TUIControllerComponent* const& TArray<_UI::TUIControllerComponent*>::At(int)const ;
template void TArray<_UI::TUIControllerComponent*>::Erase(_UI::TUIControllerComponent**, _UI::TUIControllerComponent**);
template void TArray<_UI::TUIControllerComponent*>::Expand(int);
template void TArray<_UI::TUIControllerComponent*>::MoveToNewBuffer();
template void TArray<_UI::TUITextLine*>::Clear();
template _UI::TUITextLine*& TArray<_UI::TUITextLine*>::At(int);
template _UI::TUITextLine* const& TArray<_UI::TUITextLine*>::At(int)const ;
template void TArray<_UI::TUITextLine*>::Erase(_UI::TUITextLine**, _UI::TUITextLine**);
template void TArray<_UI::TUITextLine*>::Expand(int);
template void TArray<_UI::TUITextLine*>::MoveToNewBuffer();
template _UI::TUILightScreenItem*& TArray<_UI::TUILightScreenItem*>::At(int);
template void TArray<_UI::TUILightScreenItem*>::Expand(int);
template void TArray<_UI::TUILightScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUIControllerComponent*>::SetAllocLength(int);
template _UI::TUIControllerComponent** TArray<_UI::TUIControllerComponent*>::Allocate(int);
template void TArray<_UI::TUITextLine*>::SetAllocLength(int);
template _UI::TUITextLine** TArray<_UI::TUITextLine*>::Allocate(int);
template void TArray<_UI::TUILightScreenItem*>::SetAllocLength(int);
template _UI::TUILightScreenItem** TArray<_UI::TUILightScreenItem*>::Allocate(int);
template void TArray<_UI::TUILightScreenItem*>::Erase(_UI::TUILightScreenItem**, _UI::TUILightScreenItem**);
// FUNCTION: SHH 0x10806a60 ??_E?$TArray@PAUTUIControllerComponent@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10806aa0 ??_G?$TArray@PAUTUITextLine@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10806ae0 ??_G?$TArray@PAUTUILightScreenItem@_UI@@@@UAEPAXI@Z
