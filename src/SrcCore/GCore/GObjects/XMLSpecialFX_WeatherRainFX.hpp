#ifndef XMLSPECIALFX_WEATHERRAINFX_HPP
#define XMLSPECIALFX_WEATHERRAINFX_HPP

#include "XMLSpecialFXObjects.h"
// Settings for rain: its strength and how that changes, the wind, and the splashes on the ground.
struct TWeatherRainFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x1036a3e0
	static const char* XML_GetName() { return "WeatherRain"; }
	// Starts disabled, with light wind and default splashes. Geometry blocks the rain.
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
	template <class T> void SerializeCommon(T& f);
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
// Returns a new copy of the rain settings, which the caller must delete.
inline TXMLSpecialFX* TWeatherRainFX::CreateCopy() // FUNCTION: SHH 0x1036aa80
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherRainFX* pNewFx = new TWeatherRainFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}
// Marks the rain and its fog as switched off. Ignores pFX.
inline void TWeatherRainFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x1036aa50
{
	m_enable = false;
	m_enableFog = false;
}
// Transfers the rain settings and limits the strengths of rain and fog to 0 to 1.
template <class T>
inline void TWeatherRainFX::SerializeCommon(T& f)
{
	f.XML_Attr("EnableFog", m_enableFog);
	f.XML_Attr("Intensity", m_intensity);
	f.XML_Attr("IntensityMin", m_intensityMin);
	f.XML_Attr("IntensityChangeTimeMin", m_changeTimeMin);
	f.XML_Attr("IntensityChangeTimeMax", m_changeTimeMax);
	f.XML_Attr("WindDirectionInDegrees", m_windDirection);
	f.XML_Attr("WindMagnitude", m_windMagnitude);
	f.XML_Attr("WindChangeTimeMin", m_windChangeMin);
	f.XML_Attr("WindChangeTimeMax", m_windChangeMax);
	f.XML_Attr("FogIntensity", m_weatherFogIntensity);
	f.XML_Attr("RainSoundFx", m_rainSoundFx);
	f.XML_Attr("RainSplashOpacity", m_rainSplashOpacity);
	f.XML_Attr("RainSplashSizeStart", m_rainSplashSizeStart);
	f.XML_Attr("RainSplashSizeEndMin", m_rainSplashSizeEndMin);
	f.XML_Attr("RainSplashSizeEndMax", m_rainSplashSizeEndMax);
	f.XML_Attr("RainSplashLifeSpanMin", m_rainSplashLifeSpanMin);
	f.XML_Attr("RainSplashLifeSpanMax", m_rainSplashLifeSpanMax);
	f.XML_Attr("RainSplashSpawningCharacterBias", m_rainSplashSpawningCharacterBias);
	f.XML_Attr("BlockableByGeometry", m_blockableByGeometry);

	if (m_intensity < 0.0)
		m_intensity = 0.0f;
	else if (m_intensity > 1.0)
		m_intensity = 1.0f;

	if (m_intensityMin < 0.0)
		m_intensityMin = 0.0f;
	else if (m_intensityMin > 1.0)
		m_intensityMin = 1.0f;

	if (m_weatherFogIntensity < 0.0)
		m_weatherFogIntensity = 0.0f;
	else if (m_weatherFogIntensity > 1.0)
		m_weatherFogIntensity = 1.0f;
}
// Transfers the rain settings to or from XML.
inline void TWeatherRainFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1036a400
{
	TXMLSpecialFX::XML_Serialize(f);
	SerializeCommon(f);
}
// Gives the rain settings to the effects editor.
inline void TWeatherRainFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x1036a430
{
	TXMLSpecialFX::Dbg_Serialize(f);
	SerializeCommon(f);
}




















// Copies all rain settings.
inline TXMLSpecialFX& TWeatherRainFX::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x1036ab50
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TWeatherRainFX& other = static_cast<const TWeatherRainFX&>(otherEffect);

	m_enableFog = other.m_enableFog;
	m_intensity = other.m_intensity;
	m_intensityMin = other.m_intensityMin;
	m_changeTimeMin = other.m_changeTimeMin;
	m_changeTimeMax = other.m_changeTimeMax;
	m_windDirection = other.m_windDirection;
	m_windMagnitude = other.m_windMagnitude;
	m_windChangeMin = other.m_windChangeMin;
	m_windChangeMax = other.m_windChangeMax;
	m_weatherFogIntensity = other.m_weatherFogIntensity;
	m_rainSoundFx = other.m_rainSoundFx;
	m_rainSplashOpacity = other.m_rainSplashOpacity;
	m_rainSplashSizeStart = other.m_rainSplashSizeStart;
	m_rainSplashSizeEndMin = other.m_rainSplashSizeEndMin;
	m_rainSplashSizeEndMax = other.m_rainSplashSizeEndMax;
	m_rainSplashLifeSpanMin = other.m_rainSplashLifeSpanMin;
	m_rainSplashLifeSpanMax = other.m_rainSplashLifeSpanMax;
	m_rainSplashSpawningCharacterBias = other.m_rainSplashSpawningCharacterBias;
	m_blockableByGeometry = other.m_blockableByGeometry;

	return *this;
}
// Blends the rain settings. Switches count as on while either the old or the new setting is on.
inline bool TWeatherRainFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x1036a460
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TWeatherRainFX* pTarget = static_cast<TWeatherRainFX*>(pTargetFXState);
	TWeatherRainFX* pPrev = static_cast<TWeatherRainFX*>(pPrevEntry);

	m_intensity = InterpolateValue(pPrev->m_intensity, pTarget->m_intensity, MixRatio);
	m_intensityMin = InterpolateValue(pPrev->m_intensityMin, pTarget->m_intensityMin, MixRatio);
	m_changeTimeMin = InterpolateValue(pPrev->m_changeTimeMin, pTarget->m_changeTimeMin, MixRatio);
	m_changeTimeMax = InterpolateValue(pPrev->m_changeTimeMax, pTarget->m_changeTimeMax, MixRatio);
	m_windDirection = InterpolateValue(pPrev->m_windDirection, pTarget->m_windDirection, MixRatio);
	m_windMagnitude = InterpolateValue(pPrev->m_windMagnitude, pTarget->m_windMagnitude, MixRatio);
	m_windChangeMin = InterpolateValue(pPrev->m_windChangeMin, pTarget->m_windChangeMin, MixRatio);
	m_windChangeMax = InterpolateValue(pPrev->m_windChangeMax, pTarget->m_windChangeMax, MixRatio);
	m_weatherFogIntensity = InterpolateValue(pPrev->m_weatherFogIntensity, pTarget->m_weatherFogIntensity, MixRatio);

	m_rainSplashOpacity = InterpolateValue(pPrev->m_rainSplashOpacity, pTarget->m_rainSplashOpacity, MixRatio);
	m_rainSplashSizeStart = InterpolateValue(pPrev->m_rainSplashSizeStart, pTarget->m_rainSplashSizeStart, MixRatio);
	m_rainSplashSizeEndMin = InterpolateValue(pPrev->m_rainSplashSizeEndMin, pTarget->m_rainSplashSizeEndMin, MixRatio);
	m_rainSplashSizeEndMax = InterpolateValue(pPrev->m_rainSplashSizeEndMax, pTarget->m_rainSplashSizeEndMax, MixRatio);
	m_rainSplashLifeSpanMin = InterpolateValue(pPrev->m_rainSplashLifeSpanMin, pTarget->m_rainSplashLifeSpanMin, MixRatio);
	m_rainSplashLifeSpanMax = InterpolateValue(pPrev->m_rainSplashLifeSpanMax, pTarget->m_rainSplashLifeSpanMax, MixRatio);
	m_rainSplashSpawningCharacterBias = InterpolateValue(pPrev->m_rainSplashSpawningCharacterBias, pTarget->m_rainSplashSpawningCharacterBias, MixRatio);

	m_enableFog = pTarget->m_enableFog || pPrev->m_enableFog;
	m_rainSoundFx = pTarget->m_rainSoundFx;
	m_enable = pTarget->m_enable || pPrev->m_enable;
	m_blockableByGeometry = pTarget->m_blockableByGeometry || pPrev->m_blockableByGeometry;
	return true;
}

#endif
