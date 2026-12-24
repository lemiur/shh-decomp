#ifndef XMLSPECIALFX_CINEMAFILTERDEPTHOFFIELDFX_HPP
#define XMLSPECIALFX_CINEMAFILTERDEPTHOFFIELDFX_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"
struct TCinemaFilterDepthOfFieldFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10364480
	static const char* XML_GetName() { return "CinemaFilterDepthOfField"; }
	// Starts disabled, with an empty range. This depth of field is never drawn; TDepthOfFieldFX is.
	TCinemaFilterDepthOfFieldFX() // FUNCTION: SHH 0x103643f0
		: TXMLSpecialFX(XML_SFX_CINEMAFILTERDEPTHOFFIELD),
		  m_near(0.0f),
		  m_far(0.0f)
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

	float m_near; /* +0x014 */
	float m_far; /* +0x018 */
}; // sizeof 0x1C
// Counts this effect as a user of the cinema filters, only once.
inline void TCinemaFilterDepthOfFieldFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10364530
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}
// Gives up one use of the cinema filters.
inline void TCinemaFilterDepthOfFieldFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x103645f0
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}

#include "StdMem_Track.h"
// Returns a new copy of the near and far distances, which the caller must delete.
inline TXMLSpecialFX* TCinemaFilterDepthOfFieldFX::CreateCopy() // FUNCTION: SHH 0x10364750
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterDepthOfFieldFX* pNewFx = new TCinemaFilterDepthOfFieldFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}
// Blends the near and far distances. The effect counts as on while either setting is on.
inline bool TCinemaFilterDepthOfFieldFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10364620
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TCinemaFilterDepthOfFieldFX* pTarget = static_cast<TCinemaFilterDepthOfFieldFX*>(pTargetFXState);
	TCinemaFilterDepthOfFieldFX* pPrev = static_cast<TCinemaFilterDepthOfFieldFX*>(pPrevEntry);
	m_near = InterpolateValue(pPrev->m_near, pTarget->m_near, MixRatio);
	m_far = InterpolateValue(pPrev->m_far, pTarget->m_far, MixRatio);
	m_enable = pPrev->m_enable || pTarget->m_enable;
	return true;
}
// Transfers the near and far distances.
template <class T>
inline void TCinemaFilterDepthOfFieldFX::XML_SerializeCommon(T& f)
{
	f.XML_Attr("Near", m_near);
	f.XML_Attr("Far", m_far);
}
// Transfers the near and far distances to or from XML.
inline void TCinemaFilterDepthOfFieldFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103644a0
{
	TXMLSpecialFX::XML_Serialize(f);
	XML_SerializeCommon(f);
}
// Gives the near and far distances to the effects editor.
inline void TCinemaFilterDepthOfFieldFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10364500
{
	TXMLSpecialFX::Dbg_Serialize(f);
	XML_SerializeCommon(f);
}
// Passes the distances and the switch to the cinema filters, which store them but don't draw any blur.
inline void TCinemaFilterDepthOfFieldFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10364570
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->SetActiveDepthOfField(m_enable);
	pCF->SetDOFNearFarPlane(m_near, m_far);
}
// Copies the near and far distances.
inline TXMLSpecialFX& TCinemaFilterDepthOfFieldFX::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x10364820
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TCinemaFilterDepthOfFieldFX& other = static_cast<const TCinemaFilterDepthOfFieldFX&>(otherEffect);

	m_near = other.m_near;
	m_far = other.m_far;

	return *this;
}

#endif
