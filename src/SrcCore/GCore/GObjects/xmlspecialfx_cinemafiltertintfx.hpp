#ifndef XMLSPECIALFX_CINEMAFILTERTINTFX_HPP
#define XMLSPECIALFX_CINEMAFILTERTINTFX_HPP

#include "XMLSpecialFXObjects.h"
#include "StdColor.h"

struct TCinemaFilterTintFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x103655c0
	static const char* XML_GetName() { return "CinemaFilterTint"; }

	TCinemaFilterTintFX() // FUNCTION: SHH 0x103654f0
		: TXMLSpecialFX(XML_SFX_CINEMAFILTERTINT),
		  m_tintAmount(0.0f),
		  m_tintColor(0.0f, 0.0f, 0.0f)
	{}
	template <class T> void XML_SerializeCommon(T& f);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);

	float m_tintAmount; /* +0x014 */
	TRGB m_tintColor; /* +0x018 */
}; // sizeof 0x24

#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"

inline void TCinemaFilterTintFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10365740
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}

inline void TCinemaFilterTintFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x10365780
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}

#include "StdMem_Track.h"

inline TXMLSpecialFX* TCinemaFilterTintFX::CreateCopy() // FUNCTION: SHH 0x10365a60
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterTintFX* pNewFx = new TCinemaFilterTintFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

template <class T>
void TCinemaFilterTintFX::XML_SerializeCommon(T& f)
{
	enum { MAX_TINT_COMPONENT = 32768 };

	f.XML_Attr("TintAmount", m_tintAmount);
	f.XML_Element("TintColor", m_tintColor);

	if (m_tintAmount < 0.0)
		m_tintAmount = 0.0f;
	else if (m_tintAmount > 1.0)
		m_tintAmount = 1.0f;

	if (m_tintColor.r < 0.0)
		m_tintColor.r = 0.0f;
	else if (m_tintColor.r > static_cast<double>(MAX_TINT_COMPONENT))
		m_tintColor.r = MAX_TINT_COMPONENT;

	if (m_tintColor.g < 0.0)
		m_tintColor.g = 0.0f;
	else if (m_tintColor.g > static_cast<double>(MAX_TINT_COMPONENT))
		m_tintColor.g = MAX_TINT_COMPONENT;

	if (m_tintColor.b < 0.0)
		m_tintColor.b = 0.0f;
	else if (m_tintColor.b > static_cast<double>(MAX_TINT_COMPONENT))
		m_tintColor.b = MAX_TINT_COMPONENT;
}

inline void TCinemaFilterTintFX::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x103655e0 // Retail initializes an extra formatter temporary before the two calls.
{
	TXMLSpecialFX::XML_Serialize(f);
	XML_SerializeCommon(f);
}

inline void TCinemaFilterTintFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10365620
{
	TXMLSpecialFX::Dbg_Serialize(f);
	XML_SerializeCommon(f);
}

inline void TCinemaFilterTintFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10365650
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->SetActiveTint(m_enable);
	pCF->SetTintAmount(m_tintAmount);
	pCF->SetTintColor(m_tintColor.r / 255.0, m_tintColor.g / 255.0, m_tintColor.b / 255.0);
}

inline bool TCinemaFilterTintFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x103657b0
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TCinemaFilterTintFX* pTarget = static_cast<TCinemaFilterTintFX*>(pTargetFXState);
	TCinemaFilterTintFX* pPrev = static_cast<TCinemaFilterTintFX*>(pPrevEntry);
	m_tintAmount = InterpolateValue(pPrev->m_tintAmount, pTarget->m_tintAmount, MixRatio);
	if (pPrev->m_enable && !m_enable)
		m_tintColor = pPrev->m_tintColor;
	else
		m_tintColor = InterpolateValue(pPrev->m_tintColor, pTarget->m_tintColor, MixRatio);
	m_enable = pPrev->m_enable || pTarget->m_enable;
	return true;
}

inline TXMLSpecialFX& TCinemaFilterTintFX::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x10365b30
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TCinemaFilterTintFX& other = static_cast<const TCinemaFilterTintFX&>(otherEffect);

	m_tintAmount = other.m_tintAmount;
	m_tintColor = other.m_tintColor;

	return *this;
}

#endif
