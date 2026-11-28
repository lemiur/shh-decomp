#include "ITeleport.h"
#include "InstanceManager.h"
#include "../../../Slayer/Standard/StdDynArray.inl"
#include "ICharacter.h"
#include "GO.h"
#include "IPoint.h"
















INSTANCE_IMPLEMENT(ITeleportTarget, IEntity) // FUNCTION: SHH 0x10380ba0 // FUNCTION: SHH 0x10380bb0 // FUNCTION: SHH 0x10380bc0 // FUNCTION: SHH 0x10380bd0 // FUNCTION: SHH 0x10380be0


ITeleportTarget::ITeleportTarget() // FUNCTION: SHH 0x10380c20
{
	m_affectRotation = true;
	m_teleportCamera = true;
	m_triggeredCount = 0;
	m_pCharacter = 0;
	m_bSnapToGround = true;
	m_bResetSequence = true;
}
ITeleportTarget::~ITeleportTarget() // FUNCTION: SHH 0x10380d00
{
}
// STUB: SHH 0x10380d20 ?Init@ITeleportTarget (lines 39-56): needs rtti_cast<T> (stdrtti.h), the TMatrix4 copy constructor and TVector operators


















void ITeleportTarget::Trigger() // FUNCTION: SHH 0x10380f80
{
	m_triggeredCount++;

	ICharacter* pCharacter = GetCharacter();
	if (!pCharacter)
		pCharacter = (ICharacter*)TGO::GetPlayer();

	if (pCharacter->PlayingCinematic())
		pCharacter->m_fTeleportedDuringCinematic = true;
	TeleportCharacter(pCharacter, m_bResetSequence);
}

// STUB: SHH 0x10381000 ?TeleportCharacter@ITeleportTarget (lines 71-94): needs TCollision and ICharacter members

























void ITeleportTarget::Prop_Serialize() // STUB: SHH 0x103811d0 (frame 0x18 short: matches once StdDynArray.inl has the End/Add change in the lane report)
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddBool("Affect rotation?", m_affectRotation, 0);
	GetClassScriptDef()->Prop_AddBool("Teleport camera?", m_teleportCamera, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Character", m_pCharacter, 0)->SetHelpText("The character to teleport here.  If this is empty then the player will be teleported.");
	GetClassScriptDef()->Prop_AddBool("Snap To Ground?", m_bSnapToGround, 0)->SetHelpText("Should the teleport location be snapped to the ground.");
	GetClassScriptDef()->Prop_AddBool("Reset Sequence?", m_bResetSequence, 0)->SetHelpText("Should the character's sequence be reset to their default idle as soon as they teleport.");
}

// STUB: SHH 0x103812c0 ?SlayEd_QueryDrawInfo@ITeleportTarget (lines 107-114, PC body differs): not reconstructed








ICharacter* ITeleportTarget::GetCharacter() const // STUB: SHH 0x103816a0 (frame 8 short: matches once rtti_cast is declared inline in StdRTTI.h; VC8 declines it and reserves its locals)
{
	IPointSpawnPlayer* pSpawnPlayer = rtti_cast<IPointSpawnPlayer>(m_pCharacter);
	if (pSpawnPlayer) return pSpawnPlayer->m_pPlayer;
	ICharacter* pCharacter = (ICharacter*)(m_pCharacter ? m_pCharacter.GetPtr() : TGO::GetPlayer());
	ASSERTMSG(pCharacter, "ITeleportTarget can't get character.");
	return pCharacter;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10381be0 ??_GITeleportTarget@@UAEPAXI@Z
// FUNCTION: SHH 0x10381f70 ??_G?$TScriptDefTemplate@UITeleportTarget@@@@UAEPAXI@Z
