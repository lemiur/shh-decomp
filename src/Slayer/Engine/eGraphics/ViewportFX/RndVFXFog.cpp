#include "RenderAPI.h"
#include "RndVFXFog.h"
#include "Material/RndMaterial.h"
#include "../../../Standard/StdMathVector.h"
#include "System/RndDisplayManager.h"
// Starts disabled, as white fog that begins at a distance of 1 and is full at 1000.
TRndVFXFog::TRndVFXFog() : m_tint(1.0f, 1.0f, 1.0f) // FUNCTION: SHH 0x1115f0f0
{
	m_type = RND_VFX_FOG;
	m_bIsEnabled = false;
	m_tint.r = 1.0f;
	m_tint.g = 1.0f;
	m_tint.b = 1.0f;
	m_volnear = 1.0f;
	m_near = 1.0f;
	m_volfar = 1000.0f;
	m_far = 1000.0f;
	m_scale = 1.0f;
}
// Resets the fog settings that all materials share, so that no fog is drawn.
void TRndVFXFog::Release() // FUNCTION: SHH 0x1115f1e0
{
	TRndMaterial::s_fogDensity = 0.0f;
	TRndMaterial::s_fogColour = TVector4(0.0f, 0.0f, 0.0f, 1.0f);
	TRndMaterial::s_fogCoeffs = TVector4(1.0f, 0.0f, 0.0f, 0.0f);
	TRndMaterial::s_fogVolFarPlane = 0.0f;
	TRndMaterial::s_fogVolNearPlane = 0.0f;
}
// Draws nothing itself: passes the fog settings on to the materials. Cameras skip it while it is disabled.
void TRndVFXFog::Render() // FUNCTION: SHH 0x1115f2e0
{
	TRndMaterial::s_fogDensity = m_bIsEnabled ? m_scale : 0.0f;
	TRndMaterial::s_fogColour = TVector4(m_tint.r, m_tint.g, m_tint.b, 1.0f);
	TRndMaterial::s_fogCoeffs = TVector4(
		static_cast<float>(1.0 / (static_cast<double>(m_far) - m_near)),
		static_cast<float>(m_near / (static_cast<double>(m_near) - m_far)),
		0.0f, 0.0f);
	TRndMaterial::s_fogVolFarPlane = m_volfar;
	TRndMaterial::s_fogVolNearPlane = m_volnear;
	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOFOG) || TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SHOWOVERDRAW))
		TRndMaterial::s_fogDensity = 0.0f;

}
// Sets the fog distances; a negative distance for volumetric fog means the same as for normal fog.
void TRndVFXFog::SetNearFar(const float nval, const float fval, const float volnval, const float volfval) // FUNCTION: SHH 0x1115f4b0
{
	m_near = nval;
	m_far = fval;
	m_volnear = volnval < 0.0 ? nval : volnval;
	m_volfar = volfval < 0.0 ? fval : volfval;
}
// Sets the color of the fog.
void TRndVFXFog::SetTint(const TRGB& col) // FUNCTION: SHH 0x1115f550
{
	m_tint = col;
}
// Sets the density of the fog while the effect is enabled.
void TRndVFXFog::SetScale(const float scale) // FUNCTION: SHH 0x1115f580
{
	m_scale = scale;
}



























