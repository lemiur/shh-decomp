#ifndef FXSTRIPINSTANCE_H
#define FXSTRIPINSTANCE_H

#include "FXInstance.h"
#include "FXStripSupport.h"

struct TFXStripTemplate;
struct TFXStripBuildData;
struct TRndTexture;

struct TFXStripInstance : public TFXInstance
{
	RTTI_DECLARE_NO_ID(TFXStripInstance, TFXInstance)
	virtual ~TFXStripInstance();
	virtual bool Init(TResource<TFXTemplate>& pTemplate);
	virtual int Tick(float elapsed, const TMatrix4& tmParent);
	virtual int Render(const TMatrix4& cameraPos, const TMatrix4& objectPos, float fade);
	virtual void Reset();
	virtual void Trigger();
	virtual void UnTrigger();
	void ShiftColor(const TRGBA& targetColor, float time);
	virtual bool SetTemplate(TResource<TFXTemplate>& pTemplate);
	virtual void RenderStrip(const TVector& cameraPos);
	virtual bool IsActive() const;
	virtual TFXType GetType() const { return FXSTRIP; }
	float GetAlphaMul() const { return m_alphaMul; }
	void SetAlphaMul(float alpha) { m_alphaMul = alpha; }
	int GetNumSegsAlive() const { return m_segList.GetSize(); }
	int GetTotalSegsCreated() const { return m_totalSegsCreated; }
	virtual bool GetEndFrameSegment(TFXStripSegment&) const { return false; }
	virtual bool RequiresFixedTick() const { return false; }
	virtual TString toString() const { return TString(static_cast<const char*>(0)); }
	virtual void GetOptionsList(TOptionsList&) {}
	virtual float GetAge() { return 0.0f; }
	virtual float GetNormalizedAge() { return 0.0f; }

	bool m_persistent;
	TRGBA m_stripColor;
	float m_normalzedAge;
	TResource<TFXStripTemplate> m_StripTemplate;

protected:
	TFXStripInstance(TResource<TFXStripTemplate>& pTemplate);
	enum { InitStripSegments = 16 };
	virtual void UpdateStrip(float elapsed);
	void RenderStripDebug();
	virtual void TickTextureFrame(float elapsed);
	virtual void TickInterpolators(float elapsed);
	virtual bool CheckDeletion();
	void PushNewSegment(const TFXStripSegment& seg);
	void InsertDegenerate(const TVector& start, const TVector& end);
	void RecordSegment(const TFXStripSegment& curSeg, const TFXStripSegment& nextSeg, TFXStripBuildData& buildData, int i);
	void RecordSegmentJoint(const TFXStripSegment& seg, const TFXStripBuildData& buildData);
	TResource<TRndTexture> GetCurrentTexture() const;

	bool m_active;
	bool m_cameraFacing;
	float m_alphaMul;
	float m_timeElapsed;
	float m_texFrameElapsed;
	int m_currentTextureFrame;
	TCircularArray<TFXStripSegment> m_segList;
	TFXStripInterpolator<float> m_fadeInSlider;
	TFXStripInterpolator<float> m_fadeOutSlider;
	TFXStripInterpolator<TRGBA> m_colorShifter;

private:
	int m_totalSegsCreated;
};

#endif
