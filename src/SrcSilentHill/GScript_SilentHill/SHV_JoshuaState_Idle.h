#ifndef SHV_JOSHUASTATE_IDLE_H
#define SHV_JOSHUASTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_joshua_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_joshua_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "joshua_idle", 1, score)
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
		c.Blend(c.sIdle, 0, 15, true);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return true;
	}

	virtual void ExecuteNavigation(float elapsed)
	{
		T& c = *this->m_character;
		{
			short sTargetSequence = c.sIdle;
			int iStartFrame = 0;
			int iBlendFrames = 10;
			bool bStayInTurn = false;
			float rTurnAngle = 0.0f;
			float rThrowScale = 1.0f;
			bool bAllowTurnAnim = true;
			bool bTurnLeft = false;
			bool bTurnRight = false;
			short sTurnL = c.sIdle;
			short sTurnR = c.sIdle;
			const bool bFacingCorrect = MathAbs(c.IntendedFacingDirAngle()) < 15.0;
			const bool bHeadedAway = MathAbs(c.replicatedControls.ctrlAngle) > 135.0;
			rTurnAngle = MathAbs(c.replicatedControls.ctrlAngle);
			rThrowScale = c.replicatedControls.ctrlSpeed / c.Run_Stick_Max;
			bAllowTurnAnim = !(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
			bTurnLeft = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 180.0f);
			bTurnRight = STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 180.0f);
			if (bAllowTurnAnim && (bTurnLeft || bTurnRight))
			{
				bStayInTurn = c.bInTurn;
				if (bFacingCorrect)
				{
					c.Rotate_TowardsFacing(c.IntendedFacingDir(), c.GetTurnSpeed(), false, false);
				}
				else if (bHeadedAway)
				{
					sTurnL = c.sTurnL180;
					sTurnR = c.sTurnR180;
				}
				else
				{
					sTurnL = c.sTurnL;
					sTurnR = c.sTurnR;
				}
			}
			sTargetSequence = bTurnLeft ? sTurnL : sTurnR;
			c.Nav_UpdateRotation();
			if (!c.IsCurSequence(sTargetSequence) && !bStayInTurn)
				c.Blend(sTargetSequence, iStartFrame, iBlendFrames, false);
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
