#include "RndVFXFog.h"
#include "../material/RndMaterial.h"
#include "../../../Standard/StdMathVector.h"




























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


void TRndVFXFog::Render() // STUB: SHH 0x1115f2e0 // Fog coefficient updates require access to the material fog state and its original update path.
{
	// The fog coefficient calculation and material updates need recovery.









}

void TRndVFXFog::SetNearFar(const float nval, const float fval, const float volnval, const float volfval) // FUNCTION: SHH 0x1115f4b0
{
	m_near = nval;
	m_far = fval;
	m_volnear = volnval < 0.0 ? nval : volnval;
	m_volfar = volfval < 0.0 ? fval : volfval;
}

void TRndVFXFog::SetTint(const TRGB& col) // FUNCTION: SHH 0x1115f550
{
	m_tint = col;
}

void TRndVFXFog::SetScale(const float scale) // FUNCTION: SHH 0x1115f580
{
	m_scale = scale;
}


void TRndVFXFog::Release() // STUB: SHH 0x1115f1e0 // The retail release accesses material fog globals that are protected in the shared declaration.
{
	// The retail fog globals are public on PC. The shared material header declares them protected.
}
