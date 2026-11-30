#include "StdDynArray.hpp"

struct TIDString;
struct TVariableDefinition;

// FUNCTION: SHH 0x1025b370 ??0?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAE@XZ
// FUNCTION: SHH 0x1025b3f0 ??1?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAE@XZ
// FUNCTION: SHH 0x1025b4e0 ?OnHeapSwitch@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEXXZ
// FUNCTION: SHH 0x1025b520 ?OnHeapReset@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEXXZ
// FUNCTION: SHH 0x1025d0d0 ??_G?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEPAXI@Z
// FUNCTION: SHH 0x1025d150 ?Clear@?$TArray@_K@@QAEXXZ
// FUNCTION: SHH 0x1025f1f0 ?Expand@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@AAEXH@Z
// FUNCTION: SHH 0x1025f290 ?MoveToNewBuffer@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@AAEXXZ
// FUNCTION: SHH 0x1025fed0 ?SetAllocLength@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEXH@Z

template TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::TArray();
template TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::~TArray();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::OnHeapSwitch();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::OnHeapReset();
template void TArray<unsigned __int64>::Clear();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::Expand(int);
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::MoveToNewBuffer();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::SetAllocLength(int);
