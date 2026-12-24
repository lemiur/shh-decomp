#include "RenderAPI.h"
#include "TDebugGrapher.h"
#include "StdMathTrig.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
TVector TDebugGraph_Locator_Relative::GetRelativeAxisVecN() // FUNCTION: SHH 0x10872790
{
	TMatrix4 parentMtx = m_parent.GetMatrix();
	TVector axis(0.0f, 0.0f, 0.0f);

	switch (m_relativeDir)
	{
	case X_POS:
		axis = parentMtx.rx;
		break;
	case X_NEG:
		axis = -parentMtx.rx;
		break;
	case Y_POS:
		axis = parentMtx.ry;
		break;
	case Y_NEG:
		axis = -parentMtx.ry;
		break;
	case Z_POS:
		axis = parentMtx.rz;
		break;
	case Z_NEG:
		axis = -parentMtx.rz;
		break;
	}
	axis.Normalize();
	return axis;
}
// Places this graph beside its parent, along the chosen axis of the parent, so that the two just touch.
void TDebugGraph_Locator_Relative::CalcRelativePos() // FUNCTION: SHH 0x10872aa0
{
	TMatrix4 parentMtx = m_parent.GetMatrix();
	TVector dirVec = GetRelativeAxisVecN();

	float dist = (float)(m_parent.GetWidth() * 0.5 + GetWidth() * 0.5);
	dirVec *= dist;

	m_mtx.Set(parentMtx.Get_Matrix3()->rx, parentMtx.Get_Matrix3()->ry, parentMtx.Get_Matrix3()->rz, parentMtx.rl + dirVec);
}
// Draws the bar for a value, which is first limited to the range from 0 to 1.
void TDebugGraph_Bar::RenderNormalizedValue(float value) // FUNCTION: SHH 0x10872bf0
{
	value = MClamp(value, 0.0f, 1.0f);
	RenderValue(value);
}

// Draws the bar as a line from the graph's position along its Y axis. A negative value points down.
void TDebugGraph_Bar::RenderValue(float value) // FUNCTION: SHH 0x10872c70
{
	TMatrix4 mtx = m_location.GetMatrix();
	TVector VisRepPosFrom = mtx.rl;

	TVector VisRepPosTo = VisRepPosFrom + mtx.ry * value * m_scale;
	TRnd3DPrim::Line(VisRepPosFrom, VisRepPosTo, 0.2f, m_color, false, -1);
}
