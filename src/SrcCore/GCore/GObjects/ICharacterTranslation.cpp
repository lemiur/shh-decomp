#include "ICharacter.h"
#include "ICharacterPhysics.h"
#include "GameCharState.h"
#include "CharScriptImplement.h"
#include "GO.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "HavokCharacterPhysics.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "input.h"
#include "VariableOperationNames.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }

extern bool L_KeyboardDebugMode();
extern bool L_GamepadDebugMode();
// Returns true while the debug control for forward is held: up arrow, numpad 8 or a gamepad button.
static bool L_Debug_Up() // FUNCTION: SHH 0x10584b40 static L_Debug_Up
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x48) || IEngine()->Input()->DebugKeyState(0xc8))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, 0xc)->m_lOn);
}
// Returns true while the debug control for backward is held: down arrow, numpad 2 or a gamepad button.
static bool L_Debug_Down() // FUNCTION: SHH 0x10584c90 static L_Debug_Down
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x50) || IEngine()->Input()->DebugKeyState(0xd0))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, 0xd)->m_lOn);
}
// Returns true while the debug control for left is held: left arrow, numpad 4 or a gamepad button.
static bool L_Debug_Left() // FUNCTION: SHH 0x10584de0 static L_Debug_Left
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x4b) || IEngine()->Input()->DebugKeyState(0xcb))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, 0xe)->m_lOn);
}
// Returns true while the debug control for right is held: right arrow, numpad 6 or a gamepad button.
static bool L_Debug_Right() // FUNCTION: SHH 0x10584f30 static L_Debug_Right
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x4d) || IEngine()->Input()->DebugKeyState(0xcd))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, 0xf)->m_lOn);
}
// Returns true while the debug control for up is held: Page Up, numpad 9 or a gamepad button.
static bool L_Debug_FloatUp() // FUNCTION: SHH 0x10585080 static L_Debug_FloatUp
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x49) || IEngine()->Input()->DebugKeyState(0xc9))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, 0x10)->m_lOn);
}
// Returns true while the debug control for down is held: Page Down, numpad 3 or a gamepad button.
static bool L_Debug_FloatDown() // FUNCTION: SHH 0x105851d0 static L_Debug_FloatDown
{
	return (L_KeyboardDebugMode() && (IEngine()->Input()->DebugKeyState(0x51) || IEngine()->Input()->DebugKeyState(0xd1))) ||
		(L_GamepadDebugMode() && IEngine()->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, 0)->GetObjectState(INPUT_OBJECT_BUTTON, 0x11)->m_lOn);
}
// Returns true while the debug controls move the character freely.
bool ICharacter::IsInputDebugMode() const // FUNCTION: SHH 0x105845b0
{
	return m_debugInputMode;
}
// Removes the animation movement that the script has disabled. In debug mode, flies the character instead.
void ICharacter::ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t) // FUNCTION: SHH 0x105845d0
{
	if (m_nTickZeroTranslation)
	{
		--m_nTickZeroTranslation;
		translation.Set(0.0f, 0.0f, 0.0f);
	}

	static bool bWasInDebugMode = false;

	if (m_debugInputMode)
	{
		if (!bWasInDebugMode && this == TGO::GetPlayer())
			m_worldCollisionRep->Disable();
		bWasInDebugMode = true;

		SetVelocity(TVector(0.0f, 0.0f, 0.0f));

		TVector movement(0.0f, 0.0f, 0.0f);
		if (L_Debug_Up())
			movement.z += t * 200.0;
		if (L_Debug_Down())
			movement.z -= t * 200.0;
		if (L_Debug_FloatUp())
			movement.y += t * 200.0;
		if (L_Debug_FloatDown())
			movement.y -= t * 200.0;
		if (L_Debug_Left())
			movement.x -= t * 200.0;
		if (L_Debug_Right())
			movement.x += t * 200.0;

		TVector camZ = TGO::GetCamera()->Mtx_GetWorld().rz;
		camZ.y = 0.0f;
		camZ.Normalize();

		TVector camY(0.0f, 1.0f, 0.0f);
		TVector camX = camY % camZ;

		TVector dL = camZ * movement.z + camY * movement.y + camX * movement.x;

		pScriptData->physical.queuedDeltas += dL;

		TMatrix4 World(Mtx_GetWorld());
		World.rl += dL;
		Mtx_SetWorld(World, true);
	}
	else
	{
		if (bWasInDebugMode && this == TGO::GetPlayer())
		{
			m_worldCollisionRep->Teleport(Mtx_GetWorld().rl);
			m_worldCollisionRep->Enable();
		}
		bWasInDebugMode = false;
	}

	if (!m_pMesh->IsAHOActive())
	{
		if (!(pScriptData->flags & 8))
		{
			translation.x = 0.0f;
			translation.z = 0.0f;
			if (!(pScriptData->flags & 4))
				translation.y = 0.0f;
		}
		if (!(pScriptData->flags & 0x10))
			rotationAngle = 0.0f;
	}

	pState->GetCurrentStateId();

	if (m_pPhysicsControl && !m_debugInputMode)
		m_pPhysicsControl->ApplyAnimationDelta(translation, rotationAngle, t);
}
