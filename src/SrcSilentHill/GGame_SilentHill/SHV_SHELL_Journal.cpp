#include "StdDynArray.hpp"
#include "SHV_ObjectiveSystem.h"
#include "SHV_JournalSystem.h"

namespace _UI { struct TUITextScreenItem; }
namespace _UI { struct TUIWordWrappedTextScreenItem; }

// FUNCTION: SHH 0x10d948e0 ??0?$TArray@PAUTUITextScreenItem@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10d94960 ??1?$TArray@PAUTUITextScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10d94a50 ?OnHeapSwitch@?$TArray@PAUTUITextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d94a90 ?OnHeapReset@?$TArray@PAUTUITextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d94b50 ?Add@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEHABQAUTUITextScreenItem@_UI@@@Z
// FUNCTION: SHH 0x10d94cb0 ??1?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10d94da0 ?OnHeapSwitch@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d94de0 ?OnHeapReset@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d94ea0 ?Add@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEHABQAUTUIWordWrappedTextScreenItem@_UI@@@Z
// FUNCTION: SHH 0x10d95330 ?At@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEAAPAUTUITextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10d95420 ?Expand@?$TArray@PAUTUITextScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10d954c0 ?MoveToNewBuffer@?$TArray@PAUTUITextScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10d95570 ?At@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEAAPAUTUIWordWrappedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10d95660 ?Expand@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10d95700 ?MoveToNewBuffer@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10d95a30 ?SetAllocLength@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10d95be0 ?Allocate@?$TArray@PAUTUITextScreenItem@_UI@@@@CAPAPAUTUITextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10d95c30 ?SetAllocLength@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10d95de0 ?Allocate@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@CAPAPAUTUIWordWrappedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10d95f30 ?Erase@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEXPAPAUTUITextScreenItem@_UI@@0@Z
// FUNCTION: SHH 0x10d96010 ?Erase@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEXPAPAUTUIWordWrappedTextScreenItem@_UI@@0@Z

template TArray<_UI::TUITextScreenItem*>::TArray();
template TArray<_UI::TUITextScreenItem*>::~TArray();
template void TArray<_UI::TUITextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUITextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUITextScreenItem*>::Add(_UI::TUITextScreenItem* const&);
template TArray<_UI::TUIWordWrappedTextScreenItem*>::~TArray();
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUIWordWrappedTextScreenItem*>::Add(_UI::TUIWordWrappedTextScreenItem* const&);
template _UI::TUITextScreenItem*& TArray<_UI::TUITextScreenItem*>::At(int);
template void TArray<_UI::TUITextScreenItem*>::Expand(int);
template void TArray<_UI::TUITextScreenItem*>::MoveToNewBuffer();
template _UI::TUIWordWrappedTextScreenItem*& TArray<_UI::TUIWordWrappedTextScreenItem*>::At(int);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::Expand(int);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUITextScreenItem*>::SetAllocLength(int);
template _UI::TUITextScreenItem** TArray<_UI::TUITextScreenItem*>::Allocate(int);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::SetAllocLength(int);
template _UI::TUIWordWrappedTextScreenItem** TArray<_UI::TUIWordWrappedTextScreenItem*>::Allocate(int);
template void TArray<_UI::TUITextScreenItem*>::Erase(_UI::TUITextScreenItem**, _UI::TUITextScreenItem**);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::Erase(_UI::TUIWordWrappedTextScreenItem**, _UI::TUIWordWrappedTextScreenItem**);
// FUNCTION: SHH 0x10d95040 ??_E?$TArray@PAUTUITextScreenItem@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d95080 ??_G?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d94310 ?Clear@?$TArray@UTSilentHillObjective@@@@QAEXXZ
template void TArray<TSilentHillObjective>::Clear();
// FUNCTION: SHH 0x10d943a0 ?Clear@?$TArray@UTSilentHillJournalEntry@@@@QAEXXZ
template void TArray<TSilentHillJournalEntry>::Clear();
