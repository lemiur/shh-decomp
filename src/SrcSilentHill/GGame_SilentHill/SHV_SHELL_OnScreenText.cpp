#include "StdDynArray.hpp"

namespace _UI { struct TSubtitleData; }
namespace _UI { struct TTextMessageData; }

// FUNCTION: SHH 0x10da8f90 ??0?$TArray@PAUTSubtitleData@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10da9010 ??1?$TArray@PAUTSubtitleData@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10da9100 ?OnHeapSwitch@?$TArray@PAUTSubtitleData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9140 ?OnHeapReset@?$TArray@PAUTSubtitleData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9200 ?Add@?$TArray@PAUTSubtitleData@_UI@@@@QAEHABQAUTSubtitleData@_UI@@@Z
// FUNCTION: SHH 0x10da9360 ?Remove@?$TArray@PAUTSubtitleData@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x10da93d0 ??0?$TArray@PAUTTextMessageData@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10da9450 ??1?$TArray@PAUTTextMessageData@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10da9540 ?OnHeapSwitch@?$TArray@PAUTTextMessageData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9580 ?OnHeapReset@?$TArray@PAUTTextMessageData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9640 ?Add@?$TArray@PAUTTextMessageData@_UI@@@@QAEHABQAUTTextMessageData@_UI@@@Z
// FUNCTION: SHH 0x10da97a0 ?InsertAtIndex@?$TArray@PAUTTextMessageData@_UI@@@@QAEXHABQAUTTextMessageData@_UI@@@Z
// FUNCTION: SHH 0x10da98a0 ?Remove@?$TArray@PAUTTextMessageData@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x10daa0a0 ?Clear@?$TArray@PAUTSubtitleData@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10daa120 ?At@?$TArray@PAUTSubtitleData@_UI@@@@QAEAAPAUTSubtitleData@_UI@@H@Z
// FUNCTION: SHH 0x10daa210 ?Erase@?$TArray@PAUTSubtitleData@_UI@@@@QAEXPAPAUTSubtitleData@_UI@@0@Z
// FUNCTION: SHH 0x10daa2f0 ?Expand@?$TArray@PAUTSubtitleData@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10daa390 ?MoveToNewBuffer@?$TArray@PAUTSubtitleData@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10daa440 ?Clear@?$TArray@PAUTTextMessageData@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10daa4c0 ?At@?$TArray@PAUTTextMessageData@_UI@@@@QAEAAPAUTTextMessageData@_UI@@H@Z
// FUNCTION: SHH 0x10daa5b0 ?At@?$TArray@PAUTTextMessageData@_UI@@@@QBEABQAUTTextMessageData@_UI@@H@Z
// FUNCTION: SHH 0x10daa960 ?Erase@?$TArray@PAUTTextMessageData@_UI@@@@QAEXPAPAUTTextMessageData@_UI@@0@Z
// FUNCTION: SHH 0x10daaa40 ?Expand@?$TArray@PAUTTextMessageData@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10daaae0 ?MoveToNewBuffer@?$TArray@PAUTTextMessageData@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10daafe0 ?SetAllocLength@?$TArray@PAUTSubtitleData@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10dab190 ?Allocate@?$TArray@PAUTSubtitleData@_UI@@@@CAPAPAUTSubtitleData@_UI@@H@Z
// FUNCTION: SHH 0x10dab1e0 ?SetAllocLength@?$TArray@PAUTTextMessageData@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10dab390 ?Allocate@?$TArray@PAUTTextMessageData@_UI@@@@CAPAPAUTTextMessageData@_UI@@H@Z

template TArray<_UI::TSubtitleData*>::TArray();
template TArray<_UI::TSubtitleData*>::~TArray();
template void TArray<_UI::TSubtitleData*>::OnHeapSwitch();
template void TArray<_UI::TSubtitleData*>::OnHeapReset();
template int TArray<_UI::TSubtitleData*>::Add(_UI::TSubtitleData* const&);
template bool TArray<_UI::TSubtitleData*>::Remove(int);
template TArray<_UI::TTextMessageData*>::TArray();
template TArray<_UI::TTextMessageData*>::~TArray();
template void TArray<_UI::TTextMessageData*>::OnHeapSwitch();
template void TArray<_UI::TTextMessageData*>::OnHeapReset();
template int TArray<_UI::TTextMessageData*>::Add(_UI::TTextMessageData* const&);
template void TArray<_UI::TTextMessageData*>::InsertAtIndex(int, _UI::TTextMessageData* const&);
template bool TArray<_UI::TTextMessageData*>::Remove(int);
template void TArray<_UI::TSubtitleData*>::Clear();
template _UI::TSubtitleData*& TArray<_UI::TSubtitleData*>::At(int);
template void TArray<_UI::TSubtitleData*>::Erase(_UI::TSubtitleData**, _UI::TSubtitleData**);
template void TArray<_UI::TSubtitleData*>::Expand(int);
template void TArray<_UI::TSubtitleData*>::MoveToNewBuffer();
template void TArray<_UI::TTextMessageData*>::Clear();
template _UI::TTextMessageData*& TArray<_UI::TTextMessageData*>::At(int);
template _UI::TTextMessageData* const& TArray<_UI::TTextMessageData*>::At(int)const ;
template void TArray<_UI::TTextMessageData*>::Erase(_UI::TTextMessageData**, _UI::TTextMessageData**);
template void TArray<_UI::TTextMessageData*>::Expand(int);
template void TArray<_UI::TTextMessageData*>::MoveToNewBuffer();
template void TArray<_UI::TSubtitleData*>::SetAllocLength(int);
template _UI::TSubtitleData** TArray<_UI::TSubtitleData*>::Allocate(int);
template void TArray<_UI::TTextMessageData*>::SetAllocLength(int);
template _UI::TTextMessageData** TArray<_UI::TTextMessageData*>::Allocate(int);
// FUNCTION: SHH 0x10da9fe0 ??_E?$TArray@PAUTSubtitleData@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10daa020 ??_E?$TArray@PAUTTextMessageData@_UI@@@@UAEPAXI@Z
