#include "../../GScriptCore/Scripting.h"
#include "ICharacterAnimAI.h"
#include "ICharacter.h"
#include "../TGameFacialAnimation.h"
#include <math.h>
#include "Slayer/standard/StdBitField.h"
// include: c:\slayer\PC
#include "GO.h"
#include "GameCharState.h"
#include "IStreamedCinematicManager.h"
#include "StdMathTransform.h"
#include "StdMathTrig.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "StdDynArray.hpp"
#include "GOTypes.h"







































inline float TSimpleADSR::GetValueAtTime(float time) // FUNCTION: SHH 0x1055e870
{
	if (time < m_attackTime)
		return time / m_attackTime * m_attackValue;
	else if (time < m_decayTime)
		return (time - m_attackTime) / (m_decayTime - m_attackTime) * (m_decayValue - m_attackValue) + m_attackValue;
	else if (time < m_sustainTime)
		return (time - m_decayTime) / (m_sustainTime - m_decayTime) * (m_sustainValue - m_decayValue) + m_decayValue;
	else if (time < m_releaseTime)
		return (m_releaseTime - time) * m_sustainValue / (m_releaseTime - m_sustainTime);
	else
		return 0.0f;
}








































inline float TSimpleLFO::GetValueAtTime(float time) // FUNCTION: SHH 0x1055e9d0
{
	if (m_type == LFO_NONE)
	{
		return m_median + m_amplitude;
	}
	else
	{
		float phase = time / m_frequency;
		phase -= static_cast<int>(phase);

		switch (m_type)
		{
		case LFO_SINE:
			phase *= 6.28318531f;
			phase = sin(phase);
			break;
		case LFO_SQUARE:
			if (phase < 0.5)
				phase = 1.0f;
			else
				phase = -1.0f;
			break;
		case LFO_TRIANGLE:
			int quadrant = static_cast<int>(phase * 4.0);
			switch (quadrant)
			{
			case 1:
			case 2:
				phase = 0.5 - phase;
				break;
			case 3:
				phase -= 1.0;
				break;
			}
			phase /= 0.25;
		}
		return phase * m_amplitude + m_median;
	}
}

















static TSimpleADSR emotionADSR;
static TRotator emotionRot;
static TSimpleLFO emotionLFO;

void SetHeadEmotion() // FUNCTION: SHH 0x1055d920
{
	if (!emotionADSR.Tick(0.02f))
	{
		emotionADSR.Set(1.0f, 0.1f, 1.0f, 0.1f, 1.0f, 1.0f, 1.5f);
		emotionLFO.Set(0.35f, 0.5f, TSimpleLFO::LFO_SINE, 0.0f);
	}
	emotionRot.m_yaw = emotionADSR.GetValue() * emotionLFO.GetValueAtTime(emotionADSR.m_time);
}







float ICharacter::HowWellCanISeeObject(IObject* pObject, float rangeInInches, float FOVInDegrees, bool bPerformLineOfSightTrace) // FUNCTION: SHH 0x1055da80
{
	TVector eyePos = m_headtrackmgr.HeadPosition();

	TVector objPos;
	ICharacter* pCharTarget = rtti_cast<ICharacter>(pObject);
	if (pCharTarget)
	{
		objPos = pCharTarget->m_headtrackmgr.HeadPosition();
	}
	else
	{
		objPos = TGO::GetEyeLocation(pObject);
	}

	TVector lineOfSight = objPos - eyePos;
	float distance = lineOfSight.Length();
	if (distance <= rangeInInches)
	{
		TVector normalLOS = lineOfSight / distance;
		float dot = Mtx_GetWorld().rz ^ normalLOS;
		float angle = MACos(dot) * 57.29578f * 2.0f;

		if (angle < FOVInDegrees)
		{
			if (bPerformLineOfSightTrace)
			{






				ASSERTMSG((eyePos).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", eyePos.x, eyePos.y, eyePos.z, __LINE__, __FILE__));
				ASSERTMSG((objPos).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", objPos.x, objPos.y, objPos.z, __LINE__, __FILE__));

				TCollision coll;
				TArray<IObject*> ignore;
				ignore.Add(this);
				ignore.Add(pObject);
				IObject* hit;
				if (TGO::TestCollision_LineTrace(coll, eyePos, objPos, 0.0f, 0x6001c, &hit, &ignore))
				{
					return 0.0f;
				}
			}
			float facing = (normalLOS ^ pObject->Mtx_GetWorld().rz) * -0.5 + 0.5;
			return 1.0f - (angle / FOVInDegrees + distance / rangeInInches + facing) * 0.33f;
		}
	}






	return 0.0f;
}



























void ICharacter::AnimateHead(float elapsed) // FUNCTION: SHH 0x1055e0a0
{
	if (Ghosted())
		return;

	bool bInCinematic = IStreamedCinematicManager::IsStreamingCinePlaying() != 0;
	bool bDead = !bInCinematic && (!GetAI() || m_health.isDead || m_health.current <= 0.0);

	if (!bInCinematic)
	{
		IObject* camera = TGO::GetCamera();
		float distFromCamSquared = (camera->Mtx_GetWorld().rl - Mtx_GetPosition()).LengthSquared();
		if (distFromCamSquared > m_animateHeadMaxCamDist * m_animateHeadMaxCamDist)
			return;
	}

	if (!bDead && true)
	{
		float time = TGO::GetTotalElapsedGameTime();
		float elapsed = TGO::GetElapsedTimeThisFrame();

		if (!bInCinematic && true && !pState->IsCurCategory(17, 14) && !pState->pLocals->isStunned)
		{
			m_headtrackmgr.Update(this, elapsed);
		}
		else if (GetFA().GetHeadTrackOn())
		{
			GetFA().HeadTrackOff();
		}
	}
	else
	{
		GetFA().DisableHeadTracking();
	}
}






























const char* ICharacter::GetExpressionNameFromAnimationCategory() // FUNCTION: SHH 0x1055e2c0
{
	bool bStartAnim = m_script->Sequence_GetTick(0) < 4;

	if (pState->pLocals->isStunned)
		return "EXP_DEAD";
	else if (bStartAnim && m_script->CurSequence_IsCategories(TBitField<96>(2, 14, 17, 18), -1))
		return "EXP_PAIN";
	else if (m_script->CurSequence_IsCategories(TBitField<96>(7, 15), -1))
		return "EXP_ANGER";
	else if (m_script->CurSequence_IsCategories(TBitField<96>(16), -1))
		return "EXP_ANGER";
	else if (m_script->CurSequence_IsCategories(TBitField<96>(5), -1))
		return "EXP_SURPRISE";
	else if (m_script->CurSequence_IsCategories(TBitField<96>(4, 6, 10, 13, 9), -1))
		return "EXP_DETERMINED";






	return 0;
}

void ICharacter::PlayFacialSequence(const char* name, unsigned char iSpeed) // FUNCTION: SHH 0x1055e490
{
	GetFA().PlaySequence(name, iSpeed);
}



void ICharacter::PlayExpression(const char* name, float duration, float interpTime) // FUNCTION: SHH 0x1055e500
{
	GetFA().SetExpression(name, duration, interpTime);
}

void ICharacter::SetMood(const char* moodName) // FUNCTION: SHH 0x1055e530
{
	GetFA().SetExpression(moodName, 0.0f, 0.2f);
}
// FUNCTION: SHH 0x1055ebb0 ??0?$TBitField@$0GA@@@QAE@I@Z
template TBitField<96>::TBitField(unsigned int);
// FUNCTION: SHH 0x1055ec20 ?Set@?$TBitField@$0GA@@@QAEXI@Z
template void TBitField<96>::Set(unsigned int);
