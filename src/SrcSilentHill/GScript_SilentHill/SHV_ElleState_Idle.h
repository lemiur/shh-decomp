#ifndef SHV_ELLESTATE_IDLE_H
#define SHV_ELLESTATE_IDLE_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_elle_idle : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 0,
	};

	TScriptState_elle_idle(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "elle_idle", 1, score)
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
		c.bIdle_FirstTime = true;
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
	}

	virtual void SetAnim()
	{
		T& c = *this->m_character;
		c.Blend(c.sIdle, 0, 30, false);
	}

	virtual bool ScoreControl()
	{
		T& c = *this->m_character;
		return true;
	}

	virtual void ExecuteNavigation(float elapsed);

	virtual void ExecuteMoves(float elapsed)
	{
		T& c = *this->m_character;
	}

	virtual void DuringCommitted(float elapsed)
	{
		T& c = *this->m_character;
	}
};

template <class T>
void TScriptState_elle_idle<T>::ExecuteNavigation(float elapsed)
{
	T& c = *this->m_character;
	if (!c.Dialogue_IsActive())
	{
		short sTargetSequence = c.sIdle;
		const bool bUseFollowGoal = (c.AI_GetDestinationHint() == 0);
		int iTweenFrames = 20;

		{
			float rTurnAngle = 0.0f;
			float rThrowScale = 1.0f;
			bool bAllowTurnAnim = true;
			bool bTurnRight = false;
			bool bTurnLeft;

			if (bUseFollowGoal)
			{
				rTurnAngle = MAbs(c.replicatedControls.ctrlCameraAngle);
				rThrowScale = c.replicatedControls.ctrlCameraSpeed / c.Run_Stick_Max;
				bAllowTurnAnim = (c.replicatedControls.ctrlCameraSpeed > 0.21f && MAbs(c.replicatedControls.ctrlCameraX) > 0.05);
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

			const bool bSelectTurnSequence = (bAllowTurnAnim && (bTurnLeft || bTurnRight)) ? true : false;
			if (bSelectTurnSequence)
			{
				sTargetSequence = bTurnLeft ? c.sTurnL : c.sTurnR;
				iTweenFrames = 8;
			}

			c.Anim_Translate((c.IsCurSequence(c.sTurnL_Precision) || c.IsCurSequence(c.sTurnR_Precision) || c.IsCurSequence(c.sTurnL_Stalk) || c.IsCurSequence(c.sTurnR_Stalk) || c.IsCurSequence(c.sTurnL_Hurt) || c.IsCurSequence(c.sTurnR_Hurt) || c.IsCurSequence(c.sTurnL_Wade) || c.IsCurSequence(c.sTurnR_Wade) || c.IsCurSequence(c.sTurnL) || c.IsCurSequence(c.sTurnR)) ? true : false, false, true);
		}

		{
			float rCtrlX = c.replicatedControls.ctrlX;
			float rCtrlZ = c.replicatedControls.ctrlZ;
			float rCtrlSpeed = c.replicatedControls.ctrlSpeed;
			if (bUseFollowGoal)
			{
				rCtrlX = c.replicatedControls.ctrlCameraX;
				rCtrlZ = 0.0f;
				rCtrlSpeed = (c.replicatedControls.ctrlCameraSpeed <= 0.1f) ? 0.0f : c.replicatedControls.ctrlCameraSpeed;
			}
			TVector vIntendedFacing = c.grCharFacingDir(0);
			if (rCtrlX != 0.0f || rCtrlZ != 0.0f)
			{
				if (true)
					vIntendedFacing = c.grCtrlFacingDir_CharRel(rCtrlX, rCtrlZ);
				else
					vIntendedFacing = c.grCtrlFacingDir_CamRel(rCtrlX, rCtrlZ);
			}
			c.SetIntendedFacingDir(vIntendedFacing);
			const float rAbsAngleDelta = (rCtrlX == 0.0f && rCtrlZ == 0.0f) ? 0.0f : MAbs(c.grFacingAngle(c.IntendedFacingDir()));
			if (rAbsAngleDelta != 0.0f)
				c.SetTurnScale((rAbsAngleDelta / 180.0f) * rCtrlSpeed);
			else
			{
				c.SetTurnScale(0.0f);
				c.ResetIntendedFacingDir();
			}
			if (c.IsCurSequence(c.sTurnL) || c.IsCurSequence(c.sTurnR))
			{
				const float rAnimSpeed = ((c.Turn_AnimSpeed_Max - c.Turn_AnimSpeed_Min) * c.GetTurnScale()) * 2.0f + c.Turn_AnimSpeed_Min;
				c.Anim_SetSpeed(rAnimSpeed, 0);
			}
			c.SetTurnSpeed((c.Idle_TurnSpeed_Max - c.Idle_TurnSpeed_Min) * c.GetTurnScale() / 10.0 + c.Idle_TurnSpeed_Min);
			if (rAbsAngleDelta != 0.0f)
				c.Rotate_TowardsFacing(c.IntendedFacingDir(), c.GetTurnSpeed(), false, false);
		}

		if (!c.IsCurSequence(sTargetSequence))
			c.Blend(sTargetSequence, 0, iTweenFrames, false);
		else
			c.tTimeInIdle++;
	}
}

#endif
