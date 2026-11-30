#include "StdDynArray.hpp"

struct TSplineCR;

// FUNCTION: SHH 0x10eccb90 ?Reset@?$TArray@PAUTSplineCR@@@@QAEXXZ
template void TArray<TSplineCR*>::Reset();
// FUNCTION: SHH 0x10ed3d70 ??0?$TArray@PAUTSplineCR@@@@QAE@ABU0@@Z
template TArray<TSplineCR*>::TArray(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed7be0 ??$Add@PBQAUTSplineCR@@@?$TArray@PAUTSplineCR@@@@QAEXPBQAUTSplineCR@@0@Z
template void TArray<TSplineCR*>::Add<TSplineCR* const*>(TSplineCR* const*, TSplineCR* const*);

#include "StdDynArray.hpp"
struct TSplineCR;
