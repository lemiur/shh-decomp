#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"

struct IPatrolNode;

// FUNCTION: SHH 0x106d2020 ??0?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAE@XZ
template TArray<IInstancePtr<IPatrolNode> >::TArray();
// FUNCTION: SHH 0x106d20a0 ??1?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAE@XZ
template TArray<IInstancePtr<IPatrolNode> >::~TArray();
// FUNCTION: SHH 0x106d21d0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPatrolNode> >::OnHeapSwitch();
// FUNCTION: SHH 0x106d2210 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPatrolNode> >::OnHeapReset();
// FUNCTION: SHH 0x106d2520 ?Erase@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@QAEXPAU?$IInstancePtr@UIPatrolNode@@@@0@Z
template void TArray<IInstancePtr<IPatrolNode> >::Erase(IInstancePtr<IPatrolNode>*, IInstancePtr<IPatrolNode>*);
// FUNCTION: SHH 0x106d2640 ?Allocate@?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@CAPAU?$IInstancePtr@UIPatrolNode@@@@H@Z
template IInstancePtr<IPatrolNode>* TArray<IInstancePtr<IPatrolNode> >::Allocate(int);
// FUNCTION: SHH 0x106d2310 ??_E?$TArray@U?$IInstancePtr@UIPatrolNode@@@@@@UAEPAXI@Z

#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"
struct IPatrolNode;
