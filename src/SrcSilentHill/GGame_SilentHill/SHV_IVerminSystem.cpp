#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdSequenceOptimizers.hpp"

struct TSplineCR;
struct IPointSpline;
struct IBound;

// FUNCTION: SHH 0x10eccb90 ?Reset@?$TArray@PAUTSplineCR@@@@QAEXXZ
template void TArray<TSplineCR*>::Reset();
// FUNCTION: SHH 0x10ed3d70 ??0?$TArray@PAUTSplineCR@@@@QAE@ABU0@@Z
template TArray<TSplineCR*>::TArray(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed7be0 ??$Add@PBQAUTSplineCR@@@?$TArray@PAUTSplineCR@@@@QAEXPBQAUTSplineCR@@0@Z
template void TArray<TSplineCR*>::Add<TSplineCR* const*>(TSplineCR* const*, TSplineCR* const*);


// FUNCTION: SHH 0x10ecd2f0 ??0?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAE@XZ
template TArray<IInstancePtr<IPointSpline> >::TArray();
// FUNCTION: SHH 0x10ecd370 ??1?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAE@XZ
template TArray<IInstancePtr<IPointSpline> >::~TArray();
// FUNCTION: SHH 0x10ecd4a0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::OnHeapSwitch();
// FUNCTION: SHH 0x10ecd4e0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::OnHeapReset();
// FUNCTION: SHH 0x10ecd5e0 ?Remove@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAE_NH@Z
template bool TArray<IInstancePtr<IPointSpline> >::Remove(int);
// FUNCTION: SHH 0x10ecd650 ??0?$TArray@U?$IInstancePtr@UIBound@@@@@@QAE@XZ
template TArray<IInstancePtr<IBound> >::TArray();
// FUNCTION: SHH 0x10ecd6d0 ??1?$TArray@U?$IInstancePtr@UIBound@@@@@@UAE@XZ
template TArray<IInstancePtr<IBound> >::~TArray();
// FUNCTION: SHH 0x10ecd800 ?Clear@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXXZ
template void TArray<IInstancePtr<IBound> >::Clear();
// FUNCTION: SHH 0x10ecd8c0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IBound> >::OnHeapSwitch();
// FUNCTION: SHH 0x10ecd900 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IBound> >::OnHeapReset();
// FUNCTION: SHH 0x10ecfe40 ?At@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEAAU?$IInstancePtr@UIPointSpline@@@@H@Z
template IInstancePtr<IPointSpline>& TArray<IInstancePtr<IPointSpline> >::At(int);
// FUNCTION: SHH 0x10ecff30 ?Erase@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXPAU?$IInstancePtr@UIPointSpline@@@@0@Z
template void TArray<IInstancePtr<IPointSpline> >::Erase(IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*);
// FUNCTION: SHH 0x10ed0050 ?At@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEAAU?$IInstancePtr@UIBound@@@@H@Z
template IInstancePtr<IBound>& TArray<IInstancePtr<IBound> >::At(int);
// FUNCTION: SHH 0x10ed0140 ?Expand@?$TArray@U?$IInstancePtr@UIBound@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IBound> >::Expand(int);
// FUNCTION: SHH 0x10ed02c0 ??1?$IInstancePtr@UIBound@@@@QAE@XZ
template IInstancePtr<IBound>::~IInstancePtr();
// FUNCTION: SHH 0x10ed4760 ?Allocate@?$TArray@U?$IInstancePtr@UIBound@@@@@@CAPAU?$IInstancePtr@UIBound@@@@H@Z
template IInstancePtr<IBound>* TArray<IInstancePtr<IBound> >::Allocate(int);
// FUNCTION: SHH 0x10ed6ce0 ??0?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IPointSpline> >::TArray(TArray<IInstancePtr<IPointSpline> > const&);
// FUNCTION: SHH 0x10ed6db0 ?Reset@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::Reset();
// FUNCTION: SHH 0x10ed70d0 ??1?$IInstancePtr@UIPointSpline@@@@QAE@XZ
template IInstancePtr<IPointSpline>::~IInstancePtr();
// FUNCTION: SHH 0x10ed70e0 ??0?$TArray@U?$IInstancePtr@UIBound@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IBound> >::TArray(TArray<IInstancePtr<IBound> > const&);
// FUNCTION: SHH 0x10ed71b0 ?Reset@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXXZ
template void TArray<IInstancePtr<IBound> >::Reset();
// FUNCTION: SHH 0x10ed7330 ?Erase@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXPAU?$IInstancePtr@UIBound@@@@0@Z
template void TArray<IInstancePtr<IBound> >::Erase(IInstancePtr<IBound>*, IInstancePtr<IBound>*);
// FUNCTION: SHH 0x10ed8400 ?Expand@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IPointSpline> >::Expand(int);
// FUNCTION: SHH 0x10ed8580 ??$Add@PBU?$IInstancePtr@UIPointSpline@@@@@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXPBU?$IInstancePtr@UIPointSpline@@@@0@Z
template void TArray<IInstancePtr<IPointSpline> >::Add<IInstancePtr<IPointSpline> const*>(IInstancePtr<IPointSpline> const*, IInstancePtr<IPointSpline> const*);
// FUNCTION: SHH 0x10ed85c0 ??$Add@PBU?$IInstancePtr@UIBound@@@@@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXPBU?$IInstancePtr@UIBound@@@@0@Z
template void TArray<IInstancePtr<IBound> >::Add<IInstancePtr<IBound> const*>(IInstancePtr<IBound> const*, IInstancePtr<IBound> const*);
// FUNCTION: SHH 0x10ed9240 ?Allocate@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@CAPAU?$IInstancePtr@UIPointSpline@@@@H@Z
template IInstancePtr<IPointSpline>* TArray<IInstancePtr<IPointSpline> >::Allocate(int);
// FUNCTION: SHH 0x10ecf940 ??_E?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ecf980 ??_E?$TArray@U?$IInstancePtr@UIBound@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ed58d0 ?Add@?$TArray@PAUTSplineCR@@@@QAEXABU1@@Z
template void TArray<TSplineCR*>::Add(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed6ea0 ?Add@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IPointSpline> >::Add(TArray<IInstancePtr<IPointSpline> > const&);
// FUNCTION: SHH 0x10ed72a0 ?Add@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IBound> >::Add(TArray<IInstancePtr<IBound> > const&);
// FUNCTION: SHH 0x10ed3e40 ??4?$TArray@PAUTSplineCR@@@@QAEAAU0@ABU0@@Z
template TArray<TSplineCR*>& TArray<TSplineCR*>::operator=(TArray<TSplineCR*> const&);
// FUNCTION: SHH 0x10ed43d0 ??4?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IPointSpline> >& TArray<IInstancePtr<IPointSpline> >::operator=(TArray<IInstancePtr<IPointSpline> > const&);
// FUNCTION: SHH 0x10ed44b0 ??4?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IBound> >& TArray<IInstancePtr<IBound> >::operator=(TArray<IInstancePtr<IBound> > const&);

// FUNCTION: SHH 0x10ecda00 ?Add@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEHABU?$IInstancePtr@UIBound@@@@@Z
template int TArray<IInstancePtr<IBound> >::Add(IInstancePtr<IBound> const&);
// FUNCTION: SHH 0x10ed01e0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIBound@@@@@@AAEXXZ
template void TArray<IInstancePtr<IBound> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed4590 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIBound@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IBound> >::SetAllocLength(int);
// FUNCTION: SHH 0x10ed6f30 ?Add@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEHABU?$IInstancePtr@UIPointSpline@@@@@Z
template int TArray<IInstancePtr<IPointSpline> >::Add(IInstancePtr<IPointSpline> const&);
// FUNCTION: SHH 0x10ed7450 ??$Move@PAU?$IInstancePtr@UIBound@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIBound@@@@00@Z
template void opt::Move<IInstancePtr<IBound>*, IInstancePtr<IBound>*>(IInstancePtr<IBound>*, IInstancePtr<IBound>*, IInstancePtr<IBound>*);
// FUNCTION: SHH 0x10ed84a0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@AAEXXZ
template void TArray<IInstancePtr<IPointSpline> >::MoveToNewBuffer();
// FUNCTION: SHH 0x10ed9070 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIPointSpline@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IPointSpline> >::SetAllocLength(int);
// FUNCTION: SHH 0x10ed9290 ??$Move@PAU?$IInstancePtr@UIPointSpline@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIPointSpline@@@@00@Z
template void opt::Move<IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*>(IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*, IInstancePtr<IPointSpline>*);
