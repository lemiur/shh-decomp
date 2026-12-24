#ifndef XMLSPECIALFX_CINEMAFILTERBRIGHTNESSFX_HPP
#define XMLSPECIALFX_CINEMAFILTERBRIGHTNESSFX_HPP

#include "XMLSpecialFXObjects.h"
#include "StdMem_Track.h"
struct TCinemaFilterBrightnessFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10363e50
	static const char* XML_GetName() { return "CinemaFilterBrightness"; }
	// Starts disabled. The normal contrast is 1; the 0 set here would turn the whole picture gray.
	TCinemaFilterBrightnessFX() // FUNCTION: SHH 0x103641c0
		: TXMLSpecialFX(XML_SFX_CINEMAFILTERBRIGHTNESS),
		  m_brightness(0.0f),
		  m_contrast(0.0f)
	{}
	template <class T> void XML_SerializeCommon(T& f);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);

	float m_brightness; /* +0x014 */
	float m_contrast; /* +0x018 */
}; // sizeof 0x1C
// Transfers brightness (limited to -10 to 10) and contrast (limited to -1 to 10).
template <class T>
inline void TCinemaFilterBrightnessFX::XML_SerializeCommon(T& f)
{
	f.XML_Attr("Brightness", m_brightness);
	f.XML_Attr("Contrast", m_contrast);
	if (m_brightness < -10.0)
		m_brightness = -10.0f;
	else if (m_brightness > 10.0)
		m_brightness = 10.0f;
	if (m_contrast < -1.0)
		m_contrast = -1.0f;
	else if (m_contrast > 10.0)
		m_contrast = 10.0f;
}
// Transfers brightness and contrast to or from XML.
inline void TCinemaFilterBrightnessFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10363e70
{
	TXMLSpecialFX::XML_Serialize(f);
	XML_SerializeCommon(f);
}
// Gives brightness and contrast to the effects editor.
inline void TCinemaFilterBrightnessFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10363ea0
{
	TXMLSpecialFX::Dbg_Serialize(f);
	XML_SerializeCommon(f);
}
// Blends brightness and contrast. The filter counts as on while either the old or the new setting is on.
inline bool TCinemaFilterBrightnessFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10363fc0
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TCinemaFilterBrightnessFX* pTarget = static_cast<TCinemaFilterBrightnessFX*>(pTargetFXState);
	TCinemaFilterBrightnessFX* pPrev = static_cast<TCinemaFilterBrightnessFX*>(pPrevEntry);
	m_brightness = InterpolateValue(pPrev->m_brightness, pTarget->m_brightness, MixRatio);
	m_contrast = InterpolateValue(pPrev->m_contrast, pTarget->m_contrast, MixRatio);
	m_enable = pPrev->m_enable || pTarget->m_enable;
	return true;
}
// Returns a new copy of the brightness settings, which the caller must delete.
inline TXMLSpecialFX* TCinemaFilterBrightnessFX::CreateCopy() // FUNCTION: SHH 0x103640f0
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterBrightnessFX* pNewFx = new TCinemaFilterBrightnessFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}
// Copies brightness and contrast.
inline TXMLSpecialFX& TCinemaFilterBrightnessFX::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x10364250
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TCinemaFilterBrightnessFX& other = static_cast<const TCinemaFilterBrightnessFX&>(otherEffect);
	m_brightness = other.m_brightness;
	m_contrast = other.m_contrast;
	return *this;
}

#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"
// Counts this filter as a user of the cinema filters, only once.
inline void TCinemaFilterBrightnessFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10363ed0
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}
// Gives up one use of the cinema filters.
inline void TCinemaFilterBrightnessFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x10363f90
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}
// Passes brightness, contrast and the on/off switch to the cinema filters.
inline void TCinemaFilterBrightnessFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10363f10
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->SetActiveBrightness(m_enable);
	pCF->SetBrightness(m_brightness);
	pCF->SetContrast(m_contrast);
}

#endif
