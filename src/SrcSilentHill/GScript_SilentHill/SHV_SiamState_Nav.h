#ifndef SHV_SIAMSTATE_NAV_H
#define SHV_SIAMSTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../../Slayer/Standard/StdMathTrig.h"

template <class T>
struct TScriptState_siam_nav : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_siam_nav(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "siam_nav", 4, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.tSiamChargingTime = 0;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.tSiamChargingTime = 0;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		{
			short sTargetSequence = c.sOmni_Walk;
			int iStartFrame = 71;
			int iBlendFrames = 10;
			c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
		}
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		{
			float fDegsToFacing = 0.0f;
			TVector vRetreatDir;
			vRetreatDir = c.Siam_GetRetreatDir();
			TVector vMovementDir;
			c.AI_GetMovementDirection(vMovementDir);
			TVector vToTarget;
			c.AI_GetFacingToTarget(vToTarget);
			if (c.bRetreatingToResetArmor)
				fDegsToFacing = MAbs(c.AI_GetAngleToFacing(vRetreatDir));
			if (c.AI_GetBrain().Get_NavStatus() == NAV_Set)
				fDegsToFacing = MAbs(c.AI_GetAngleToFacing(vMovementDir));
			else if (c.AI_GetTargetCharClass() != -1)
				fDegsToFacing = MAbs(c.AI_GetAngleToFacing(vToTarget));
			else
				return false;
			if (c.bIsSiamDoingTurn || (!c.bRetreatingToResetArmor && MAbs(fDegsToFacing) >= 45.0f))
				return false;
			if (!c.Player_Controlled())
			{
				if (!c.bRetreatingToResetArmor)
				{
				}
				else
				{
					if (c.rDegToRetreatFacing >= 25.0f)
						return false;
				}
			}
			return !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min);
		}
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			short sTargetSequence = c.sOmni_Walk;
			int iStartFrame = 71;
			int iBlendFrames = 10;
			if (c.Target_DistanceBeyond(200.0f, -1) || c.bRetreatingToResetArmor)
			{
				sTargetSequence = c.sOmni_Run;
				iStartFrame = 20;
				iBlendFrames = 12;
				if (c.IsCurSequence(c.sOmni_Run) && c.tSiamChargingTime >= 70 && !c.bRetreatingToResetArmor && c.AI_GetBrain().Get_NavStatus() != NAV_Set)
					c.CurSequence_SetCategory(_sqcat_fullycommitted, true, -1);
			}
			if (!c.IsCurSequence(c.sIdle_ToStalk) && !c.IsCurSequence(c.sOmni_Run))
				c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
			if (c.Player_Controlled())
			{
				c.PlayerSiamFacingUpdate();
			}
			else
			{
				c.turnSpeed = 200.0f;
				if (!c.bRetreatingToResetArmor)
				{
					TVector vIntendedFacing;
					if (c.AI_GetBrain().Get_NavStatus() == NAV_Set)
					{
						c.AI_GetMovementDirection(vIntendedFacing);
						c.Rotate_TowardsFacing(vIntendedFacing, c.turnSpeed, false, false);
					}
					else if (c.AI_GetTargetCharClass() != -1)
					{
						c.AI_GetFacingToTarget(vIntendedFacing);
						c.Rotate_TowardsFacing(vIntendedFacing, c.turnSpeed, false, false);
					}
				}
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
