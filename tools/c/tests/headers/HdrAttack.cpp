// Compile check: TMap is only forward-declared (two type parameters).
struct TGenericTable { int stub; };
template <class T> struct TArray { T* pData; };
#include "TAttackTable.gen.h"
