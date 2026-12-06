#ifndef SHV_FERALSTATE_IDLE_H
#define SHV_FERALSTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"
#include "AutoGenCharSeq.h"

template <class T>
struct TScriptState_feral_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_feral_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "feral_idle", 1, score)
	{
	}

	virtual void Init()
	{
		T& c = *this->m_character;
	}

	virtual void Enter()
	{
		T& c = *this->m_character;
		c.DisableHeadTracking();
		c.nav_State = IDLING;
		c.TurnStartFrame = 0;
		c.TurnBlendFrames = 10;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(sq_idx_Feral_Idle, 0, 15, true);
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
			short sTargetSequence = sq_idx_Feral_Idle;
			bool bDelayTrans = false;
			bool bStayInTurn = false;
			float rTurnAngle = 0.0f;
			float rThrowScale = 1.0f;
			bool bAllowTurnAnim = true;
			bool bTurnLeft = false;
			bool bTurnRight = false;

			if (c.Player_Controlled() && !c.IsCameraLocked() && !c.IsLDCamera())
			{
				rTurnAngle = MAbs(c.replicatedControls.ctrlCameraAngle);
				rThrowScale = c.replicatedControls.ctrlCameraSpeed / c.Run_Stick_Max;
				bAllowTurnAnim = (c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min && rTurnAngle > 20.0 && rTurnAngle <= 160.0);
				bTurnLeft = (STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, -90.0f, 180.0f));
				bTurnRight = (STICK_IS_ACTIVE(c, false) && c.Control_DetermineStickInput(false, 90.0f, 180.0f));
			}
			else
			{
				rTurnAngle = MAbs(c.replicatedControls.ctrlAngle);
				rThrowScale = c.replicatedControls.ctrlSpeed / c.Run_Stick_Max;
				bAllowTurnAnim = !(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 90.0f));
				bTurnLeft = (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 180.0f));
				bTurnRight = (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 180.0f));
			}

			TVector VNavDirection;
			VNavDirection = c.AI_GetBrain().Get_MoveDir();
			if (VNavDirection.IsZero())
				c.AI_GetFacingDirWorld(VNavDirection, 0);
			float fDegsToFacing = 0.0f;
			if (VNavDirection.IsNonZero())
				fDegsToFacing = c.AI_GetAngleToFacing(VNavDirection);

			if (fDegsToFacing >= 70.0 && fDegsToFacing <= 130.0)
			{
				sTargetSequence = sq_idx_Feral_TurnR;
			}
			else if (fDegsToFacing >= 131.0 && fDegsToFacing <= 180.0)
			{
				sTargetSequence = sq_idx_Feral_TurnR_180_Nav;
				c.Turn_AnimSpeed_Min = 0.4f;
				c.Turn_AnimSpeed_Max = 0.4f;
			}
			else if (fDegsToFacing <= -70.0 && fDegsToFacing >= -130.0)
			{
				sTargetSequence = sq_idx_Feral_TurnL;
			}
			else if (fDegsToFacing <= -131.0 && fDegsToFacing >= -180.0)
			{
				sTargetSequence = sq_idx_Feral_TurnL_180_Nav;
				c.Turn_AnimSpeed_Min = 0.4f;
				c.Turn_AnimSpeed_Max = 0.4f;
			}

			const bool bTranslate = c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0);
			c.Anim_Translate(bTranslate, false, true);
			c.Nav_UpdateRotation();

			if (!c.IsCurSequence(sTargetSequence) && !bDelayTrans && !bStayInTurn)
				c.Blend(sTargetSequence, c.TurnStartFrame, c.TurnBlendFrames, false);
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
