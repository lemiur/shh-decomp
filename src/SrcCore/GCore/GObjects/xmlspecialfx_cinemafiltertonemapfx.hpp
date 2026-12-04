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

#endif
