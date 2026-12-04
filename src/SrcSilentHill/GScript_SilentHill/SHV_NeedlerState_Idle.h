#ifndef SHV_NEEDLERSTATE_IDLE_H
#define SHV_NEEDLERSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_needler_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_needler_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "needler_idle", 1, score)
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

			if (!c.Nav_HandleCeilingTransition())
			{
				if (!c.Player_Controlled())
				{
					c.UpdateNeedlerFacing();
					if (c.bIsNDLDoingTurn)
						return;
				}
				else if (c.Idle_SelectTurnSequence(sTargetSequence))
				{
					iStartFrame = 15;
					iBlendFrames = 15;
				}

				if (!c.IsCurSequence(sTargetSequence))
					c.Blend(sTargetSequence, iStartFrame, 5, false);
			}

			c.Nav_UpdateRotation();
		}
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
		if (!(c.Health_GetPoints() > 0.0f) && !c.bIsDeathStateAllowed && c.bIsUsingCeilingNav)
			c.Blend(sq_idx_NDL_Ceil_Release, 0, 10, false);
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		c.Nav_HandleCeilingTransition();
	}
};

#endif
