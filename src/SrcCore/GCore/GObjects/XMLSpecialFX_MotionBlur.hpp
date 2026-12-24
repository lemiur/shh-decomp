#ifndef XMLSPECIALFX_MOTIONBLUR_HPP
#define XMLSPECIALFX_MOTIONBLUR_HPP

#include "XMLSpecialFXObjects.h"
#include "StdMem_Track.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXMotionBlur.h"
// Settings for motion blur, which are passed on to the renderer but never drawn.
struct TMotionBlurFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x1036bcb0
	static const char* XML_GetName() { return "MotionBlur"; }
	// Starts disabled, with a camera blur strength of 1.
	TMotionBlurFX() // FUNCTION: SHH 0x1036bc30
		: TXMLSpecialFX(XML_SFX_MOTION_BLUR),
		  m_CameraMultiplier(1.0f)
	{}
	// Transfers the strength of the camera blur to or from XML.
	virtual void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1036bcd0
	{
		TXMLSpecialFX::XML_Serialize(f);
		f.XML_Attr("CameraMultiplier", m_CameraMultiplier);
	}

	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	// Blends the blur strength. The blur counts as on while either the old or the new setting is on.
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x1036bd80
	{
		if (MixRatio > 1.0f)
		{
			*this = *pTargetFXState;
			return false;
		}
		TMotionBlurFX* pTarget = static_cast<TMotionBlurFX*>(pTargetFXState);
		TMotionBlurFX* pPrev = static_cast<TMotionBlurFX*>(pPrevEntry);

		m_CameraMultiplier = InterpolateValue(pPrev->m_CameraMultiplier, pTarget->m_CameraMultiplier, MixRatio);
		m_enable = pTarget->m_enable || pPrev->m_enable;
		return true;
	}
	// Passes the on/off switch and the strength to the renderer, which never draws any blur. Ignores pFX.
	virtual void SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x1036be60
	{
		TRndVFXMotionBlur::SetEnabled(m_enable);
		TRndVFXMotionBlur::SetCameraBlurMultiplier(m_CameraMultiplier);
	}
	// Does nothing; motion blur needs no setup.
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x1036bea0
	// Switches the motion blur off.
	virtual void Release(TRndVFX* pFX) // FUNCTION: SHH 0x1036beb0
	{
		TRndVFXMotionBlur::SetEnabled(false);
	}
	// Returns a new copy of the motion blur settings, which the caller must delete.
	virtual TXMLSpecialFX* CreateCopy() // FUNCTION: SHH 0x1036bed0
	{
		Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
		TMotionBlurFX* copy = new TMotionBlurFX;
		*copy = *this;
		Mem_PopCategory("XML SFXManager Data");
		return copy;
	}
	// Copies all motion blur settings.
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x1036bfa0
	{
		AssertType(otherEffect.GetType());
		TXMLSpecialFX::operator=(otherEffect);
		TMotionBlurFX motionBlurFx = static_cast<const TMotionBlurFX&>(otherEffect);
		m_CameraMultiplier = motionBlurFx.m_CameraMultiplier;
		return *this;
	}

	float m_CameraMultiplier; /* +0x014 */
}; // sizeof 0x18
// Gives the strength of the camera blur to the effects editor.
inline void TMotionBlurFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x1036bd20
{
	TXMLSpecialFX::Dbg_Serialize(f);
	f.XML_Attr("CameraMultiplier", m_CameraMultiplier);
}

#endif
