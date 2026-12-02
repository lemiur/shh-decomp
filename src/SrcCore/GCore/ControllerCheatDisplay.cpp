#include "StdDynArray.hpp"
#include "InteractiveConsoleDebugDisplay.h"
#include "StdRTTI.h"
struct TRTTI;

struct TI_C_D_D_Field;

// FUNCTION: SHH 0x1011c960 ?Contains@?$TArray@E@@QBE_NABE@Z
// FUNCTION: SHH 0x1011c9c0 ?Contains@?$TArray@H@@QBE_NABH@Z
// FUNCTION: SHH 0x1011ca20 ?Add@?$TArray@PAUTI_C_D_D_Field@@@@QAEHABQAUTI_C_D_D_Field@@@Z
// FUNCTION: SHH 0x1011d3b0 ?At@?$TArray@PAUTI_C_D_D_Field@@@@QAEAAPAUTI_C_D_D_Field@@H@Z
// FUNCTION: SHH 0x1011d4a0 ?Expand@?$TArray@PAUTI_C_D_D_Field@@@@AAEXH@Z
// FUNCTION: SHH 0x1011d540 ?MoveToNewBuffer@?$TArray@PAUTI_C_D_D_Field@@@@AAEXXZ
// FUNCTION: SHH 0x1011d910 ?SetAllocLength@?$TArray@PAUTI_C_D_D_Field@@@@QAEXH@Z
// FUNCTION: SHH 0x1011dac0 ?Allocate@?$TArray@PAUTI_C_D_D_Field@@@@CAPAPAUTI_C_D_D_Field@@H@Z
// FUNCTION: SHH 0x1011dda0 ?Erase@?$TArray@PAUTI_C_D_D_Field@@@@QAEXPAPAUTI_C_D_D_Field@@0@Z

template bool TArray<unsigned char>::Contains(unsigned char const&)const ;
template bool TArray<int>::Contains(int const&)const ;
template int TArray<TI_C_D_D_Field*>::Add(TI_C_D_D_Field* const&);
template TI_C_D_D_Field*& TArray<TI_C_D_D_Field*>::At(int);
template void TArray<TI_C_D_D_Field*>::Expand(int);
template void TArray<TI_C_D_D_Field*>::MoveToNewBuffer();
template void TArray<TI_C_D_D_Field*>::SetAllocLength(int);
template TI_C_D_D_Field** TArray<TI_C_D_D_Field*>::Allocate(int);
template void TArray<TI_C_D_D_Field*>::Erase(TI_C_D_D_Field**, TI_C_D_D_Field**);

// FUNCTION: SHH 0x1011d250 ??$rtti_cast@UTI_C_D_D_ElementToggleFlags@@@@YAPAUTI_C_D_D_ElementToggleFlags@@PAUTRTTI@@@Z
template TI_C_D_D_ElementToggleFlags* rtti_cast<TI_C_D_D_ElementToggleFlags>(TRTTI*);
