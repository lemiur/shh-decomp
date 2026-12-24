#ifndef XMLSPECIALFX_CINEMAFILTERTINTFX_HPP
#define XMLSPECIALFX_CINEMAFILTERTINTFX_HPP

#include "XMLSpecialFXObjects.h"
#include "StdColor.h"
// Settings for coloring the whole picture.
struct TCinemaFilterTintFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x103655c0
	static const char* XML_GetName() { return "CinemaFilterTint"; }
	// Starts disabled, with black as the color and a strength of 0.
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
// Counts this filter as a user of the cinema filters, only once.
inline void TCinemaFilterTintFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10365740
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}
// Gives up one use of the cinema filters.
inline void TCinemaFilterTintFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x10365780
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}

#include "StdMem_Track.h"
// Returns a new copy of the tint settings, which the caller must delete.
inline TXMLSpecialFX* TCinemaFilterTintFX::CreateCopy() // FUNCTION: SHH 0x10365a60
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterTintFX* pNewFx = new TCinemaFilterTintFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}
// Transfers strength (limited to 0 to 1) and color. Color values above 255 are allowed, up to 32768.
template <class T>
inline void TCinemaFilterTintFX::XML_SerializeCommon(T& f)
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
// Transfers the strength and color of the tint to or from XML.
inline void TCinemaFilterTintFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103655e0
{
	TXMLSpecialFX::XML_Serialize(f);
	XML_SerializeCommon(f);
}
// Gives the strength and color of the tint to the effects editor.
inline void TCinemaFilterTintFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10365620
{
	TXMLSpecialFX::Dbg_Serialize(f);
	XML_SerializeCommon(f);
}
// Passes the tint to the cinema filters, with the color changed from 0-255 to 0-1.
inline void TCinemaFilterTintFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10365650
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->SetActiveTint(m_enable);
	pCF->SetTintAmount(m_tintAmount);
	pCF->SetTintColor(m_tintColor.r / 255.0, m_tintColor.g / 255.0, m_tintColor.b / 255.0);
}
// Blends the strength and color of the tint. It counts as on while either the old or the new setting is on.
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
// Copies the strength and color of the tint.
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
