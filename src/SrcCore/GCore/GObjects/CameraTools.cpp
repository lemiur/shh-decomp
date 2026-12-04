#include "CameraTools.h"
#include "StdDynArray.hpp"
#include "StdMathVector.h"



static const double kPi = 3.14159265358979323846f;
static const double kTwoPi = 6.28318530717958647692f;
static const double kNegativePi = -3.14159265358979323846f;













float TCameraTools::RadianDiff(const float& A, const float& B) // FUNCTION: SHH 0x10487cc0
{

	float diff = A - B;
	if (diff > kPi)
		diff -= kTwoPi;
	else if (diff < kNegativePi)
		diff += kTwoPi;
	return diff;
}




float TCameraTools::RadianAdd(const float& A, const float& B) // FUNCTION: SHH 0x10487d40
{

	float angle = A + B;
	if (angle > kTwoPi)
		angle -= kTwoPi;
	else if (angle < 0.0)
		angle += kTwoPi;
	return angle;
}





float TCameraTools::RadianClamp(float A) // FUNCTION: SHH 0x10487dc0
{
	if (A > kTwoPi)
		A -= kTwoPi;
	else if (A < 0.0)
		A += kTwoPi;
	return A;
}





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




void TCameraTools::AddRate(TVector& Result, const TVector& Src, const TVector& AddValue, const TVector& Rate) // FUNCTION: SHH 0x10487ec0
{
	Result.x = AddRate(Src.x, AddValue.x, Rate.x);
	Result.y = AddRate(Src.y, AddValue.y, Rate.y);
	Result.z = AddRate(Src.z, AddValue.z, Rate.z);
}





void TCameraTools::Parallel(TVector& Dest, const TVector& Delta, const TVector& Normal) // FUNCTION: SHH 0x10487f50
{
	Dest = Normal * (Delta ^ Normal);
}






































































template <> void TemplateZero<TVector>(TVector& vel) { vel.x = 0.0f; vel.y = 0.0f; vel.z = 0.0f; } // FUNCTION: SHH 0x10488400
template <> void TemplateZero<TVector2>(TVector2& vel) { vel.x = 0.0f; vel.y = 0.0f; } // FUNCTION: SHH 0x10488440
template <> void TemplateZero<float>(float& vel) { vel = 0.0f; } // FUNCTION: SHH 0x10488470

float ConvertFOV(float horizAngle) // STUB: SHH 0x10488490 // Retail inlines MATan with different local storage and a separate return path.
{
	float halfAngle = horizAngle * 0.5f * (3.14159265358979323846f / 180.0f);









	float ratio = 9.0f / 16.0f;
	float tangent = tanf(halfAngle);
	float angle = atan2f(tangent * ratio, 1.0f);
	float verticalAngle = angle < 0.0f ? static_cast<float>(angle + kTwoPi) : angle;
	return verticalAngle * 2.0 * static_cast<float>(180.0 / 3.14159265358979323846);
}

void TCameraDebugLogger::Clear() // FUNCTION: SHH 0x10488550
{
	m_msgs.Clear();
}



void TCameraDebugLogger::Add(const TString& str, const TRGBA& color) // FUNCTION: SHH 0x10488570
{

	m_msgs.Add(TColorString(color, str));

}

































































void SpinViewAroundX(const float radians, TVector& v) // FUNCTION: SHH 0x104889c0
{
	float sine, cosine;
	cosine = cosf(radians);
	sine = sinf(radians);
	v.Set(v.x, v.y * cosine + v.z * -sine, v.y * sine + v.z * cosine);
}






void SpinViewAroundY(const float radians, TVector& v) // FUNCTION: SHH 0x10488a90
{
	float sine, cosine;
	cosine = cosf(radians);
	sine = sinf(radians);
	v.Set(v.x * cosine + v.z * sine, v.y, v.x * -sine + v.z * cosine);
}



















































// FUNCTION: SHH 0x104895c0 ?Clear@?$TArray@UTColorString@@@@QAEXXZ
template void TArray<TColorString>::Clear();
