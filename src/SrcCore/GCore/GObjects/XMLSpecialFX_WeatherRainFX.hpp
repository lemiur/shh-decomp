#ifndef XMLSPECIALFX_WEATHERRAINFX_HPP
#define XMLSPECIALFX_WEATHERRAINFX_HPP

#include "XMLSpecialFXObjects.h"

struct TWeatherRainFX : public TXMLSpecialFX
{
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
	TWeatherRainFX();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	bool m_enableFog;
	float m_intensity;
	float m_intensityMin;
	float m_changeTimeMin;
	float m_changeTimeMax;
	float m_windDirection;
	float m_windMagnitude;
	float m_windChangeMin;
	float m_windChangeMax;
	float m_weatherFogIntensity;
	TString m_rainSoundFx;
	float m_rainSplashOpacity;
	float m_rainSplashSizeStart;
	float m_rainSplashSizeEndMin;
	float m_rainSplashSizeEndMax;
	float m_rainSplashLifeSpanMin;
	float m_rainSplashLifeSpanMax;
	float m_rainSplashSpawningCharacterBias;
	bool m_blockableByGeometry;
};

#endif
