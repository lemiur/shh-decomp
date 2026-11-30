#include "StdDynArray.hpp"

struct NavDbg_Primitive;
struct NavDbg_Group;

// FUNCTION: SHH 0x10e17f20 ?Reset@?$TArray@PAUNavDbg_Primitive@@@@QAEXXZ
// FUNCTION: SHH 0x10e17fd0 ?At@?$TArray@PAUNavDbg_Primitive@@@@QAEAAPAUNavDbg_Primitive@@H@Z
// FUNCTION: SHH 0x10e180c0 ?At@?$TArray@PAUNavDbg_Group@@@@QAEAAPAUNavDbg_Group@@H@Z

template void TArray<NavDbg_Primitive*>::Reset();
template NavDbg_Primitive*& TArray<NavDbg_Primitive*>::At(int);
template NavDbg_Group*& TArray<NavDbg_Group*>::At(int);
