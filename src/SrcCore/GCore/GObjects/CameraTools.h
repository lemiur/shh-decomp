#ifndef CAMERATOOLS_H
#define CAMERATOOLS_H

template <class T> void TemplateZero(T& vel);






































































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


	void Update(float elapsed);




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
