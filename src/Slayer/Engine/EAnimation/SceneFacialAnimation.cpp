#include "SceneFacialAnimation.h"
#include "../../Standard/StdAssert.h"
#include "StdDynArray.hpp"
#include "../../Standard/StdMathTrig.h"
#include <exception>
enum { FACIAL_ANIMATION_GROUP_MAX = 5 };
#define HALF_PI 1.5707964f


// Starts with every part of the face at rest and no facial animation available.
TFacialAnimation::TFacialAnimation() : m_DoesCurrentAnimationHaveFA(false), m_bAnimIsDirty(false) // FUNCTION: SHH 0x10fd2400
{
}











// Fades one part of the face (brows, glance, eyelids, mouth or head) to another frame of its animation within
// interpTime seconds. duration is really the weight to reach. With bIsViseme, the previous frame is not faded
// out.
void TFacialAnimation::Set(unsigned int group, unsigned int frame, float interpTime, float duration, bool bIsViseme) // FUNCTION: SHH 0x10fd2440
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	m_group[group].Set(frame, interpTime, duration, bIsViseme);
}
















// Tells a part of the face whether speech is playing. While it is, a new speech shape fades in from zero
// instead of from the weight of the previous shape.
void TFacialAnimation::SetVisemePlaying(unsigned int group, bool playing) // FUNCTION: SHH 0x10fd24b0
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	m_group[group].SetVisemePlaying(playing);
}


// Fades one part of the face between the character animation (0) and the separate facial animation (1), within
// time seconds.
void TFacialAnimation::SetAEToFAEInterp(unsigned int group, float interp, float time) // FUNCTION: SHH 0x10fd2500
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	m_group[group].SetAEtoAEFInterp(interp, time);
}

// Returns how much the facial animation currently replaces the character animation for this part of the face,
// from 0 to 1.
float TFacialAnimation::GetAEToFAEInterp(unsigned int group) // FUNCTION: SHH 0x10fd2560
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	return m_group[group].GetAEtoFAEInterp();
}
// Fades all five parts of the face between the character animation (0) and the facial animation (1).
void TFacialAnimation::SetAEToFAEInterp(float interp, float time) // FUNCTION: SHH 0x10fd25c0
{
	for (unsigned int group = 0; group < FACIAL_ANIMATION_GROUP_MAX; ++group)
		m_group[group].SetAEtoAEFInterp(interp, time);
}
// Advances the fades of all five parts of the face.
void TFacialAnimation::Tick(float elapsed) // FUNCTION: SHH 0x10fd2610
{
	for (unsigned int group = 0; group < FACIAL_ANIMATION_GROUP_MAX; ++group)
		m_group[group].Tick(elapsed);
}
// Starts at rest at frame 0, with the face left to the character animation.
TFacialAnimationGroup::TFacialAnimationGroup() // FUNCTION: SHH 0x10fd2660
	: m_currentAEtoFAEInterp(0.0f), m_oldAEtoFAEInterp(0.0f), m_desiredAEtoFAEInterp(0.0f),
	  m_AEtoFAEInterp(0.0f), m_AEtoFAEInterpTime(0.0f), m_oldFrame(0), m_frame(0),
	  m_oldInterp(0.0f), m_interp(0.0f), m_fOldMaxWeight(0.0f), m_bDecreaseOldInterp(false),
	  m_fDiff(0.0f), m_fPreInterp(0.0f), m_interpTime(0.0f), m_animationIndex(0), m_numFrames(0),
	  m_isDirty(false), m_bVisemePlaying(false), m_pdBoneIndices(0)
{
}
// Fades to a new frame and, unless bIsViseme, fades out the old one; the same frame only gets a new weight.
void TFacialAnimationGroup::Set(unsigned int frame, float interpTime, float maxWeight, bool bIsViseme) // FUNCTION: SHH 0x10fd2770
{
	m_fOldMaxWeight = m_interp;
	if (frame != m_frame)
	{
		m_oldInterp = m_interp;
		m_fDiff = maxWeight;
		m_interp = 0.0f;
		m_bDecreaseOldInterp = !bIsViseme;
		if (m_bVisemePlaying)
			m_fOldMaxWeight = 0.0f;
	}
	else
	{
		m_fDiff = maxWeight - m_interp;
		m_bDecreaseOldInterp = false;
		m_oldInterp = 0.0f;
	}
	m_oldFrame = m_frame;
	m_frame = frame;
	m_interpTime = interpTime;
	m_fPreInterp = 0.0f;
	m_fMaxWeight = maxWeight;
	m_isDirty = true;
}
// Starts a fade between the character animation (0) and the facial animation (1), if the target is new.
void TFacialAnimationGroup::SetAEtoAEFInterp(float interp, float time) // FUNCTION: SHH 0x10fd2870
{
	m_AEtoFAEInterpTime = time;
	if (m_desiredAEtoFAEInterp != interp)
	{
		m_oldAEtoFAEInterp = m_currentAEtoFAEInterp;
		m_AEtoFAEInterp = 0.0f;
		m_desiredAEtoFAEInterp = interp;
		m_isDirty = true;
	}
}
// Advances both fades: linear towards the facial animation, and eased with a sine curve between frames.
void TFacialAnimationGroup::Tick(float elapsed) // FUNCTION: SHH 0x10fd28d0
{
	const float oldAEtoFAEInterp = m_AEtoFAEInterp;
	const float oldInterp = m_interp;

	m_AEtoFAEInterp = MathMin<float>(m_AEtoFAEInterp + (m_AEtoFAEInterpTime != 0.0 ? elapsed / m_AEtoFAEInterpTime : 1.0), 1.0f);
	m_currentAEtoFAEInterp = m_oldAEtoFAEInterp + (m_desiredAEtoFAEInterp - m_oldAEtoFAEInterp) * m_AEtoFAEInterp;

	m_fPreInterp = MathMin<float>(m_fPreInterp + (m_interpTime != 0.0 ? elapsed / m_interpTime : 1.0), 1.0f);
	const float fCurrentInterp = MSin(m_fPreInterp * HALF_PI);
	if (m_bDecreaseOldInterp)
	{
		m_interp = fCurrentInterp * m_fDiff;
		m_oldInterp = (1.0f - fCurrentInterp) * m_fOldMaxWeight;
	}
	else
	{
		m_interp = m_fOldMaxWeight + fCurrentInterp * m_fDiff;
	}
	if (m_oldInterp < 0.0)
		m_oldInterp = 0.0f;

	if (oldAEtoFAEInterp != m_AEtoFAEInterp || oldInterp != m_interp)
		m_isDirty = true;
}




















































// Returns the previous and the current frame of one part of the face, with the weight of each.
void TFacialAnimation::GetFrameDetails(unsigned int group, unsigned int* oldFrame, unsigned int* frame, float* oldInterp, float* interp) // FUNCTION: SHH 0x10fd2b50
{
	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);

	*oldFrame = m_group[group].GetOldFrame();
	*frame = m_group[group].GetFrame();
	*oldInterp = m_group[group].GetOldInterp();
	*interp = m_group[group].GetInterp();
}
float TFacialAnimation::GetOldMaxWeight(unsigned int group) // FUNCTION: SHH 0x10fd2c10
{

	ASSERT(group < FACIAL_ANIMATION_GROUP_MAX && group >= 0);
	return m_group[group].GetOldMaxWeight();
}

// FUNCTION: SHH 0x10fd2eb0
