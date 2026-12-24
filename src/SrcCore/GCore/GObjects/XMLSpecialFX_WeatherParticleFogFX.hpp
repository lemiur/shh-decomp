#ifndef XMLSPECIALFX_WEATHERPARTICLEFOGFX_HPP
#define XMLSPECIALFX_WEATHERPARTICLEFOGFX_HPP

#include "XMLSpecialFXObjects.h"
#include "xmlspecialfx_weatherfxtextures.hpp"
#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherParticleFog.h"
// Settings for fog made of particles around the camera, and for the cone of light in the fog.
struct TWeatherParticleFogFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10368f80
	static const char* XML_GetName() { return "WeatherParticleFog"; }
	// Starts disabled, with the default settings of the particle fog and without a texture.
	TWeatherParticleFogFX() // FUNCTION: SHH 0x10368ea0
		: TXMLSpecialFX(XML_SFX_WEATHER_PARTICLEFOG)
	{}
	// Unlocks the fog texture.
	virtual ~TWeatherParticleFogFX() // FUNCTION: SHH 0x10369cf0
	{
		TWeatherFXTextures::Unlock(m_particleFogTexture, m_textureFilename);
	}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10369950
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10369960
	virtual void Release(TRndVFX* pFX) { m_enable = false; } // FUNCTION: SHH 0x10369970
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual void LockResources();
	virtual void PreCacheResources();
	virtual void UnlockResources();
	template <class T> void CommonSerialize(T& f);
	TResource<TRndTexture> m_particleFogTexture; /* +0x014 */
	TString m_textureFilename; /* +0x018 */
	TRndWeatherParticleFog::TParams m_farFogParams; /* +0x020 */
}; // sizeof 0x110

#include "StdMem_Track.h"
// Returns a new copy with its own lock on the fog texture, which the caller must delete.
inline TXMLSpecialFX* TWeatherParticleFogFX::CreateCopy() // FUNCTION: SHH 0x10369990
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherParticleFogFX* pNewFx = new TWeatherParticleFogFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}
// Loads the fog texture and keeps it in memory, if one is named.
inline void TWeatherParticleFogFX::LockResources() // FUNCTION: SHH 0x10369b60
{
	if (m_textureFilename.IsEmpty())
		return;
	Mem_PushCategory("Weather Textures", MEMORYGROUP_FX_UI);
	TWeatherFXTextures::Lock(m_particleFogTexture, m_textureFilename);
	Mem_PopCategory("Weather Textures");
}
// Loads the fog texture ahead of time, if one is named.
inline void TWeatherParticleFogFX::PreCacheResources() // FUNCTION: SHH 0x10369c00
{
	if (m_textureFilename.IsEmpty())
		return;
	TWeatherFXTextures::Precache(m_particleFogTexture, m_textureFilename);
}
// Lets go of the fog texture.
inline void TWeatherParticleFogFX::UnlockResources() // FUNCTION: SHH 0x10369c80
{
	TWeatherFXTextures::Unlock(m_particleFogTexture, m_textureFilename);
}
// Transfers the particle settings (area, speed, size, number, fading), the light cone and the texture name.
template <class T>
inline void TWeatherParticleFogFX::CommonSerialize(T& f)
{
	f.XML_Element("Color", m_farFogParams.m_color);

	f.XML_Attr("HalfDistribSizeXNear", m_farFogParams.m_halfDistribSizeNear.x);
	f.XML_Attr("HalfDistribSizeXFar", m_farFogParams.m_halfDistribSizeFar.x);

	f.XML_Attr("HalfDistribSizeYNear", m_farFogParams.m_halfDistribSizeNear.y);
	f.XML_Attr("HalfDistribSizeYFar", m_farFogParams.m_halfDistribSizeFar.y);

	f.XML_Attr("HalfDistribSizeZ", m_farFogParams.m_halfDistribSizeNear.z);

	f.XML_Attr("MinVelY", m_farFogParams.m_minVel.y);
	f.XML_Attr("MaxVelY", m_farFogParams.m_maxVel.y);
	f.XML_Attr("ConeRadius", m_farFogParams.m_coneRadius);
	f.XML_Attr("ConeHeight", m_farFogParams.m_coneHeight);
	f.XML_Attr("FrontConeDensityScale", m_farFogParams.m_frontCone.m_coneDensityScale);
	f.XML_Attr("FrontConeDensityPower", m_farFogParams.m_frontCone.m_coneDensityPower);
	f.XML_Attr("FrontConeDensityClamp", m_farFogParams.m_frontCone.m_coneDensityClamp);
	f.XML_Attr("FrontConeAttenRange", m_farFogParams.m_frontCone.m_coneAttenRange);
	f.XML_Attr("FrontConeAttenPower", m_farFogParams.m_frontCone.m_coneAttenPower);
	f.XML_Attr("SideConeDensityScale", m_farFogParams.m_sideCone.m_coneDensityScale);
	f.XML_Attr("SideConeDensityPower", m_farFogParams.m_sideCone.m_coneDensityPower);
	f.XML_Attr("SideConeDensityClamp", m_farFogParams.m_sideCone.m_coneDensityClamp);
	f.XML_Attr("SideConeAttenRange", m_farFogParams.m_sideCone.m_coneAttenRange);
	f.XML_Attr("SideConeAttenPower", m_farFogParams.m_sideCone.m_coneAttenPower);
	f.XML_Attr("WindDir", m_farFogParams.m_windDir);
	f.XML_Attr("MinSpeed", m_farFogParams.m_minSpeed);
	f.XML_Attr("MaxSpeed", m_farFogParams.m_maxSpeed);
	f.XML_Attr("WorldYFadeoutBegin", m_farFogParams.m_worldYFadeoutBegin);
	f.XML_Attr("WorldYFadeoutHeight", m_farFogParams.m_worldYFadeoutHeight);

	f.XML_Attr("MinSize", m_farFogParams.m_minSize);
	f.XML_Attr("MaxSize", m_farFogParams.m_maxSize);
	f.XML_Attr("FadeInTime", m_farFogParams.m_fadeInTime);
	f.XML_Attr("MinRotSpeed", m_farFogParams.m_minRotSpeed);
	f.XML_Attr("MaxRotSpeed", m_farFogParams.m_maxRotSpeed);
	f.XML_Attr("MaxAlpha", m_farFogParams.m_maxAlpha);
	f.XML_Attr("NumParticles", m_farFogParams.m_numParticles);
	f.XML_Attr("DivisorBase", m_farFogParams.m_divisorBase);
	f.XML_Attr("DivisorMult", m_farFogParams.m_divisorMult);
	f.XML_Attr("AverageNumParts", m_farFogParams.m_averageNumParts);
	f.XML_Attr("SystemMaxAlpha", m_farFogParams.m_systemMaxAlpha);
	f.XML_Attr("FarFadeoutBegin", m_farFogParams.m_farFadeoutBegin);
	f.XML_Attr("FarFadeoutDepth", m_farFogParams.m_farFadeoutDepth);
	f.XML_Attr("NearFadeoutBegin", m_farFogParams.m_nearFadeoutBegin);
	f.XML_Attr("NearFadeoutDepth", m_farFogParams.m_nearFadeoutDepth);
	f.XML_Attr("TextureFilename", m_textureFilename);
}
// Transfers the particle fog settings to or from XML.
inline void TWeatherParticleFogFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10368fa0
{
	TXMLSpecialFX::XML_Serialize(f);
	CommonSerialize(f);
}
// Gives the settings to the effects editor. A new effect gets its default values back afterwards.
inline void TWeatherParticleFogFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10368fd0
{
	TXMLSpecialFX::Dbg_Serialize(f);

	TRndWeatherParticleFog::TParams defaultFarParams = m_farFogParams;
	CommonSerialize(f);
	if (f.IsCreating())
	{
		m_farFogParams = defaultFarParams;
	}
}


























// Copies all fog settings, lets go of the old texture and loads the new one.
inline TXMLSpecialFX& TWeatherParticleFogFX::operator=(const TXMLSpecialFX& newEffect) // FUNCTION: SHH 0x10369a60
{
	AssertType(newEffect.GetType());
	TXMLSpecialFX::operator=(newEffect);
	const TWeatherParticleFogFX& other = static_cast<const TWeatherParticleFogFX&>(newEffect);

	UnlockResources();
	m_farFogParams = other.m_farFogParams;
	m_textureFilename = other.m_textureFilename;
	LockResources();

	return *this;
}
// Blends most of the fog settings, but not the light cone or the wind. The texture changes at the end.
inline bool TWeatherParticleFogFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10369070
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TWeatherParticleFogFX* pTarget = static_cast<TWeatherParticleFogFX*>(pTargetFXState);
	TWeatherParticleFogFX* pPrev = static_cast<TWeatherParticleFogFX*>(pPrevEntry);

	m_farFogParams.m_color = InterpolateValue(pPrev->m_farFogParams.m_color, pTarget->m_farFogParams.m_color, MixRatio);
	m_farFogParams.m_minSize = InterpolateValue(pPrev->m_farFogParams.m_minSize, pTarget->m_farFogParams.m_minSize, MixRatio);
	m_farFogParams.m_maxSize = InterpolateValue(pPrev->m_farFogParams.m_maxSize, pTarget->m_farFogParams.m_maxSize, MixRatio);
	m_farFogParams.m_fadeInTime = InterpolateValue(pPrev->m_farFogParams.m_fadeInTime, pTarget->m_farFogParams.m_fadeInTime, MixRatio);
	m_farFogParams.m_halfDistribSizeNear = InterpolateValue(pPrev->m_farFogParams.m_halfDistribSizeNear, pTarget->m_farFogParams.m_halfDistribSizeNear, MixRatio);
	m_farFogParams.m_halfDistribSizeFar = InterpolateValue(pPrev->m_farFogParams.m_halfDistribSizeFar, pTarget->m_farFogParams.m_halfDistribSizeFar, MixRatio);

	m_farFogParams.m_farFadeoutBegin = InterpolateValue(pPrev->m_farFogParams.m_farFadeoutBegin, pTarget->m_farFogParams.m_farFadeoutBegin, MixRatio);
	m_farFogParams.m_farFadeoutDepth = InterpolateValue(pPrev->m_farFogParams.m_farFadeoutDepth, pTarget->m_farFogParams.m_farFadeoutDepth, MixRatio);
	m_farFogParams.m_nearFadeoutBegin = InterpolateValue(pPrev->m_farFogParams.m_nearFadeoutBegin, pTarget->m_farFogParams.m_nearFadeoutBegin, MixRatio);
	m_farFogParams.m_nearFadeoutDepth = InterpolateValue(pPrev->m_farFogParams.m_nearFadeoutDepth, pTarget->m_farFogParams.m_nearFadeoutDepth, MixRatio);
	m_farFogParams.m_maxAlpha = InterpolateValue(pPrev->m_farFogParams.m_maxAlpha, pTarget->m_farFogParams.m_maxAlpha, MixRatio);
	m_farFogParams.m_minRotSpeed = InterpolateValue(pPrev->m_farFogParams.m_minRotSpeed, pTarget->m_farFogParams.m_minRotSpeed, MixRatio);
	m_farFogParams.m_maxRotSpeed = InterpolateValue(pPrev->m_farFogParams.m_maxRotSpeed, pTarget->m_farFogParams.m_maxRotSpeed, MixRatio);
	m_farFogParams.m_minVel = InterpolateValue(pPrev->m_farFogParams.m_minVel, pTarget->m_farFogParams.m_minVel, MixRatio);
	m_farFogParams.m_maxVel = InterpolateValue(pPrev->m_farFogParams.m_maxVel, pTarget->m_farFogParams.m_maxVel, MixRatio);

	m_farFogParams.m_numParticles = InterpolateValue(pPrev->m_farFogParams.m_numParticles, pTarget->m_farFogParams.m_numParticles, MixRatio);
	m_farFogParams.m_divisorBase = InterpolateValue(pPrev->m_farFogParams.m_divisorBase, pTarget->m_farFogParams.m_divisorBase, MixRatio);
	m_farFogParams.m_divisorMult = InterpolateValue(pPrev->m_farFogParams.m_divisorMult, pTarget->m_farFogParams.m_divisorMult, MixRatio);
	m_farFogParams.m_averageNumParts = InterpolateValue(pPrev->m_farFogParams.m_averageNumParts, pTarget->m_farFogParams.m_averageNumParts, MixRatio);
	m_farFogParams.m_systemMaxAlpha = InterpolateValue(pPrev->m_farFogParams.m_systemMaxAlpha, pTarget->m_farFogParams.m_systemMaxAlpha, MixRatio);

	m_enable = pTarget->m_enable || pPrev->m_enable;
	m_rampTime = pTarget->m_rampTime;
	TRndWeatherParticleFog::SetTexture(m_particleFogTexture);
	return true;
}

#endif
