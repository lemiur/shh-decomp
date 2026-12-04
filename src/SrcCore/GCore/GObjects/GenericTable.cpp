#include "GenericTable.h"
#include "StdDynArray.h"








bool TGenericTable::ReadDamage(TArray<char const *>& dList, short& damage, short& damageTicks, short& damageAttacker, short& damageAttackerTicks, TString& error) // STUB: SHH 0x107032d0 // Needs the damage field parser and error branches.
{
	// Needs the damage field parser and error branches.
	return false;
































































}

const char* TGenericTable::GetName() const // FUNCTION: SHH 0x10703660
{
	return *pLockInfo->lockName;
}
