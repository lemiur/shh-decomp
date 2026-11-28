#include "ITeleport.h"
#include "InstanceManager.h"
#include "../../../Slayer/Standard/StdDynArray.inl"
#include "ICharacter.h"
#include "GO.h"
#include "IPoint.h"
#include "TInstRenderData.h"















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
bool ITeleportTarget::Init() // STUB: SHH 0x10380d20 (byte-exact with /Oy and a declared TMatrix4(const TMatrix4&); vRight is not in the X360 PDB, so it would be MATCH-PENDING R17 until the form is explained)
{
	TMatrix4 m(Mtx_GetWorld());
	m.ry.Set(0.0f, 1.0f, 0.0f);
	m.rz.y = 0.0f;
	if (m.rz.Normalize() == 0.0f)
		m.rz.Set(0.0f, 0.0f, 1.0f);

	TVector vRight = m.ry % m.rz; m.rx = vRight;

	Mtx_SetWorld(m, true);
	if (m_pCharacter && !rtti_cast<ICharacter>(m_pCharacter) && !rtti_cast<IPointSpawnPlayer>(m_pCharacter))
	{
		Warning(WARNING_LevelDesign, TString("ITeleportTarget (%d) not linked to character or spawn point.", GetID()));
		return false;
	}
	return Parent::Init();
}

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

























void ITeleportTarget::Prop_Serialize() // FUNCTION: SHH 0x103811d0
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddBool("Affect rotation?", m_affectRotation, 0);
	GetClassScriptDef()->Prop_AddBool("Teleport camera?", m_teleportCamera, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Character", m_pCharacter, 0)->SetHelpText("The character to teleport here.  If this is empty then the player will be teleported.");
	GetClassScriptDef()->Prop_AddBool("Snap To Ground?", m_bSnapToGround, 0)->SetHelpText("Should the teleport location be snapped to the ground.");
	GetClassScriptDef()->Prop_AddBool("Reset Sequence?", m_bResetSequence, 0)->SetHelpText("Should the character's sequence be reset to their default idle as soon as they teleport.");
}
// STUB: SHH 0x103812c0 ?SlayEd_QueryDrawInfo@ITeleportTarget (lines 107-114): byte-exact in scratch; parked on TMatrix4(bool), TMatrix4() and /Oy (lane report)









ICharacter* ITeleportTarget::GetCharacter() const // FUNCTION: SHH 0x103816a0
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
