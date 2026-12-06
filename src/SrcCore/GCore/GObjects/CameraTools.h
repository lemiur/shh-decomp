#ifndef CAMERATOOLS_H
#define CAMERATOOLS_H
#include "GOTypes.h"
template <class T> void TemplateZero(T& vel);

template <class T>
inline T Smooth(const T& from, const T& to, T& vel, float smoothTime, float elapsed)
{
	if (0.0 == smoothTime)
	{
		return to;
	}
	float omega = (float)(2.0 / smoothTime);
	float x = (float)((double)omega * elapsed);
	float exp = (float)(1.0 / (1.0 + x + 0.48f * (double)x * x + 0.235f * (double)x * x * x));
	T change = from - to;
	T temp = (vel + change * omega) * elapsed;
	vel = (vel - temp * omega) * exp;
	return to + (change + temp) * exp;
}


struct TRGBA;
struct TString;
struct TVector;
struct TVector2;

template <> void TemplateZero<TVector>(TVector& vel);
template <> void TemplateZero<TVector2>(TVector2& vel);
template <> void TemplateZero<float>(float& vel);

struct TCameraTools
{
	static float RadianDiff(const float& A, const float& B);
	static float RadianAdd(const float& A, const float& B);
	static float RadianClamp(float A);
	static float AddRate(float Src, float AddValue, float Rate);
	static void AddRate(TVector& Result, const TVector& Src, const TVector& AddValue, const TVector& Rate);
	static void GetYawPitchFromVector(TVector& camVec, TVector& vec, float* yaw, float* pitch, float* angle, float epsilon);
	static void Parallel(TVector& Dest, const TVector& Delta, const TVector& Normal);
	static float CameraControlValue(float oldVal);
};

void ApplyRotation(TMatrix4& aMatrix, const TVector& vAxis, float fRadians);

struct TCameraDebugLogger
{
	void Clear();
	void Add(const TString& str, const TRGBA& color);
	void Output(TArray<TColorString>& dStrings, int indentLevel);

protected:
	TArray<TColorString> m_msgs;
};

void SpinViewAroundX(float deg, TVector& v);
void SpinViewAroundY(float deg, TVector& v);
float ConvertFOV(float horizAngle);
TMatrix4 ConstructLookatMatrix(const TVector& orig, const TVector& target, const TMatrix4& oldMatrix, bool useOldMtxForRoll);
float GetVectorAngleOnPlane(const TVector& v1, const TVector& v2, const TVector& normal);





















template <class T>
class TSmoother
{
public:
	TSmoother(float smoothTime = 1.0f) : m_smoothTime(smoothTime) {}
	TSmoother(const T& value, float smoothTime);
	~TSmoother() {}




	void Reset(const T& toValue) { m_target = toValue; m_cur = m_target; TemplateZero(m_vel); }
	void SetNewTarget(const T& newTarget) { m_target = newTarget; }
	T GetTarget() const;
	const T* GetCurPtr() const { return &m_cur; }

	T GetCur() const { return m_cur; }
	T GetAndUpdate(float elapsed) { Update(elapsed); return m_cur; }
	const T* GetPtrAndUpdate(float elapsed);
	void ResetAndRemember(const T& value);
	void ResetToRememberedValue();


	void Update(float elapsed)
	{
		if (m_smoothTime != 0.0) m_cur = Smooth(m_cur, m_target, m_vel, m_smoothTime, elapsed);
		else m_cur = m_target;
	}
	void SetSmoothTime(float seconds) { m_smoothTime = seconds; }
	float GetSmoothTime() const;
	float& SmoothTime();
	float GetDistToTarget() const;
	void SmoothBackToCurFrom(const T& fromValue);

protected:
	T m_rememberedValue;
	float m_smoothTime;
	T m_cur;
	T m_target;
	T m_vel;
};

#endif
