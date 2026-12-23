// FXParticleEmitterMesh.cpp -- model-backed particle emitter
#include "RenderAPI.h"
#include "FXParticleEmitterMesh.h"
#include "StdAssert.h"



// TFXParticleEmitterMesh::TFXParticleEmitterMesh
TFXParticleEmitterMesh::TFXParticleEmitterMesh() // FUNCTION: SHH 0x10feb670
{
	m_pMesh = 0;
	m_bWarned = false;
	m_Types = tecMesh;

}
// TFXParticleEmitterMesh::GetVector
bool TFXParticleEmitterMesh::GetVector(TVector& aPosition, TVector& aVector) // FUNCTION: SHH 0x10feb6d0
{
	return false;
}
// TFXParticleEmitterMesh::GetDims
TVector* TFXParticleEmitterMesh::GetDims() // FUNCTION: SHH 0x10feb6e0
{
	return 0;
}
// TFXParticleEmitterMesh::SetMesh
void TFXParticleEmitterMesh::SetMesh(TResource<TRndModel>& pMeshInstance) // FUNCTION: SHH 0x10feb6f0
{
	ASSERT(pMeshInstance.IsPtrValid());
}

// TFXParticleEmitterMesh::GetMesh
TResource<TRndModel>& TFXParticleEmitterMesh::GetMesh() // FUNCTION: SHH 0x10feb750
{
	return m_pMesh;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10feb7c0 ??_ETFXParticleEmitterMesh@@UAEPAXI@Z
