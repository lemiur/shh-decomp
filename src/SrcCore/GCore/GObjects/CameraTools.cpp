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




















void TCameraDebugLogger::Clear() // FUNCTION: SHH 0x10488550
{
	m_msgs.Clear();
}



void TCameraDebugLogger::Add(const TString& str, const TRGBA& color) // FUNCTION: SHH 0x10488570
{

	m_msgs.Add(TColorString(color, str));

}








































































































































// FUNCTION: SHH 0x104895c0 ?Clear@?$TArray@UTColorString@@@@QAEXXZ
template void TArray<TColorString>::Clear();
