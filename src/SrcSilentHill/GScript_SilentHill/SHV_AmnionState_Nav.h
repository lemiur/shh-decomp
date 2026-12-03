#ifndef SHV_AMNIONSTATE_NAV_H
#define SHV_AMNIONSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_amnion_nav : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_amnion_nav(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "amnion_nav", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 180.0f))
				c.Blend(c.sIdle_ToStalkB, 0, 10, false);
			else
				c.Blend(c.sIdle_ToStalk, 0, 10, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 180.0f))
			|| (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 180.0f));
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 180.0f))
			{
				if (!c.IsCurSequence(c.sIdle_ToStalkB))
					c.Blend(c.sOmni_NavB, 0, 10, false);
			}
			else
			{
				if (!c.IsCurSequence(c.sIdle_ToStalk))
					c.Blend(c.sOmni_NavF, 0, 10, false);
			}
			c.turnSpeed = 150.0f;
			if (c.IsCurSequence(c.sIdle) || c.IsCurSequence(c.sIdle_ToStalk))
			{
				c.turnSpeed = 10.0f;
				int tick = c.Anim_GetTick(0);
				if (tick > 25)
					c.turnSpeed = 50.0f;
			}
			TVector dir;
			if (!c.AI_GetFacingDirWorld(dir, 0))
				c.AI_GetFacingToTarget(dir);
			c.Rotate_TowardsFacing(dir, c.turnSpeed, false, false);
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
