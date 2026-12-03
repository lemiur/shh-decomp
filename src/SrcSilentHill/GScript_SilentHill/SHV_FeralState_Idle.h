#ifndef SHV_FERALSTATE_IDLE_H
#define SHV_FERALSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_feral_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_feral_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "feral_idle", 1, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.DisableHeadTracking();
		c.nav_State = IDLING;
		c.TurnStartFrame = 0;
		c.TurnBlendFrames = 10;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(sq_idx_Feral_Idle, 0, 15, true);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return true;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		// STUB: 2510-byte Feral idle navigation not yet reconstructed
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
	}
};

#endif
