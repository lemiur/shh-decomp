#include "SHV_AISensorSafeFirePosition.h"


























TAISensorSafeFirePosition::TAISensorSafeFirePosition() // FUNCTION: SHH 0x10e00200
{

}

TAISensorSafeFirePosition::~TAISensorSafeFirePosition() // FUNCTION: SHH 0x10e00220
{

}

void TAISensorSafeFirePosition::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10e00240
{
	Parent::InitSensor(eSensorType, pAI);
}

void TAISensorSafeFirePosition::ResetPosition() // FUNCTION: SHH 0x10e00260
{
	m_bPositionValid = false;
}

bool TAISensorSafeFirePosition::UpdateSensor() // STUB: SHH 0x10e00280
{
	// Pending the firing position search.
	return false;

































































}

bool TAISensorSafeFirePosition::IsGoodMovement(TAI* pAI, const TVector& vMoveDir, const float fDist, TVector& vGoodDest) // STUB: SHH 0x10e00560
{
	// Pending the movement and collision tests for a candidate firing position.
	return false;























































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e00960 ??_ETAISensorSafeFirePosition@@UAEPAXI@Z
