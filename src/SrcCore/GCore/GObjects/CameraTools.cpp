#include "CameraTools.h"
#include "StdDynArray.hpp"
#include "StdMathVector.h"
#include "StdMathTrig.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
static const double kPi = 3.14159265358979323846f;
static const double kTwoPi = 6.28318530717958647692f;
static const double kNegativePi = -3.14159265358979323846f;
static const double kControlDeadZone = 0.1f;
static const double kControlInputRange = 0.8f;









// Returns the shortest signed angle from B to A in radians, between -pi and pi. Wraps only once, so both angles
// must lie in the same turn.
float TCameraTools::RadianDiff(const float& A, const float& B) // FUNCTION: SHH 0x10487cc0
{

	float diff = A - B;
	if (diff > kPi)
		diff -= kTwoPi;
	else if (diff < kNegativePi)
		diff += kTwoPi;
	return diff;
}



// Adds two angles in radians and wraps the sum once into the range 0 to 2 pi.
float TCameraTools::RadianAdd(const float& A, const float& B) // FUNCTION: SHH 0x10487d40
{

	float angle = A + B;
	if (angle > kTwoPi)
		angle -= kTwoPi;
	else if (angle < 0.0)
		angle += kTwoPi;
	return angle;
}



// Wraps an angle in radians into the range 0 to 2 pi. It adds or subtracts only one turn, so larger angles stay
// out of range.
float TCameraTools::RadianClamp(float A) // FUNCTION: SHH 0x10487dc0
{
	if (A > kTwoPi)
		A -= kTwoPi;
	else if (A < 0.0)
		A += kTwoPi;
	return A;
}




// Moves Src by AddValue, but by no more than Rate in either direction. Rate must be positive.
float TCameraTools::AddRate(float Src, float AddValue, float Rate) // FUNCTION: SHH 0x10487e20
{
	float change = 0.0f;
	if (AddValue > 0.0)
	{

		change = Rate;
		if (change > AddValue)
			change = AddValue;
	}
	else if (AddValue < 0.0)
	{
		change = -Rate;
		if (change < AddValue)
			change = AddValue;
	}
	return Src + change;
}



// Moves each axis of Src by AddValue, limited by the rate of that axis.
void TCameraTools::AddRate(TVector& Result, const TVector& Src, const TVector& AddValue, const TVector& Rate) // FUNCTION: SHH 0x10487ec0
{
	Result.x = AddRate(Src.x, AddValue.x, Rate.x);
	Result.y = AddRate(Src.y, AddValue.y, Rate.y);
	Result.z = AddRate(Src.z, AddValue.z, Rate.z);
}




// Returns in Dest the part of Delta that runs along Normal, which must have unit length.
void TCameraTools::Parallel(TVector& Dest, const TVector& Delta, const TVector& Normal) // FUNCTION: SHH 0x10487f50
{
	Dest = Normal * (Delta ^ Normal);
}









































// Computes the turn from vec to camVec in radians: yaw around the vertical axis (0 to 2 pi), the difference in
// pitch, and the full angle between the two. Oddly, a yaw between 180 and 270 degrees comes out as 0.
void TCameraTools::GetYawPitchFromVector(TVector& camVec, TVector& vec, float* yaw, float* pitch, float* angle, float epsilon) // FUNCTION: SHH 0x10487fa0
{
	TVector y1;
	y1 = vec;
	y1.y = 0.0f;
	TVector y2;
	y2 = camVec;
	y2.y = 0.0f;
	TVector y1x2;
	y1x2 = y1 % y2;
	float y1d2 = y1 ^ y2;
	if (y1d2 > epsilon || y1x2.y > epsilon)
		*yaw = MATan(y1d2, y1x2.y);
	else
		*yaw = 0.0f;

	TVector vnorm1;
	vnorm1 = vec.Normal();
	TVector vnorm2;
	vnorm2 = camVec.Normal();
	float p1 = MASin(vnorm1.y);
	float p2 = MASin(vnorm2.y);
	*pitch = p2 - p1;


	TVector vXcv = vec % camVec;
	*angle = MATan(vec ^ camVec, vXcv ^ vXcv.Normal());
}

// Applies a dead zone of 0.1 and a steep curve to a stick value, so small inputs have less effect.
float TCameraTools::CameraControlValue(float oldVal) // FUNCTION: SHH 0x10488290
{
	float sign = oldVal < 0.0 ? -1.0f : 1.0f;
	float value;
	float vala;
	float valb;

	oldVal = (oldVal < 0.0 ? -oldVal : oldVal) - kControlDeadZone;

	if (oldVal > 0.0)
	{
		oldVal /= kControlInputRange;
		vala = sign * oldVal * oldVal * oldVal;
		valb = vala * oldVal;
		value = sign * kControlDeadZone +
			(1.0 - IStandard->base.pIF->pDynamicParams->rangedAimWeight) * vala +
			(IStandard->base.pIF->pDynamicParams->rangedAimWeight) * valb;
	}
	else
		value = 0.0f;

	return value;
}


// Sets the vector to zero; used to clear the velocity of a TSmoother.
template <> void TemplateZero<TVector>(TVector& vel) { vel.x = 0.0f; vel.y = 0.0f; vel.z = 0.0f; } // FUNCTION: SHH 0x10488400
template <> void TemplateZero<TVector2>(TVector2& vel) { vel.x = 0.0f; vel.y = 0.0f; } // FUNCTION: SHH 0x10488440
template <> void TemplateZero<float>(float& vel) { vel = 0.0f; } // FUNCTION: SHH 0x10488470
// Converts a horizontal field of view for a 16:9 screen into the vertical one, both in degrees.
float ConvertFOV(float horizAngle) // FUNCTION: SHH 0x10488490
{
	float radians = horizAngle * 0.5f * (3.14159265358979323846f / 180.0f);
	float ratio = 9.0f / 16.0f;
	float vertFOVradians = MATan(1.0f, tanf(radians) * ratio);
	float vertFOV = vertFOVradians * 2.0 * static_cast<float>(180.0 / 3.14159265358979323846);
	return vertFOV;










}
// Drops the collected debug messages.
void TCameraDebugLogger::Clear() // FUNCTION: SHH 0x10488550
{
	m_msgs.Clear();
}


// Stores a coloured message for the next call to Output.
void TCameraDebugLogger::Add(const TString& str, const TRGBA& color) // FUNCTION: SHH 0x10488570
{

	m_msgs.Add(TColorString(color, str));

}
void TCameraDebugLogger::Output(TArray<TColorString>& dStrings, int indentLevel) // FUNCTION: SHH 0x10488610
{
	TString indentStr;
	for (int i = 0; i < indentLevel; ++i)
		indentStr.Append(' ');

	for (TColorString* pMsg = m_msgs.Begin(); pMsg != m_msgs.End(); ++pMsg)
	{
		if (indentLevel)
		{
			dStrings.Add(TColorString(pMsg->m_color, TString("%s%s", *indentStr, *pMsg->m_string)));
		}
		else
		{
			dStrings.Add(*pMsg);
		}
	}

	Clear();
}











































// Builds a camera matrix at orig that looks at target. The up direction comes from the old matrix or from the
// world. When the two points are the same, it keeps the forward direction of the old matrix.
TMatrix4 ConstructLookatMatrix(const TVector& orig, const TVector& target, const TMatrix4& oldMatrix, bool useOldMtxForRoll) // FUNCTION: SHH 0x10488790
{
	TVector z;
	z = target - orig;
	if (z.Normalize() == 0.0f)
		z = oldMatrix.rz;

	TVector y;
	if (useOldMtxForRoll)
	{
		y = oldMatrix.ry;
	}
	else
	{
		if (MAbs(z.y) >= 0.99999f)
			y.Set(0.0f, 0.0f, 1.0f);
		else
			y.Set(0.0f, 1.0f, 0.0f);
	}

	TVector x;
	x = Cross(y, z);
	x.Normalize();
	y = Cross(z, x);

	return TMatrix4(x, y, z, orig);
}
// Rotates a vector around the X axis; the angle is in radians.
void SpinViewAroundX(const float radians, TVector& v) // FUNCTION: SHH 0x104889c0
{
	float sine, cosine;
	cosine = cosf(radians);
	sine = sinf(radians);
	v.Set(v.x, v.y * cosine + v.z * -sine, v.y * sine + v.z * cosine);
}





// Rotates a vector around the vertical (Y) axis; the angle is in radians.
void SpinViewAroundY(const float radians, TVector& v) // FUNCTION: SHH 0x10488a90
{
	float sine, cosine;
	cosine = cosf(radians);
	sine = sinf(radians);
	v.Set(v.x * cosine + v.z * sine, v.y, v.x * -sine + v.z * cosine);
}


// Returns the signed angle in radians between two vectors, after projecting both onto the plane with normal n.
// Returns 0 when a vector has no length in that plane.
float GetVectorAngleOnPlane(const TVector& _v1, const TVector& _v2, const TVector& n) // FUNCTION: SHH 0x10488b60
{
	TVector v1(_v1);
	TVector v2(_v2);

	v1 -= n * (v1 ^ n);
	v2 -= n * (v2 ^ n);


	if (v1.Normalize() == 0.0 || v2.Normalize() == 0.0)
		return 0.0f;

	float dot = v1 ^ v2;
	float angle = MACos(dot);
	TVector cross = v1 % n;
	if ((v2 ^ cross) < 0.0)
		angle *= -1.0;
	return angle;
}



























// Rotates a matrix by an angle in radians around an axis, which must have unit length.
void ApplyRotation(TMatrix4& aMatrix, const TVector& vAxis, float fRadians) // FUNCTION: SHH 0x10488cb0
{
	float S = MSin(fRadians);
	float C = MCos(fRadians);

	TMatrix4 aMatrixRotation(true);

	aMatrixRotation.rx.x = vAxis.x * vAxis.x * (1.0 - C) + C;
	aMatrixRotation.rx.y = vAxis.x * vAxis.y * (1.0 - C) - vAxis.z * S;
	aMatrixRotation.rx.z = vAxis.x * vAxis.z * (1.0 - C) + vAxis.y * S;

	aMatrixRotation.ry.x = vAxis.x * vAxis.y * (1.0 - C) + vAxis.z * S;
	aMatrixRotation.ry.y = vAxis.y * vAxis.y * (1.0 - C) + C;
	aMatrixRotation.ry.z = vAxis.y * vAxis.z * (1.0 - C) - vAxis.x * S;

	aMatrixRotation.rz.x = vAxis.x * vAxis.z * (1.0 - C) - vAxis.y * S;
	aMatrixRotation.rz.y = vAxis.y * vAxis.z * (1.0 - C) + vAxis.x * S;
	aMatrixRotation.rz.z = vAxis.z * vAxis.z * (1.0 - C) + C;

	aMatrix *= aMatrixRotation;
}

// FUNCTION: SHH 0x104894a0 ?MASin@@YAMM@Z
// FUNCTION: SHH 0x104895c0 ?Clear@?$TArray@UTColorString@@@@QAEXXZ


// FUNCTION: SHH 0x10489530 ??ZTVector@@QAEAAU0@ABU0@@Z
