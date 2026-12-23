#ifndef RNDLIGHT_HPP
#define RNDLIGHT_HPP

#include "Scene/rndLight.h"
#include "../../../Standard/StdMathTrig.h"







// Changes the light type. A parallel light projects without perspective; every other type uses a perspective
// projection.
inline void TRndProjectorLight::SetLightType(TRndLightType lightType) // FUNCTION: SHH 0x10e50780
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_type = lightType;
	if (lightType == RND_LIGHT_PARALLEL)
		m_usageFlags |= RND_CAMERA_2D;
	else
		m_usageFlags &= ~RND_CAMERA_2D;
}



// Chooses whether static geometry casts shadows from this light.
inline void TRndProjectorLight::SetShadowmapContainsStatic(bool enable) // FUNCTION: SHH 0x10e508a0
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	if (enable)
		m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC;
	else
		m_flags &= ~RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC;
}


// Chooses whether moving objects cast shadows from this light.
inline void TRndProjectorLight::SetShadowmapContainsDynamic(bool enable) // FUNCTION: SHH 0x10e509a0
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	if (enable)
		m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
	else
		m_flags &= ~RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
}


// Sets how the light fades with distance. The power is ignored for linear attenuation, which always uses 1.
inline void TRndProjectorLight::SetAttenuationType(TRndLightAttenuationType attenuationType, float power) // FUNCTION: SHH 0x10e50aa0
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_attenuationType = attenuationType;
	if (m_attenuationType == RND_LIGHT_ATTENUATION_LINEAR)
		m_attenuationPower = 1.0f;
	else
		m_attenuationPower = power;
}













// Changes the projected texture. Asserts if the light belongs to a sector and is locked against edits.
inline void TRndProjectorLight::SetTexture(TResource<TRndTexture> pTexture)
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");

	_SetTexture(pTexture);
}

// Adds the light to the group's scene list for one pass. Asserts on the static lights of a sector.
inline bool TRndLight::AddToRenderList(unsigned int groupBitVector) // FUNCTION: SHH 0x102977c0
{
	ASSERTMSG((m_flags & RND_LIGHT_FLAG_LIMITED_ACCESS)==0, "Can not add a static sector light to the render list!");
	return _AddToRenderList(groupBitVector, false);
}























// Sets how the light fades with distance. The power is ignored for linear attenuation, which always uses 1.
inline void TRndPixelLight::SetAttenuationType(TRndLightAttenuationType attenuationType, float power) // FUNCTION: SHH 0x10466680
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
// Moves the light and keeps the direction it points in.
inline void TRndVertexLight::SetPosition(const TVector& p) // FUNCTION: SHH 0x110ed390
{
	SetLookAtMatrix(p, p + TVector(m_matrix.rz));
}
// Turns the light to point along p and keeps its position.
inline void TRndVertexLight::SetDirection(const TVector& p) // FUNCTION: SHH 0x110ed420
{
	TVector position(m_matrix.rl);
	SetLookAtMatrix(position, position + p);
}
// Sets how far the light reaches, stored as the far clip distance.
inline void TRndVertexLight::SetRange(float r)
{
	SetFarClip(r);
}
// Sets the full outer cone angle in radians. The inner cosine is nudged if both cones are the same size.
inline void TRndVertexLight::SetOuter(float r) // FUNCTION: SHH 0x110ed0e0
{
	SetFOV(r);
	if (r == m_innerAngle)
	{
		m_cosInnerAngle = MCos(m_innerAngle * 0.5 - 0.001745329238474369);
	}
	m_cosOuterAngle = MCos(r * 0.5);
}
// Sets the full inner cone angle in radians, made slightly smaller if it equals the outer angle.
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
// Sets the texture the projector's view is rendered into.
inline void TRndProjectorLight::SetRenderTarget(TRndTexture* pSurface)
{
	TRndCamera::SetRenderTarget(pSurface);
}
// Sets what is cleared before the projector's view is rendered: colour, depth and stencil values.
inline void TRndProjectorLight::SetClearFunction(const unsigned char flags, const TColor colour, const float depth, const unsigned int stencil)
{
	TRndCamera::SetClearFunction(flags, colour, depth, stencil);
}
// Sets the part of the render target that the projector's view covers.
inline void TRndProjectorLight::SetTextureViewport(const TRectangle& dimensions)
{
	TRndCamera::SetTextureViewport(dimensions);
}




// Sets the full outer cone angle in radians. If the inner cone has the same size, its cosine is nudged so that
// the falloff between the two never divides by zero.
inline void TRndPixelLight::SetOuter(float r) // FUNCTION: SHH 0x10466790
{
	SetFOV(r);
	if (r == m_innerAngle)
	{
		m_cosInnerAngle = MCos(m_innerAngle * 0.5 - 0.001745329238474369);
	}
	m_cosOuterAngle = MCos(r * 0.5);
}
// Sets the full inner cone angle in radians, made slightly smaller if it equals the outer angle.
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









// Moves the light and keeps the direction it points in.
inline void TRndPixelLight::SetPosition(const TVector& p) // FUNCTION: SHH 0x10805750
{
	SetLookAtMatrix(p, p + TVector(m_matrix.rz));
}
// Turns the light to point along p and keeps its position.
inline void TRndPixelLight::SetDirection(const TVector& p) // FUNCTION: SHH 0x10e50bb0
{
	TVector position(m_matrix.rl);
	SetLookAtMatrix(position, position + p);
}

#endif
