#include "StdDynArray.hpp"

struct TBoneAnimPackageRef;
struct TBoneAnimRef;

// FUNCTION: SHH 0x10fd1890 ?Clear@?$TArray@PAUTBoneAnimPackageRef@@@@QAEXXZ
// FUNCTION: SHH 0x10fd1910 ?Add@?$TArray@PAUTBoneAnimPackageRef@@@@QAEHABQAUTBoneAnimPackageRef@@@Z
// FUNCTION: SHH 0x10fd1a70 ?Expand@?$TArray@PAUTBoneAnimPackageRef@@@@AAEXH@Z
// FUNCTION: SHH 0x10fd1b10 ?MoveToNewBuffer@?$TArray@PAUTBoneAnimPackageRef@@@@AAEXXZ
// FUNCTION: SHH 0x10fd1bc0 ?SetAllocLength@?$TArray@PAUTBoneAnimPackageRef@@@@QAEXH@Z
// FUNCTION: SHH 0x10fd1d70 ?Allocate@?$TArray@PAUTBoneAnimPackageRef@@@@CAPAPAUTBoneAnimPackageRef@@H@Z
// FUNCTION: SHH 0x10fd1dc0 ?Erase@?$TArray@PAUTBoneAnimPackageRef@@@@QAEXPAPAUTBoneAnimPackageRef@@0@Z
// FUNCTION: SHH 0x10fd1ea0 ??0?$TArray@PAUTBoneAnimRef@@@@QAE@XZ
// FUNCTION: SHH 0x10fd1f20 ?OnHeapSwitch@?$TArray@PAUTBoneAnimRef@@@@UAEXXZ
// FUNCTION: SHH 0x10fd1f60 ?OnHeapReset@?$TArray@PAUTBoneAnimRef@@@@UAEXXZ
// FUNCTION: SHH 0x10fd2020 ??_E?$TArray@PAUTBoneAnimRef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fd2060 ??1?$TArray@PAUTBoneAnimRef@@@@UAE@XZ
// FUNCTION: SHH 0x10fd2150 ??0?$TArray@PAUTBoneAnimPackageRef@@@@QAE@XZ
// FUNCTION: SHH 0x10fd21d0 ?OnHeapSwitch@?$TArray@PAUTBoneAnimPackageRef@@@@UAEXXZ
// FUNCTION: SHH 0x10fd2210 ?OnHeapReset@?$TArray@PAUTBoneAnimPackageRef@@@@UAEXXZ
// FUNCTION: SHH 0x10fd22d0 ??_G?$TArray@PAUTBoneAnimPackageRef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fd2310 ??1?$TArray@PAUTBoneAnimPackageRef@@@@UAE@XZ

template void TArray<TBoneAnimPackageRef*>::Clear();
template int TArray<TBoneAnimPackageRef*>::Add(TBoneAnimPackageRef* const&);
template void TArray<TBoneAnimPackageRef*>::Expand(int);
template void TArray<TBoneAnimPackageRef*>::MoveToNewBuffer();
template void TArray<TBoneAnimPackageRef*>::SetAllocLength(int);
template TBoneAnimPackageRef** TArray<TBoneAnimPackageRef*>::Allocate(int);
template void TArray<TBoneAnimPackageRef*>::Erase(TBoneAnimPackageRef**, TBoneAnimPackageRef**);
template TArray<TBoneAnimRef*>::TArray();
template void TArray<TBoneAnimRef*>::OnHeapSwitch();
template void TArray<TBoneAnimRef*>::OnHeapReset();
template TArray<TBoneAnimRef*>::~TArray();
template TArray<TBoneAnimPackageRef*>::TArray();
template void TArray<TBoneAnimPackageRef*>::OnHeapSwitch();
template void TArray<TBoneAnimPackageRef*>::OnHeapReset();
template TArray<TBoneAnimPackageRef*>::~TArray();
