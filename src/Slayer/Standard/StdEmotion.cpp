#include "StdEmotion.h"
#include "StdSimple.h"
#include "StdAssert.h"
void TEmotionSystem::Init() // STUB: SHH 0x10cb86f0 // Open. The sequence and mood registration and remapping loops still need reconstruction.
{






























}

void TEmotionSystem::ReMapExpression(unsigned short iMood, unsigned short iExpression) // STUB: SHH 0x10cb8960 // Open. The retail expression lookup uses additional stack slots.
{
	unsigned short i = 0;
	if (m_SequenceNameToIndex.Get(m_aFacialMoods[iMood].m_aExpressions[iExpression].m_strSequenceName, i))
		m_aFacialMoods[iMood].m_aExpressions[iExpression].m_pSequence = &m_aFacialSequences[i];
	else
		m_aFacialMoods[iMood].m_aExpressions[iExpression].m_pSequence = 0;
}






void TEmotionSystem_FacialSequence::Init() // FUNCTION: SHH 0x10cb8a30
{
	m_iChannels = 0;
	for (int i = 0; i < m_Poses.Length(); i++)
	{
		m_iChannels |= 1 << m_Poses[i].m_iChannel;
	}
}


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






void TEmotionSystem_FacialMood::PlaySequence(TEmotionSystem_FacialSequence* pSequence, unsigned short iSpeed) // STUB: SHH 0x10cb8b20 // Open. The pose-channel activation and sequence speed updates still need reconstruction.
{
































}



void TEmotionSystem_FacialMood::Tick(float elapsed) // STUB: SHH 0x10cb8c50 // Open. The mood channel-selection and sequence progress updates still need reconstruction.
{





































}

unsigned char TEmotionSystem_Expression::Tick(float elapsed) // STUB: SHH 0x10cb8e10 // Open. The elapsed-time and per-channel pose transitions still need reconstruction.
{
	// The pose counter and elapsed-time progression still need reconstruction.
	return 0;
}




















































void TEmotionSystem_FacialMood::SelectExpression(unsigned char iChannel) // STUB: SHH 0x10cb9120 // Open. The expression eligibility and weighted selection loops still need reconstruction.
{
	// Weighted selection and the in-dialogue eligibility check still need reconstruction.
}














































unsigned short TEmotionSystem_FacialMood::CalculateTotalChance(unsigned char iChannel) // STUB: SHH 0x10cb92d0 // Open. The per-channel eligibility filters and chance accumulation still need reconstruction.
{
	// Eligibility across simultaneously controlled channels still needs reconstruction.
	return 0;
}







































void TEmotionSystem_Expression::Play() // FUNCTION: SHH 0x10cb94b0
{
	m_iTimeSinceLastPlayed = m_iMinimumRepeat;
	m_iCurrentlyControllingChannels = 0;
	m_bIsPlaying = true;
	m_iCurrentTime = 0;
	for (int i = 0; i < 5; i++)
		m_pPoses[i] = 0;
}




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

float TEmotionSystem_Expression::GetCurrentFrame(unsigned char iChannel) // FUNCTION: SHH 0x10cb9570
{
	if (m_pPoses[iChannel])
		return static_cast<float>(m_pPoses[iChannel]->m_iFrame);
	return 0.0f;



}

float TEmotionSystem_Expression::GetCurrentWeight(unsigned char iChannel) // FUNCTION: SHH 0x10cb95b0
{
	if (m_pPoses[iChannel])
		return m_pPoses[iChannel]->m_iWeight / 256.0;
	return 0.0f;



}

TEmotionSystem_FacialSequence* TEmotionSystem::GetSequenceByName(TIDString strSequence) // FUNCTION: SHH 0x10cb9600 // Open. The lookup and return calls agree, but the retail stack frame is larger.
{
	unsigned short i = static_cast<unsigned short>(-1);

	m_SequenceNameToIndex.Get(strSequence, i);
	if (i < m_aFacialSequences.Length())
		return &m_aFacialSequences[i];

	return 0;


}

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
