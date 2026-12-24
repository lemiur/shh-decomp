#ifndef RNDVISUALHINT_ADDLIGHT_H
#define RNDVISUALHINT_ADDLIGHT_H
#include <new>
#include "VisualHints/RndVisualHint.h"
#include "../RndColor.h"
#include "System/RndMemory.h"
#include "../../../Standard/StdMemory.h"

struct TRndLight;
struct TRndTexture;
struct TRndColor;
struct TRndProjectorLightShaderConstants;
struct TRndPixelLight;
// The projector and per-pixel lights that affect one object in a frame, at most 5 of each.
struct TRndLightBatch
{
	unsigned __int64 m_projectorKey;
	unsigned __int64 m_perPixelKey;
	unsigned short m_refCounter;
	unsigned char m_numProjectors;
	unsigned char m_numPerPixels;
	unsigned short m_numProjectorsUncapped;
	unsigned short m_numPerPixelsUncapped;
	TRndProjectorLightShaderConstants* m_pProjectorLights[5];
	TRndPixelLight* m_pPerPixelLights[5];
	void ClearBatch()
	{
		m_projectorKey = 0;
		m_perPixelKey = 0;
		m_refCounter = 0;
		m_numProjectors = 0;
		m_numPerPixels = 0;
		m_numProjectorsUncapped = 0;
		m_numPerPixelsUncapped = 0;
	}
};
// Persistent hint with an object's ambient colors and sun strength; no drawing code uses its light or texture.
struct TRndVisualHintP_AddLight : public TRndVisualHint
{
protected:
	const TRndLight* m_pLight;
	TRndColor* m_pAmbient;
	TRndTexture* m_pRadianceTexture;
	float m_beautyStrength;
	float m_sunStrength;

	void SetLight(const TRndLight* pLight, TRndColor* pAmbient, TRndTexture* pRadianceTexture, float beautyStrength, float sunStrength);

public:
	TRndVisualHintP_AddLight() { m_lifespan = RND_VISUALHINTLIFE_PERSISTENT; }
	TRndVisualHintP_AddLight(const TRndLight* pLight, TRndTexture* pRadianceTexture, float beautyStrength, unsigned int numAmbient);
	virtual ~TRndVisualHintP_AddLight(); void SetSunStrength(float sunStrength) { m_sunStrength = sunStrength; }
	const TRndLight* GetLight() { return m_pLight; }
	TRndColor* GetAmbient() { return m_pAmbient; }
	TRndTexture* GetRadianceTexture() { return m_pRadianceTexture; }
	float GetBeautyStrength() { return m_beautyStrength; }
	float GetSunStrength() { return m_sunStrength; }
};
// Temporary version of the added light; it lives in the frame's stack pool and is never freed by itself.
struct TRndVisualHintT_AddLight : public TRndVisualHintP_AddLight
{
	TRndVisualHintT_AddLight(const TRndLight* pLight, TRndTexture* pRadianceTexture, float beautyStrength, TRndColor* pAmbient, float sunStrength)
	{
		SetLight(pLight, pAmbient, pRadianceTexture, beautyStrength, sunStrength);
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
	}

	virtual ~TRndVisualHintT_AddLight() {}
	static void* operator new(size_t size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void*) {} // FUNCTION: SHH 0x1115b2a0
};
// Temporary hint that attaches a batch of lights to an object.
struct TRndVisualHintT_LightBatch : public TRndVisualHint
{
	TRndLightBatch* m_pBatchData;

	TRndVisualHintT_LightBatch(TRndLightBatch* pBatchData)
	{
		m_type = RND_VISUALHINT_LIGHTBATCH;
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
		m_pBatchData = pBatchData;
	}

	virtual ~TRndVisualHintT_LightBatch() {}
	static void* operator new(size_t size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void*) {}
};
// Creates a persistent light hint with room for numAmbient ambient colors, which the hint owns.
inline TRndVisualHintP_AddLight::TRndVisualHintP_AddLight(const TRndLight* pLight, TRndTexture* pRadianceTexture, float beautyStrength, unsigned int numAmbient)
{
	TRndColor* pAmbient = 0;
	if (numAmbient)
		pAmbient = new TRndColor[numAmbient];
	m_pLight = pLight;
	m_pAmbient = pAmbient;
	m_pRadianceTexture = pRadianceTexture;
	m_beautyStrength = beautyStrength;
	m_sunStrength = 1.0f;
	m_type = RND_VISUALHINT_ADDLIGHT;
	m_lifespan = RND_VISUALHINTLIFE_PERSISTENT;
}
// Frees the ambient colors; the light and the radiance texture are not owned.
inline TRndVisualHintP_AddLight::~TRndVisualHintP_AddLight() // FUNCTION: SHH 0x1115b240
{
	delete[] m_pAmbient;
	m_pAmbient = 0;
	m_pRadianceTexture = 0;
}

#endif
