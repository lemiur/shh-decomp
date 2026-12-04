#include "TPoseSelector.h"

TPoseSelector::TPoseSelector() : m_fFPSConversion(1.0f) // FUNCTION: SHH 0x10fd2f30
{
	SetPoseCounts_2Axis(2, 2);
}

void TPoseSelector::SetFPS(int nFPS) // FUNCTION: SHH 0x10fd2f60
{
	m_fFPSConversion = static_cast<float>(nFPS) / 30.0;
}

void TPoseSelector::SetPoseCounts_2Axis(int nHoriz, int nVert) // FUNCTION: SHH 0x10fd2f90
{
	m_dPosesCounts[2] = nHoriz;
	m_dPosesCounts[0] = nHoriz;
	m_dPosesCounts[3] = nVert;
	m_dPosesCounts[1] = nVert;
}

void TPoseSelector::SetPoseCounts_Perimiter(int nTop, int nRight, int nBottom, int nLeft) // FUNCTION: SHH 0x10fd2fd0
{
	m_dPosesCounts[0] = nTop;
	m_dPosesCounts[2] = nBottom;
	m_dPosesCounts[1] = nRight;
	m_dPosesCounts[3] = nLeft;
}

void TPoseSelector::GetPoseSelector(TPoseResults& results, TPoseWeights& weights) // STUB: SHH 0x10fd3010
{
	// Pending the frame and weight calculation across the pose perimeter.
}
