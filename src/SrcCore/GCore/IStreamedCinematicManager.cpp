#include "StdDynArray.hpp"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/StdGlobal/StdCinematics.h"
#include "StdSequenceOptimizers.hpp"

struct TGMMesh;
struct TFileDependency;

// FUNCTION: SHH 0x107737d0 ?Clear@?$TArray@PAUTGMMesh@@@@QAEXXZ
template void TArray<TGMMesh*>::Clear();
// FUNCTION: SHH 0x10773f80 ??0?$TArray@UTFileDependency@@@@QAE@XZ
template TArray<TFileDependency>::TArray();
// FUNCTION: SHH 0x10774000 ??1?$TArray@UTFileDependency@@@@UAE@XZ
template TArray<TFileDependency>::~TArray();
// FUNCTION: SHH 0x10774100 ?OnHeapSwitch@?$TArray@UTFileDependency@@@@UAEXXZ
template void TArray<TFileDependency>::OnHeapSwitch();
// FUNCTION: SHH 0x10774140 ?OnHeapReset@?$TArray@UTFileDependency@@@@UAEXXZ
template void TArray<TFileDependency>::OnHeapReset();
// FUNCTION: SHH 0x10774ba0 ?At@?$TArray@PAUTGMMesh@@@@QAEAAPAUTGMMesh@@H@Z
template TGMMesh*& TArray<TGMMesh*>::At(int);
// FUNCTION: SHH 0x10775370 ?At@?$TArray@UTFileDependency@@@@QAEAAUTFileDependency@@H@Z
template TFileDependency& TArray<TFileDependency>::At(int);
// FUNCTION: SHH 0x10775460 ??$Destroy@PAUTFileDependency@@@opt@@YAXPAUTFileDependency@@0@Z
template void opt::Destroy<TFileDependency*>(TFileDependency*, TFileDependency*);
// FUNCTION: SHH 0x107767e0 ??0?$TArray@PAUTGMMesh@@@@QAE@XZ
template TArray<TGMMesh*>::TArray();
// FUNCTION: SHH 0x10776860 ?OnHeapSwitch@?$TArray@PAUTGMMesh@@@@UAEXXZ
template void TArray<TGMMesh*>::OnHeapSwitch();
// FUNCTION: SHH 0x107768a0 ?OnHeapReset@?$TArray@PAUTGMMesh@@@@UAEXXZ
template void TArray<TGMMesh*>::OnHeapReset();
// FUNCTION: SHH 0x107769a0 ??1?$TArray@PAUTGMMesh@@@@UAE@XZ
template TArray<TGMMesh*>::~TArray();
// FUNCTION: SHH 0x10774490 ??_E?$TArray@UTFileDependency@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10776960 ??_E?$TArray@PAUTGMMesh@@@@UAEPAXI@Z
