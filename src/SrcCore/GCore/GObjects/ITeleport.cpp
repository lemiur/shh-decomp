#include "ITeleport.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "GO.h"
#include "IPoint.h"
#include "TInstRenderData.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"













INSTANCE_IMPLEMENT(ITeleportTarget, IEntity) // FUNCTION: SHH 0x10380ba0 // FUNCTION: SHH 0x10380bb0 // FUNCTION: SHH 0x10380bc0 // FUNCTION: SHH 0x10380bd0 // FUNCTION: SHH 0x10380be0

// Starts with every option on: turn the character, move the camera, snap to ground, reset sequence.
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
bool ITeleportTarget::Init() // FUNCTION: SHH 0x10380d20
{
	TMatrix4 m(Mtx_GetWorld());
	m.ry.Set(0.0f, 1.0f, 0.0f);
	m.rz.y = 0.0f;
	if (m.rz.Normalize() == 0.0f)
		m.rz.Set(0.0f, 0.0f, 1.0f);

	m.rx = Cross(m.ry, m.rz);

	Mtx_SetWorld(m, true);
	if (m_pCharacter && !rtti_cast<ICharacter>(m_pCharacter) && !rtti_cast<IPointSpawnPlayer>(m_pCharacter))
	{
		Warning(WARNING_LevelDesign, TString("ITeleportTarget (%d) not linked to character or spawn point.", GetID()));
		return false;
	}
	return Parent::Init();
}
// Teleports the linked character here, or the player if none is linked.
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
// Stops the character and moves it here, onto ground within 50 units if set. Skips disabled ones.
void ITeleportTarget::TeleportCharacter(ICharacter* pCharacter, bool bResetSequence) // FUNCTION: SHH 0x10381000
{
	TMatrix4 m(Mtx_GetWorld());
	bool bOnGround = false;
	if (m_bSnapToGround)
	{
		TCollision col;
		TVector vStart = m.rl + TVector(0.0f, 50.0f, 0.0f);
		TVector vEnd = m.rl + TVector(0.0f, -50.0f, 0.0f);
		if (TGO::TestCollision_LineTrace(col, vStart, vEnd, 0.0f, 0x6001c, NULL, NULL))
		{
			bOnGround = true;
			m.rl = col.contactPoint;
		}
	}
	if (!pCharacter->Disabled())
	{
		pCharacter->SetVelocity(TVector(0.0f, 0.0f, 0.0f));
		pCharacter->Teleport(m, m_affectRotation, m_teleportCamera, bResetSequence, bOnGround, true, true);
	}
}



// Exposes the character to teleport and whether to turn it, move the camera, snap it to the ground and reset
// its animation sequence.
void ITeleportTarget::Prop_Serialize() // FUNCTION: SHH 0x103811d0
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddBool("Affect rotation?", m_affectRotation, 0);
	GetClassScriptDef()->Prop_AddBool("Teleport camera?", m_teleportCamera, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Character", m_pCharacter, 0)->SetHelpText("The character to teleport here.  If this is empty then the player will be teleported.");
	GetClassScriptDef()->Prop_AddBool("Snap To Ground?", m_bSnapToGround, 0)->SetHelpText("Should the teleport location be snapped to the ground.");
	GetClassScriptDef()->Prop_AddBool("Reset Sequence?", m_bResetSequence, 0)->SetHelpText("Should the character's sequence be reset to their default idle as soon as they teleport.");
}
void ITeleportTarget::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x103812c0
{
	dList.Add(new TInstRenderDataSprite("Teleporter", 32.0f));
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	dList.Add(new TInstRenderDataLink(this, m_pCharacter, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	Parent::SlayEd_QueryDrawInfo(dList);
}

// Returns the character to teleport: the linked one, the player if none is linked, or the player placed by the
// linked spawn point (null if that point was not used).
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
