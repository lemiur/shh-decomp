#include "TCameraInterp.h"
#include "InstanceManager.h"
#include "StdMathTrig.h"
#include "TXMLPropertyFormatter.hpp"

const char* g_pInterpModes[] =
{
	"No Interpolation (snap)",
	"Linear",
	"Slow to fast",
	"Fast to sLow",
	"Slow to Fast to Slow",
	NULL
};
































// Returns how far the interpolation has come after elapsedTime seconds, from 0 to 1 along the chosen curve.
// Without interpolation (ITP_NONE) it is 1 from the start.
float TInterpTime::Get(float elapsedTime) const // FUNCTION: SHH 0x10870f60
{
	if (elapsedTime < 0.0f) return 0.0f;
	else if (elapsedTime >= m_duration) return 1.0f;

	elapsedTime /= m_duration;



	switch (m_type)
	{
	case ITP_NONE:
		return 1.0f;
	case ITP_LINEAR:
		return elapsedTime;
	case ITP_SLOWFAST:
		return 1.0f - MCos(elapsedTime * (3.14159265f * 0.5f));
	case ITP_FASTSLOW:
		return MSin(elapsedTime * (3.14159265f * 0.5f));
	case ITP_SLOWFASTSLOW:
		return (float)((MCos(elapsedTime * 3.14159265f) - 1.0) * -0.5);
	}

	return elapsedTime;
}


// Exposes the interpolation curve and its duration in seconds to the editor.
void TInterpTime::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10871070
{
	pScriptDef->Prop_AddDrp("Interpolation Mode", (unsigned int&)m_type, 0, g_pInterpModes, 5)->SetHelpText("The type of interpolation curve to use.");
	pScriptDef->Prop_AddFlt("Interpolation Duration", m_duration, 0, 0.0f, 1.0e38f)->SetHelpText("Time (in seconds) to interpolate.");
}


// Reads or writes the curve, by its display name, and the duration. When reading, an unknown name leaves the
// curve unchanged.
void TInterpTime::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x108710f0
{
	if (formatter.XML_IsReading())
	{
		TString InterpTypeString;
		formatter.XML_Attr("InterpolationMode", InterpTypeString);

		for (int i = 0; g_pInterpModes[i]; i++)
		{
			if (StrICmp(*InterpTypeString, g_pInterpModes[i]) == 0)
				m_type = (TINTERPTYPE)i;
		}
	}
	else
	{
		TString InterpTypeString(g_pInterpModes[m_type]);
		formatter.XML_Attr("InterpolationMode", InterpTypeString);
	}

	formatter.XML_Attr("InterpolationDuration", m_duration);
}























// Blends from this camera (t = 0) to another (t = 1). The rotation takes the shorter way round; position and
// field of view change in a straight line.
void TCameraPRF::Interp(const TCameraPRF& to, float t, TCameraPRF& out) const // FUNCTION: SHH 0x10871220
{
	out.m_pos = m_pos + (to.m_pos - m_pos) * t;
	out.m_rot = MQuatSlerp(m_rot, to.m_rot, t, true);
	out.m_fov = m_fov + (to.m_fov - m_fov) * t;
}


// Builds a matrix from the camera's rotation and position.
void TCameraPRF::GetMat(TMatrix4& out) const // FUNCTION: SHH 0x10871300
{
	m_rot.MakeMatrix(out);
	out.rl = m_pos;
}

// Blends position, focus point and field of view in a straight line, from this camera to another.
void TCameraPFF::Interp(const TCameraPFF& to, float t, TCameraPFF& out) const // FUNCTION: SHH 0x10871340
{
	out.m_pos = m_pos + (to.m_pos - m_pos) * t;
	out.m_foc = m_foc + (to.m_foc - m_foc) * t;
	out.m_fov = m_fov + (to.m_fov - m_fov) * t;
}


// Returns the cross product of two camera axes.
static inline TVector CrossCameraAxes(const TVector& lhs, const TVector& rhs)
{
	return lhs % rhs;
}
// Builds a matrix that looks at the focus point. Up is Y, or Z if the view is almost straight up or down.
void TCameraPFF::GetMat(TMatrix4& out) const // FUNCTION: SHH 0x10871430
{

	out.rz = m_foc - m_pos;
	out.rz.Normalize();
	if (MAbs(out.rz.y) >= 0.99f)
		out.ry.Set(0.0f, 0.0f, 1.0f);
	else
		out.ry.Set(0.0f, 1.0f, 0.0f);
	out.rx = CrossCameraAxes(out.ry, out.rz);
	out.rx.Normalize();
	out.ry = CrossCameraAxes(out.rz, out.rx);
	out.rl = m_pos;
}





// Blends the same values as TCameraPFF and also the roll angle.
void TCameraPFFR::Interp(const TCameraPFFR& to, float t, TCameraPFFR& out) const // FUNCTION: SHH 0x108715f0
{
	TCameraPFF::Interp(to, t, out);
	out.m_roll = m_roll + (to.m_roll - m_roll) * t;
}

// Builds the matrix that looks at the focus point and tilts it by the roll angle, in degrees. A roll of 0.1
// degrees or less is ignored.
void TCameraPFFR::GetMat(TMatrix4& out) const // FUNCTION: SHH 0x10871650
{
	TCameraPFF::GetMat(out);


	if (MAbs(m_roll) > 0.1f)
	{
		float c = MCos(m_roll * 0.017453292f);
		float s = MSin(m_roll * 0.017453292f);
		TMatrix4 rollMat(TVector(c, s, 0.0f), TVector(-s, c, 0.0f), TVector(0.0f, 0.0f, 1.0f), TVector(0.0f, 0.0f, 0.0f));

		out = rollMat * out;
	}
}




// Blends from this camera matrix to another. The rotation takes the shorter way round; position and field of
// view change in a straight line.
void TCameraMat::Interp(const TCameraMat& to, float t, TCameraMat& out) const // FUNCTION: SHH 0x10871950
{
	TQuat q1 = MQuatFromMatrix(m_mat);
	TQuat q2 = MQuatFromMatrix(to.m_mat);
	TQuat q3 = MQuatSlerp(q1, q2, t, true);
	out.m_mat = MMatrixFromQuat(q3);
	out.m_mat.rl = m_mat.rl + (to.m_mat.rl - m_mat.rl) * t;
	out.m_fov = m_fov + (to.m_fov - m_fov) * t;
}































// Starts a camera move given by position and rotation, which takes duration seconds along the chosen curve.
void TCameraInterpPRF::Init(TCameraPRF& start, TCameraPRF& end, TINTERPTYPE type, float duration) // FUNCTION: SHH 0x10871a80
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}

// Gets position, rotation and field of view for the current time of the move.
void TCameraInterpPRF::Get(TCameraPRF& out) const // FUNCTION: SHH 0x10871ae0
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}

// Gets the camera matrix for the current time, without the field of view.
void TCameraInterpPRF::GetMat(TMatrix4& out) const // FUNCTION: SHH 0x10871b30
{
	TCameraPRF camera;
	Get(camera);
	camera.GetMat(out);
}





// Starts a camera move given by position and focus point, which takes duration seconds along the chosen curve.
void TCameraInterpPFF::Init(TCameraPFF& start, TCameraPFF& end, TINTERPTYPE type, float duration) // FUNCTION: SHH 0x10871ba0
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}

// Gets position, focus point and field of view for the current time of the move.
void TCameraInterpPFF::Get(TCameraPFF& out) const // FUNCTION: SHH 0x10871c00
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}

// Gets a matrix that looks from the current position at the current focus point.
void TCameraInterpPFF::GetMat(TMatrix4& out) const // FUNCTION: SHH 0x10871c50
{
	TCameraPFF camera;
	Get(camera);
	camera.GetMat(out);
}





// Starts a camera move with position, focus point and roll, which takes duration seconds.
void TCameraInterpPFFR::Init(TCameraPFFR& start, TCameraPFFR& end, TINTERPTYPE type, float duration) // FUNCTION: SHH 0x10871d50
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}

// Gets position, focus point, field of view and roll for the current time of the move.
void TCameraInterpPFFR::Get(TCameraPFFR& out) const // FUNCTION: SHH 0x10871db0
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}

// Gets a matrix that looks at the current focus point, tilted by the current roll.
void TCameraInterpPFFR::GetMat(TMatrix4& out) const // FUNCTION: SHH 0x10871e00
{
	TCameraPFFR camera;
	Get(camera);
	camera.GetMat(out);
}





// Starts a camera move between two matrices, which takes duration seconds along the chosen curve.
void TCameraInterpMat::Init(TCameraMat& start, TCameraMat& end, TINTERPTYPE type, float duration) // FUNCTION: SHH 0x10871f10
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}

// Gets the blended matrix and field of view for the current time of the move.
void TCameraInterpMat::Get(TCameraMat& out) const // FUNCTION: SHH 0x10871f70
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}

// Gets only the blended matrix for the current time of the move.
void TCameraInterpMat::GetMat(TMatrix4& out) const // FUNCTION: SHH 0x10871fc0
{
	TCameraMat camera;
	Get(camera);
	camera.GetMat(out);
}
// FUNCTION: SHH 0x10872750 ??1TCameraPRF@@QAE@XZ
// FUNCTION: SHH 0x10872760 ??1TCameraPFF@@QAE@XZ
// FUNCTION: SHH 0x10872770 ??1TCameraPFFR@@QAE@XZ
// FUNCTION: SHH 0x10872780 ??1TCameraMat@@QAE@XZ
