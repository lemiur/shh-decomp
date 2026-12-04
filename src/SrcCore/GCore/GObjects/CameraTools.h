#ifndef CAMERATOOLS_H
#define CAMERATOOLS_H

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
	const T* GetCurPtr() const;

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
