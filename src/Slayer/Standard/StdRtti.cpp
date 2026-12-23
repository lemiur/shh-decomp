// StdRtti.cpp -- compare the PC engine's type identifiers.
// flags: /O2 /Ob2
#include "StdRtti.h"
#include "StdMem_Helper.h"
#include <exception>































































TTypeInfoPrim::TTypeInfoPrim() // FUNCTION: SHH 0x10cacb00
	: unk0(0), unk4(0), m_nID(0)
{
}

TTypeInfoPrim::TTypeInfoPrim(const TTypeInfoPrim& aTypeInfo) // FUNCTION: SHH 0x10cacb10
	: unk0(aTypeInfo.unk0), unk4(aTypeInfo.unk4), m_nID(aTypeInfo.m_nID)
{
}

TTypeInfoPrim::TTypeInfoPrim(const char* name, unsigned int length, unsigned char* nID) // FUNCTION: SHH 0x10cacb30
	: unk0(name), unk4(length), m_nID(nID)
{
}
bool TTypeInfoPrim::operator==(const TTypeInfoPrim& aTypeInfo) const // FUNCTION: SHH 0x10cacb50
{
	bool bEqual = false;
	if (m_nID && aTypeInfo.m_nID == m_nID)
	{
		bEqual = true;
	}
	else if (aTypeInfo.unk4 == unk4)
	{
		if (aTypeInfo.unk0)
		{
			if (unk0 && StrCmp(aTypeInfo.unk0, unk0) == 0)
			{
				bEqual = true;
			}
		}
		else if (!unk0)
		{
			bEqual = true;
		}
	}
	return bEqual;
}

bool TTypeInfoPrim::operator!=(const TTypeInfoPrim& aTypeInfo) const // FUNCTION: SHH 0x10cacbb0
{
	return !(*this == aTypeInfo);
}

bool TTypeInfoPrim::operator<(const TTypeInfoPrim& aTypeInfo) const // FUNCTION: SHH 0x10cacc10
{
	int diff = unk0 - aTypeInfo.unk0;
	return diff < 0 || (diff == 0 && m_nID - aTypeInfo.m_nID < 0);
}
