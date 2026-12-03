#ifndef XMLSPECIALFX_HEATHAZEFX_HPP
#define XMLSPECIALFX_HEATHAZEFX_HPP

#include "XMLSpecialFXObjects.h"

struct TRndVFXHeatHaze;

struct THeatHazeFX : public TXMLSpecialFX
{
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
	THeatHazeFX();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual TXMLSpecialFX* CreateCopy();
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	virtual void PreCacheResources();
	virtual void LockResources();
	TRndVFXHeatHaze* m_pHeatHazeEffect;
	float m_distanceFalloffExponent;
	float m_pixelDistortionRange;
	float m_speedMultiplier;
	float m_perlinUVScale;
	float m_skyboxBlendFactor;
};

#endif
