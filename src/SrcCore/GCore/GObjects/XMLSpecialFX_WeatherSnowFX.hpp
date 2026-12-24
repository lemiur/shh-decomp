#ifndef XMLSPECIALFX_WEATHERSNOWFX_HPP
#define XMLSPECIALFX_WEATHERSNOWFX_HPP

#include "XMLSpecialFXObjects.h"
// Settings for snow: its strength and how that changes, the wind, and the size and fall of the flakes.
struct TWeatherSnowFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x1036b100
	static const char* XML_GetName() { return "WeatherSnow"; }
	// Starts disabled, with light wind and flakes that live about 7 seconds. Geometry blocks the snow.
	TWeatherSnowFX() // FUNCTION: SHH 0x1036af30
		: TXMLSpecialFX(XML_SFX_WEATHER_SNOW),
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
		  m_snowSizeMin(1.5f),
		  m_snowSizeMax(3.5f),
		  m_snowLifeSpanMin(6.5f),
		  m_snowLifeSpanMax(7.8f),
		  m_snowGravityMin(0.2f),
		  m_snowGravityMax(0.25f),
		  m_snowDensityMin(0.75f),
		  m_snowDensityMax(1.0f),
		  m_blockableByGeometry(true)
	{}
	template <class T> void CommonSerialize(T& f);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x1036b780
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x1036b790
	virtual void Release(TRndVFX* pFX) { m_enable = false; } // FUNCTION: SHH 0x1036b7a0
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
	float m_snowSizeMin; /* +0x03C */
	float m_snowSizeMax; /* +0x040 */
	float m_snowLifeSpanMin; /* +0x044 */
	float m_snowLifeSpanMax; /* +0x048 */
	float m_snowGravityMin; /* +0x04C */
	float m_snowGravityMax; /* +0x050 */
	float m_snowDensityMin; /* +0x054 */
	float m_snowDensityMax; /* +0x058 */
	bool m_blockableByGeometry; /* +0x05C */
}; // sizeof 0x60

#include "StdMem_Track.h"
// Returns a new copy of the snow settings, which the caller must delete.
inline TXMLSpecialFX* TWeatherSnowFX::CreateCopy() // FUNCTION: SHH 0x1036b7c0
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherSnowFX* pNewFx = new TWeatherSnowFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}
// Transfers the snow settings and limits the strengths of snow and fog to 0 to 1.
template <class T>
inline void TWeatherSnowFX::CommonSerialize(T& f)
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
	f.XML_Attr("SnowSizeMin", m_snowSizeMin);
	f.XML_Attr("SnowSizeMax", m_snowSizeMax);
	f.XML_Attr("SnowLifeSpanMin", m_snowLifeSpanMin);
	f.XML_Attr("SnowLifeSpanMax", m_snowLifeSpanMax);
	f.XML_Attr("SnowGravityMin", m_snowGravityMin);
	f.XML_Attr("SnowGravityMax", m_snowGravityMax);
	f.XML_Attr("SnowDensityMin", m_snowDensityMin);
	f.XML_Attr("SnowDensityMax", m_snowDensityMax);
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
// Transfers the snow settings to or from XML.
inline void TWeatherSnowFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1036b120
{
	TXMLSpecialFX::XML_Serialize(f);
	CommonSerialize(f);
}
// Gives the snow settings to the effects editor.
inline void TWeatherSnowFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x1036b150
{
	TXMLSpecialFX::Dbg_Serialize(f);
	CommonSerialize(f);
}
























// Copies all snow settings.
inline TXMLSpecialFX& TWeatherSnowFX::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x1036b890
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TWeatherSnowFX& other = static_cast<const TWeatherSnowFX&>(otherEffect);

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
	m_snowSizeMin = other.m_snowSizeMin;
	m_snowSizeMax = other.m_snowSizeMax;
	m_snowLifeSpanMin = other.m_snowLifeSpanMin;
	m_snowLifeSpanMax = other.m_snowLifeSpanMax;
	m_snowGravityMin = other.m_snowGravityMin;
	m_snowGravityMax = other.m_snowGravityMax;
	m_snowDensityMin = other.m_snowDensityMin;
	m_snowDensityMax = other.m_snowDensityMax;
	m_blockableByGeometry = other.m_blockableByGeometry;

	return *this;
}
// Blends the snow settings. Switches count as on while either the old or the new setting is on.
inline bool TWeatherSnowFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x1036b180
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TWeatherSnowFX* pTarget = static_cast<TWeatherSnowFX*>(pTargetFXState);
	TWeatherSnowFX* pPrev = static_cast<TWeatherSnowFX*>(pPrevEntry);

	m_intensity = InterpolateValue(pPrev->m_intensity, pTarget->m_intensity, MixRatio);
	m_intensityMin = InterpolateValue(pPrev->m_intensityMin, pTarget->m_intensityMin, MixRatio);
	m_changeTimeMin = InterpolateValue(pPrev->m_changeTimeMin, pTarget->m_changeTimeMin, MixRatio);
	m_changeTimeMax = InterpolateValue(pPrev->m_changeTimeMax, pTarget->m_changeTimeMax, MixRatio);
	m_windDirection = InterpolateValue(pPrev->m_windDirection, pTarget->m_windDirection, MixRatio);
	m_windMagnitude = InterpolateValue(pPrev->m_windMagnitude, pTarget->m_windMagnitude, MixRatio);
	m_windChangeMin = InterpolateValue(pPrev->m_windChangeMin, pTarget->m_windChangeMin, MixRatio);
	m_windChangeMax = InterpolateValue(pPrev->m_windChangeMax, pTarget->m_windChangeMax, MixRatio);
	m_weatherFogIntensity = InterpolateValue(pPrev->m_weatherFogIntensity, pTarget->m_weatherFogIntensity, MixRatio);

	m_snowSizeMin = InterpolateValue(pPrev->m_snowSizeMin, pTarget->m_snowSizeMin, MixRatio);
	m_snowSizeMax = InterpolateValue(pPrev->m_snowSizeMax, pTarget->m_snowSizeMax, MixRatio);
	m_snowLifeSpanMin = InterpolateValue(pPrev->m_snowLifeSpanMin, pTarget->m_snowLifeSpanMin, MixRatio);
	m_snowLifeSpanMax = InterpolateValue(pPrev->m_snowLifeSpanMax, pTarget->m_snowLifeSpanMax, MixRatio);
	m_snowGravityMin = InterpolateValue(pPrev->m_snowGravityMin, pTarget->m_snowGravityMin, MixRatio);
	m_snowGravityMax = InterpolateValue(pPrev->m_snowGravityMax, pTarget->m_snowGravityMax, MixRatio);
	m_snowDensityMin = InterpolateValue(pPrev->m_snowDensityMin, pTarget->m_snowDensityMin, MixRatio);
	m_snowDensityMax = InterpolateValue(pPrev->m_snowDensityMax, pTarget->m_snowDensityMax, MixRatio);

	m_enableFog = pTarget->m_enableFog || pPrev->m_enableFog;
	m_enable = pTarget->m_enable || pPrev->m_enable;
	m_blockableByGeometry = pTarget->m_blockableByGeometry || pPrev->m_blockableByGeometry;
	return true;
}

#endif
