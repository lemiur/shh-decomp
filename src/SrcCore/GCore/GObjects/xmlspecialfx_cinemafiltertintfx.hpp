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

#endif
