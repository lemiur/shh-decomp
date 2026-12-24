#include "RenderAPI.h"
#include "rndWeatherParticles.h"
#include "../../../Standard/StdMathMatrix.h"
#include <exception>















// Starts with a volume from 150 units below the camera to 300 above it. The height of 400 is replaced by their
// sum in InitVolume().
TWthrVolume::TWthrVolume() // FUNCTION: SHH 0x111827f0
{
	m_radius = 240.0f;
	m_ceiling = 300.0f;
	m_floor = 150.0f;
	m_height = 400.0f;
	m_vPosLo.Zero();
	m_vPosHi.Zero();
}

// Starts with particles that are stopped by geometry, such as roofs. The particle count of 128 is never used:
// rain and snow have fixed limits of their own.
TRndWeatherParticleSys::TRndWeatherParticleSys() : m_numParticles(128) // FUNCTION: SHH 0x111828b0
{
	m_pOcclusionHint = 0;
	m_bBlockableByGeometry = true;
}

// Nothing to release beyond the members.
TRndWeatherParticleSys::~TRndWeatherParticleSys() // FUNCTION: SHH 0x111828f0
{
}

// Sets the height of the weather volume to the sum of its parts above and below the camera.
void TRndWeatherParticleSys::InitVolume() // FUNCTION: SHH 0x11182910
{
	m_weatherVolume.m_height = m_weatherVolume.m_ceiling + m_weatherVolume.m_floor;
}

// Moves the weather volume to the camera, but nothing reads it. Returns false while time stands still.
bool TRndWeatherParticleSys::UpdateVolume(const TMatrix4& cameraMatrix, float elapsedTime) // FUNCTION: SHH 0x11182940
{
	if (elapsedTime <= 0.0)
		return false;

	m_weatherVolume.m_vPosLo.x = cameraMatrix.GetTranslation().x;
	m_weatherVolume.m_vPosLo.y = cameraMatrix.GetTranslation().y;
	m_weatherVolume.m_vPosLo.z = cameraMatrix.GetTranslation().z;
	m_weatherVolume.m_vPosHi = m_weatherVolume.m_vPosLo;
	m_weatherVolume.m_vPosLo.y -= m_weatherVolume.m_floor;
	m_weatherVolume.m_vPosHi.y += m_weatherVolume.m_ceiling;
	return true;











}
