#ifndef SHV_SMOGSTATE_IDLE_H
#define SHV_SMOGSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_smog_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_smog_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "smog_idle", 1, score)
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
		c.sIdle = c.Nav_GetRandom_Idle(true);
		c.Blend(c.sIdle, 0, 40, true);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return true;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		// The script generator wraps the state body in its own block (Slayer_d.pdb block +0x20).
		{
			short sTargetSequence = c.sIdle;
			int iBlendFrames = 10;
			if (c.Idle_SelectTurnSequence(sTargetSequence))
			{
				c.Nav_UpdateRotation();
			}
			else if (!c.IsCurSequence(c.sIdle))
			{
				c.sIdle = c.Nav_GetRandom_Idle(true);
				iBlendFrames = 40;
			}
			if (!c.IsCurSequence(sTargetSequence))
			{
				c.Blend(sTargetSequence, 0, iBlendFrames, true);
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
	}
};

#endif
