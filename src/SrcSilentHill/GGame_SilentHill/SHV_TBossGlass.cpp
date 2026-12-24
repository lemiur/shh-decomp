#include "RenderAPI.h"
#include "SHV_TBossGlass.h"
#include "InstanceManager.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
















INSTANCE_IMPLEMENT(TBossGlass, IObject) // FUNCTION: SHH 0x10e4acd0 // FUNCTION: SHH 0x10e4ace0 // FUNCTION: SHH 0x10e4acf0 // FUNCTION: SHH 0x10e4ad00 // FUNCTION: SHH 0x10e4ad10









// The pane of glass that the Sepulcher boss drops on the player. Starts still, with a hit radius of 36 units.
TBossGlass::TBossGlass() // FUNCTION: SHH 0x10e4ad50
	: m_pGlassMesh(0), m_projectileRadius(36.0f), m_velocity(0.0f), m_curDuration(0.0f), m_fallDuration(0.0f), m_bHitTarget(false)
{
	managerFlags |= MANAGERFLAG_UNK8;
}

// Does nothing: the glass has no resources of its own to load ahead.
void TBossGlass::PreCache() // FUNCTION: SHH 0x10e4adf0
{

}


// Adds nothing to the normal object setup.
bool TBossGlass::Init() // FUNCTION: SHH 0x10e4ae00
{
	if (Parent::Init())

		return true;



	return false;
}

// Looks ahead along the drop path while the glass falls; a hit ends the fall. The object itself stays put.
void TBossGlass::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e4ae20
{
	Parent::Tick(params);

	m_curDuration += params.elapsed;

	if (m_curDuration < m_fallDuration)
	{
		TVector destPoint = Mtx_GetPosition() + m_direction * (m_curDuration * m_velocity);

		TCollision collision;





		if (TGO::TestCollision_LineTrace(collision, Mtx_GetPosition(), destPoint, m_projectileRadius, 0x20, 0, 0))
		{
			m_curDuration = 0.0f;
			m_fallDuration = 0.0f;

			SetHitTarget(true);
		}
	}
	else
	{
		m_curDuration = 0.0f;
		m_fallDuration = 0.0f;
	}
}


// Frees the glass mesh, if there is one, and deletes the object.
void TBossGlass::Event_Delete() // FUNCTION: SHH 0x10e4af80
{
	if (m_pGlassMesh)
	{
		delete m_pGlassMesh;
		m_pGlassMesh = 0;
	}

	Parent::Event_Delete();
}


// Sets which way the glass falls and how fast, in units per second. Call this before SetTargetPos.
void TBossGlass::SetDropDirection(const TVector& direction, float velocity) // FUNCTION: SHH 0x10e4aff0
{
	m_direction = direction;
	m_velocity = velocity;
}


// Starts a fall that lasts as long as the glass needs to reach this position at its current speed.
void TBossGlass::SetTargetPos(const TVector& targetPos) // FUNCTION: SHH 0x10e4b030
{
	// Pending TVector::Length out of line: retail calls it, StdMathVector.h inlines it.
	m_targetPos = targetPos;
	ASSERT(m_velocity > 0.0f);


	m_fallDuration = (m_targetPos - Mtx_GetPosition()).Length() / m_velocity;
	m_curDuration = 0.0f;
}

// Sets how close to the path of the glass something must be to get hit.
void TBossGlass::SetProjectileRadius(float radius) // FUNCTION: SHH 0x10e4b0f0
{
	m_projectileRadius = radius;
}


// Returns true if the glass has hit something since the flag was last cleared.
bool TBossGlass::GetHitTarget() const // FUNCTION: SHH 0x10e4b110
{
	return m_bHitTarget;
}


// Sets or clears the hit flag. The Sepulcher clears it after it has passed the hit on to its target.
void TBossGlass::SetHitTarget(bool hit) // FUNCTION: SHH 0x10e4b130
{
	m_bHitTarget = hit;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e4b380 ??_ETBossGlass@@UAEPAXI@Z
// FUNCTION: SHH 0x10e4b710 ??_G?$TScriptDefTemplate@UTBossGlass@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e4b3c0
// FUNCTION: SHH 0x10e4b540
// FUNCTION: SHH 0x10e4b570
