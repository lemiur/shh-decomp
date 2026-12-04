#ifndef AIDIALOGMGR_H
#define AIDIALOGMGR_H

#include "StdMem_Helper.h"
#include <string.h>

struct TAI;

struct TAIDialogMgr
{
	TAIDialogMgr();
	~TAIDialogMgr();
	bool Initialize(TAI* pAI);
	void QueueDialogRequest(const char* dialogName, float fDelay);
	bool Update();

protected:
	unsigned int FindEmptySlot();

	struct TDialogRequest
	{
		bool m_bActive;
		char m_dialogName[64];
		float m_fPlayAt;
		float m_fQueuedAt;

		TDialogRequest() : m_bActive(false) {}
		void Set(const char* dialogName, float fDelay, float fQueuedAt)
		{
			m_bActive = true;
			m_fPlayAt = fQueuedAt + fDelay;
			m_fQueuedAt = fQueuedAt;
			memset(m_dialogName, 0, sizeof(m_dialogName));
			StrCpy(m_dialogName, dialogName);
		}
		void UnSet() { m_bActive = false; }
		float GetPlayTime() { return m_fPlayAt; }
	};

	TDialogRequest m_dDialogQueue[4];
	unsigned int m_iEmptySlot;
	TAI* m_pAI;
};

#endif
