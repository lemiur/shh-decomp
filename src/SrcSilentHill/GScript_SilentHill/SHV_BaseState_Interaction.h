#ifndef SHV_BASESTATE_INTERACTION_H
#define SHV_BASESTATE_INTERACTION_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_interaction : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 10,
	};

	TScriptState_interaction(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "interaction", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
		c.Phys_ScaleMyGravity(0.0f);
		c.Phys_EnableEnvironCollisions(false);
		c.Phys_SetWorldCollision(false, true);
		c.CurSequence_SetCategory(_sqcat_interaction, true, -1);
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		if (c.Phys_GetGravityScale() == 0.0f)
			c.Phys_ScaleMyGravity(1.0f);
		c.Phys_RestoreCollisions();
		c.IMS_ClearIMS();
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return false;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		if (c.Phys_GetGravityScale() == 0.0f)
			c.Phys_ScaleMyGravity(0.0f);
		if (!c.IsSqCat(_sqcat_interaction, -1))
			c.CurSequence_SetCategory(_sqcat_interaction, true, -1);
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		if (c.Phys_GetGravityScale() == 0.0f)
			c.Phys_ScaleMyGravity(0.0f);
		if (!c.IsSqCat(_sqcat_interaction, -1))
			c.CurSequence_SetCategory(_sqcat_interaction, true, -1);
	}
};

#endif
