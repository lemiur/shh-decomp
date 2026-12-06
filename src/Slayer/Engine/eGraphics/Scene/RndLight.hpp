#ifndef RNDLIGHT_HPP
#define RNDLIGHT_HPP

#include "RndLight.h"
#include "../../../Standard/StdMathTrig.h"









inline void TRndProjectorLight::SetLightType(TRndLightType lightType) // STUB: SHH 0x10e50780 // the assert's __LINE__ is 17
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_type = lightType;
	if (lightType == RND_LIGHT_PARALLEL)
		m_usageFlags |= RND_CAMERA_2D;
	else
		m_usageFlags &= ~RND_CAMERA_2D;
}




inline void TRndProjectorLight::SetShadowmapContainsStatic(bool enable) // STUB: SHH 0x10e508a0 // the assert's __LINE__ is 30
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	if (enable)
		m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC;
	else
		m_flags &= ~RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC;
}



inline void TRndProjectorLight::SetShadowmapContainsDynamic(bool enable) // STUB: SHH 0x10e509a0 // the assert's __LINE__ is 41
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	if (enable)
		m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
	else
		m_flags &= ~RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
}



inline void TRndProjectorLight::SetAttenuationType(TRndLightAttenuationType attenuationType, float power) // STUB: SHH 0x10e50aa0 // the assert's __LINE__ is 52
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_attenuationType = attenuationType;
	if (m_attenuationType == RND_LIGHT_ATTENUATION_LINEAR)
		m_attenuationPower = 1.0f;
	else
		m_attenuationPower = power;
}














inline void TRndProjectorLight::SetTexture(TResource<TRndTexture> pTexture)
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");

	_SetTexture(pTexture);
}


inline bool TRndLight::AddToRenderList(unsigned int groupBitVector) // FUNCTION: SHH 0x102977c0
{
	ASSERTMSG((m_flags & RND_LIGHT_FLAG_LIMITED_ACCESS)==0, "Can not add a static sector light to the render list!");
	return _AddToRenderList(groupBitVector, false);
}
























inline void TRndPixelLight::SetAttenuationType(TRndLightAttenuationType attenuationType, float power) // STUB: SHH 0x10466680 // the assert's __LINE__ is 112
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_attenuationType = attenuationType;
	if (m_attenuationType == RND_LIGHT_ATTENUATION_LINEAR)
		m_attenuationPower = 1.0f;
	else
		m_attenuationPower = power;
}

// rndlight.h:218
inline void TRndLight::SetName(const char* pName) // FUNCTION: SHH 0x10e50670
{
	m_name = TIDString(pName);
	StrCpy(m_pName, pName);
}

inline void TRndVertexLight::SetPosition(const TVector& p) // FUNCTION: SHH 0x110ed390
{
	SetLookAtMatrix(p, p + TVector(m_matrix.rz));
}

inline void TRndVertexLight::SetDirection(const TVector& p) // FUNCTION: SHH 0x110ed420
{
	TVector position(m_matrix.rl);
	SetLookAtMatrix(position, position + p);
}

inline void TRndVertexLight::SetRange(float r)
{
	SetFarClip(r);
}

inline void TRndVertexLight::SetOuter(float r) // FUNCTION: SHH 0x110ed0e0
{
	SetFOV(r);
	if (r == m_innerAngle)
	{
		m_cosInnerAngle = MCos(m_innerAngle * 0.5 - 0.001745329238474369);
	}
	m_cosOuterAngle = MCos(r * 0.5);
}

inline void TRndVertexLight::SetInner(float r) // FUNCTION: SHH 0x110ed1b0
{
	m_innerAngle = r;
	if (r == GetFOV())
	{
		m_cosInnerAngle = MCos(r * 0.5 - 0.001745329238474369);
	}
	else
	{
		m_cosInnerAngle = MCos(r * 0.5);
	}
}

inline void TRndProjectorLight::SetRenderTarget(TRndTexture* pSurface)
{
	TRndCamera::SetRenderTarget(pSurface);
}

inline void TRndProjectorLight::SetClearFunction(const unsigned char flags, const TColor colour, const float depth, const unsigned int stencil)
{
	TRndCamera::SetClearFunction(flags, colour, depth, stencil);
}

inline void TRndProjectorLight::SetTextureViewport(const TRectangle& dimensions)
{
	TRndCamera::SetTextureViewport(dimensions);
}

inline void TRndPixelLight::SetRange(float r)
{
	SetFarClip(r);
}

inline void TRndPixelLight::SetOuter(float r) // FUNCTION: SHH 0x10466790
{
	SetFOV(r);
	if (r == m_innerAngle)
	{
		m_cosInnerAngle = MCos(m_innerAngle * 0.5 - 0.001745329238474369);
	}
	m_cosOuterAngle = MCos(r * 0.5);
}

inline void TRndPixelLight::SetInner(float r) // FUNCTION: SHH 0x10466860
{
	m_innerAngle = r;
	if (r == GetFOV())
	{
		m_cosInnerAngle = MCos(r * 0.5 - 0.001745329238474369);
	}
	else
	{
		m_cosInnerAngle = MCos(r * 0.5);
	}
}

// rndcolor.h:24; TRGB is complete here, through RndCamera.hpp.
inline TRndColorConvert::TRndColorConvert(const TRGB& col)
{
	r = col.r;
	g = col.g;
	b = col.b;
	a = 1.0f;
}

inline void TRndPixelLight::SetPosition(const TVector& p) // FUNCTION: SHH 0x10805750
{
	SetLookAtMatrix(p, p + TVector(m_matrix.rz));
}

inline void TRndPixelLight::SetDirection(const TVector& p) // FUNCTION: SHH 0x10e50bb0
{
	TVector position(m_matrix.rl);
	SetLookAtMatrix(position, position + p);
}

#endif
