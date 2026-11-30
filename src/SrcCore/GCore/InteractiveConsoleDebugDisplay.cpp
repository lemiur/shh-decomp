#include "StdDynArray.hpp"

struct TI_C_D_D_Field;
struct TI_C_D_D_Element;

// FUNCTION: SHH 0x10235f50 ?Clear@?$TArray@E@@QAEXXZ
// FUNCTION: SHH 0x10235fd0 ??0?$TArray@PAUTI_C_D_D_Field@@@@QAE@XZ
// FUNCTION: SHH 0x10236050 ??1?$TArray@PAUTI_C_D_D_Field@@@@UAE@XZ
// FUNCTION: SHH 0x10236140 ?Clear@?$TArray@PAUTI_C_D_D_Field@@@@QAEXXZ
// FUNCTION: SHH 0x102361c0 ?OnHeapSwitch@?$TArray@PAUTI_C_D_D_Field@@@@UAEXXZ
// FUNCTION: SHH 0x10236200 ?OnHeapReset@?$TArray@PAUTI_C_D_D_Field@@@@UAEXXZ
// FUNCTION: SHH 0x102362c0 ?Remove@?$TArray@PAUTI_C_D_D_Field@@@@QAE_NH@Z
// FUNCTION: SHH 0x10236330 ??0?$TArray@PAUTI_C_D_D_Element@@@@QAE@XZ
// FUNCTION: SHH 0x102363b0 ??1?$TArray@PAUTI_C_D_D_Element@@@@UAE@XZ
// FUNCTION: SHH 0x10236580 ?Clear@?$TArray@PAUTI_C_D_D_Element@@@@QAEXXZ
// FUNCTION: SHH 0x10236600 ?OnHeapSwitch@?$TArray@PAUTI_C_D_D_Element@@@@UAEXXZ
// FUNCTION: SHH 0x10236640 ?OnHeapReset@?$TArray@PAUTI_C_D_D_Element@@@@UAEXXZ
// FUNCTION: SHH 0x10236700 ?Add@?$TArray@PAUTI_C_D_D_Element@@@@QAEHABQAUTI_C_D_D_Element@@@Z
// FUNCTION: SHH 0x10236860 ?Sort@?$TArray@PAUTI_C_D_D_Element@@@@QAEXP6AHPBQAUTI_C_D_D_Element@@0@Z@Z
// FUNCTION: SHH 0x10238410 ??_G?$TArray@PAUTI_C_D_D_Field@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10238450 ??_G?$TArray@PAUTI_C_D_D_Element@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10238590 ?At@?$TArray@E@@QBEABEH@Z
// FUNCTION: SHH 0x10238680 ?Reset@?$TArray@PAUTI_C_D_D_Element@@@@QAEXXZ
// FUNCTION: SHH 0x10238730 ?At@?$TArray@PAUTI_C_D_D_Element@@@@QAEAAPAUTI_C_D_D_Element@@H@Z
// FUNCTION: SHH 0x102388b0 ?Erase@?$TArray@PAUTI_C_D_D_Element@@@@QAEXPAPAUTI_C_D_D_Element@@0@Z
// FUNCTION: SHH 0x10238990 ?Sort@?$TArray@PAUTI_C_D_D_Element@@@@QAEXHHP6AHPBQAUTI_C_D_D_Element@@0@Z@Z
// FUNCTION: SHH 0x10238aa0 ?Expand@?$TArray@PAUTI_C_D_D_Element@@@@AAEXH@Z
// FUNCTION: SHH 0x10238b40 ?MoveToNewBuffer@?$TArray@PAUTI_C_D_D_Element@@@@AAEXXZ
// FUNCTION: SHH 0x10239e60 ?SetAllocLength@?$TArray@PAUTI_C_D_D_Element@@@@QAEXH@Z
// FUNCTION: SHH 0x1023a010 ?Allocate@?$TArray@PAUTI_C_D_D_Element@@@@CAPAPAUTI_C_D_D_Element@@H@Z
// FUNCTION: SHH 0x1023a060 ??$Add@PBQAUTI_C_D_D_Element@@@?$TArray@PAUTI_C_D_D_Element@@@@QAEXPBQAUTI_C_D_D_Element@@0@Z

template void TArray<unsigned char>::Clear();
template TArray<TI_C_D_D_Field*>::TArray();
template TArray<TI_C_D_D_Field*>::~TArray();
template void TArray<TI_C_D_D_Field*>::Clear();
template void TArray<TI_C_D_D_Field*>::OnHeapSwitch();
template void TArray<TI_C_D_D_Field*>::OnHeapReset();
template bool TArray<TI_C_D_D_Field*>::Remove(int);
template TArray<TI_C_D_D_Element*>::TArray();
template TArray<TI_C_D_D_Element*>::~TArray();
template void TArray<TI_C_D_D_Element*>::Clear();
template void TArray<TI_C_D_D_Element*>::OnHeapSwitch();
template void TArray<TI_C_D_D_Element*>::OnHeapReset();
template int TArray<TI_C_D_D_Element*>::Add(TI_C_D_D_Element* const&);
template void TArray<TI_C_D_D_Element*>::Sort(int (__cdecl*)(TI_C_D_D_Element* const*, TI_C_D_D_Element* const*));
template unsigned char const& TArray<unsigned char>::At(int)const ;
template void TArray<TI_C_D_D_Element*>::Reset();
template TI_C_D_D_Element*& TArray<TI_C_D_D_Element*>::At(int);
template void TArray<TI_C_D_D_Element*>::Erase(TI_C_D_D_Element**, TI_C_D_D_Element**);
template void TArray<TI_C_D_D_Element*>::Sort(int, int, int (__cdecl*)(TI_C_D_D_Element* const*, TI_C_D_D_Element* const*));
template void TArray<TI_C_D_D_Element*>::Expand(int);
template void TArray<TI_C_D_D_Element*>::MoveToNewBuffer();
template void TArray<TI_C_D_D_Element*>::SetAllocLength(int);
template TI_C_D_D_Element** TArray<TI_C_D_D_Element*>::Allocate(int);
template void TArray<TI_C_D_D_Element*>::Add<TI_C_D_D_Element* const*>(TI_C_D_D_Element* const*, TI_C_D_D_Element* const*);
// FUNCTION: SHH 0x10238820 ?Add@?$TArray@PAUTI_C_D_D_Element@@@@QAEXABU1@@Z
template void TArray<TI_C_D_D_Element*>::Add(TArray<TI_C_D_D_Element*> const&);
// FUNCTION: SHH 0x102364a0 ??4?$TArray@PAUTI_C_D_D_Element@@@@QAEAAU0@ABU0@@Z
template TArray<TI_C_D_D_Element*>& TArray<TI_C_D_D_Element*>::operator=(TArray<TI_C_D_D_Element*> const&);
