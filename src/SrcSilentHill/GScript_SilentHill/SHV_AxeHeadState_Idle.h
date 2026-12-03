#ifndef SHV_AXEHEADSTATE_IDLE_H
#define SHV_AXEHEADSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_axehead_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_axehead_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "axehead_idle", 1, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.nav_State = IDLING;
		c.DisableHeadTracking();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(c.sIdle, 0, 15, true);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return true;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			short sTargetSequence = c.sIdle;
			int iStartFrame = 0;
			int iBlendFrames = 30;
			c.Idle_SelectTurnSequence(sTargetSequence);
			c.Nav_UpdateRotation();
			if (!c.IsCurSequence(sTargetSequence))
				c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
		}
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
