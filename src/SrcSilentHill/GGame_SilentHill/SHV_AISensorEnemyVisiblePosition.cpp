#include "SHV_AISensorEnemyVisiblePosition.h"


























TAISensorEnemyVisiblePosition::TAISensorEnemyVisiblePosition() // FUNCTION: SHH 0x10df9e20
{

}

TAISensorEnemyVisiblePosition::~TAISensorEnemyVisiblePosition() // FUNCTION: SHH 0x10df9e40
{

}

void TAISensorEnemyVisiblePosition::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10df9e60
{
	Parent::InitSensor(eSensorType, pAI);
}

void TAISensorEnemyVisiblePosition::ResetPosition() // FUNCTION: SHH 0x10df9e80
{
	m_bVisiblePositionValid = false;
}

bool TAISensorEnemyVisiblePosition::UpdateSensor() // STUB: SHH 0x10df9ea0
{
	// Pending the enemy visibility and navigation queries.
	return false;




























































































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dfa6c0 ??_GTAISensorEnemyVisiblePosition@@UAEPAXI@Z
