#include "SHV_TBlurJitter.h"
#include "IObject.h"




























TBlurJitter::TBlurJitter() // STUB: SHH 0x10df0cf0
	: m_pIMesh(0), m_pTGMMesh(0), m_OrientationMtx(true), m_bOrientToCamera(true),
	  m_AxisDepth(2.0f, 2.0f, 2.0f), m_bDoNotTint(false), m_bUseWeaponGlow(false), m_bUseWeaponGlowTint(false)
{
}
void TBlurJitter::Reset() // FUNCTION: SHH 0x10df0da0
{
	m_pIMesh = 0;
	m_pTGMMesh = 0;
}

void TBlurJitter::Start() // STUB: SHH 0x10df0dc0
{
	// Pending the mesh shader and blur resource setup.



























}

void TBlurJitter::Stop(IObject* pIMesh) // FUNCTION: SHH 0x10df0f30
{
	IObject* pOldIMesh = m_pIMesh;
	TGMMesh* pOldTGMMesh = m_pTGMMesh;
	m_pIMesh = pIMesh;
	m_pTGMMesh = 0;
	Stop();
	m_pIMesh = pOldIMesh; m_pTGMMesh = pOldTGMMesh;
}

void TBlurJitter::Stop(TGMMesh* pTGMMesh) // FUNCTION: SHH 0x10df0f80
{
	IObject* pOldIMesh = m_pIMesh;
	TGMMesh* pOldTGMMesh = m_pTGMMesh;
	m_pTGMMesh = pTGMMesh;
	m_pIMesh = 0;
	Stop();
	m_pIMesh = pOldIMesh; m_pTGMMesh = pOldTGMMesh;
}

void TBlurJitter::Stop() // STUB: SHH 0x10df0fd0
{
	// Pending the mesh shader reset and blur teardown.
























}

bool TBlurJitter::IsManagingMesh(IObject* pIMesh) // FUNCTION: SHH 0x10df1110
{
	return m_pIMesh == pIMesh;
}

bool TBlurJitter::IsManagingMesh(TGMMesh* pTGMMesh) // FUNCTION: SHH 0x10df1130
{
	return m_pTGMMesh == pTGMMesh || (m_pIMesh && m_pIMesh->Mesh() == pTGMMesh);
}

bool TBlurJitter::IsRunning() // FUNCTION: SHH 0x10df1180
{
	return GetTGMMesh() != 0;
}

void TBlurJitter::Tick(float fElapsed) // STUB: SHH 0x10df11a0
{
	// Pending the blur cycle update and matrix setup.







































































}



TGMMesh* TBlurJitter::GetTGMMesh() // FUNCTION: SHH 0x10df1490
{
	TGMMesh* pTGMMesh = 0;

	if (m_pIMesh)
		pTGMMesh = m_pIMesh->Mesh();
	else
		pTGMMesh = m_pTGMMesh;
	return pTGMMesh;
}
