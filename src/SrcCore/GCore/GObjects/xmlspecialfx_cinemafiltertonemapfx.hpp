#ifndef XMLSPECIALFX_CINEMAFILTERTONEMAPFX_HPP
#define XMLSPECIALFX_CINEMAFILTERTONEMAPFX_HPP

#include "XMLSpecialFXObjects.h"

struct TCinemaFilterToneMapFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10365dc0
	static const char* XML_GetName() { return "CinemaFilterToneMap"; }

	TCinemaFilterToneMapFX() // FUNCTION: SHH 0x10365cf0
		: TXMLSpecialFX(XML_SFX_CINEMAFILTERTONEMAP),
		  m_toneMappingDarkThreshold(0.0f),
		  m_toneMappingDarkClamp(0.0f),
		  m_toneMappingBrightThreshold(0.0f),
		  m_toneMappingBrightClamp(0.0f),
		  m_toneMappingDampening(0.0f)
	{}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	template <class T> void XML_SerializeCommon(T& f);
	float m_toneMappingDarkThreshold; /* +0x014 */
	float m_toneMappingDarkClamp; /* +0x018 */
	float m_toneMappingBrightThreshold; /* +0x01C */
	float m_toneMappingBrightClamp; /* +0x020 */
	float m_toneMappingDampening; /* +0x024 */
}; // sizeof 0x28

#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"

inline void TCinemaFilterToneMapFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10365e40
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}

inline void TCinemaFilterToneMapFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x10365f60
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}

#include "StdMem_Track.h"

inline TXMLSpecialFX* TCinemaFilterToneMapFX::CreateCopy() // FUNCTION: SHH 0x103661a0
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterToneMapFX* pNewFx = new TCinemaFilterToneMapFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

template <class T>
void TCinemaFilterToneMapFX::XML_SerializeCommon(T& f)
{
	f.XML_Attr("ToneMappingDarkThreshold", m_toneMappingDarkThreshold);
	f.XML_Attr("ToneMappingDarkClamp", m_toneMappingDarkClamp);
	f.XML_Attr("ToneMappingBrightThreshold", m_toneMappingBrightThreshold);
	f.XML_Attr("ToneMappingBrightClamp", m_toneMappingBrightClamp);
	f.XML_Attr("ToneMappingDampening", m_toneMappingDampening);

	if (m_toneMappingDarkThreshold < 0.0)
		m_toneMappingDarkThreshold = 0.0f;
	else if (m_toneMappingDarkThreshold > 100.0)
		m_toneMappingDarkThreshold = 100.0f;
	if (m_toneMappingDarkClamp < 0.0)
		m_toneMappingDarkClamp = 0.0f;
	else if (m_toneMappingDarkClamp > 100.0)
		m_toneMappingDarkClamp = 100.0f;
	if (m_toneMappingBrightThreshold < 0.0)
		m_toneMappingBrightThreshold = 0.0f;
	else if (m_toneMappingBrightThreshold > 100.0)
		m_toneMappingBrightThreshold = 100.0f;
	if (m_toneMappingBrightClamp < 0.0)
		m_toneMappingBrightClamp = 0.0f;
	else if (m_toneMappingBrightClamp > 100.0)
		m_toneMappingBrightClamp = 100.0f;
	if (m_toneMappingDampening < 0.0)
		m_toneMappingDampening = 0.0f;
	else if (m_toneMappingDampening > 1.0)
		m_toneMappingDampening = 1.0f;
}

inline void TCinemaFilterToneMapFX::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10365de0 // The formatter expansion reserves 0x48 bytes of stack, retail reserves 0x2C.
{
	TXMLSpecialFX::XML_Serialize(f);
	XML_SerializeCommon(f);
}

inline void TCinemaFilterToneMapFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10365e10
{
	TXMLSpecialFX::Dbg_Serialize(f);
	XML_SerializeCommon(f);
}

inline void TCinemaFilterToneMapFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10365e80
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->SetActiveToneMap(m_enable);
	pCF->SetToneMappingDarkThreshold(m_toneMappingDarkThreshold, m_toneMappingDarkClamp);
	pCF->SetToneMappingBrightThreshold(m_toneMappingBrightThreshold, m_toneMappingBrightClamp);
	pCF->SetToneMappingDampening(m_toneMappingDampening);
}

inline bool TCinemaFilterToneMapFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10365f90
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TCinemaFilterToneMapFX* pTarget = static_cast<TCinemaFilterToneMapFX*>(pTargetFXState);
	TCinemaFilterToneMapFX* pPrev = static_cast<TCinemaFilterToneMapFX*>(pPrevEntry);

	m_toneMappingDarkThreshold = InterpolateValue(pPrev->m_toneMappingDarkThreshold, pTarget->m_toneMappingDarkThreshold, MixRatio);
	m_toneMappingDarkClamp = InterpolateValue(pPrev->m_toneMappingDarkClamp, pTarget->m_toneMappingDarkClamp, MixRatio);
	m_toneMappingBrightThreshold = InterpolateValue(pPrev->m_toneMappingBrightThreshold, pTarget->m_toneMappingBrightThreshold, MixRatio);
	m_toneMappingBrightClamp = InterpolateValue(pPrev->m_toneMappingBrightClamp, pTarget->m_toneMappingBrightClamp, MixRatio);
	m_toneMappingDampening = InterpolateValue(pPrev->m_toneMappingDampening, pTarget->m_toneMappingDampening, MixRatio);
	m_enable = pPrev->m_enable || pTarget->m_enable;
	return true;
}

inline TXMLSpecialFX& TCinemaFilterToneMapFX::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x10366270
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TCinemaFilterToneMapFX& other = static_cast<const TCinemaFilterToneMapFX&>(otherEffect);

	m_toneMappingDarkThreshold = other.m_toneMappingDarkThreshold;
	m_toneMappingDarkClamp = other.m_toneMappingDarkClamp;
	m_toneMappingBrightThreshold = other.m_toneMappingBrightThreshold;
	m_toneMappingBrightClamp = other.m_toneMappingBrightClamp;
	m_toneMappingDampening = other.m_toneMappingDampening;

	return *this;
}

#endif
