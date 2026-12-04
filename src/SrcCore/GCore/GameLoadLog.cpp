#include "StdDynArray.hpp"
#include "GameLoadLog.h"
// FUNCTION: SHH 0x101ed5d0 ?Clear@?$TArray@I@@QAEXXZ

template void TArray<unsigned int>::Clear();
#include "StdColor.h"
#include "StdStringTable.h"

// GLOBAL: SHH 0x118e3734
bool TGameLoadLog::m_enabled;




































void TGameLoadLog::Clear() // FUNCTION: SHH 0x101ec4c0
{
	if (m_stringTable) m_stringTable->Reset();

	m_nString = 0;
}

void TGameLoadLog::Custom(void (*callback)(float, float, void*), void* pData, bool treatAsTemporary, bool updateRender) // FUNCTION: SHH 0x101ec4f0
{
	if (!m_enabled)
		return;
	if (!callback)
		return;

	if (m_overwriteLatestMessage)
		m_nString--;

	if (m_nString == 24)
	{
		m_nString--;
		for (int i = 0; i < m_nString; i++)
		{
			m_dColors[i] = m_dColors[i + 1];
			m_dString[i] = m_dString[i + 1];
			m_dType[i] = m_dType[i + 1];
		}
	}

	m_dColors[m_nString] = TRGB(0.0f, 0.0f, 0.0f);
	m_dType[m_nString] = CustomDraw;
	m_dCustomDrawCallbacks[m_nString] = callback;
	m_dCustomDrawCallbackArg[m_nString] = pData;
	m_dString[m_nString] = 0;
	m_nString++;
	m_overwriteLatestMessage = treatAsTemporary;
	if (updateRender)
		Render();
}








































void TGameLoadLog::SetEnabled(bool enable) // FUNCTION: SHH 0x101ec860
{
	m_enabled = enable;
}


// FUNCTION: SHH 0x101ecd50 ?Reset@TStrTable@@QAEXXZ
