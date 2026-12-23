#include "IGroupEntity.h"
#include "InstanceManager.h"
INSTANCE_IMPLEMENT(IGroupEntity, IEntity) // FUNCTION: SHH 0x107b9d00 // FUNCTION: SHH 0x107b9d10 // FUNCTION: SHH 0x107b9d20 // FUNCTION: SHH 0x107b9d30 // FUNCTION: SHH 0x107b9d40
// Starts without any recorded movement.
IGroupEntity::IGroupEntity() : m_bPositionDirty(false) // FUNCTION: SHH 0x107b9d80
{
}
// Nothing to release beyond the members.
IGroupEntity::~IGroupEntity() // FUNCTION: SHH 0x107b9db0
{
}
// Takes the current transform as the last one, so that the jump to it does not count as movement.
void IGroupEntity::UpdateLastPosition() // FUNCTION: SHH 0x107b9dd0
{
	m_tmLastPosition = Mtx_GetWorld();
	m_bPositionDirty = false;
}
// Records whether the entity has moved or turned since the last tick, and the movement and its direction.
void IGroupEntity::Tick_PreProcess() // FUNCTION: SHH 0x107b9e10
{
	if (Mtx_GetWorld() != m_tmLastPosition)
	{



		m_bPositionDirty = true;

		m_vMovement = Mtx_GetWorld().rl - m_tmLastPosition.rl;

		m_vMovementNorm = m_vMovement;
		m_vMovementNorm.Normalize();
	} else m_bPositionDirty = false;
}
void IGroupEntity::Tick_PostProcess() // FUNCTION: SHH 0x107b9ee0
{
	if (m_bPositionDirty)
	{
		m_tmLastPosition = Mtx_GetWorld();
		m_bPositionDirty = false;
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x107ba040 ??_GIGroupEntity@@UAEPAXI@Z
// FUNCTION: SHH 0x107ba3d0 ??_E?$TScriptDefTemplate@UIGroupEntity@@@@UAEPAXI@Z
