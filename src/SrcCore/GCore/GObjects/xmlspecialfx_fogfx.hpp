#ifndef XMLSPECIALFX_FOGFX_HPP
#define XMLSPECIALFX_FOGFX_HPP

#include "XMLSpecialFXObjects.h"
#include "StdColor.h"

struct TFogFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10366d30
	static const char* XML_GetName() { return "Fog"; }

	TFogFX() // FUNCTION: SHH 0x10366c40
		: TXMLSpecialFX(XML_SFX_FOG),
		  m_tint(1.0f, 1.0f, 1.0f),
		  m_nearDistance(10.0f),
		  m_farDistance(1200.0f),
		  m_density(0.8f)
	{}
	template <class T> void XML_SerializeCommon(T& f);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual void SetCameraAttributes(ICameraControlManager* pMCam);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);

	TRGB m_tint; /* +0x014 */
	float m_nearDistance; /* +0x020 */
	float m_farDistance; /* +0x024 */
	float m_density; /* +0x028 */
}; // sizeof 0x2C

#include "StdMem_Track.h"

inline TXMLSpecialFX* TFogFX::CreateCopy() // FUNCTION: SHH 0x103671c0
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TFogFX* pNewFx = new TFogFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXFog.h"

inline void TFogFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10366dd0
{
	TRndVFXFog* pfog = static_cast<TRndVFXFog*>(pFX);
	pfog->SetTint(m_tint / 255.0f);
	pfog->SetNearFar(m_nearDistance, m_farDistance, -1.0f, -1.0f);
	pfog->SetScale(m_density);
	pfog->SetActive(m_enable);
}

inline void TFogFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x10366f30
{
	TRndVFXFog* pThisFX = static_cast<TRndVFXFog*>(pFX);
	pThisFX->Release();
}

template <class T>
void TFogFX::XML_SerializeCommon(T& f)
{
	f.XML_Attr("Near", m_nearDistance);
	f.XML_Attr("Far", m_farDistance);
	f.XML_Attr("Density", m_density);
	f.XML_Element("TintColor", m_tint);
}

inline void TFogFX::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10366d50 // The inherited formatter call reserves a different frame.
{
	TXMLSpecialFX::XML_Serialize(f);
	XML_SerializeCommon(f);
}

inline void TFogFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10366d80
{
	TXMLSpecialFX::Dbg_Serialize(f);
	XML_SerializeCommon(f);
}

inline void TFogFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10366db0
{
	// NOTE: The original binds the fog renderer without initializing it here.
	TRndVFXFog* pThisFX = static_cast<TRndVFXFog*>(pFX);
}

#include "ICameraControl.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"

inline void TFogFX::SetCameraAttributes(ICameraControlManager* pMCam) // FUNCTION: SHH 0x10366f60
{
	if (pMCam)
	{
		TRndCamera* rndCamera = pMCam->GetRenderCamera();
		if (rndCamera)
		{
			rndCamera->SetClearColor(TColor(255, static_cast<unsigned char>(m_tint.r),
				static_cast<unsigned char>(m_tint.g), static_cast<unsigned char>(m_tint.b)));
		}
	}
}

inline bool TFogFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10367000
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TFogFX* pTarget = static_cast<TFogFX*>(pTargetFXState);
	TFogFX* pPrev = static_cast<TFogFX*>(pPrevEntry);

	m_tint = InterpolateValue(pPrev->m_tint, pTarget->m_tint, MixRatio);
	m_nearDistance = InterpolateValue(pPrev->m_nearDistance, pTarget->m_nearDistance, MixRatio);
	m_farDistance = InterpolateValue(pPrev->m_farDistance, pTarget->m_farDistance, MixRatio);
	m_density = InterpolateValue(pPrev->m_density, pTarget->m_density, MixRatio);

	m_enable = pPrev->m_enable || pTarget->m_enable;
	return true;
}

inline TXMLSpecialFX& TFogFX::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x10367290
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TFogFX& other = static_cast<const TFogFX&>(otherEffect);

	m_tint.r = other.m_tint.r;
	m_tint.g = other.m_tint.g;
	m_tint.b = other.m_tint.b;
	m_nearDistance = other.m_nearDistance;
	m_farDistance = other.m_farDistance;
	m_density = other.m_density;

	return *this;
}

#endif
