#include "SHV_TAlexFlashlight.h"
#include <exception>

void TAlexFlashlight::SetTargetModeNormal() // FUNCTION: SHH 0x10dd9010
{
	m_eTargetMode = MODE_NORMAL;
}

void TAlexFlashlight::SetTargetModeReaction() // FUNCTION: SHH 0x10dd9030
{
	m_eTargetMode = MODE_REACTION;
}

void TAlexFlashlight::SetTargetModePrecision() // FUNCTION: SHH 0x10dd9050
{
	m_eTargetMode = MODE_PRECISION;
}

void TAlexFlashlight::SetTargetModeStalk() // FUNCTION: SHH 0x10dd9070
{
	m_eTargetMode = MODE_STALK;
}
