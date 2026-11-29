#ifndef RNDVISUALHINT_ADDLIGHT_H
#define RNDVISUALHINT_ADDLIGHT_H

#include "RndVisualHint.h"
#include "../system/RndMemory.h"
#include "../../../Standard/StdMemory.h"

struct TRndLight;
struct TRndTexture;
struct TRndColor;
struct TRndLightBatch;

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
	TRndVisualHintP_AddLight();
	TRndVisualHintP_AddLight(const TRndLight* pLight, TRndTexture* pRadianceTexture, float beautyStrength, unsigned int numAmbient);
	virtual ~TRndVisualHintP_AddLight();
	const TRndLight* GetLight() { return m_pLight; }
	TRndColor* GetAmbient() { return m_pAmbient; }
	TRndTexture* GetRadianceTexture() { return m_pRadianceTexture; }
	float GetBeautyStrength() { return m_beautyStrength; }
	float GetSunStrength() { return m_sunStrength; }
};

struct TRndVisualHintT_AddLight : public TRndVisualHintP_AddLight
{
	TRndVisualHintT_AddLight(const TRndLight* pLight, TRndTexture* pRadianceTexture, float beautyStrength, TRndColor* pAmbient, float sunStrength)
	{
		SetLight(pLight, pAmbient, pRadianceTexture, beautyStrength, sunStrength);
		m_lifespan = RND_VISUALHINTLIFE_TEMPORARY;
	}

	virtual ~TRndVisualHintT_AddLight() {}
	static void* operator new(size_t size) { return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16); }
	static void operator delete(void*) {} // STUB: SHH 0x1115b2a0 // The add-light destruction path is incomplete and the unit does not emit this symbol.
};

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

#endif
