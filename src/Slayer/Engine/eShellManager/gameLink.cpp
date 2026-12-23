#include "gamelink.h"
#include "../../Standard/StdMem_Track.h"













// Appends a named module to the list, which Exec() calls in order. A null callback reserves the place until
// Modify() fills it in. pTimerName creates a timer in the group, but Exec() measures the module under its own
// name. Always returns true.
bool TGameLinkManager::Add(char* name, void (*callback)(float&, unsigned int&), unsigned int type, const char* pTimerName, ETimerGroup group) // FUNCTION: SHH 0x10f689b0
{
	TGameLink* link = new TGameLink;

	link->Set(name, callback, type);
	if (pTimerName)
		link->m_cachedTimer = TTimerManager::CacheTimer(group, pTimerName);
	link->m_timerGroup = group;



	if (!m_tail)
	{
		m_tail = link;
		m_head = link;
	}
	else
	{
		m_tail->m_next = link;
		link->m_prev = m_tail;
		m_tail = link;
	}
	return true;
}
bool TGameLinkManager::Insert(char* name, void (*callback)(float&, unsigned int&), char* insertto_name, bool insertBefore, unsigned int type) // FUNCTION: SHH 0x10f68aa0
{
	TGameLink* anchor = Find(insertto_name);

	if (!anchor)
		return false;
	TGameLink* link = new TGameLink;

	link->Set(name, callback, type);

	if (insertBefore)
	{
		if (anchor == m_head)
		{
			link->m_next = m_head;
			m_head->m_prev = link;
			m_head = link;
		}
		else
		{
			TGameLink* prev = anchor->m_prev;
			anchor->m_prev = link;
			prev->m_next = link;
			link->m_next = anchor;
			link->m_prev = prev;
		}
	}
	else
	{

		if (anchor == m_tail)
		{
			m_tail->m_next = link;
			link->m_prev = m_tail;
			m_tail = link;
		}
		else
		{
			TGameLink* next = anchor->m_next;
			anchor->m_next = link;
			link->m_prev = anchor;
			link->m_next = next;
			next->m_prev = link;
		}
	}


	return true;
}

// Takes a module out of the list, without freeing it. System modules cannot be removed.
void TGameLinkManager::Remove(char* name) // FUNCTION: SHH 0x10f68c30
{
	TGameLink* link = Find(name);

	if (link)
	{
		if (link->GetType() == GAME_LINK_SYSTEM)
		{

			ASSERTMSG(0, "Can not remove system component!!!\n");
		}
		else
		{
			TGameLink* prev = link->m_prev;
			TGameLink* next = link->m_next;

			if (prev) prev->m_next = next;
			if (next) next->m_prev = prev;

			if (m_head == link) m_head = next;
			if (m_tail == link) m_tail = prev;
		}
	}
}
// Calls all modules of the list in order and measures the time that each one takes.
void TGameLinkManager::Exec(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f68d80
{
	TGameLink* link = m_head;

	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_SYSTEM);
	TTimerManager::PushTimer(__FILE__, __LINE__, "SystemManagers");
	while (link)
	{
		if (link->m_callback)
		{
			TTimerManager::PushGroup(__FILE__, __LINE__, link->m_timerGroup);

			if (link->m_cachedTimer)
			{
				TTimerManager::PushTimer(__FILE__, __LINE__, link->m_name);

				link->m_callback(elapse, flags);
				TTimerManager::PopTimer(__FILE__, __LINE__);
			}
	// statement
			else
			{
				TTimerManager::PushTimer(__FILE__, __LINE__, link->m_name);

				link->m_callback(elapse, flags);
				TTimerManager::PopTimer(__FILE__, __LINE__);
			}
			TTimerManager::PopGroup(link->m_timerGroup);
		}

		link = link->m_next;
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_SYSTEM);
}

// Replaces the callback of a module. An unknown name is ignored.
void TGameLinkManager::Modify(char* name, void (*callback)(float&, unsigned int&)) // FUNCTION: SHH 0x10f68eb0
{
	TGameLink* link = Find(name);

	if (link)
	{
		link->m_callback = callback;
	}
}
