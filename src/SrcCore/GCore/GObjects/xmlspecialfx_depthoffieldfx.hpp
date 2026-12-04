#ifndef XMLSPECIALFX_DEPTHOFFIELDFX_HPP
#define XMLSPECIALFX_DEPTHOFFIELDFX_HPP

#include "XMLSpecialFXObjects.h"
#include "StdMem_Track.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXDepthOfField.h"

struct TDepthOfFieldFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10366530
	static const char* XML_GetName() { return "DepthOfField"; }

	TDepthOfFieldFX() // FUNCTION: SHH 0x10366470
		: TXMLSpecialFX(XML_SFX_DEPTH_OF_FIELD),
		  m_Near(1.0f),
		  m_FocusPoint(20.0f),
		  m_Far(1500.0f),
		  m_Power(0.0f)
	{}

	template <class T>
	void XML_SerializeCommon(T& f)
	{
		f.XML_Attr("Near", m_Near);
		f.XML_Attr("FocusPoint", m_FocusPoint);
		f.XML_Attr("Far", m_Far);
		f.XML_Attr("Power", m_Power);
	}

	virtual void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10366550
	{
		TXMLSpecialFX::XML_Serialize(f);
		XML_SerializeCommon(f);
	}

	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f) { TXMLSpecialFX::Dbg_Serialize(f); XML_SerializeCommon(f); } // FUNCTION: SHH 0x10366580

	virtual TXMLSpecialFX* CreateCopy() // FUNCTION: SHH 0x103665b0
	{
		Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
		TDepthOfFieldFX* copy = new TDepthOfFieldFX;
		*copy = *this;
		Mem_PopCategory("XML SFXManager Data");
		return copy;
	}

	virtual void SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10366680
	{
		TRndVFXDepthOfField* pDOF = static_cast<TRndVFXDepthOfField*>(pFX);
		pDOF->SetActive(m_enable);
		pDOF->SetParams(m_Power, m_Near, m_FocusPoint, m_Far);
	}

	virtual void InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x103666f0
	{
		TRndVFXDepthOfField* pDOF = static_cast<TRndVFXDepthOfField*>(pFX);
		pDOF->Init();
	}

	virtual void Release(TRndVFX* pFX) // FUNCTION: SHH 0x10366710
	{
		TRndVFXDepthOfField* pDOF = static_cast<TRndVFXDepthOfField*>(pFX);
		pDOF->Release();
	}

	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10366740
	{
		if (MixRatio > 1.0f)
		{
			*this = *pTargetFXState;
			return false;
		}
		TDepthOfFieldFX* pTarget = static_cast<TDepthOfFieldFX*>(pTargetFXState);
		TDepthOfFieldFX* pPrev = static_cast<TDepthOfFieldFX*>(pPrevEntry);

		float MixRatioSqr = MixRatio * MixRatio;
		m_Power = InterpolateValue(pPrev->m_Power, pTarget->m_Power, MixRatioSqr);
		m_Near = InterpolateValue(pPrev->m_Near, pTarget->m_Near, MixRatioSqr);
		m_FocusPoint = InterpolateValue(pPrev->m_FocusPoint, pTarget->m_FocusPoint, MixRatioSqr);
		m_Far = InterpolateValue(pPrev->m_Far, pTarget->m_Far, MixRatioSqr);

		if (m_Far < m_Near)
			m_Far = m_Near;
		else if (m_Far > 65000.0f)
			m_Far = 65000.0f;

		if (m_FocusPoint < m_Near)
			m_FocusPoint = m_Near;
		else if (m_FocusPoint > m_Far)
			m_FocusPoint = m_Far;

		m_enable = pTarget->m_enable || pPrev->m_enable;
		return true;
	}

	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x103669d0
	{
		AssertType(otherEffect.GetType());
		TXMLSpecialFX::operator=(otherEffect);
		TDepthOfFieldFX depthOfFieldFx = static_cast<const TDepthOfFieldFX&>(otherEffect);
		m_Near = depthOfFieldFx.m_Near;
		m_FocusPoint = depthOfFieldFx.m_FocusPoint;
		m_Far = depthOfFieldFx.m_Far;
		m_Power = depthOfFieldFx.m_Power;
		return *this;
	}

	float m_Near; /* +0x014 */
	float m_FocusPoint; /* +0x018 */
	float m_Far; /* +0x01C */
	float m_Power; /* +0x020 */
}; // sizeof 0x24

#endif
