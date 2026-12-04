#include "../../GScriptCore/Scripting.h"
#include "ICharacterAnimAI.h"
#include "ICharacter.h"
#include "../TGameFacialAnimation.h"
#include <math.h>
#include "Slayer/standard/StdBitField.h"
// include: c:\slayer\PC















































float TSimpleADSR::GetValueAtTime(float time) // FUNCTION: SHH 0x1055e870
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








































float TSimpleLFO::GetValueAtTime(float time) // FUNCTION: SHH 0x1055e9d0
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





















// void SetHeadEmotion() // STUB: SHH 0x1055d920 // Needs the retail control flow and member operations.
// {






// }







// float ICharacter::HowWellCanISeeObject(IObject* pObject, float rangeInInches, float FOVInDegrees, bool bPerformLineOfSightTrace) // STUB: SHH 0x1055da80 // Needs the retail control flow and member operations.
// {





















































// }



























// void ICharacter::AnimateHead(float elapsed) // STUB: SHH 0x1055e0a0 // Needs the retail control flow and member operations.
// {






















































// }







// const char* ICharacter::GetExpressionNameFromAnimationCategory() // STUB: SHH 0x1055e2c0 // Needs the retail control flow and member operations.
// {




















// }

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
