#include "StdDynArray.hpp"

namespace _UI { struct TUIScript; }

// FUNCTION: SHH 0x10897ac0 ??0?$TArray@PAUTUIScript@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10897b40 ??1?$TArray@PAUTUIScript@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10897c30 ?OnHeapSwitch@?$TArray@PAUTUIScript@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10897c70 ?OnHeapReset@?$TArray@PAUTUIScript@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10897d30 ?Add@?$TArray@PAUTUIScript@_UI@@@@QAEHABQAUTUIScript@_UI@@@Z
// FUNCTION: SHH 0x10897e90 ?Remove@?$TArray@PAUTUIScript@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x10898000 ?Clear@?$TArray@PAUTUIScript@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10898080 ?At@?$TArray@PAUTUIScript@_UI@@@@QAEAAPAUTUIScript@_UI@@H@Z
// FUNCTION: SHH 0x10898170 ?At@?$TArray@PAUTUIScript@_UI@@@@QBEABQAUTUIScript@_UI@@H@Z
// FUNCTION: SHH 0x10898260 ?Erase@?$TArray@PAUTUIScript@_UI@@@@QAEXPAPAUTUIScript@_UI@@0@Z
// FUNCTION: SHH 0x10898340 ?Expand@?$TArray@PAUTUIScript@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x108983e0 ?MoveToNewBuffer@?$TArray@PAUTUIScript@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10898490 ?SetAllocLength@?$TArray@PAUTUIScript@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10898640 ?Allocate@?$TArray@PAUTUIScript@_UI@@@@CAPAPAUTUIScript@_UI@@H@Z

template TArray<_UI::TUIScript*>::TArray();
template TArray<_UI::TUIScript*>::~TArray();
template void TArray<_UI::TUIScript*>::OnHeapSwitch();
template void TArray<_UI::TUIScript*>::OnHeapReset();
template int TArray<_UI::TUIScript*>::Add(_UI::TUIScript* const&);
template bool TArray<_UI::TUIScript*>::Remove(int);
template void TArray<_UI::TUIScript*>::Clear();
template _UI::TUIScript*& TArray<_UI::TUIScript*>::At(int);
template _UI::TUIScript* const& TArray<_UI::TUIScript*>::At(int)const ;
template void TArray<_UI::TUIScript*>::Erase(_UI::TUIScript**, _UI::TUIScript**);
template void TArray<_UI::TUIScript*>::Expand(int);
template void TArray<_UI::TUIScript*>::MoveToNewBuffer();
template void TArray<_UI::TUIScript*>::SetAllocLength(int);
template _UI::TUIScript** TArray<_UI::TUIScript*>::Allocate(int);
// FUNCTION: SHH 0x10897fc0 ??_G?$TArray@PAUTUIScript@_UI@@@@UAEPAXI@Z
