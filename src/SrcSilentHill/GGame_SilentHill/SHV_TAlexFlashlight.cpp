#include "SHV_TAlexFlashlight.h"
#include <exception>
// Records the normal target mode. Nothing reads the mode, so the flashlight behaves the same.
void TAlexFlashlight::SetTargetModeNormal() // FUNCTION: SHH 0x10dd9010
{
	m_eTargetMode = MODE_NORMAL;
}
// Records the reaction target mode. Never called, and nothing reads the mode.
void TAlexFlashlight::SetTargetModeReaction() // FUNCTION: SHH 0x10dd9030
{
	m_eTargetMode = MODE_REACTION;
}
// Records the precise aiming target mode. Nothing reads the mode, so the flashlight behaves the same.
void TAlexFlashlight::SetTargetModePrecision() // FUNCTION: SHH 0x10dd9050
{
	m_eTargetMode = MODE_PRECISION;
}
// Records the stalk target mode. Never called, and nothing reads the mode.
void TAlexFlashlight::SetTargetModeStalk() // FUNCTION: SHH 0x10dd9070
{
	m_eTargetMode = MODE_STALK;
}
