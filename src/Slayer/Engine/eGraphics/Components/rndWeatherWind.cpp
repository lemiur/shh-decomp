#include "RenderAPI.h"
#include "rndWeatherWind.h"
#include "rndWeatherMgr.h"


static const double DEGREES_TO_RADIANS = float(3.1415927f / 180.0f);
static const double TWO_PI = 2.0f * 3.1415927f;







// Sets the steady wind (direction 0 to 359 degrees, strength 0 to 1) and how often the varying wind picks a new
// target, in seconds. An oddity: the given maximum time is ignored when it is not below the minimum, so the
// previous maximum stays in use.
void TRndWthrWind::SetWind(float windDirInDegrees, float windMagnitude, float windChangeMinInSecond, float windChangeMaxInSecond) // FUNCTION: SHH 0x1118a970
{
	m_constWindDir = windDirInDegrees;
	if (m_constWindDir < 0.0)
		m_constWindDir = 0.0f;
	if (m_constWindDir > 359.0)
		m_constWindDir = 359.0f;

	m_varWindMagMax = windMagnitude;
	m_constWindMag = windMagnitude;
	if (m_constWindMag < 0.0)
		m_constWindMag = 0.0f;
	if (m_constWindMag > 1.0)
		m_constWindMag = 1.0f;

	m_varWindChangeTimeMin = windChangeMinInSecond <= windChangeMaxInSecond ? windChangeMinInSecond : windChangeMaxInSecond;
	if (m_varWindChangeTimeMin < 1.0)
		m_varWindChangeTimeMin = 1.0f;
	if (m_varWindChangeTimeMin > 60.0)
		m_varWindChangeTimeMin = 60.0f;
	// The retail assignment keeps the previous maximum for an ordered range.
	m_varWindChangeTimeMax = windChangeMinInSecond <= windChangeMaxInSecond ? m_varWindChangeTimeMax : windChangeMinInSecond;
	if (m_varWindChangeTimeMax < 1.0)
		m_varWindChangeTimeMax = 1.0f;
	if (m_varWindChangeTimeMax > 120.0)
		m_varWindChangeTimeMax = 120.0f;

	float constWindDir = m_constWindDir * DEGREES_TO_RADIANS;
	m_vConstWind.x = cos(constWindDir);
	m_vConstWind.y = sin(constWindDir);
	m_vConstWind *= m_constWindMag;
}



















// Starts with a steady wind of strength 0.25 at 90 degrees, a varying wind that changes every 3 to 12 seconds,
// and short gusts every 1 to 4 seconds.
TRndWthrWind::TRndWthrWind() // FUNCTION: SHH 0x1118abc0
{
	m_constWindMag = 0.25f;
	m_constWindDir = 90.0f;
	m_varWindMagMax = 0.66667f;
	m_varWindChangeTimeMin = 3.0f;
	m_varWindChangeTimeMax = 12.0f;
	m_chopMagMax = 0.4f;
	m_chopDelayMin = 1.0f;
	m_chopDelayMax = 4.0f;
	m_varWindTimer = 0.0f;
	m_varWindTime = 1.0f;
	m_chopTimer = 0.0f;
	m_chopDelayTimer = 0.0f;

	m_vConstWind.Set(0.0f, 0.0f);
	m_vVarWindStart.Set(0.0f, 0.0f);
	m_vVarWindEnd.Set(0.0f, 0.0f);
	m_vChop.Set(0.0f, 0.0f);
	m_vVarWind.Set(0.0f, 0.0f);
	m_vWind.Zero();
	m_vWindSmooth.Zero();

	float constWindDir = m_constWindDir * DEGREES_TO_RADIANS;
	m_vConstWind.x = cos(constWindDir);
	m_vConstWind.y = sin(constWindDir);
	m_vConstWind *= m_constWindMag;

	if (m_varWindChangeTimeMax < m_varWindChangeTimeMin)
		m_varWindChangeTimeMax = m_varWindChangeTimeMin;
	if (m_chopDelayMax < m_chopDelayMin)
		m_chopDelayMax = m_chopDelayMin;
}

// Adds steady wind, slow variation and gusts into the wind vector; the smooth one omits the gusts.
void TRndWthrWind::Tick(const float elapseTime) // FUNCTION: SHH 0x1118aea0
{
	TVector2 vChopNoise(0.0f, 0.0f);
	float chopFactor = 0.0f;

	if (m_varWindMagMax > 0.0)
	{
		m_varWindTimer -= elapseTime;
		if (m_varWindTimer < 0.0)
		{
			m_varWindTime = TRndWeatherManager::RandInRange(m_varWindChangeTimeMin, m_varWindChangeTimeMax);
			m_varWindTimer = m_varWindTime;
			m_vVarWindStart = m_vVarWind;
			m_vVarWindEnd = TRndWeatherManager::RandInUnitCircle() * m_varWindMagMax;
		}

		float fract = m_varWindTimer / m_varWindTime;
		m_vVarWind = m_vVarWindStart * fract + m_vVarWindEnd * (1.0 - fract);
	}

	if (m_chopMagMax > 0.0)
	{
		m_chopDelayTimer -= elapseTime;
		m_chopTimer += elapseTime;
		if (m_chopDelayTimer < 0.0)
		{
			m_chopDelayTimer = TRndWeatherManager::RandInRange(m_chopDelayMin, m_chopDelayMax);
			m_chopTimer = 0.0f;
			m_vChop = TRndWeatherManager::RandInUnitCircle() * m_chopMagMax;
		}

		chopFactor = sin(float(m_chopTimer * TWO_PI));
		if (m_chopTimer > 0.5)
			chopFactor /= 2.0 * m_chopTimer;

		vChopNoise = TRndWeatherManager::RandInUnitCircle() * (m_chopMagMax * 0.5 * chopFactor);
	}

	TVector2 vWind2 = m_vConstWind + m_vVarWind + m_vChop * chopFactor + vChopNoise;
	float length = vWind2.Length();
	if (length > 1.0)
		vWind2 /= length;

	m_vWind.x = vWind2.x;
	m_vWind.z = vWind2.y;

	vWind2 = m_vConstWind + m_vVarWind;
	length = vWind2.Length();
	if (length > 1.0)
		vWind2 /= length;

	m_vWindSmooth.x = vWind2.x;
	m_vWindSmooth.z = vWind2.y;
}
