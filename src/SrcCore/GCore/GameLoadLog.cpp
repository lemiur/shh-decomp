#include "StdDynArray.hpp"
#include "GameLoadLog.h"
// FUNCTION: SHH 0x101ed5d0 ?Clear@?$TArray@I@@QAEXXZ

template void TArray<unsigned int>::Clear();
#include "StdColor.h"
#include "StdStringTable.h"

// GLOBAL: SHH 0x118e3734
bool TGameLoadLog::m_enabled;




































void TGameLoadLog::Clear() // STUB: SHH 0x101ec4c0 // Retail reserves a 0x14-byte frame that no recorded statement accounts for; the frame is open.
{
	if (m_stringTable) m_stringTable->Reset();

	m_nString = 0;
}








































































void TGameLoadLog::SetEnabled(bool enable) // FUNCTION: SHH 0x101ec860
{
	m_enabled = enable;
}


