#ifndef XMLSPECIALFX_CINEMAFILTERBRIGHTNESSFX_HPP
#define XMLSPECIALFX_CINEMAFILTERBRIGHTNESSFX_HPP

#include "XMLSpecialFXObjects.h"
#include "StdMem_Track.h"
struct TCinemaFilterBrightnessFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10363e50
	static const char* XML_GetName() { return "CinemaFilterBrightness"; }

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

template <class T>
void TCinemaFilterBrightnessFX::XML_SerializeCommon(T& f)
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

inline void TCinemaFilterBrightnessFX::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10363e70 // The base formatter call leaves a smaller frame than retail.
{
	TXMLSpecialFX::XML_Serialize(f);
	XML_SerializeCommon(f);
}

inline void TCinemaFilterBrightnessFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10363ea0
{
	TXMLSpecialFX::Dbg_Serialize(f);
	XML_SerializeCommon(f);
}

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

inline TXMLSpecialFX* TCinemaFilterBrightnessFX::CreateCopy() // FUNCTION: SHH 0x103640f0
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterBrightnessFX* pNewFx = new TCinemaFilterBrightnessFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

inline TXMLSpecialFX& TCinemaFilterBrightnessFX::operator=(const TXMLSpecialFX& otherEffect) // STUB: SHH 0x10364250 // The shared AssertType expansion uses header line 115, retail uses line 121.
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TCinemaFilterBrightnessFX& other = static_cast<const TCinemaFilterBrightnessFX&>(otherEffect);
	m_brightness = other.m_brightness;
	m_contrast = other.m_contrast;
	return *this;
}

#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"

inline void TCinemaFilterBrightnessFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10363ed0
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}

inline void TCinemaFilterBrightnessFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x10363f90
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}

inline void TCinemaFilterBrightnessFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10363f10
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->SetActiveBrightness(m_enable);
	pCF->SetBrightness(m_brightness);
	pCF->SetContrast(m_contrast);
}

#endif
