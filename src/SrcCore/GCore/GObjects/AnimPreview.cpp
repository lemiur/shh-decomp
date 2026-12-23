#include <limits.h>
#include "AnimPreview.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdString.h"
#include "StdTime.h"
#include "StdMathTrig.h"
#include "StdMem_Track.h"




// Starts with the idle animation, not playing.
TAnimPreviewData::TAnimPreviewData() // FUNCTION: SHH 0x10260c20
{
	Clear();
}
// Goes back to the first frame of the idle animation, at normal speed and not playing.
void TAnimPreviewData::Clear() // FUNCTION: SHH 0x10260c70
{
	m_strAnimPreview = "--idle--";
	m_nAnimPreviewLength = 0;
	m_nAnimPreviewFrame = 0;
	m_fAnimPreviewElapsed = 0.0f;
	m_fAnimScaleSpeed = 1.0f;
	m_nAnimPreviewMode = 0;
}
// Moves the preview on by the elapsed time and starts over at the end of the animation.
void TAnimPreviewData::Tick(float fElapsed) // FUNCTION: SHH 0x10260cd0
{

	m_fAnimPreviewElapsed += fElapsed * m_fAnimScaleSpeed;

	float fLength = TTickTime::TicksToTime(m_nAnimPreviewLength);
	m_fAnimPreviewElapsed = m_nAnimPreviewLength ? MathWrapFloat(m_fAnimPreviewElapsed, fLength) : 0.0f;
	m_nAnimPreviewFrame = TTickTime::TimeToTicks(m_fAnimPreviewElapsed);
}




// Starts with animation allowed but the preview mode on static.
TAnimPreview::TAnimPreview() // FUNCTION: SHH 0x10260d90
{
	m_nPreviewMode = 0;
	m_bEnableAnimation = true;
}
// Plays the preview if animation is allowed and either preview mode is set to animate.
void TAnimPreview::Tick(float fElapsed) // FUNCTION: SHH 0x10260df0
{
	if (m_bEnableAnimation)
	{
		TAnimPreviewData& previewData = *this;

		if (m_nPreviewMode || previewData.m_nAnimPreviewMode) previewData.Tick(fElapsed);
	}
}


// Exposes the preview settings to the editor: the animation from a sorted list, its length and frame in ticks
// (1/60 of a second), whether it plays, and its speed.
void TAnimPreview::Prop_Serialize(TScriptDef* pDef, const TString& scriptName) // FUNCTION: SHH 0x10260e40
{
	struct TInline
	{
		static int StringCompare(const TString* p1, const TString* p2) // FUNCTION: SHH 0x10261040
		{
			return StrICmp(p1->GetBufPtr(), p2->GetBufPtr());
		}
	};

	m_dAnimPreviewList.Sort(TInline::StringCompare);

	const char** pAnimationList = new const char*[m_dAnimPreviewList.Length() + 3];

	pAnimationList[0] = "--idle--";
	pAnimationList[1] = "--Nothing--";

	for (int i = 0; i < m_dAnimPreviewList.Length(); i++)
	{
		pAnimationList[i + 2] = m_dAnimPreviewList.At(i).GetBufPtr();
	}

	pAnimationList[m_dAnimPreviewList.Length() + 2] = 0;
	pDef->Prop_AddDrpStr("First frame preview", m_strAnimPreview, 0, pAnimationList, m_dAnimPreviewList.Length() + 2)->nSlayEdPropType = 2;
	delete[] pAnimationList;







	const char* pAnimationMode[3] = { "Static (Not animated)", "Animate", 0 };
	pDef->Prop_AddInt("Animation preview length", m_nAnimPreviewLength, 1, INT_MIN, INT_MAX)->SetHelpText("The length of the animation in 'ticks', which are 1/60 of a second");
	pDef->Prop_AddInt("Animation preview frame", m_nAnimPreviewFrame, 0, INT_MIN, INT_MAX)->SetHelpText("The tick frame of the animation to preview (-1 means it will go to 'last' frame)")->nSlayEdPropType = 2;
	pDef->Prop_AddDrp("Animation preview mode", m_nAnimPreviewMode, 0, pAnimationMode, 2)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Animation preview speed", m_fAnimScaleSpeed, 0, 0.0f, 10.0f)->SetHelpText("Modifies the speed of animation playback");
}

// FUNCTION: SHH 0x102611f0 ??1TAnimPreviewData@@QAE@XZ
// FUNCTION: SHH 0x10261210 ?Sort@?$TArray@UTString@@@@QAEXP6AHPBUTString@@0@Z@Z
// FUNCTION: SHH 0x10261240 ?Sort@?$TArray@UTString@@@@QAEXHHP6AHPBUTString@@0@Z@Z



