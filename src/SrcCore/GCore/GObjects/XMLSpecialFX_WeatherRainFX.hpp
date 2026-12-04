#ifndef XMLSPECIALFX_WEATHERRAINFX_HPP
#define XMLSPECIALFX_WEATHERRAINFX_HPP

#include "XMLSpecialFXObjects.h"

struct TWeatherRainFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x1036a3e0
	static const char* XML_GetName() { return "WeatherRain"; }

	TWeatherRainFX() // FUNCTION: SHH 0x1036a1e0
		: TXMLSpecialFX(XML_SFX_WEATHER_RAIN),
		  m_enableFog(false),
		  m_intensity(0.0f),
		  m_intensityMin(0.0f),
		  m_changeTimeMin(0.0f),
		  m_changeTimeMax(0.0f),
		  m_windDirection(0.0f),
		  m_windMagnitude(0.2f),
		  m_windChangeMin(0.0f),
		  m_windChangeMax(0.0f),
		  m_weatherFogIntensity(0.0f),
		  m_rainSplashOpacity(55.0f),
		  m_rainSplashSizeStart(1.5f),
		  m_rainSplashSizeEndMin(4.0f),
		  m_rainSplashSizeEndMax(7.0f),
		  m_rainSplashLifeSpanMin(0.17f),
		  m_rainSplashLifeSpanMax(0.25f),
		  m_rainSplashSpawningCharacterBias(0.02f),
		  m_blockableByGeometry(true)
	{}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x1036aa30
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x1036aa40
	virtual void Release(TRndVFX* pFX);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);

	bool m_enableFog; /* +0x014 */
	float m_intensity; /* +0x018 */
	float m_intensityMin; /* +0x01C */
	float m_changeTimeMin; /* +0x020 */
	float m_changeTimeMax; /* +0x024 */
	float m_windDirection; /* +0x028 */
	float m_windMagnitude; /* +0x02C */
	float m_windChangeMin; /* +0x030 */
	float m_windChangeMax; /* +0x034 */
	float m_weatherFogIntensity; /* +0x038 */
	TString m_rainSoundFx; /* +0x03C */
	float m_rainSplashOpacity; /* +0x040 */
	float m_rainSplashSizeStart; /* +0x044 */
	float m_rainSplashSizeEndMin; /* +0x048 */
	float m_rainSplashSizeEndMax; /* +0x04C */
	float m_rainSplashLifeSpanMin; /* +0x050 */
	float m_rainSplashLifeSpanMax; /* +0x054 */
	float m_rainSplashSpawningCharacterBias; /* +0x058 */
	bool m_blockableByGeometry; /* +0x05C */
}; // sizeof 0x60

#include "StdMem_Track.h"

inline TXMLSpecialFX* TWeatherRainFX::CreateCopy() // FUNCTION: SHH 0x1036aa80
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherRainFX* pNewFx = new TWeatherRainFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

#endif
