#ifndef SHV_ASPHYXIASTATE_NAV_H
#define SHV_ASPHYXIASTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_asphyxia_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_asphyxia_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "asphyxia_navigation", 0x10000000, score)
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
		if (c.giCommand_On(7, 0) > 0)
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f))
				c.Blend(sq_idx_Asph_WalkB_Forced, 0, 10, false);
			else
				c.Blend(sq_idx_Asph_WalkF_Forced, 0, 10, false);
		}
		else
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f))
				c.Blend(sq_idx_Asph_WalkB, 0, 10, false);
			else
				c.Blend(sq_idx_Asph_WalkF, 0, 10, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
			|| (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f));
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		if (c.giCommand_On(7, 0) > 0)
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f))
			{
				if (c.CurSequence_GetIndex() != sq_idx_Asph_WalkB)
					c.Blend(sq_idx_Asph_WalkB_Forced, 0, 10, false);
			}
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
			{
				if (c.CurSequence_GetIndex() != sq_idx_Asph_WalkF)
					c.Blend(sq_idx_Asph_WalkF_Forced, 0, 10, false);
			}
		}
		else
		{
			if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f))
			{
				if (c.CurSequence_GetIndex() != sq_idx_Asph_WalkB)
					c.Blend(sq_idx_Asph_WalkB, 0, 10, false);
			}
			else if (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f))
			{
				if (c.CurSequence_GetIndex() != sq_idx_Asph_WalkF)
					c.Blend(sq_idx_Asph_WalkF, 0, 10, false);
			}
		}
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		if (c.AI_GetTargetCharClass() == -1 || c.Target_Dead(-1) || c.AI_IsDisabled())
			c.SwitchState(0, true);
	}
};

#endif
