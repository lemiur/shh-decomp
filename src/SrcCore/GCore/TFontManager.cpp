#include "StdDynArray.hpp"
#include "TFontManager.h"

struct TFontCharacter;
struct TFont;

// FUNCTION: SHH 0x107e5080 ??0?$TArray@PAUTFontCharacter@@@@QAE@XZ
// FUNCTION: SHH 0x107e5100 ??1?$TArray@PAUTFontCharacter@@@@UAE@XZ
// FUNCTION: SHH 0x107e51f0 ?Clear@?$TArray@PAUTFontCharacter@@@@QAEXXZ
// FUNCTION: SHH 0x107e5270 ?OnHeapSwitch@?$TArray@PAUTFontCharacter@@@@UAEXXZ
// FUNCTION: SHH 0x107e52b0 ?OnHeapReset@?$TArray@PAUTFontCharacter@@@@UAEXXZ
// FUNCTION: SHH 0x107e5370 ?Add@?$TArray@PAUTFontCharacter@@@@QAEHABQAUTFontCharacter@@@Z
// FUNCTION: SHH 0x107e54d0 ??0?$TArray@PAUTFont@@@@QAE@XZ
// FUNCTION: SHH 0x107e5550 ??1?$TArray@PAUTFont@@@@UAE@XZ
// FUNCTION: SHH 0x107e5640 ?OnHeapSwitch@?$TArray@PAUTFont@@@@UAEXXZ
// FUNCTION: SHH 0x107e5680 ?OnHeapReset@?$TArray@PAUTFont@@@@UAEXXZ
// FUNCTION: SHH 0x107e5740 ?Add@?$TArray@PAUTFont@@@@QAEHABQAUTFont@@@Z
// FUNCTION: SHH 0x107e58a0 ?Contains@?$TArray@PAUTFont@@@@QBE_NABQAUTFont@@@Z
// FUNCTION: SHH 0x107e69a0 ??_E?$TArray@PAUTFontCharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107e69e0 ??_G?$TArray@PAUTFont@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107e6a20 ?At@?$TArray@PAUTFontCharacter@@@@QAEAAPAUTFontCharacter@@H@Z
// FUNCTION: SHH 0x107e6b10 ?At@?$TArray@PAUTFontCharacter@@@@QBEABQAUTFontCharacter@@H@Z
// FUNCTION: SHH 0x107e6c00 ?Expand@?$TArray@PAUTFontCharacter@@@@AAEXH@Z
// FUNCTION: SHH 0x107e6ca0 ?MoveToNewBuffer@?$TArray@PAUTFontCharacter@@@@AAEXXZ
// FUNCTION: SHH 0x107e6d50 ?Clear@?$TArray@PAUTFont@@@@QAEXXZ
// FUNCTION: SHH 0x107e6dd0 ?At@?$TArray@PAUTFont@@@@QBEABQAUTFont@@H@Z
// FUNCTION: SHH 0x107e6ec0 ?Remove@?$TArray@PAUTFont@@@@QAE_NH@Z
// FUNCTION: SHH 0x107e6f30 ?Idx@?$TArray@PAUTFont@@@@QBEHABQAUTFont@@@Z
// FUNCTION: SHH 0x107e6f90 ?Expand@?$TArray@PAUTFont@@@@AAEXH@Z
// FUNCTION: SHH 0x107e7030 ?MoveToNewBuffer@?$TArray@PAUTFont@@@@AAEXXZ
// FUNCTION: SHH 0x107e8270 ?SetAllocLength@?$TArray@PAUTFontCharacter@@@@QAEXH@Z
// FUNCTION: SHH 0x107e8420 ?Allocate@?$TArray@PAUTFontCharacter@@@@CAPAPAUTFontCharacter@@H@Z
// FUNCTION: SHH 0x107e8470 ?At@?$TArray@PAUTFont@@@@QAEAAPAUTFont@@H@Z
// FUNCTION: SHH 0x107e8560 ?Erase@?$TArray@PAUTFont@@@@QAEXPAPAUTFont@@0@Z
// FUNCTION: SHH 0x107e8640 ?SetAllocLength@?$TArray@PAUTFont@@@@QAEXH@Z
// FUNCTION: SHH 0x107e87f0 ?Allocate@?$TArray@PAUTFont@@@@CAPAPAUTFont@@H@Z
// FUNCTION: SHH 0x107e8cc0 ?Reset@?$TArray@PAUTFontCharacter@@@@QAEXXZ
// FUNCTION: SHH 0x107e8e00 ?Erase@?$TArray@PAUTFontCharacter@@@@QAEXPAPAUTFontCharacter@@0@Z
// FUNCTION: SHH 0x107e90e0 ??$Add@PBQAUTFontCharacter@@@?$TArray@PAUTFontCharacter@@@@QAEXPBQAUTFontCharacter@@0@Z

template TArray<TFontCharacter*>::TArray();
template TArray<TFontCharacter*>::~TArray();
template void TArray<TFontCharacter*>::Clear();
template void TArray<TFontCharacter*>::OnHeapSwitch();
template void TArray<TFontCharacter*>::OnHeapReset();
template int TArray<TFontCharacter*>::Add(TFontCharacter* const&);
template TArray<TFont*>::TArray();
template TArray<TFont*>::~TArray();
template void TArray<TFont*>::OnHeapSwitch();
template void TArray<TFont*>::OnHeapReset();
template int TArray<TFont*>::Add(TFont* const&);
template bool TArray<TFont*>::Contains(TFont* const&)const ;
template TFontCharacter*& TArray<TFontCharacter*>::At(int);
template TFontCharacter* const& TArray<TFontCharacter*>::At(int)const ;
template void TArray<TFontCharacter*>::Expand(int);
template void TArray<TFontCharacter*>::MoveToNewBuffer();
template void TArray<TFont*>::Clear();
template TFont* const& TArray<TFont*>::At(int)const ;
template bool TArray<TFont*>::Remove(int);
template int TArray<TFont*>::Idx(TFont* const&)const ;
template void TArray<TFont*>::Expand(int);
template void TArray<TFont*>::MoveToNewBuffer();
template void TArray<TFontCharacter*>::SetAllocLength(int);
template TFontCharacter** TArray<TFontCharacter*>::Allocate(int);
template TFont*& TArray<TFont*>::At(int);
template void TArray<TFont*>::Erase(TFont**, TFont**);
template void TArray<TFont*>::SetAllocLength(int);
template TFont** TArray<TFont*>::Allocate(int);
template void TArray<TFontCharacter*>::Reset();
template void TArray<TFontCharacter*>::Erase(TFontCharacter**, TFontCharacter**);
template void TArray<TFontCharacter*>::Add<TFontCharacter* const*>(TFontCharacter* const*, TFontCharacter* const*);
// FUNCTION: SHH 0x107e68c0 ??$ClearAndDelete@U?$TArray@PAUTFont@@@@@@YAXAAU?$TArray@PAUTFont@@@@@Z
template void ClearAndDelete<TArray<TFont*> >(TArray<TFont*>&);
// FUNCTION: SHH 0x107e8d70 ?Add@?$TArray@PAUTFontCharacter@@@@QAEXABU1@@Z
template void TArray<TFontCharacter*>::Add(TArray<TFontCharacter*> const&);
// FUNCTION: SHH 0x107e8190 ??4?$TArray@PAUTFontCharacter@@@@QAEAAU0@ABU0@@Z
template TArray<TFontCharacter*>& TArray<TFontCharacter*>::operator=(TArray<TFontCharacter*> const&);
