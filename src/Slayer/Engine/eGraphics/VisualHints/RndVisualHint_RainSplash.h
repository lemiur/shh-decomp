#ifndef RNDVISUALHINT_RAINSPLASH_H
#define RNDVISUALHINT_RAINSPLASH_H

#include "VisualHints/RndVisualHint.h"
#include "System/RndMemory.h"
#include "../../../Standard/StdMathVector.h"

struct TRndProjectorLight;
struct TRndTexture;

struct TRndVisualHintP_WeatherData : public TRndVisualHint
{
	unsigned int m_blockerFlags;
	TVector m_gridCenter;
	TVector2 m_offset;
	float m_depthToWorldCoefficients[4];
	float m_projToDepthCoefficients[4];
	float m_cameraHeight;
	TRndProjectorLight* m_pProjectorLight;
	TRndTexture* m_pDepthTexture;

	TRndVisualHintP_WeatherData(const TVector& gridCenter, const TVector2& offset)
		: m_cameraHeight(0.0f), m_pProjectorLight(0), m_pDepthTexture(0)
	{
		m_type = RND_VISUALHINT_WEATHER_DATA;
		m_lifespan = RND_VISUALHINTLIFE_PERSISTENT;
		m_gridCenter = gridCenter;
		m_offset = offset;
		m_blockerFlags = 0;
	}

	virtual ~TRndVisualHintP_WeatherData() {}
	bool IsBlockable() const { return m_blockerFlags != 0; }
	unsigned int GetBlockableFlags() const { return m_blockerFlags; }
	void SetBlockableFlags(unsigned int flags) { m_blockerFlags = flags; }
	const TVector& GetGridCenter() const { return m_gridCenter; }
	void SetGridCenter(const TVector& center) { m_gridCenter = center; }
	const TVector2& GetOffset() const { return m_offset; }
	void SetCameraHeight(float height) { m_cameraHeight = height; }
	void SetProjectorLight(TRndProjectorLight* pLight) { m_pProjectorLight = pLight; }
	void SetDepthTexture(TRndTexture* pTexture) { m_pDepthTexture = pTexture; }
	void SetDepthToWorldCoefficients(const float* pCoeffs) { for (unsigned int i = 0; i < 4; ++i) m_depthToWorldCoefficients[i] = pCoeffs[i]; }
	void SetProjToDepthCoefficients(const float* pCoeffs) { for (unsigned int i = 0; i < 4; ++i) m_projToDepthCoefficients[i] = pCoeffs[i]; }
	const float* GetDepthToWorldCoefficients() const { return m_depthToWorldCoefficients; }
	const float* GetProjToDepthCoefficients() const { return m_projToDepthCoefficients; }
	float GetCameraHeight() const { return m_cameraHeight; }
	TRndProjectorLight* GetProjectorLight() { return m_pProjectorLight; }
	TRndTexture* GetDepthTexture() { return m_pDepthTexture; }
};

struct TRndVisualHintT_WeatherData : public TRndVisualHintP_WeatherData
{
	TRndVisualHintT_WeatherData(const TVector& gridCenter, const TVector2& offset);
	virtual ~TRndVisualHintT_WeatherData() {}
	static void* operator new(size_t size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void*) {} // FUNCTION: SHH 0x1115b4f0
	virtual TRndVisualHint* Duplicate();
};

#endif
