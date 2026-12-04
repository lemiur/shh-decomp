#include "TargetHoming.h"
#include "StdMathMatrix.h"
#include "StdMathTransform.h"
















TTargetHomer::TTargetHomer(ICharacter* pCharacter) // FUNCTION: SHH 0x106ec560
{
	m_pMe = pCharacter;
	m_idTarget = 0;
	m_homingBone = -1;
	m_rotateDuration = 0.0f;
	m_moveDuration = 0.0f;
	m_moveElapsed = 0.0f;
	m_movePrevElapsed = 0.0f;
	m_rotateElapsed = 0.0f;
	m_rotatePrevElapsed = 0.0f;
	m_distance = 0.0f;
	m_rotationOffset = 0.0f;
	m_rotationRemaining = false;



}

TMatrix4 TTargetHomer::GetTargetMatrix(IObject* pObject) // STUB: SHH 0x106ec620 // Needs the target bone and root transforms.
{
	// Needs the target bone and root transforms.
	return TMatrix4();
























}

void TTargetHomer::LockOnTarget(const THoming& homing) // STUB: SHH 0x106ec810 // Needs the homing timing and priority checks.
{
	// Needs the homing timing and priority checks.














































}

void TTargetHomer::Initialize(float rotationOffset) // STUB: SHH 0x106ecbc0 // Needs motion and facing initialization.
{
	// Needs motion and facing initialization.

















































}

void TTargetHomer::ApplyMovement(const TVector& movement, const TVector& facing, const TRotation& rotation) // STUB: SHH 0x106ed1b0 // Needs the character movement and rotation API.
{
	// Needs the character movement and rotation API.






























}

void TTargetHomer::Tick(float elapsed) // STUB: SHH 0x106ed350 // Needs the homing interpolation and completion checks.
{
	// Needs the homing interpolation and completion checks.




























































































}
// STUB: SHH 0x106ee2c0 ?Set@TRotation@@QAEXABUTAxisAngle@@@Z // The inline rotation helper is emitted by the homing code.
