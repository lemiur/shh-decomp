#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "TOptionsList.h"

struct TOption;
struct TOptionsList;
struct TIDString;

// FUNCTION: SHH 0x100c5c20 ??0?$TArray@PAUTOption@@@@QAE@XZ
// FUNCTION: SHH 0x100c5ca0 ??1?$TArray@PAUTOption@@@@UAE@XZ
// FUNCTION: SHH 0x100c5d90 ?At@?$TArray@PAUTOption@@@@QAEAAPAUTOption@@H@Z
// FUNCTION: SHH 0x100c5e80 ?Add@?$TArray@PAUTOption@@@@QAEHABQAUTOption@@@Z
// FUNCTION: SHH 0x100c5fe0 ??0?$TArray@UTIDString@@@@QAE@XZ
// FUNCTION: SHH 0x100c6060 ??1?$TArray@UTIDString@@@@UAE@XZ
// FUNCTION: SHH 0x100c6240 ?OnHeapSwitch@?$TArray@UTIDString@@@@UAEXXZ
// FUNCTION: SHH 0x100c6280 ?OnHeapReset@?$TArray@UTIDString@@@@UAEXXZ
// FUNCTION: SHH 0x100c6910 ??_G?$TArray@PAUTOption@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c6950 ??_E?$TArray@UTIDString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c69d0 ?Clear@?$TArray@PAUTOption@@@@QAEXXZ
// FUNCTION: SHH 0x100c6a50 ?At@?$TArray@PAUTOption@@@@QBEABQAUTOption@@H@Z
// FUNCTION: SHH 0x100c6b40 ?SetAllocLength@?$TArray@PAUTOption@@@@QAEXH@Z
// FUNCTION: SHH 0x100c6cf0 ?Expand@?$TArray@PAUTOption@@@@AAEXH@Z
// FUNCTION: SHH 0x100c6d90 ?MoveToNewBuffer@?$TArray@PAUTOption@@@@AAEXXZ
// FUNCTION: SHH 0x100c6e40 ?Reset@?$TArray@UTIDString@@@@QAEXXZ
// FUNCTION: SHH 0x100c7300 ?Erase@?$TArray@PAUTOption@@@@QAEXPAPAUTOption@@0@Z
// FUNCTION: SHH 0x100c73e0 ?Allocate@?$TArray@PAUTOption@@@@CAPAPAUTOption@@H@Z
// FUNCTION: SHH 0x100c7430 ??$Add@PBUTIDString@@@?$TArray@UTIDString@@@@QAEXPBUTIDString@@0@Z

template TArray<TOption*>::TArray();
template TArray<TOption*>::~TArray();
template TOption*& TArray<TOption*>::At(int);
template int TArray<TOption*>::Add(TOption* const&);
template TArray<TIDString>::TArray();
template TArray<TIDString>::~TArray();
template void TArray<TIDString>::OnHeapSwitch();
template void TArray<TIDString>::OnHeapReset();
template void TArray<TOption*>::Clear();
template TOption* const& TArray<TOption*>::At(int)const ;
template void TArray<TOption*>::SetAllocLength(int);
template void TArray<TOption*>::Expand(int);
template void TArray<TOption*>::MoveToNewBuffer();
template void TArray<TIDString>::Reset();
template void TArray<TOption*>::Erase(TOption**, TOption**);
template TOption** TArray<TOption*>::Allocate(int);
template void TArray<TIDString>::Add<TIDString const*>(TIDString const*, TIDString const*);
// FUNCTION: SHH 0x100c6f00 ?Add@?$TArray@UTIDString@@@@QAEXABU1@@Z
template void TArray<TIDString>::Add(TArray<TIDString> const&);
// FUNCTION: SHH 0x100c6160 ??4?$TArray@UTIDString@@@@QAEAAU0@ABU0@@Z
template TArray<TIDString>& TArray<TIDString>::operator=(TArray<TIDString> const&);
