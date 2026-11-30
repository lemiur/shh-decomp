#include "StdDynArray.hpp"

namespace _UI { struct TUINonLocalizedTextScreenItem; }

// FUNCTION: SHH 0x10dce250 ??1?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10dce340 ?OnHeapSwitch@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10dce380 ?OnHeapReset@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10dce440 ?Add@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEHABQAUTUINonLocalizedTextScreenItem@_UI@@@Z
// FUNCTION: SHH 0x10dce5e0 ?At@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEAAPAUTUINonLocalizedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10dce6d0 ?Expand@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10dce770 ?MoveToNewBuffer@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10dce820 ?SetAllocLength@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10dce9d0 ?Allocate@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@CAPAPAUTUINonLocalizedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10dcea20 ?Erase@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEXPAPAUTUINonLocalizedTextScreenItem@_UI@@0@Z

template TArray<_UI::TUINonLocalizedTextScreenItem*>::~TArray();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUINonLocalizedTextScreenItem*>::Add(_UI::TUINonLocalizedTextScreenItem* const&);
template _UI::TUINonLocalizedTextScreenItem*& TArray<_UI::TUINonLocalizedTextScreenItem*>::At(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::Expand(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::SetAllocLength(int);
template _UI::TUINonLocalizedTextScreenItem** TArray<_UI::TUINonLocalizedTextScreenItem*>::Allocate(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::Erase(_UI::TUINonLocalizedTextScreenItem**, _UI::TUINonLocalizedTextScreenItem**);
// FUNCTION: SHH 0x10dce5a0 ??_G?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEPAXI@Z
