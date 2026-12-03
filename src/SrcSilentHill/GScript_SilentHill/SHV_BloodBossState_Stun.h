#ifndef SHV_BLOODBOSSSTATE_STUN_H
#define SHV_BLOODBOSSSTATE_STUN_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_bloodboss_stun : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 11,
	};

	TScriptState_bloodboss_stun(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "bloodboss_stun", 0x100, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		if (c.bIsBiped)
		{
			c.iBiArmBrokeCtrStunEnter = 0;
			for (int i = 4; i < 8; i++)
			{
				if (c.BiBodyPartsBroken[i])
					c.iBiArmBrokeCtrStunEnter++;
			}
			c.RemoveBoundFromWorld(c.m_BiNormCBoundHandle);
			c.AddBoundToWorld(c.m_BiStunnedCBoundHandle);
		}
		else if (!c.bIsBiped)
		{
			if (!c.bQuadStunOnePast)
				c.Health_SetAmount(c.rHealthQuadStunOne);
			else if (!c.bQuadStunTwoPast)
				c.Health_SetAmount(c.rHealthQuadStunTwo);
			else
				c.Health_SetAmount(c.rQuadFinalStunHealth);
			c.RemoveBoundFromWorld(c.m_QuadGroundCBoundHandle);
			c.AddBoundToWorld(c.m_QuadStunnedCBoundHandle);
		}
		c.rStartStunTime = TGO::GetTotalElapsedGameTime();
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.rStartStunTime = 0.0f;
		c.ClearImmunity(0x10000000);
		if (!c.bIsBiped)
		{
			c.RemoveBoundFromWorld(c.m_QuadStunnedCBoundHandle);
			c.AddBoundToWorld(c.m_QuadGroundCBoundHandle);
		}
		else
		{
			c.RemoveBoundFromWorld(c.m_BiStunnedCBoundHandle);
			c.AddBoundToWorld(c.m_BiNormCBoundHandle);
		}
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		if (c.bIsBiped)
		{
			c.Blend(sq_idx_BloodBoss_Bi_TransToStun, 0, 10, false);
		}
		else if (c.bOnCeiling)
		{
			c.Blend(sq_idx_BloodBoss_Quad_CeilingFallToStun, 0, 10, false);
		}
		else if (!c.IsCurSequence(sq_idx_BloodBoss_Quad_Stunned))
		{
			c.Blend(sq_idx_BloodBoss_Quad_TransToStun, 0, 10, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		if (c.bStayStunned)
			return true;
		else
			c.bStunDone = true;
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
		if (c.bIsBiped)
		{
			if (c.IsSqCat(_sqcat_stunned, -1))
			{
				float rGameTime = TGO::GetTotalElapsedGameTime();
				if (rGameTime > c.rStartStunTime + 20.0)
				{
					c.Health_SetAmount((float)(c.rQuadHealthStart + 35.0));
					c.bStayStunned = false;
					char_script_BaseCharacter::bBipedCanPry = false;
					c.Blend(sq_idx_BloodBoss_Bi_TransFromStun, 0, 10, false);
				}
				else
				{
					{
						int iArmCtr = 0;
						for (int i = 4; i < 8; i++)
						{
							if (c.BiBodyPartsBroken[i])
								iArmCtr++;
						}
						if (iArmCtr > c.iBiArmBrokeCtrStunEnter + 1 || (iArmCtr > 3 && c.iBiArmBrokeCtrStunEnter < 4))
						{
							c.Health_SetAmount((float)(c.rQuadHealthStart + 35.0));
							c.bStayStunned = false;
							c.Blend(sq_idx_BloodBoss_Bi_TransFromStun_Two, 0, 10, false);
						}
					}
					int ctr = 0;
					int iNumBrokeNeeded = 8;
					for (int i = 0; i < iNumBrokeNeeded; i++)
					{
						if (c.BiBodyPartsBroken[i])
							ctr++;
					}
					if (ctr > iNumBrokeNeeded - 1)
						char_script_BaseCharacter::bBipedCanPry = true;
				}
			}
		}
		else if (c.IsSqCat(_sqcat_stunned, -1))
		{
			float rGameTime = TGO::GetTotalElapsedGameTime();
			if (rGameTime > c.rStartStunTime + 10.0)
			{
				c.Health_RestorePoints(50.0f);
				c.bStayStunned = false;
				c.Blend(sq_idx_BloodBoss_Quad_TransFromStun, 0, 10, false);
			}
		}
	}
};

#endif
