#include "../../GScriptCore/Scripting.h"
#include "ICharacterAnimAI.h"
#include "ICharacter.h"
#include "../TGameFacialAnimation.h"
#include <math.h>
#include "Slayer\standard\StdBitField.h"
// include: c:\slayer\PC
#include "GO.h"
#include "GameCharState.h"
#include "IStreamedCinematicManager.h"
#include "StdMathTransform.h"
#include "StdMathTrig.h"
#include "ScriptCharacter.h"
#include "StdDynArray.hpp"
#include "GOTypes.h"
#include "VariableOperationNames.h"



































// Returns the envelope's height at a time in seconds: it climbs to the attack value, moves to the decay value
// and then to the sustain value, and falls to 0 by the release time. Each time is measured from the start, not
// from the previous stage.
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





































// Returns the oscillator's value at a time in seconds, as the median plus or minus the amplitude. m_frequency
// is used as the length of one cycle in seconds, not as cycles per second. A type of LFO_NONE gives the
// constant median + amplitude.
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

















static TRotator emotionRot;
static TSimpleADSR emotionADSR;
static TSimpleLFO emotionLFO;
// Advances a repeating side-to-side head shake by 0.02 seconds. It has no effect: nothing reads emotionRot.
void SetHeadEmotion() // FUNCTION: SHH 0x1055d920
{
	if (!emotionADSR.Tick(0.02f))
	{
		emotionADSR.Set(1.0f, 0.1f, 1.0f, 0.1f, 1.0f, 1.0f, 1.5f);
		emotionLFO.Set(0.35f, 0.5f, TSimpleLFO::LFO_SINE, 0.0f);
	}
	emotionRot.m_yaw = emotionADSR.GetValue() * emotionLFO.GetValueAtTime(emotionADSR.m_time);
}



// Rates how well this character sees an object, from 0 (not at all) to nearly 1. Angle off the line of sight,
// distance and the object's facing each lower the score; an object that faces this character scores lower than
// one that turns its back. FOVInDegrees is the full width of the view cone. The optional line trace gives 0
// when something is in the way.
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























// Lets the head tracker turn the head toward something worth looking at. Head tracking is switched off during
// streamed cinematics, while the character is stunned or knocked down, and once it is dead or has no AI. Does
// nothing for ghosted characters or, outside cinematics, for those farther from the camera than
// m_animateHeadMaxCamDist.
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



























// Picks a facial expression that suits the current sequence: pain at the start of a hit reaction, anger for
// attacks and grabs, surprise for falling, determination for blocking, stalking, interacting or being in the
// air, and the dead face while stunned. Returns a null pointer when nothing fits.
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
// Plays a named facial sequence on the character. Does nothing if the mesh has no facial animation.
void ICharacter::PlayFacialSequence(const char* name, unsigned char iSpeed) // FUNCTION: SHH 0x1055e490
{
	GetFA().PlaySequence(name, iSpeed);
}

// Blends the face to a named expression. A duration above 0 limits how long it is held; an unknown name changes
// nothing.
void ICharacter::PlayExpression(const char* name, float duration, float interpTime) // FUNCTION: SHH 0x1055e500
{
	GetFA().SetExpression(name, duration, interpTime);
}
// Switches the face to a named expression after 0.1 seconds and keeps it there without a time limit.
void ICharacter::SetMood(const char* moodName) // FUNCTION: SHH 0x1055e530
{
	GetFA().SetExpression(moodName, 0.0f, 0.2f);
}
// FUNCTION: SHH 0x1055ebb0 ??0?$TBitField@$0GA@@@QAE@I@Z

// FUNCTION: SHH 0x1055ec20 ?Set@?$TBitField@$0GA@@@QAEXI@Z

