#ifndef SHV_ELLESTATE_NAV_H
#define SHV_ELLESTATE_NAV_H

#include "../../SrcCore/GScriptCore/Scripting.h"

template <class T>
struct TScriptState_elle_navigation : public scripting::TScriptStateImpl<T>
{
	enum
	{
		score = 1,
	};

	TScriptState_elle_navigation(T* owner)
		: scripting::TScriptStateImpl<T>(owner, "elle_navigation", 0x10000000, score)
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
	}

	virtual void Exit()
	{
		T& c = *this->m_character;
		c.IntendedBlendRatio = 0.0f;
		c.ActualBlendRatio = 0.0f;
		c.Nav_Reset();
	}

	virtual void SetAnim();

	virtual bool ScoreControl();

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
void TScriptState_elle_navigation<T>::SetAnim()
{
	T& c = *this->m_character;
	c.Blend(STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 220.0f) ? c.sOmni_NavF : c.sOmni_NavB, 15, 25, false);
	{
		bool bRunning = c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max || MMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) >= c.Walk_Stick_Max ? true : false;
		c.nav_State = bRunning ? RUNNING : (c.InShallowLiquid() ? SPLASHING : WALKING);
		c.IntendedBlendRatio = bRunning ? 1.0f : 0.0f;
		c.Nav_UpdateStickControl();
	}
}

template <class T>
bool TScriptState_elle_navigation<T>::ScoreControl()
{
	T& c = *this->m_character;
	{
		bool bBumpAllowsNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
		bool bStickNav = !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) && !c.IsSqCat(TBitField<96>(_sqcat_attack, _sqcat_reaction, _sqcat_grab, _sqcat_grabreact, _sqcat_block, _sqcat_counter), 0) && bBumpAllowsNav ? true : false;
		bool bDecelerating = this == c.GetCurrentState() && MMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) != 0.0f ? true : false;
		return bStickNav || bDecelerating;
	}
}












template <class T>
inline void TScriptState_elle_navigation<T>::ExecuteNavigation(float elapsed)
{
	T& c = *this->m_character;
	{
		short targetSeq = (STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 0.0f, 220.0f)) ? c.sOmni_NavF : c.sOmni_NavB;
		int iStartTick = 0;
		int iBlendTicks = 10;
		bool bReadyToSwitch = true;
		const bool bUseFollowGoal = (c.AI_GetDestinationHint() == 0);

		iStartTick = c.Sequence_GetTick(0);
		iBlendTicks = 18;
		const bool bOnLeftFoot = (iStartTick >= 25 && iStartTick <= 35) ? true : false;
		const bool bOnRightFoot = (iStartTick >= 70 && iStartTick <= 80) ? true : false;
		bReadyToSwitch = ((bOnLeftFoot || bOnRightFoot) && !c.tNavSwitchTimer);

		if (!(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) && bReadyToSwitch && !c.IsCurSequence(targetSeq))
		{
			c.tNavSwitchTimer = 30;
			c.Blend(targetSeq, iStartTick, iBlendTicks, false);
		}

		const bool bRunning = (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max || MMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ)) >= c.Walk_Stick_Max) ? true : false;
		c.nav_State = bRunning ? RUNNING : (c.InShallowLiquid() ? SPLASHING : WALKING);
		c.IntendedBlendRatio = bRunning ? 1.0f : 0.0f;

		{
			const bool bBumpAllowNav = c.bBump_DetectionAllowed ? c.bBump_AllowNav : 1;
			float rStickSpeed = bBumpAllowNav ? c.replicatedControls.ctrlSpeed : 0.0f;
			bool bStickInNavState = bBumpAllowNav ? !(c.replicatedControls.ctrlSpeed < c.Walk_Stick_Min) : 0;
			float rStickSpeedMin = c.Default_Stick_Min;
			float rStickSpeedMax = c.Default_Stick_Max;
			float rAnimSpeedMin = 0.0f;
			float rAnimSpeedMax = 0.0f;

			switch (c.nav_State)
			{
			case RUNNING:
				bStickInNavState = (c.replicatedControls.ctrlSpeed >= c.Walk_Stick_Max);
			case WALKING:
			{
				rStickSpeedMin = c.Walk_Stick_Min;
				rStickSpeedMax = c.Run_Stick_Max;

				rAnimSpeedMin = c.Walk_Anim_Speed_Min;
				rAnimSpeedMax = c.Run_Anim_Speed_Max;
				break;
			}

			case SPLASHING:
			{
				rAnimSpeedMin = c.Splash_Anim_Speed_Min;
				rAnimSpeedMax = c.Splash_Anim_Speed_Max;
				break;
			}

			default:
			{







				ASSERT(0);
				break;
			}
			}
			const bool bStickInIdle = (c.replicatedControls.ctrlSpeed == 0.0f && c.bBump_AllowNav) ? true : false;
			if (!bStickInIdle || c.rLastNavX != 0.0f || c.rLastNavX != 0.0f)
			{
				const float rAnimSpeed = bStickInNavState ? rStickSpeed : MMax(MAbs(c.rLastNavX), MAbs(c.rLastNavZ));
				const float rAnimScale = (rAnimSpeed - rStickSpeedMin) / (rStickSpeedMax - rStickSpeedMin);
				c.Anim_SetSpeed(rAnimSpeedMin + (rAnimSpeedMax - rAnimSpeedMin) * rAnimScale, 0);
			}
			else
				c.Anim_SetSpeed(1.0f, 0);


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
				{ vIntendedFacing = c.grCtrlFacingDir_CharRel(rCtrlX, rCtrlZ); }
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
				{ c.Rotate_TowardsFacing(c.IntendedFacingDir(), c.GetTurnSpeed(), false, false); }
			}
		}

		c.Nav_UpdateBlendRatio();



















		ASSERT(c.GetElapsed() == elapsed);
	}
}

#endif
