#include "StdEmotion.h"
#include "StdSimple.h"
#include "StdAssert.h"
#include "StdRandom.h"
void TEmotionSystem::Init() // FUNCTION: SHH 0x10cb86f0
{
	for (int i = 0; i < m_aFacialSequences.Length(); i++)
	{
		m_SequenceNameToIndex.Add(m_aFacialSequences[i].m_strName, i);
		m_aFacialSequences[i].Init();
	}
	for (int i = 0; i < m_aFacialMoods.Length(); i++)
	{
		m_MoodNameToIndex.Add(m_aFacialMoods[i].m_strMoodName, i);
		for (int j = 0; j < m_aFacialMoods[i].m_aExpressions.Length(); j++)
		{
			unsigned short index = 0;
			if (m_SequenceNameToIndex.Get(m_aFacialMoods[i].m_aExpressions[j].m_strSequenceName, index))
			{
				m_aFacialMoods[i].m_aExpressions[j].m_pSequence = &m_aFacialSequences[index];
			}
			else
			{
				m_aFacialMoods[i].m_aExpressions[j].m_pSequence = 0;
			}
		}
		for (int j = 0; j < 4; j++)
		{
			m_aFacialMoods[i].m_aDirections[j].m_pSequence = 0;
		}
	}
	m_bInitialized = true;
}
// Looks up the facial sequence of one expression again by its name; it becomes null when the name is unknown.
void TEmotionSystem::ReMapExpression(unsigned short iMood, unsigned short iExpression) // FUNCTION: SHH 0x10cb8960
{
	unsigned short index = 0;
	if (m_SequenceNameToIndex.Get(m_aFacialMoods[iMood].m_aExpressions[iExpression].m_strSequenceName, index))
		m_aFacialMoods[iMood].m_aExpressions[iExpression].m_pSequence = &m_aFacialSequences[index];
	else
		m_aFacialMoods[iMood].m_aExpressions[iExpression].m_pSequence = 0;
}





// Works out which of the five face channels the sequence uses, from the channels of its poses.
void TEmotionSystem_FacialSequence::Init() // FUNCTION: SHH 0x10cb8a30
{
	m_iChannels = 0;
	for (int i = 0; i < m_Poses.Length(); i++)
	{
		m_iChannels |= 1 << m_Poses[i].m_iChannel;
	}
}

// Starts the mood: each face channel that is still free gets a randomly chosen expression.
void TEmotionSystem_FacialMood::Init() // FUNCTION: SHH 0x10cb8aa0
{
	for (int i = 0; i < 5; i++)
		m_iCurrentExpressionIndex[i] = 0;

	for (int iChannel = 0; iChannel < 5; iChannel++)
	{
		if (!(m_iChannelStatus & (1 << iChannel)))
			SelectExpression(iChannel);
	}
}




// Plays a sequence on top of the mood, at iSpeed percent of its normal speed, and gives it the face channels it
// uses. At most four can play at once; when all four slots are busy, the request is ignored.
void TEmotionSystem_FacialMood::PlaySequence(TEmotionSystem_FacialSequence* pSequence, unsigned short iSpeed) // FUNCTION: SHH 0x10cb8b20
{
	unsigned char iDirection;
	if (pSequence)
	{
		TEmotionSystem_Expression* pExpression = 0;
		iDirection = 0;
		for (int i = 0; i < 4; i++)
		{
			if (!m_aDirections[i].m_bIsPlaying)
			{
				pExpression = &m_aDirections[i];
				iDirection = i + 1;
				break;
			}
		}
		if (!pExpression) return;
		pExpression->m_pSequence = pSequence;
		pExpression->m_iSpeed = iSpeed;
		pExpression->Play();
		for (int i = 0; i < 5; i++)
		{
			if (pExpression->m_pSequence->m_iChannels & (1 << i))
			{
				m_iNewDirections |= (1 << i);
				m_iChannelStatus |= (1 << i);
				m_iCurrentExpressionIndex[i] = -iDirection;
			}
		}
		pExpression->Tick(0.001f);
	}
}
// Advances all playing sequences and expressions, then picks a new expression for each channel that is free.
void TEmotionSystem_FacialMood::Tick(float elapsed) // FUNCTION: SHH 0x10cb8c50
{
	if (elapsed == 0.0) return;
	m_iNewPoses = m_iNewDirections;
	m_iNewDirections = 0;
	m_iChannelStatus = 0;
	for (int i = 0; i < 4; i++)
	{
		m_iNewPoses |= m_aDirections[i].Tick(elapsed);
		if (m_aDirections[i].m_bIsPlaying)
			m_iChannelStatus |= m_aDirections[i].m_iCurrentlyControllingChannels;
	}
	for (int i = 0; i < m_aExpressions.Length(); i++)
	{
		m_iNewPoses |= m_aExpressions[i].Tick(elapsed);
		if (m_aExpressions[i].m_bIsPlaying)
			m_iChannelStatus |= m_aExpressions[i].m_iCurrentlyControllingChannels;
	}
	for (int i = 4; i >= 0; i--)
	{
		if (!(m_iChannelStatus & (1 << i)))
			SelectExpression(i);
	}
}
// Advances the playing expression, or counts down its repeat delay. Returns the channels that got a new pose.
unsigned char TEmotionSystem_Expression::Tick(float elapsed) // FUNCTION: SHH 0x10cb8e10
{
	unsigned char iNewPoses = 0;
	if (m_bIsPlaying)
	{
		unsigned short iOldTime = m_iCurrentTime;
		m_iCurrentTime += elapsed * 1000.0 * (float(m_iSpeed) / 100.0) + 1.0;
		for (int i = 0; i < 5; i++)
		{
			if (m_iCurrentlyControllingChannels & (1 << i))
			{
				m_iPoseCounters[i] += elapsed * 1000.0 * (float(m_iSpeed) / 100.0) + 1.0;
				if (m_iPoseCounters[i] >= m_pPoses[i]->m_iLength)
				{
					m_pPoses[i] = 0;
					m_iCurrentlyControllingChannels &= ~(1 << i);
				}
			}
		}
		for (int i = 0; i < m_pSequence->m_Poses.Length(); i++)
		{
			if (m_pSequence->m_Poses[i].m_iStart >= iOldTime && m_pSequence->m_Poses[i].m_iStart < m_iCurrentTime)
			{
				iNewPoses |= (1 << m_pSequence->m_Poses[i].m_iChannel);
				m_iPoseCounters[m_pSequence->m_Poses[i].m_iChannel] = 0;
				m_pPoses[m_pSequence->m_Poses[i].m_iChannel] = &m_pSequence->m_Poses[i];
				m_iCurrentlyControllingChannels |= (1 << m_pSequence->m_Poses[i].m_iChannel);
			}
		}
	}
	else if (m_iTimeSinceLastPlayed > 0)
	{
		if (elapsed * 1000.0 >= float(m_iTimeSinceLastPlayed))
			m_iTimeSinceLastPlayed = 0;
		else
			m_iTimeSinceLastPlayed -= elapsed * 1000.0;
	}
	if (!m_iCurrentlyControllingChannels)
		m_bIsPlaying = false;
	return iNewPoses;
}
// Starts a random expression for a channel, weighted by chance; it also takes the other free channels it uses.
void TEmotionSystem_FacialMood::SelectExpression(unsigned char iChannel) // FUNCTION: SHH 0x10cb9120
{
	unsigned short iTotalChance = CalculateTotalChance(iChannel);
	unsigned short iRand = iTotalChance * TRandom::Rand(1.0f);
	unsigned short iSum = 0;
	for (int i = 0; i < m_aExpressions.Length(); i++)
	{
		if (m_aExpressions[i].m_bCurrentlyEligible)
		{
			iSum += m_aExpressions[i].m_iChance;
			if (iRand <= iSum)
			{
				m_aExpressions[i].Play();
				int iChannels = (~m_iChannelStatus) & m_aExpressions[i].m_pSequence->m_iChannels;
				for (int j = 0; j < 5; j++)
				{
					int iBit = 1 << j;
					if (iChannels & iBit)
					{
						m_iNewPoses |= iBit;
						m_iChannelStatus |= iBit;
						m_iCurrentExpressionIndex[j] = i;
					}
				}
				m_aExpressions[i].Tick(0.001f);
				break;
			}
		}
	}
}
// Marks the expressions that may play on a channel now, and returns the sum of their chances.
unsigned short TEmotionSystem_FacialMood::CalculateTotalChance(unsigned char iChannel) // FUNCTION: SHH 0x10cb92d0
{
	unsigned short iTotalChance = 0;
	for (int i = 0; i < m_aExpressions.Length(); i++)
	{
		m_aExpressions[i].m_bCurrentlyEligible = false;
		if (!m_aExpressions[i].m_pSequence) continue;
		bool bUsesChannel = (m_aExpressions[i].m_pSequence->m_iChannels & (1 << iChannel));
		if (bUsesChannel && m_aExpressions[i].m_iTimeSinceLastPlayed == 0 && (!m_bInDialogue || (m_bInDialogue && !m_aExpressions[i].m_bDialogueDisable)))
		{
			if (m_aExpressions[i].m_bAllOrNone)
			{
				if ((m_aExpressions[i].m_pSequence->m_iChannels & ~(m_aExpressions[i].m_pSequence->m_iChannels & m_iChannelStatus)) == m_aExpressions[i].m_pSequence->m_iChannels)
				{
					iTotalChance += m_aExpressions[i].m_iChance;
					m_aExpressions[i].m_bCurrentlyEligible = true;
				}
			}
			else
			{
				iTotalChance += m_aExpressions[i].m_iChance;
				m_aExpressions[i].m_bCurrentlyEligible = true;
			}
		}
	}
	return iTotalChance;
}









































































// Starts the expression from its beginning and sets the delay that must pass, once it has ended, before it can
// be chosen again.
void TEmotionSystem_Expression::Play() // FUNCTION: SHH 0x10cb94b0
{
	m_iTimeSinceLastPlayed = m_iMinimumRepeat;
	m_iCurrentlyControllingChannels = 0;
	m_bIsPlaying = true;
	m_iCurrentTime = 0;
	for (int i = 0; i < 5; i++)
		m_pPoses[i] = 0;
}


// Returns the blend time of the channel's current pose in seconds, adjusted for the playing speed, or 0 when
// the channel has no pose.
float TEmotionSystem_Expression::GetCurrentTween(unsigned char iChannel) // FUNCTION: SHH 0x10cb9510
{
	if (m_pPoses[iChannel])
	{
		return m_pPoses[iChannel]->m_iTween / 1000.0 / (m_iSpeed / 100.0);
	}
	else
	{
		return 0.0f;
	}
}
// Returns the animation frame of the channel's current pose, or 0 when the channel has no pose.
float TEmotionSystem_Expression::GetCurrentFrame(unsigned char iChannel) // FUNCTION: SHH 0x10cb9570
{
	if (m_pPoses[iChannel])
		return static_cast<float>(m_pPoses[iChannel]->m_iFrame);
	return 0.0f;



}
// Returns the weight of the channel's current pose, from 0 to just under 1, or 0 when it has no pose.
float TEmotionSystem_Expression::GetCurrentWeight(unsigned char iChannel) // FUNCTION: SHH 0x10cb95b0
{
	if (m_pPoses[iChannel])
		return m_pPoses[iChannel]->m_iWeight / 256.0;
	return 0.0f;



}
// Finds a facial sequence by its name; returns null when there is none.
TEmotionSystem_FacialSequence* TEmotionSystem::GetSequenceByName(TIDString strSequence) // FUNCTION: SHH 0x10cb9600 // Open. The lookup and return calls agree, but the retail stack frame is larger.
{
	unsigned short i = static_cast<unsigned short>(-1);

	m_SequenceNameToIndex.Get(strSequence, i);
	if (i < m_aFacialSequences.Length())
		return &m_aFacialSequences[i];

	return 0;


}
// Returns the animation frame that a face channel shows now, from an expression or a played sequence.
float TEmotionSystem_FacialMood::GetPoseFrame(short iChannel) // FUNCTION: SHH 0x10cb96b0
{
	if (m_iCurrentExpressionIndex[iChannel] >= 0)
	{
		unsigned short iExpression = m_iCurrentExpressionIndex[iChannel];
		if (iExpression < m_aExpressions.Length() && iExpression >= 0)
			return m_aExpressions[iExpression].GetCurrentFrame(iChannel);
		else
		{
			Warning(WARNING_Programming, "This expression doesn't exist!");
			return 0.0f;
		}
	}
	else
	{
		unsigned short iDirection = -m_iCurrentExpressionIndex[iChannel] - 1;
		if (iDirection < 4 && iDirection >= 0)
			return m_aDirections[iDirection].GetCurrentFrame(iChannel);
		else
		{
			Warning(WARNING_Programming, "This expression doesn't exist!");
			return 0.0f;
		}
	}
}





// Returns the weight of the pose that a face channel shows now, from an expression or a played sequence.
float TEmotionSystem_FacialMood::GetPoseWeight(short iChannel) // FUNCTION: SHH 0x10cb9850
{
	if (m_iCurrentExpressionIndex[iChannel] >= 0)
	{
		unsigned short iExpression = m_iCurrentExpressionIndex[iChannel];
		if (iExpression < m_aExpressions.Length() && iExpression >= 0)
			return m_aExpressions[iExpression].GetCurrentWeight(iChannel);
		else
		{
			Warning(WARNING_Programming, "This expression doesn't exist!");
			return 0.0f;
		}
	}
	else
	{
		unsigned short iDirection = -m_iCurrentExpressionIndex[iChannel] - 1;
		if (iDirection < 4 && iDirection >= 0)
			return m_aDirections[iDirection].GetCurrentWeight(iChannel);
		else
		{
			Warning(WARNING_Programming, "This expression doesn't exist!");
			return 0.0f;
		}
	}
}





// Returns how long, in seconds, a face channel takes to blend into its current pose, from an expression or a
// played sequence.
float TEmotionSystem_FacialMood::GetPoseTweenTime(short iChannel) // FUNCTION: SHH 0x10cb99f0
{
	ASSERT(iChannel < CHANNEL_COUNT);
	if (m_iCurrentExpressionIndex[iChannel] >= 0)
	{
		unsigned short iExpression = m_iCurrentExpressionIndex[iChannel];
		if (iExpression < m_aExpressions.Length() && iExpression >= 0)
			return m_aExpressions[iExpression].GetCurrentTween(iChannel);
		else
		{
			Warning(WARNING_Programming, "This expression doesn't exist!");
			return 0.0f;
		}
	}
	else
	{
		unsigned short iDirection = -m_iCurrentExpressionIndex[iChannel] - 1;
		if (iDirection < 4 && iDirection >= 0)
			return m_aDirections[iDirection].GetCurrentTween(iChannel);
		else
		{
			Warning(WARNING_Programming, "This expression doesn't exist!");
			return 0.0f;
		}
	}
}









#include <StdDynArray.hpp>
