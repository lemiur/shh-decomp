#ifndef SHV_SWARMSTATE_DEATH_H
#define SHV_SWARMSTATE_DEATH_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_swarm_death : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 13,
	};

	TScriptState_swarm_death(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "swarm_death", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.Hud_UntriggerTextMessage(TIDStringLiteral("IDS_IMS_REMOVE_SWARM"));
		c.SetAchievement(25);
		c.Swarm_DetachMyself();
		c.Death_Enter();
		c.EnableNormalGravity(true);
		c.nAttachID = -1;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Death_Exit();
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Death_SetAnim();
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return c.bIsDeathStateAllowed && !(c.Health_GetPoints() > 0.0f);
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
		c.Swarm_Death_UpdateState();
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		c.Swarm_Death_UpdateState();
	}
};

#endif
