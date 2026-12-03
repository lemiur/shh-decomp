#ifndef AISTATESEQUENCE_H
#define AISTATESEQUENCE_H

#include "AIStateBase.h"
#include "StdDynArray.h"

struct TAI;

struct TAIStateSequence : public TAIStateBase
{
	typedef TAIStateBase Parent;
	TAIStateSequence();
	virtual ~TAIStateSequence();
	virtual bool Initialize(TAI* pAI);
	virtual void Uninitialize();
	virtual void Update();
	virtual TAIStateBase* Clone();
	void AddSequenceTask(const char* sequenceName, float fTweenTime, unsigned int nSkip, bool bDetectComplete);
	void AddSequenceTask(short seqIndex, float fTweenTime, unsigned int nSkip, bool bDetectComplete);
	bool IsCommitted();
protected:
	bool StartSequenceTask(unsigned int iTask);
	void InsureSequenceRunning(short seqIndex, float fTweenTime, unsigned int nSkip);
public:
	struct TStateSequenceTask
	{
		TStateSequenceTask() : m_bExternalComplete(false) {}
		short m_seqIndex; /* +0x000 */
		float m_fTweenTime; /* +0x004 */
		unsigned int m_nSkip; /* +0x008 */
		bool m_bAutoDetect; /* +0x00C */
		bool m_bExternalComplete; /* +0x00D */
	}; // sizeof 0x10
protected:
	TArray<TAIStateSequence::TStateSequenceTask> m_dTasks; /* +0x020 */
	int m_iCurrentTask; /* +0x040 */
	bool m_bModeLegacy; /* +0x044 */
	short m_currentSeqIndex; /* +0x046 */
}; // sizeof 0x48

#endif
