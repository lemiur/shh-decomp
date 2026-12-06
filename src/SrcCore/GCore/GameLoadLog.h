#ifndef GAMELOADLOG_H
#define GAMELOADLOG_H

#include "StdColor.h"
struct TStrTable;
struct TTrivialMemoryPool;

struct TGameLoadLog {
	enum EMsgType
	{
		String = 0,
		CustomDraw = 1,
	}; // sizeof 0x4
	typedef void (*CustomDrawCallback)(float, float, void*);
	static void Clear(); // gameloadlog.cpp:47
	static void Message(const char* string, bool treatAsTemporary = false, bool updateRender = true, TRGB color = s_white); // gameloadlog.cpp:88
	static void Custom(void (*callback)(float, float, void*), void* pData, bool treatAsTemporary, bool updateRender); // gameloadlog.cpp:55
	static void SetEnabled(bool enable); // gameloadlog.cpp:126
	static void Render(); // gameloadlog.cpp:130
	static bool m_enabled;
protected:
	static TRGB s_white;
	static bool m_overwriteLatestMessage;
	static TStrTable* m_stringTable;
	static TTrivialMemoryPool* m_persistentMemPool;
	static unsigned short m_dString[24];
	static TRGB m_dColors[24];
	static TGameLoadLog::EMsgType m_dType[24];
	static void (*m_dCustomDrawCallbacks[24])(float, float, void*);
	static void* m_dCustomDrawCallbackArg[24];
	static int m_nString;
}; // sizeof 0x1

#endif
