#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "ICharacter.h"
#include "ICharacterPhysics.h"
// FUNCTION: SHH 0x10583d80 ?At@?$TArray@U?$TArray@H@@@@QAEAAU?$TArray@H@@H@Z
// FUNCTION: SHH 0x10583e70 ?Add@?$TArray@U?$TArray@H@@@@QAEHABU?$TArray@H@@@Z
// FUNCTION: SHH 0x10584030 ?Expand@?$TArray@U?$TArray@H@@@@AAEXH@Z
// FUNCTION: SHH 0x105840d0 ?MoveToNewBuffer@?$TArray@U?$TArray@H@@@@AAEXXZ
// FUNCTION: SHH 0x10584150 ?SetAllocLength@?$TArray@U?$TArray@H@@@@QAEXH@Z
// FUNCTION: SHH 0x105842b0 ?Allocate@?$TArray@U?$TArray@H@@@@CAPAU?$TArray@H@@H@Z
// FUNCTION: SHH 0x10584300 ??$UninitializedCopy@PAU?$TArray@H@@PAU1@@opt@@YAXPAU?$TArray@H@@00@Z
// FUNCTION: SHH 0x105843c0 ?Erase@?$TArray@U?$TArray@H@@@@QAEXPAU?$TArray@H@@0@Z
// FUNCTION: SHH 0x105844e0 ??$Move@PAU?$TArray@H@@PAU1@@opt@@YAXPAU?$TArray@H@@00@Z

template TArray<int>& TArray<TArray<int> >::At(int);
template int TArray<TArray<int> >::Add(TArray<int> const&);
template void TArray<TArray<int> >::Expand(int);
template void TArray<TArray<int> >::MoveToNewBuffer();
template void TArray<TArray<int> >::SetAllocLength(int);
template TArray<int>* TArray<TArray<int> >::Allocate(int);
template void opt::UninitializedCopy<TArray<int>*, TArray<int>*>(TArray<int>*, TArray<int>*, TArray<int>*);
template void TArray<TArray<int> >::Erase(TArray<int>*, TArray<int>*);
template void opt::Move<TArray<int>*, TArray<int>*>(TArray<int>*, TArray<int>*, TArray<int>*);

// FUNCTION: SHH 0x10583c20 ?Remove@?$TArray@UTDelayedScript@@@@QAE_NH@Z
template bool TArray<TDelayedScript>::Remove(int);
// FUNCTION: SHH 0x10583c90 ?At@?$TArray@UTDelayedScript@@@@QAEAAUTDelayedScript@@H@Z
template TDelayedScript& TArray<TDelayedScript>::At(int);

bool ICharacter::CharRequiresFixedTick() // FUNCTION: SHH 0x1057f800
{
	if (m_pPhysicsControl && m_pPhysicsControl->RequiresFixedTick())
		return true;
	return false;
}

bool ICharacter::IsGrowingBoundActive() // FUNCTION: SHH 0x1057fff0
{
	return m_growingBound > -1 && m_growingBoundSet > -1;
}
