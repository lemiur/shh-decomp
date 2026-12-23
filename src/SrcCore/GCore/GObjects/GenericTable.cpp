#include "GenericTable.h"
#include "StdDynArray.hpp"
#include "StdString.h"
#include <exception>






bool TGenericTable::ReadDamage(TArray<char const *>& dList, short& damage, short& damageTicks, short& damageAttacker, short& damageAttackerTicks, TString& error) // FUNCTION: SHH 0x107032d0
{
	if (dList.Length() > 0)
	{
		const char* pReadString = dList.At(0);
		int nItems = TOpCharArray::GetDelimited_Count(dList[0], ")(");
		if (nItems > 0)
		{
			char buffer[256];

			TOpCharArray::GetDelimited_Value(buffer, pReadString, ")(", 256);

			if (!TOpCharArray::IsInt(buffer))
			{
				error = TString("Number expected for defender damage but instead got %s", buffer);
				return false;
			}

			damage = AToI(buffer);


			if (nItems > 1)
			{
				TOpCharArray::GetDelimited_Value(buffer, pReadString, ")(", 256);
				if (!TOpCharArray::IsInt(buffer))
				{
					error = TString("Number expected for defender damage ticks but instead got %s", buffer);
					return false;
				}

				damageTicks = AToI(buffer);
			}
		}
	}

	if (dList.Length() > 1)
	{
		const char* pReadString = dList.At(1);
		int nItems = TOpCharArray::GetDelimited_Count(pReadString, ")(");
		if (nItems > 0)
		{
			char buffer[256];

			TOpCharArray::GetDelimited_Value(buffer, pReadString, ")(", 256);

			if (!TOpCharArray::IsInt(buffer))
			{
				error = TString("Number expected for attacker damage but instead got %s", buffer);
				return false;
			}

			damageAttacker = AToI(buffer);


			if (nItems > 1)
			{
				TOpCharArray::GetDelimited_Value(buffer, pReadString, ")(", 256);
				if (!TOpCharArray::IsInt(buffer))
				{
					error = TString("Number expected for attacker damage ticks but instead got %s", buffer);
					return false;
				}

				damageAttackerTicks = AToI(buffer);
			}
		}
	}

	return true;
}

const char* TGenericTable::GetName() const // FUNCTION: SHH 0x10703660
{
	return *pLockInfo->lockName;
}
