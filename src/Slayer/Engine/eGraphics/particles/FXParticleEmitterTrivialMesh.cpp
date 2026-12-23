// FXParticleEmitterTrivialMesh.cpp -- particle emitter for a mesh effect instance
#include "RenderAPI.h"
#include "FXParticleEmitterTrivialMesh.h"













// TFXParticleEmitterTrivialMesh::TFXParticleEmitterTrivialMesh
TFXParticleEmitterTrivialMesh::TFXParticleEmitterTrivialMesh(TFXMeshInstance* pFXMeshInst) // FUNCTION: SHH 0x10fee2b0
{
	m_pFXMesh = 0;
	SetMesh(pFXMeshInst);
	m_Types = tecMesh;
}
// TFXParticleEmitterTrivialMesh::~TFXParticleEmitterTrivialMesh
TFXParticleEmitterTrivialMesh::~TFXParticleEmitterTrivialMesh() // FUNCTION: SHH 0x10fee340
{
}
// TFXParticleEmitterTrivialMesh::GetVector
bool TFXParticleEmitterTrivialMesh::GetVector(TVector& aPosition, TVector& aDirection) // FUNCTION: SHH 0x10fee3a0
{



	bool bResult = false;
	return bResult;
}
// TFXParticleEmitterTrivialMesh::UpdateEmitter
void TFXParticleEmitterTrivialMesh::UpdateEmitter() // FUNCTION: SHH 0x10fee3c0
{
}
// TFXParticleEmitterTrivialMesh::SetMesh
void TFXParticleEmitterTrivialMesh::SetMesh(TFXMeshInstance* pFXMeshInst) // FUNCTION: SHH 0x10fee3d0
{
	m_pFXMesh = pFXMeshInst;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10fee460 ??_GTFXParticleEmitterTrivialMesh@@UAEPAXI@Z
