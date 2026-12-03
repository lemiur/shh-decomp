// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "AIEnumValues.h"
#include "AIAStarPlanner.h"
#include "Slayer/standard/StdBitField.h"

// FUNCTION: SHH 0x105e0da0 ?IsSet@?$TBitField@$0IA@@@QBE_NI@Z
template bool TBitField<128>::IsSet(unsigned int) const;

// FUNCTION: SHH 0x105e0e20 ??0?$TArray@W4EAIActionType@@@@QAE@XZ
template TArray<EAIActionType>::TArray();
// FUNCTION: SHH 0x105e0ea0 ??1?$TArray@W4EAIActionType@@@@UAE@XZ
template TArray<EAIActionType>::~TArray();
// FUNCTION: SHH 0x105e0fb0 ?Clear@?$TArray@W4EAIActionType@@@@QAEXXZ
template void TArray<EAIActionType>::Clear();
// FUNCTION: SHH 0x105e1050 ?OnHeapSwitch@?$TArray@W4EAIActionType@@@@UAEXXZ
template void TArray<EAIActionType>::OnHeapSwitch();
// FUNCTION: SHH 0x105e1090 ?OnHeapReset@?$TArray@W4EAIActionType@@@@UAEXXZ
template void TArray<EAIActionType>::OnHeapReset();
// FUNCTION: SHH 0x105e1170 ?Add@?$TArray@W4EAIActionType@@@@QAEHABW4EAIActionType@@@Z
template int TArray<EAIActionType>::Add(EAIActionType const&);
// FUNCTION: SHH 0x105e12c0 ?Sort@?$TArray@W4EAIActionType@@@@QAEXP6AHPBW4EAIActionType@@0@Z@Z
template void TArray<EAIActionType>::Sort(int (__cdecl*)(EAIActionType const*, EAIActionType const*));
// FUNCTION: SHH 0x105e15c0 ??0?$TArray@U?$TArray@W4EAIActionType@@@@@@QAE@XZ
template TArray<TArray<EAIActionType> >::TArray();
// FUNCTION: SHH 0x105e1640 ??1?$TArray@U?$TArray@W4EAIActionType@@@@@@UAE@XZ
template TArray<TArray<EAIActionType> >::~TArray();
// FUNCTION: SHH 0x105e1770 ?OnHeapSwitch@?$TArray@U?$TArray@W4EAIActionType@@@@@@UAEXXZ
template void TArray<TArray<EAIActionType> >::OnHeapSwitch();
// FUNCTION: SHH 0x105e17b0 ?OnHeapReset@?$TArray@U?$TArray@W4EAIActionType@@@@@@UAEXXZ
template void TArray<TArray<EAIActionType> >::OnHeapReset();
// FUNCTION: SHH 0x105e18b0 ?SetLength@?$TArray@U?$TArray@W4EAIActionType@@@@@@QAEXHABU?$TArray@W4EAIActionType@@@@@Z
template void TArray<TArray<EAIActionType> >::SetLength(int, TArray<EAIActionType> const&);
// FUNCTION: SHH 0x105e19f0 ??_E?$TArray@W4EAIActionType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105e1a30 ??_G?$TArray@U?$TArray@W4EAIActionType@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105e1a70 ??0?$TArray@W4EAIActionType@@@@QAE@ABU0@@Z
template TArray<EAIActionType>::TArray(TArray<EAIActionType> const&);
// FUNCTION: SHH 0x105e1b40 ?At@?$TArray@W4EAIActionType@@@@QAEAAW4EAIActionType@@H@Z
template EAIActionType& TArray<EAIActionType>::At(int);
// FUNCTION: SHH 0x105e1c30 ?Sort@?$TArray@W4EAIActionType@@@@QAEXHHP6AHPBW4EAIActionType@@0@Z@Z
template void TArray<EAIActionType>::Sort(int, int, int (__cdecl*)(EAIActionType const*, EAIActionType const*));
// FUNCTION: SHH 0x105e1d40 ?Expand@?$TArray@W4EAIActionType@@@@AAEXH@Z
template void TArray<EAIActionType>::Expand(int);
// FUNCTION: SHH 0x105e1de0 ?MoveToNewBuffer@?$TArray@W4EAIActionType@@@@AAEXXZ
template void TArray<EAIActionType>::MoveToNewBuffer();
// FUNCTION: SHH 0x105e1fb0 ?At@?$TArray@U?$TArray@W4EAIActionType@@@@@@QAEAAU?$TArray@W4EAIActionType@@@@H@Z
template TArray<EAIActionType>& TArray<TArray<EAIActionType> >::At(int);
// FUNCTION: SHH 0x105e20a0 ?Erase@?$TArray@U?$TArray@W4EAIActionType@@@@@@QAEXPAU?$TArray@W4EAIActionType@@@@0@Z
template void TArray<TArray<EAIActionType> >::Erase(TArray<EAIActionType>*, TArray<EAIActionType>*);
// FUNCTION: SHH 0x105e21c0 ?Expand@?$TArray@U?$TArray@W4EAIActionType@@@@@@AAEXH@Z
template void TArray<TArray<EAIActionType> >::Expand(int);
// FUNCTION: SHH 0x105e2260 ??4?$TArray@W4EAIActionType@@@@QAEAAU0@ABU0@@Z
template TArray<EAIActionType>& TArray<EAIActionType>::operator=(TArray<EAIActionType> const&);
// FUNCTION: SHH 0x105e2340 ?Add@?$TArray@W4EAIActionType@@@@QAEXABU1@@Z
template void TArray<EAIActionType>::Add(TArray<EAIActionType> const&);
// FUNCTION: SHH 0x105e23d0 ?SetAllocLength@?$TArray@W4EAIActionType@@@@QAEXH@Z
template void TArray<EAIActionType>::SetAllocLength(int);
// FUNCTION: SHH 0x105e25f0 ?Allocate@?$TArray@W4EAIActionType@@@@CAPAW4EAIActionType@@H@Z
template EAIActionType* TArray<EAIActionType>::Allocate(int);
// FUNCTION: SHH 0x105e2640 ?SetAllocLength@?$TArray@U?$TArray@W4EAIActionType@@@@@@QAEXH@Z
template void TArray<TArray<EAIActionType> >::SetAllocLength(int);
// FUNCTION: SHH 0x105e27a0 ?Reset@?$TArray@W4EAIActionType@@@@QAEXXZ
template void TArray<EAIActionType>::Reset();
// FUNCTION: SHH 0x105e2870 ?Erase@?$TArray@W4EAIActionType@@@@QAEXPAW4EAIActionType@@0@Z
template void TArray<EAIActionType>::Erase(EAIActionType*, EAIActionType*);
// FUNCTION: SHH 0x105e2970 ??$Add@PBW4EAIActionType@@@?$TArray@W4EAIActionType@@@@QAEXPBW4EAIActionType@@0@Z
template void TArray<EAIActionType>::Add<EAIActionType const*>(EAIActionType const*, EAIActionType const*);
// FUNCTION: SHH 0x105e29b0 ?Allocate@?$TArray@U?$TArray@W4EAIActionType@@@@@@CAPAU?$TArray@W4EAIActionType@@@@H@Z
template TArray<EAIActionType>* TArray<TArray<EAIActionType> >::Allocate(int);
// FUNCTION: SHH 0x105e2a00 ??$UninitializedCopy@PAU?$TArray@W4EAIActionType@@@@PAU1@@opt@@YAXPAU?$TArray@W4EAIActionType@@@@00@Z
template void opt::UninitializedCopy<TArray<EAIActionType>*, TArray<EAIActionType>*>(TArray<EAIActionType>*, TArray<EAIActionType>*, TArray<EAIActionType>*);
// FUNCTION: SHH 0x105e2ac0 ??$Move@PAU?$TArray@W4EAIActionType@@@@PAU1@@opt@@YAXPAU?$TArray@W4EAIActionType@@@@00@Z
template void opt::Move<TArray<EAIActionType>*, TArray<EAIActionType>*>(TArray<EAIActionType>*, TArray<EAIActionType>*, TArray<EAIActionType>*);

// FUNCTION: SHH 0x105e12f0 ?PreAllocate@?$TSimplePool@UTAIAStarNodePlanner@@@@QAEXH@Z
template void TSimplePool<TAIAStarNodePlanner>::PreAllocate(int);
// FUNCTION: SHH 0x105e1400 ?Alloc@?$TSimplePool@UTAIAStarNodePlanner@@@@QAEPAUTAIAStarNodePlanner@@XZ
template TAIAStarNodePlanner* TSimplePool<TAIAStarNodePlanner>::Alloc();
// FUNCTION: SHH 0x105e14d0 ?Free@?$TSimplePool@UTAIAStarNodePlanner@@@@QAEXPAUTAIAStarNodePlanner@@@Z
template void TSimplePool<TAIAStarNodePlanner>::Free(TAIAStarNodePlanner*);
// FUNCTION: SHH 0x105e1eb0 ?GetMemory@?$TSimplePool@UTAIAStarNodePlanner@@@@AAEPAUSimplePoolNode@1@XZ
template TSimplePool<TAIAStarNodePlanner>::SimplePoolNode* TSimplePool<TAIAStarNodePlanner>::GetMemory();
