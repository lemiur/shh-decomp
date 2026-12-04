#ifndef XMLSPECIALFX_WEATHERFOGFX_HPP
#define XMLSPECIALFX_WEATHERFOGFX_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherFog.h"

struct TWeatherFogFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x103674a0
	static const char* XML_GetName() { return "WeatherFog"; }

	TWeatherFogFX() // FUNCTION: SHH 0x10368190
		: TXMLSpecialFX(XML_SFX_WEATHER_FOG)
	{}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368080
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368090
	virtual void Release(TRndVFX* pFX) { m_enable = false; } // FUNCTION: SHH 0x103680a0
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	template <class T> void Serialize(T& f);
	TRndWeatherFog::Settings m_Settings; /* +0x020 */
}; // sizeof 0xE0

#include "StdMem_Track.h"

inline TXMLSpecialFX* TWeatherFogFX::CreateCopy() // FUNCTION: SHH 0x103680c0
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherFogFX* pNewFx = new TWeatherFogFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

template <class T>
void TWeatherFogFX::Serialize(T& f)
{
	f.XML_Attr("TurbulenceSpeed3", m_Settings.m_TurbulanceSpeed[3]);
	f.XML_Attr("TurbulenceSpeed2", m_Settings.m_TurbulanceSpeed[2]);
	f.XML_Attr("TurbulenceSpeed1", m_Settings.m_TurbulanceSpeed[1]);
	f.XML_Attr("TurbulenceSpeed0", m_Settings.m_TurbulanceSpeed[0]);

	f.XML_Attr("TurbulenceMagnitude3", m_Settings.m_TurbulanceMagnitude[3]);
	f.XML_Attr("TurbulenceMagnitude2", m_Settings.m_TurbulanceMagnitude[2]);
	f.XML_Attr("TurbulenceMagnitude1", m_Settings.m_TurbulanceMagnitude[1]);
	f.XML_Attr("TurbulenceMagnitude0", m_Settings.m_TurbulanceMagnitude[0]);

	f.XML_Attr("OctaveBlendWeightsSpeed", m_Settings.m_OctaveBlendWeightsSpeed);

	f.XML_Attr("OctaveBlendWeightBase3", m_Settings.m_OctaveBlendWeightBases[3]);
	f.XML_Attr("OctaveBlendWeightBase2", m_Settings.m_OctaveBlendWeightBases[2]);
	f.XML_Attr("OctaveBlendWeightBase1", m_Settings.m_OctaveBlendWeightBases[1]);
	f.XML_Attr("OctaveBlendWeightBase0", m_Settings.m_OctaveBlendWeightBases[0]);

	f.XML_Attr("OctaveBlendWeightMagnitude3", m_Settings.m_OctaveBlendWeightMagnitudes[3]);
	f.XML_Attr("OctaveBlendWeightMagnitude2", m_Settings.m_OctaveBlendWeightMagnitudes[2]);
	f.XML_Attr("OctaveBlendWeightMagnitude1", m_Settings.m_OctaveBlendWeightMagnitudes[1]);
	f.XML_Attr("OctaveBlendWeightMagnitude0", m_Settings.m_OctaveBlendWeightMagnitudes[0]);


	f.XML_Attr("WindSpeedZ", m_Settings.m_WorldSpaceScrollSpeed.z);
	f.XML_Attr("WindSpeedY", m_Settings.m_WorldSpaceScrollSpeed.y);
	f.XML_Attr("WindSpeedX", m_Settings.m_WorldSpaceScrollSpeed.x);

	f.XML_Attr("DepthNearMaxDensity", m_Settings.m_DepthNearMaxDensity);
	f.XML_Attr("DepthNearRange", m_Settings.m_DepthNearRange);
	f.XML_Attr("DepthNear", m_Settings.m_DepthNear);

	f.XML_Attr("DepthFarMinDensity", m_Settings.m_DepthFarMinDensity);
	f.XML_Attr("DepthFarRange", m_Settings.m_DepthFarRange);
	f.XML_Attr("DepthFar", m_Settings.m_DepthFar);

	f.XML_Attr("HeightLowerDensity", m_Settings.m_HeightLowerDensity);
	f.XML_Attr("HeightUpperDensity", m_Settings.m_HeightUpperDensity);
	f.XML_Attr("HeightLowerBound", m_Settings.m_HeightLowerBound);
	f.XML_Attr("HeightUpperBound", m_Settings.m_HeightUpperBound);

	f.XML_Attr("TextureScaleZ", m_Settings.m_WorldToUVWScale.z);
	f.XML_Attr("TextureScaleY", m_Settings.m_WorldToUVWScale.y);
	f.XML_Attr("TextureScaleX", m_Settings.m_WorldToUVWScale.x);

	f.XML_Attr("Fade", m_Settings.m_Fade);
	f.XML_Attr("Power", m_Settings.m_Power);
	f.XML_Attr("BlurAmount", m_Settings.m_BlurAmount);

	f.XML_Attr("ColorB", m_Settings.m_Color.b);
	f.XML_Attr("ColorG", m_Settings.m_Color.g);
	f.XML_Attr("ColorR", m_Settings.m_Color.r);
}

inline void TWeatherFogFX::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x103674c0 // The formatter expansion reserves 0x48 bytes of stack, retail reserves 0x14.
{
	TXMLSpecialFX::XML_Serialize(f);
	Serialize(f);
}

inline void TWeatherFogFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x103674f0
{
	TXMLSpecialFX::Dbg_Serialize(f);
	Serialize(f);
}























































inline TXMLSpecialFX& TWeatherFogFX::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x10368240
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TWeatherFogFX& other = static_cast<const TWeatherFogFX&>(otherEffect);

	m_Settings = other.m_Settings;

	return *this;
}

#endif
