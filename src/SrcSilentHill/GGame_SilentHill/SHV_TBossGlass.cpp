#include "RenderAPI.h"
#include "SHV_TBossGlass.h"
#include "InstanceManager.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
















INSTANCE_IMPLEMENT(TBossGlass, IObject) // FUNCTION: SHH 0x10e4acd0 // FUNCTION: SHH 0x10e4ace0 // FUNCTION: SHH 0x10e4acf0 // FUNCTION: SHH 0x10e4ad00 // FUNCTION: SHH 0x10e4ad10










TBossGlass::TBossGlass() // FUNCTION: SHH 0x10e4ad50
	: m_pGlassMesh(0), m_projectileRadius(36.0f), m_velocity(0.0f), m_curDuration(0.0f), m_fallDuration(0.0f), m_bHitTarget(false)
{
	managerFlags |= MANAGERFLAG_UNK8;
}


void TBossGlass::PreCache() // FUNCTION: SHH 0x10e4adf0
{

}



bool TBossGlass::Init() // FUNCTION: SHH 0x10e4ae00
{
	if (Parent::Init())

		return true;



	return false;
}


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



void TBossGlass::Event_Delete() // FUNCTION: SHH 0x10e4af80
{
	if (m_pGlassMesh)
	{
		delete m_pGlassMesh;
		m_pGlassMesh = 0;
	}

	Parent::Event_Delete();
}



void TBossGlass::SetDropDirection(const TVector& direction, float velocity) // FUNCTION: SHH 0x10e4aff0
{
	m_direction = direction;
	m_velocity = velocity;
}



void TBossGlass::SetTargetPos(const TVector& targetPos) // FUNCTION: SHH 0x10e4b030
{
	// Pending TVector::Length out of line: retail calls it, StdMathVector.h inlines it.
	m_targetPos = targetPos;
	ASSERT(m_velocity > 0.0f);


	m_fallDuration = (m_targetPos - Mtx_GetPosition()).Length() / m_velocity;
	m_curDuration = 0.0f;
}


void TBossGlass::SetProjectileRadius(float radius) // FUNCTION: SHH 0x10e4b0f0
{
	m_projectileRadius = radius;
}



bool TBossGlass::GetHitTarget() const // FUNCTION: SHH 0x10e4b110
{
	return m_bHitTarget;
}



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
