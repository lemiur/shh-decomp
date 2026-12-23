#ifndef GAMELINK_H
#define GAMELINK_H

#include "../../Standard/StdAssert.h"
#include "../../Standard/StdTimer.h"

enum
{
	GAME_LINK_NORMAL,
	GAME_LINK_SYSTEM
};

const unsigned int GAME_NAME_LENGTH = 32;
// One module in a list: its name, the function to call and the timer group in which it is measured.
struct TGameLink
{
	char m_name[GAME_NAME_LENGTH];
	void (*m_callback)(float&, unsigned int&);
	unsigned int m_type;
	TGameLink* m_next;
	TGameLink* m_prev;
	TTimer* m_cachedTimer;
	ETimerGroup m_timerGroup;

	TGameLink()
	{
		m_name[0] = 0;
		m_callback = 0;
		m_prev = 0;
		m_next = 0;
		m_cachedTimer = 0;
	}

	void Set(char* name, void (*callback)(float&, unsigned int&), unsigned int type);
	unsigned int GetType() { return m_type; }
};










// Sets the name, callback and type of the module. The name must be shorter than 32 characters.
inline void TGameLink::Set(char* name, void (*callback)(float&, unsigned int&), unsigned int type) // FUNCTION: SHH 0x10f69060
{
	unsigned int length = StrLen(name);

	ASSERTMSG(length<GAME_NAME_LENGTH, TString("Module names need to be less than %d!!!\n", GAME_NAME_LENGTH));

	StrCpy(m_name, name);

	m_type = type;
	m_callback = callback;
}
// An ordered list of named modules for starting, stopping or updating the game; Exec() calls them all.
struct TGameLinkManager
{
private:
	TGameLink* m_head;
	TGameLink* m_tail;

	TGameLink* Find(char* name)
	{
		TGameLink* link = m_head;
		while (link)
		{
			if (!StrICmp(name, link->m_name))
				return link;
			link = link->m_next;
		}
		return 0;
	}

public:
	TGameLinkManager() { m_tail = 0; m_head = 0; }
	~TGameLinkManager();
	bool Add(char* name, void (*callback)(float&, unsigned int&), unsigned int type, const char* pTimerName, ETimerGroup group);
	bool Insert(char* name, void (*callback)(float&, unsigned int&), char* insertto_name, bool insertBefore, unsigned int type);
	void Remove(char* name);
	void Exec(float& elapse, unsigned int& flags);
	void Modify(char* name, void (*callback)(float&, unsigned int&));
};

#endif
