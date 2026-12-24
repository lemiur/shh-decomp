#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include "GameLoadLog.h"
// FUNCTION: SHH 0x101ed5d0 ?Clear@?$TArray@I@@QAEXXZ


#include "Slayer\standard\STdStringTable.h"
#include "Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "VisualHints/RndVisualHint.h"
#include "System/RndDisplayManager.h"
#include <exception>
// include: c:\slayer\PC
// GLOBAL: SHH 0x118e3734
bool TGameLoadLog::m_enabled = true;












void (*TGameLoadLog::m_dCustomDrawCallbacks[24])(float, float, void*);
unsigned short TGameLoadLog::m_dString[24];
TGameLoadLog::EMsgType TGameLoadLog::m_dType[24];
void* TGameLoadLog::m_dCustomDrawCallbackArg[24];
bool TGameLoadLog::m_overwriteLatestMessage = false;
TStrTable* TGameLoadLog::m_stringTable = 0;
int TGameLoadLog::m_nString = 0;
TRGB TGameLoadLog::s_white(255.0f, 255.0f, 255.0f);
TRGB TGameLoadLog::m_dColors[24];
TTrivialMemoryPool* TGameLoadLog::m_persistentMemPool = 0; // GLOBAL: SHH 0x11a90e5c












// Removes all lines. The screen changes only when the log is drawn the next time.
void TGameLoadLog::Clear() // FUNCTION: SHH 0x101ec4c0
{
	if (m_stringTable) m_stringTable->Reset();

	m_nString = 0;
}
// Adds a line drawn by callback(x, y, pData). Once the log scrolls, the line no longer has its own callback.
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

// Adds a line, and drops the oldest of 24 if full. A temporary line is replaced by the next message.
void TGameLoadLog::Message(const char* string, bool treatAsTemporary, bool updateRender, TRGB color) // FUNCTION: SHH 0x101ec670
{
	if (!m_enabled)
		return;

	if (!m_stringTable)
	{
		m_stringTable = new TStrTable(0x10000, 0x100);
		m_stringTable->SetManagedFlags(TStdContainerManaged::MANAGED_Ignore);
	}
	unsigned short idx = m_stringTable->Insert(string, false);

	if (m_nString > 0 && m_overwriteLatestMessage)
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

	m_dColors[m_nString] = color;
	m_dType[m_nString] = String;
	m_dCustomDrawCallbacks[m_nString] = NULL;
	m_dString[m_nString] = idx;
	m_nString++;
	m_overwriteLatestMessage = treatAsTemporary;
	if (updateRender)
		Render();
}

// Turns the loading log on or off. While it is off, new messages are dropped and nothing is drawn. Lines that
// are already there are kept.
void TGameLoadLog::SetEnabled(bool enable) // FUNCTION: SHH 0x101ec860
{
	m_enabled = enable;
}
// Draws the lines of the loading log and presents the frame at once. Does nothing while the log is off.
void TGameLoadLog::Render() // FUNCTION: SHH 0x101ec870
{
	if (!m_enabled)
		return;

	TRndVisualHintManager::BeginFrame();

	const char* dString[24];
	TRGB prevColor = s_white;
	int nBatch = 0;
	int nLine = 0;
	int yDelta = 16;

	if (m_nString > 0)
		prevColor = m_dColors[0];

	for (int i = 0; i < m_nString; i++)
	{
		switch (m_dType[i])
		{
		case String:
			if (m_dColors[i] != prevColor)
			{
				TRndFont::DrawASCIIStringList(80.0f, static_cast<float>(nLine * yDelta + 80), yDelta, dString, nBatch, TColor(prevColor), 0.5f, 0.5f, -1, -1);
				nLine += nBatch;
				nBatch = 0;
			}
			dString[nBatch] = (*m_stringTable)[m_dString[i]];
			nBatch++;
			prevColor = m_dColors[i];
			break;

		case CustomDraw:
			if (m_dCustomDrawCallbacks[i])
				m_dCustomDrawCallbacks[i](80.0f, static_cast<float>(nLine * yDelta + 80), m_dCustomDrawCallbackArg[i]);
			nLine++;
			break;
		}
	}

	if (nBatch != 0)
	{
		TRndFont::DrawASCIIStringList(80.0f, static_cast<float>(nLine * yDelta + 80), yDelta, dString, nBatch, TColor(prevColor), 0.5f, 0.5f, -1, -1);
	}

	TRndDisplayManager::Present();
	TRndVisualHintManager::EndFrame();
}


// FUNCTION: SHH 0x101ecd50 ?Reset@TStrTable@@QAEXXZ
// FUNCTION: SHH 0x101ece40 ??0TStrTable@@QAE@HH@Z
// FUNCTION: SHH 0x101ecf10 ?SetManagedFlags@TStrTable@@UAEXG@Z
// FUNCTION: SHH 0x101ecf70 ?OnHeapSwitch@TStrTable@@UAEXXZ
// FUNCTION: SHH 0x101ed000 ?OnHeapReset@TStrTable@@UAEXXZ
// FUNCTION: SHH 0x101ed0b0 ??_GTStrTable@@UAEPAXI@Z
// FUNCTION: SHH 0x101ed0f0 ??1TStrTable@@UAE@XZ
// FUNCTION: SHH 0x101ed1b0 ?Insert@TStrTable@@QAEGPBD_N@Z
// FUNCTION: SHH 0x101ed240 ?InsertRawString@TStrTable@@IAEGPBD_N@Z
// FUNCTION: SHH 0x101ed3d0 ?Find@TStrTable@@QBE_NPBDAAG@Z
// FUNCTION: SHH 0x101ed490 ?Resize@TStrTable@@IAEXXZ
