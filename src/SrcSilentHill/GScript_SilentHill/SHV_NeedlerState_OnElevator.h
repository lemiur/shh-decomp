#ifndef SHV_NEEDLERSTATE_ONELEVATOR_H
#define SHV_NEEDLERSTATE_ONELEVATOR_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_needler_interaction : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 10,
	};

	TScriptState_needler_interaction(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "needler_interaction", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.Inventory_FadeDown(-1.0f);
		c.Phys_ScaleMyGravity(0.0f);
		c.Phys_TurnOffAllCollisions();
		c.bIsDeathStateAllowed = false;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Inventory_FadeUp(-1.0f);
		if (c.Phys_GetGravityScale() == 0.0f)
			c.Phys_ScaleMyGravity(1.0f);
		c.Phys_RestoreCollisions();
		c.bIsDeathStateAllowed = true;
		c.IMS_ClearIMS();
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return c.bIsUsingElevatorNav;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		c.Phys_ScaleMyGravity(0.0f);
		if (c.IsSqCat(_sqcat_reaction, -1) && !c.IsCurSequence(sq_idx_NDL_R1_Elevator))
			c.Blend(sq_idx_NDL_Elev_Release, 0, 10, false);
	}

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		c.Phys_ScaleMyGravity(0.0f);
		if (c.IsSqCat(_sqcat_reaction, -1) && !c.IsCurSequence(sq_idx_NDL_R1_Elevator))
			c.Blend(sq_idx_NDL_Elev_Release, 0, 10, false);
	}
};

#endif
