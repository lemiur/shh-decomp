#include "../../../Slayer/Tools/HavokTools/GNavMesh/nm_types.h"
#include "StdDynArray.hpp"
#include "IInteractiveMesh.h"
#include "StdRTTI.h"

struct TNMFaceLocater;
struct TNMEdge;

// FUNCTION: SHH 0x10332930 ??0?$TArray@UTNMFaceLocater@@@@QAE@XZ
// FUNCTION: SHH 0x103329b0 ??1?$TArray@UTNMFaceLocater@@@@UAE@XZ
// FUNCTION: SHH 0x10332ac0 ?Clear@?$TArray@UTNMFaceLocater@@@@QAEXXZ
// FUNCTION: SHH 0x10332b60 ?Reset@?$TArray@UTNMFaceLocater@@@@QAEXXZ
// FUNCTION: SHH 0x10332c30 ?OnHeapSwitch@?$TArray@UTNMFaceLocater@@@@UAEXXZ
// FUNCTION: SHH 0x10332c70 ?OnHeapReset@?$TArray@UTNMFaceLocater@@@@UAEXXZ
// FUNCTION: SHH 0x10332d50 ?Add@?$TArray@UTNMFaceLocater@@@@QAEHABUTNMFaceLocater@@@Z
// FUNCTION: SHH 0x10332ea0 ??1?$TArray@PAUTNMEdge@@@@UAE@XZ
// FUNCTION: SHH 0x10332f90 ?Clear@?$TArray@PAUTNMEdge@@@@QAEXXZ
// FUNCTION: SHH 0x10333010 ?OnHeapSwitch@?$TArray@PAUTNMEdge@@@@UAEXXZ
// FUNCTION: SHH 0x10333050 ?OnHeapReset@?$TArray@PAUTNMEdge@@@@UAEXXZ
// FUNCTION: SHH 0x10333110 ?Add@?$TArray@PAUTNMEdge@@@@QAEHABQAUTNMEdge@@@Z
// FUNCTION: SHH 0x10333270 ?Contains@?$TArray@PAUTNMEdge@@@@QBE_NABQAUTNMEdge@@@Z
// FUNCTION: SHH 0x10333340 ??_E?$TArray@UTNMFaceLocater@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10333380 ??_E?$TArray@PAUTNMEdge@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103333c0 ?At@?$TArray@UTNMFaceLocater@@@@QAEAAUTNMFaceLocater@@H@Z
// FUNCTION: SHH 0x103334b0 ?Expand@?$TArray@UTNMFaceLocater@@@@AAEXH@Z
// FUNCTION: SHH 0x10333550 ?MoveToNewBuffer@?$TArray@UTNMFaceLocater@@@@AAEXXZ
// FUNCTION: SHH 0x10333620 ?Expand@?$TArray@PAUTNMEdge@@@@AAEXH@Z
// FUNCTION: SHH 0x103336c0 ?MoveToNewBuffer@?$TArray@PAUTNMEdge@@@@AAEXXZ
// FUNCTION: SHH 0x10333770 ?SetAllocLength@?$TArray@UTNMFaceLocater@@@@QAEXH@Z
// FUNCTION: SHH 0x10333990 ?Allocate@?$TArray@UTNMFaceLocater@@@@CAPAUTNMFaceLocater@@H@Z
// FUNCTION: SHH 0x103339e0 ?SetAllocLength@?$TArray@PAUTNMEdge@@@@QAEXH@Z
// FUNCTION: SHH 0x10333b90 ?Allocate@?$TArray@PAUTNMEdge@@@@CAPAPAUTNMEdge@@H@Z
// FUNCTION: SHH 0x10333be0 ?Erase@?$TArray@UTNMFaceLocater@@@@QAEXPAUTNMFaceLocater@@0@Z
// FUNCTION: SHH 0x10333ce0 ?Erase@?$TArray@PAUTNMEdge@@@@QAEXPAPAUTNMEdge@@0@Z

template TArray<TNMFaceLocater>::TArray();
template TArray<TNMFaceLocater>::~TArray();
template void TArray<TNMFaceLocater>::Clear();
template void TArray<TNMFaceLocater>::Reset();
template void TArray<TNMFaceLocater>::OnHeapSwitch();
template void TArray<TNMFaceLocater>::OnHeapReset();
template int TArray<TNMFaceLocater>::Add(TNMFaceLocater const&);
template TArray<TNMEdge*>::~TArray();
template void TArray<TNMEdge*>::Clear();
template void TArray<TNMEdge*>::OnHeapSwitch();
template void TArray<TNMEdge*>::OnHeapReset();
template int TArray<TNMEdge*>::Add(TNMEdge* const&);
template bool TArray<TNMEdge*>::Contains(TNMEdge* const&)const ;
template TNMFaceLocater& TArray<TNMFaceLocater>::At(int);
template void TArray<TNMFaceLocater>::Expand(int);
template void TArray<TNMFaceLocater>::MoveToNewBuffer();
template void TArray<TNMEdge*>::Expand(int);
template void TArray<TNMEdge*>::MoveToNewBuffer();
template void TArray<TNMFaceLocater>::SetAllocLength(int);
template TNMFaceLocater* TArray<TNMFaceLocater>::Allocate(int);
template void TArray<TNMEdge*>::SetAllocLength(int);
template TNMEdge** TArray<TNMEdge*>::Allocate(int);
template void TArray<TNMFaceLocater>::Erase(TNMFaceLocater*, TNMFaceLocater*);
template void TArray<TNMEdge*>::Erase(TNMEdge**, TNMEdge**);

// FUNCTION: SHH 0x103332d0 ??$rtti_cast@UIInteractiveMesh@@@@YAPAUIInteractiveMesh@@PAUTRTTI@@@Z
template IInteractiveMesh* rtti_cast<IInteractiveMesh>(TRTTI*);
