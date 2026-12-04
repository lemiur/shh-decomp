#ifndef XMLSPECIALFX_HEATHAZEFX_HPP
#define XMLSPECIALFX_HEATHAZEFX_HPP

#include "XMLSpecialFXObjects.h"

struct TRndVFXHeatHaze;

struct THeatHazeFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x1036c240
	static const char* XML_GetName() { return "HeatHaze"; }

	THeatHazeFX() // FUNCTION: SHH 0x1036c160
		: TXMLSpecialFX(XML_SFX_HEAT_HAZE),
		  m_pHeatHazeEffect(0),
		  m_distanceFalloffExponent(1.6f),
		  m_pixelDistortionRange(5.0f),
		  m_speedMultiplier(10.0f),
		  m_perlinUVScale(2.0f),
		  m_skyboxBlendFactor(1.0f)
	{}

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

	TRndVFXHeatHaze* m_pHeatHazeEffect; /* +0x014 */
	float m_distanceFalloffExponent; /* +0x018 */
	float m_pixelDistortionRange; /* +0x01C */
	float m_speedMultiplier; /* +0x020 */
	float m_perlinUVScale; /* +0x024 */
	float m_skyboxBlendFactor; /* +0x028 */
}; // sizeof 0x2C

#include "StdMem_Track.h"

inline TXMLSpecialFX* THeatHazeFX::CreateCopy() // FUNCTION: SHH 0x1036c420
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	THeatHazeFX* pNewFx = new THeatHazeFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXHeatHaze.h"

inline void THeatHazeFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1036c260
{
	TXMLSpecialFX::XML_Serialize(f);
	f.XML_Attr("DistanceFalloffExponent", m_distanceFalloffExponent);
	f.XML_Attr("PixelDistortionRange", m_pixelDistortionRange);
	f.XML_Attr("SpeedMultiplier", m_speedMultiplier);
	f.XML_Attr("PerlinUVScale", m_perlinUVScale);
	f.XML_Attr("SkyboxBlendFactor", m_skyboxBlendFactor);
}

inline void THeatHazeFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x1036c300
{
	TXMLSpecialFX::Dbg_Serialize(f);
	f.XML_Attr("DistanceFalloffExponent", m_distanceFalloffExponent);
	f.XML_Attr("PixelDistortionRange", m_pixelDistortionRange);
	f.XML_Attr("SpeedMultiplier", m_speedMultiplier);
	f.XML_Attr("PerlinUVScale", m_perlinUVScale);
	f.XML_Attr("SkyboxBlendFactor", m_skyboxBlendFactor);
}

inline void THeatHazeFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x1036c4f0
{
	m_pHeatHazeEffect = static_cast<TRndVFXHeatHaze*>(pFX);
	m_pHeatHazeEffect->SetActive(m_enable);
	m_pHeatHazeEffect->SetDistanceFalloffExponent(m_distanceFalloffExponent);
	m_pHeatHazeEffect->SetPixelDistortionRange(m_pixelDistortionRange);
	m_pHeatHazeEffect->SetSpeedMultiplier(m_speedMultiplier);
	m_pHeatHazeEffect->SetPerinUVScale(m_perlinUVScale);
	m_pHeatHazeEffect->SetSkyboxBlendFactor(m_skyboxBlendFactor);
}

inline void THeatHazeFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x1036c610
{
	m_pHeatHazeEffect = static_cast<TRndVFXHeatHaze*>(pFX);
}

inline void THeatHazeFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x1036c630
{
	pFX->Release();
}

inline void THeatHazeFX::PreCacheResources() // FUNCTION: SHH 0x1036c7e0
{
	TRndVFXHeatHaze::PreCacheResources();
}

inline void THeatHazeFX::LockResources() // FUNCTION: SHH 0x1036c800
{
	if (m_pHeatHazeEffect)
		m_pHeatHazeEffect->Initialize();
}

inline bool THeatHazeFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x1036c650
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	// RULE-EXCEPTION: R17, the original retains the typed endpoints without interpolating their fields.
	THeatHazeFX* pTarget = static_cast<THeatHazeFX*>(pTargetFXState);
	THeatHazeFX* pPrev = static_cast<THeatHazeFX*>(pPrevEntry);
	return true;
}

inline TXMLSpecialFX& THeatHazeFX::operator=(const TXMLSpecialFX& otherEffect) // STUB: SHH 0x1036c6b0 // The shared AssertType asserts at line 115, retail uses line 121.
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	THeatHazeFX heatHazeFX = static_cast<const THeatHazeFX&>(otherEffect);
	m_distanceFalloffExponent = heatHazeFX.m_distanceFalloffExponent;
	m_pixelDistortionRange = heatHazeFX.m_pixelDistortionRange;
	m_speedMultiplier = heatHazeFX.m_speedMultiplier;
	m_perlinUVScale = heatHazeFX.m_perlinUVScale;
	m_skyboxBlendFactor = heatHazeFX.m_skyboxBlendFactor;
	m_pHeatHazeEffect = heatHazeFX.m_pHeatHazeEffect;
	return *this;
}

#endif
