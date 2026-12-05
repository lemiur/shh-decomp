#ifndef SHV_ALEXSTATE_LOOKAT_H
#define SHV_ALEXSTATE_LOOKAT_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_lookat : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 5,
	};

	TScriptState_lookat(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "lookat", 1, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.bLookAtCameraOn = true;
		c.nav_State = IDLING;
		c.Flashlight_SetTargetToLookAt();
		c.Flashlight_EnableParticleFogHighlighting(false, 0.5f);
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.bLookAtCameraOn = false;
		c.Flashlight_SetSourceAndTargetToDefault();
		c.Flashlight_EnableParticleFogHighlighting(true, 0.3f);
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(c.sIdle, 0, 10, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.bIdleOnly)
			return false;
		if (c.bUseSepulCam)
			return false;
		if (c.Hud_IsCombatWheelActive())
			return false;
		if (c.IsSqCat(TBitField<96>(_sqcat_reaction, _sqcat_grabreact), 0))
			return false;
		if (c.bLookAtCameraOn)
		{
			if (c.gbCommand_WasOn(68, 0, 0, 2))
				return false;
			else
				return true;
		}
		else if (c.gbCommand_WasOn(68, 0, 0, 2) && (c.nav_State == IDLING || c.nav_State == WALKING || c.nav_State == RUNNING))
			return true;
		return false;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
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
