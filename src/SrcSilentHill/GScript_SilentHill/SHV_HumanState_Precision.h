#ifndef SHV_HUMANSTATE_PRECISION_H
#define SHV_HUMANSTATE_PRECISION_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_precision : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 6,
	};

	TScriptState_precision(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "precision", 0x10000000, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.nav_State = PRECISION;
		c.IntendedBlendRatio = 0.0f;
		c.PrecisionMode = 1;
		c.Nav_Reset();
		c.Ranged_Reset();
		c.IV.Precision_Enter();
		c.DisableHeadTracking();
		c.TwoHandWeaponIK_Enable(true);
		c.CancelHoming(0);
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
		{
			c.Flashlight_EnableParticleFogHighlighting(false, 0.5f);
			if (c.Item_Is1HRangedInHand())
				c.AddBoundToWorld(c.precisionGunBound);
			else
				c.AddBoundToWorld(c.precisionRifleBound);
			c.Target_FindProspects();
			c.Target_FindCharacterProspects();
		}
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.Nav_Reset();
		c.IV.Precision_Exit();
		c.PrecisionMode = 0;
		if (c.IsLayeredSequencePlaying(1, true, -1))
			c.StopLayeredSequence(1, 10);
		c.TwoHandWeaponIK_Enable(false);
		c.EnableHeadTracking();
		c.Flashlight_SetSourceAndTargetToDefault();
		if (c.Player_Controlled() && c.GetID() == c.GetPlayerID())
		{
			c.Flashlight_EnableParticleFogHighlighting(true, 0.3f);
			c.RemoveBoundFromWorld(c.precisionGunBound);
			c.RemoveBoundFromWorld(c.precisionRifleBound);
		}
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(sq_idx_Pistol_Aim_OmniNav, 0, 10, false);
	}

	virtual bool ScoreControl();

	virtual void ExecuteNavigation(float elapsed);

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
		if (c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0))
			c.SwitchState(0, false);
	}
};

#endif
