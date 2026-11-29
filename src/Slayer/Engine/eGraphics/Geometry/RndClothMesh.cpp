#include "RndClothMesh.h"
#include "RndClothMeshData.hpp"
#include "../../../Standard/StdHashMulti.h"
#include "../../../Standard/StdList.h"
#include "../../../Standard/StdTrivialMemoryPool.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdMathTrig.h"
enum
{
	CLOTH_RESET_REQUEST = 1,
	CLOTH_BINDING_REQUEST = 2,
	CLOTH_ENABLE_REQUEST = 4,
	CLOTH_DISABLE_REQUEST = 8
};
// GLOBAL: SHH 0x11dfd4f8
bool TRndClothMeshInterface::m_bGlobalClothEnable[1];
// GLOBAL: SHH 0x11dfd4fc
TSList<TRndClothMeshInterface*> TRndClothMeshInterface::m_currentListOfInterfaces;
// GLOBAL: SHH 0x11dfd504
THashMulti<TRndClothMeshInterface::TRndClothSharedResource> TRndClothMeshInterface::m_sharedResourcesHash;






































TRndClothMeshInterface::TRndClothMeshInterface() // FUNCTION: SHH 0x11030e50
{
}



TRndClothMeshInterface::~TRndClothMeshInterface() // FUNCTION: SHH 0x11030e70
{
	RemoveClothMeshFromList(this);
}



void TRndClothMeshInterface::AddClothMeshToList(TRndClothMeshInterface* pClothMesh) // FUNCTION: SHH 0x11030e90
{
	if (static_cast<TRndClothMesh*>(pClothMesh)->m_bInstanced)
		m_currentListOfInterfaces.PushBack(pClothMesh);
}









void TRndClothMeshInterface::RemoveClothMeshFromList(TRndClothMeshInterface* pClothMesh) // STUB: SHH 0x11030ec0 // The shared TSList remove return temporary reserves a larger frame.
{
	if (static_cast<TRndClothMesh*>(pClothMesh)->m_bInstanced)
		m_currentListOfInterfaces.Remove(pClothMesh);
}









void TRndClothMeshInterface::Init() // STUB: SHH 0x11030ef0 // The setup loop's frame and hash initialization expansion differ.
{
	for (unsigned int i = 0; i < sizeof(m_bGlobalClothEnable) / sizeof(m_bGlobalClothEnable[0]); ++i)
		m_bGlobalClothEnable[i] = true;

	m_sharedResourcesHash.SetDivisor(1001);
}







void TRndClothMeshInterface::Shutdown() // FUNCTION: SHH 0x11030f30
{
	ClearAllLists();
}



void TRndClothMeshInterface::OnMapUnload() // FUNCTION: SHH 0x11030f40
{
	for (unsigned int i = 0; i < sizeof(m_bGlobalClothEnable) / sizeof(m_bGlobalClothEnable[0]); ++i)
		m_bGlobalClothEnable[i] = true;
	ClearAllLists();
}









void TRndClothMeshInterface::ClearAllLists() // FUNCTION: SHH 0x11030f80
{
	m_currentListOfInterfaces.Clear();
	m_sharedResourcesHash.Clear();
}




void TRndClothMeshInterface::SynchronizeAllForMultithreading() // STUB: SHH 0x11030fa0 // The shared TSList iterator increment and comparison expand differently.
{
	enum { GameBuffer = 0, SimulationBuffer = 0 };
	// PC shares the enable flag between the game and simulation buffers.
	m_bGlobalClothEnable[SimulationBuffer] = m_bGlobalClothEnable[GameBuffer];

	for (TSList<TRndClothMeshInterface*>::iterator it = m_currentListOfInterfaces.begin(); it != m_currentListOfInterfaces.end(); it++)
	{
		TRndClothMeshInterface* pClothMesh = *it;
		pClothMesh->SynchronizeForMultithreading();
	}
}


void* TRndClothMeshInterface::AcquireSharedResource(void* pResource, bool bDeleteOnRelease) // STUB: SHH 0x11031010 // The shared resource value constructor and hash insertion temporaries differ.
{
	unsigned int key = reinterpret_cast<unsigned int>(pResource) >> 4;
	if (!m_sharedResourcesHash.Contains(key))
		m_sharedResourcesHash.Insert(key, TRndClothSharedResource(0, pResource, bDeleteOnRelease));

	TRndClothSharedResource& resource = m_sharedResourcesHash.Find(key)->GetRef();
	++resource.m_refCount;
	return pResource;
}









void TRndClothMeshInterface::ReleaseSharedResource(void* pResource) // STUB: SHH 0x110310b0 // The reference-count release frame and hash lookup/cleanup branches differ.
{
	unsigned int hashKey = reinterpret_cast<unsigned int>(pResource) >> 4;



	ASSERT(m_sharedResourcesHash.Contains( hashKey ));
	if (m_sharedResourcesHash.Contains(hashKey))
	{
		TRndClothSharedResource& sharedResource = m_sharedResourcesHash.Find(hashKey)->GetRef();
		ASSERT(sharedResource.m_pData == pResource);
		if (sharedResource.m_refCount > 0)
			--sharedResource.m_refCount;
		if (sharedResource.m_refCount == 0)
		{
			if (sharedResource.m_bDeleteOnRelease)
				TRndClothMesh::FreeMemoryAlignedForCloth(pResource);
			m_sharedResourcesHash.Remove(hashKey);
		}
	}
}








void TRndClothMeshInterface::SetEnabledAllClothMeshes(bool enable) // FUNCTION: SHH 0x110311e0
{
	m_bGlobalClothEnable[0] = enable;
}



bool TRndClothMeshInterface::GetEnabledAllClothMeshes() // FUNCTION: SHH 0x110311f0
{
	return m_bGlobalClothEnable[0];
}




void* TRndClothMesh::AllocMemoryAlignedForCloth(unsigned int sizeInBytesRequested) // FUNCTION: SHH 0x11031200
{
	TTrivialMemoryPool::Enable();

	void* pMemoryBlock = __Mem_Allocate(sizeInBytesRequested, 16, __FILE__, __LINE__);
	TTrivialMemoryPool::Disable();
	return pMemoryBlock;
}




void TRndClothMesh::FreeMemoryAlignedForCloth(void* pMemoryBlock) // FUNCTION: SHH 0x11031230
{
	Mem_Free(pMemoryBlock);
}




TRndClothMesh::TRndClothMesh() // STUB: SHH 0x11031250 // The aligned vector temporaries and initialization layout differ.
{
	m_pParentMesh = 0;
	m_pGeometry = 0;
	m_bInstanced = false;
	m_bDeferReset = false;
	m_bSimulationRanOnceAtLeast = false;
	m_bIsActive = true;
	m_bAppliedWithInitialWorldTransform = false;
	m_interfaceFlags = 0;
	m_previousWorldTransform.Identity();

	m_collisionFlags = 0;
	m_collisionGroup = 0;
	m_previousTimeStamp = 0.0f;
	m_numOfIterations = 0;
	m_gravityScalar = 0.0f;
	m_dampingScalar = 0.0f;
	m_timeStep = 0.0f;
	m_stiffness = 0.0f;
	m_horzStretch = 0.0f;
	m_vertStretch = 0.0f;
	m_bUseWind = false;
	m_windVelocity = 0.0f;
	m_windTurbulence = 0.0f;
	m_windDirection = TVector(0.0f, 0.0f, 0.0f);

	m_numOfVertices = 0;
	m_numOfAttachmentBindings = 0;
	m_numOfSphereBindings = 0;
	m_numOfCapsuleBindings = 0;
	m_numOfTaperedCapsuleBindings = 0;
	m_numOfTriangleTaperedCapsuleBindings = 0;
	m_numOfEdgeConstraints = 0;
	m_numOfStiffConstraints = 0;
	m_numOfBoundConstraints = 0;
	m_numOfSphereConstraints = 0;
	m_numOfCapsuleConstraints = 0;
	m_numOfTaperedCapsuleConstraints = 0;
	m_numOfTriangleTaperedCapsuleConstraints = 0;

	m_pBindPoseVertices = 0;
	m_pOldPositions = 0;
	m_pNewPositions = 0;
	m_pAttachmentBindings = 0;
	m_pSphereBindings = 0;
	m_pCapsuleBindings = 0;
	m_pTaperedCapsuleBindings = 0;
	m_pTriangleTaperedCapsuleBindings = 0;
	m_pEdgeConstraints = 0;
	m_pStiffConstraints = 0;
	m_pBoundConstraints = 0;
	m_pSphereConstraints = 0;
	m_pCapsuleConstraints = 0;
	m_pTaperedCapsuleConstraints = 0;
	m_pTriangleTaperedCapsuleConstraints = 0;
	m_numOfExternalTaperedCapsules = 0;
	m_numOfRenderVertexUVs = 0;
	m_numOfRenderTriangles = 0;
	m_pNormals = 0;
	m_pTangents = 0;
	m_pBitangents = 0;
	m_pRenderVertexUVs = 0;
	m_pRenderTriangles = 0;

	m_vConstants = TRndClothMeshVector(0.0f, 0.0f, 0.0f, 0.0f);
	m_vWindFactor = TRndClothMeshVector(0.0f, 0.0f, 0.0f, 0.0f);
	m_vWindDirection = TRndClothMeshVector(0.0f, 0.0f, 0.0f, 0.0f);
	m_vMinPosition = TRndClothMeshVector(0.0f, 0.0f, 0.0f, 0.0f);
	m_vMaxPosition = TRndClothMeshVector(0.0f, 0.0f, 0.0f, 0.0f);
	m_numOfCollisionTriangles = 0;
	m_pCollisionTriangles = 0;
}












TRndClothMesh::~TRndClothMesh() // FUNCTION: SHH 0x110319f0
{
	ReleaseSharedResources();

	if (m_pOldPositions)
	{
		FreeMemoryAlignedForCloth(m_pOldPositions);
		m_pOldPositions = 0;
	}
	if (m_pNewPositions)
	{
		FreeMemoryAlignedForCloth(m_pNewPositions);
		m_pNewPositions = 0;
	}
	if (m_pAttachmentBindings)
	{
		FreeMemoryAlignedForCloth(m_pAttachmentBindings);
		m_pAttachmentBindings = 0;
	}
	if (m_pSphereBindings)
	{
		FreeMemoryAlignedForCloth(m_pSphereBindings);
		m_pSphereBindings = 0;
	}
	if (m_pCapsuleBindings)
	{
		FreeMemoryAlignedForCloth(m_pCapsuleBindings);
		m_pCapsuleBindings = 0;
	}
	if (m_pTaperedCapsuleBindings)
	{
		FreeMemoryAlignedForCloth(m_pTaperedCapsuleBindings);
		m_pTaperedCapsuleBindings = 0;
	}
	if (m_pTriangleTaperedCapsuleBindings)
	{
		FreeMemoryAlignedForCloth(m_pTriangleTaperedCapsuleBindings);
		m_pTriangleTaperedCapsuleBindings = 0;
	}
	if (m_pSphereConstraints)
	{
		FreeMemoryAlignedForCloth(m_pSphereConstraints);
		m_pSphereConstraints = 0;
	}
	if (m_pCapsuleConstraints)
	{
		FreeMemoryAlignedForCloth(m_pCapsuleConstraints);
		m_pCapsuleConstraints = 0;
	}
	if (m_pTaperedCapsuleConstraints)
	{
		FreeMemoryAlignedForCloth(m_pTaperedCapsuleConstraints);
		m_pTaperedCapsuleConstraints = 0;
	}
	if (m_pTriangleTaperedCapsuleConstraints)
	{
		FreeMemoryAlignedForCloth(m_pTriangleTaperedCapsuleConstraints);
		m_pTriangleTaperedCapsuleConstraints = 0;
	}
	if (m_pNormals)
	{
		FreeMemoryAlignedForCloth(m_pNormals);
		m_pNormals = 0;
	}
	if (m_pTangents)
	{
		FreeMemoryAlignedForCloth(m_pTangents);
		m_pTangents = 0;
	}
	if (m_pBitangents)
	{
		FreeMemoryAlignedForCloth(m_pBitangents);
		m_pBitangents = 0;
	}
}

























void TRndClothMesh::AcquireSharedResources(TRndClothMesh* pTemplateClothMesh, bool bIsMemoryImage) // FUNCTION: SHH 0x11031ca0
{
	bool bDeleteOnRelease = !bIsMemoryImage;
	if (pTemplateClothMesh->m_numOfVertices > 0)
		m_pBindPoseVertices = static_cast<TRndClothMeshVector*>(AcquireSharedResource(pTemplateClothMesh->m_pBindPoseVertices, bDeleteOnRelease));

	if (pTemplateClothMesh->m_numOfEdgeConstraints > 0)
		m_pEdgeConstraints = static_cast<TRndClothMeshConstraint*>(AcquireSharedResource(pTemplateClothMesh->m_pEdgeConstraints, bDeleteOnRelease));

	if (pTemplateClothMesh->m_numOfStiffConstraints > 0)
		m_pStiffConstraints = static_cast<TRndClothMeshConstraint*>(AcquireSharedResource(pTemplateClothMesh->m_pStiffConstraints, bDeleteOnRelease));

	if (pTemplateClothMesh->m_numOfBoundConstraints > 0)
		m_pBoundConstraints = static_cast<TRndClothMeshConstraint*>(AcquireSharedResource(pTemplateClothMesh->m_pBoundConstraints, bDeleteOnRelease));

	if (pTemplateClothMesh->m_numOfRenderVertexUVs > 0)
		m_pRenderVertexUVs = static_cast<TRndClothMeshRenderVertexUV*>(AcquireSharedResource(pTemplateClothMesh->m_pRenderVertexUVs, bDeleteOnRelease));

	if (m_numOfRenderTriangles > 0)
		m_pRenderTriangles = static_cast<TRndClothMeshRenderTriangle*>(AcquireSharedResource(pTemplateClothMesh->m_pRenderTriangles, bDeleteOnRelease));

	if (m_numOfCollisionTriangles > 0)
		m_pCollisionTriangles = static_cast<TRndClothMeshCollisionTriangle*>(AcquireSharedResource(pTemplateClothMesh->m_pCollisionTriangles, bDeleteOnRelease));
}


























void TRndClothMesh::ReleaseSharedResources() // FUNCTION: SHH 0x11031df0
{
	if (m_pBindPoseVertices)
	{
		ReleaseSharedResource(m_pBindPoseVertices);
		m_pBindPoseVertices = 0;
	}

	if (m_pEdgeConstraints)
	{
		ReleaseSharedResource(m_pEdgeConstraints);
		m_pEdgeConstraints = 0;
	}

	if (m_pStiffConstraints)
	{
		ReleaseSharedResource(m_pStiffConstraints);
		m_pStiffConstraints = 0;
	}

	if (m_pBoundConstraints)
	{
		ReleaseSharedResource(m_pBoundConstraints);
		m_pBoundConstraints = 0;
	}

	if (m_pRenderVertexUVs)
	{
		ReleaseSharedResource(m_pRenderVertexUVs);
		m_pRenderVertexUVs = 0;
	}

	if (m_pRenderTriangles)
	{
		ReleaseSharedResource(m_pRenderTriangles);
		m_pRenderTriangles = 0;
	}

	if (m_pCollisionTriangles)
	{
		ReleaseSharedResource(m_pCollisionTriangles);
		m_pCollisionTriangles = 0;
	}
}



























void TRndClothMesh::Reset() // FUNCTION: SHH 0x11032490
{
	m_interfaceFlags |= CLOTH_RESET_REQUEST;
}



void TRndClothMesh::SetEnabled(bool enable) // FUNCTION: SHH 0x110324b0
{
	if (enable)
	{
		m_interfaceFlags |= CLOTH_ENABLE_REQUEST;
		m_interfaceFlags &= ~CLOTH_DISABLE_REQUEST;
	}
	else
	{
		m_interfaceFlags |= CLOTH_DISABLE_REQUEST;
		m_interfaceFlags &= ~CLOTH_ENABLE_REQUEST;
	}
}



bool TRndClothMesh::GetEnabled() const // FUNCTION: SHH 0x11032510
{
	return m_bIsActive;
}




void TRndClothMesh::SetEnableAttachmentBinding(unsigned int bindingIndex, bool enable) // FUNCTION: SHH 0x11032530
{
	ASSERT(bindingIndex < m_numOfAttachmentBindings);
	m_interfaceFlags |= CLOTH_BINDING_REQUEST;
	m_pAttachmentBindings[bindingIndex].m_updateFlag |= CLOTH_BINDING_REQUEST;
	m_pAttachmentBindings[bindingIndex].m_enabledBuffered = enable;
}



void TRndClothMesh::SynchronizeForMultithreading() // FUNCTION: SHH 0x110325d0
{
	if (m_interfaceFlags & CLOTH_RESET_REQUEST)
	{
		m_bDeferReset = true;
		m_interfaceFlags &= ~CLOTH_RESET_REQUEST;
		return;
	}
	if (m_interfaceFlags & CLOTH_ENABLE_REQUEST)
	{
		m_interfaceFlags &= ~CLOTH_ENABLE_REQUEST;
		m_bIsActive = true;
	}
	if (m_interfaceFlags & CLOTH_DISABLE_REQUEST)
	{
		m_interfaceFlags &= ~CLOTH_DISABLE_REQUEST;
		m_bIsActive = false;
	}
	if (m_interfaceFlags & CLOTH_BINDING_REQUEST)
	{
		m_interfaceFlags &= ~CLOTH_BINDING_REQUEST;
		for (unsigned int i = 0; i < m_numOfAttachmentBindings; ++i)
		{
			if (m_pAttachmentBindings[i].m_updateFlag & CLOTH_BINDING_REQUEST)
			{
				m_pAttachmentBindings[i].m_updateFlag &= ~CLOTH_BINDING_REQUEST;
				m_pAttachmentBindings[i].m_enabled = m_pAttachmentBindings[i].m_enabledBuffered;
			}
		}
	}
}






















































































































































































































































































































































































































































































































void TRndClothMesh::MemoryImagePostLoad() // FUNCTION: SHH 0x11035280
{
	SetEnabled(m_bIsActive);
	AcquireSharedResources(this, true);
}


















void TRndClothMesh::MemoryImagePreUnload() // FUNCTION: SHH 0x110352b0
{
	RemoveClothMeshFromList(this);
	ReleaseSharedResources();
}

















































void TRndClothMesh::GetCurrentIterationsAndTimestep(unsigned int& newNumIterations, float& newTimeStep) // STUB: SHH 0x11035540 // The inline rounding/clamp helpers and their floating-point staging differ.
{
	newNumIterations = m_numOfIterations;
	newTimeStep = m_timeStep;

	float currentTimeStamp = TRndDeviceManager::GetTimeDeltaMs();
	float elapsed = currentTimeStamp - m_previousTimeStamp;
	m_previousTimeStamp = currentTimeStamp;
	if (elapsed > 16.0f)
	{
		float intervalCount = elapsed / 16.0f;
		int wholeIntervals = static_cast<int>(intervalCount);
		int iterations = intervalCount > wholeIntervals ? wholeIntervals + 1 : wholeIntervals;
		newNumIterations = iterations * m_numOfIterations;

		unsigned int extraIterations = ComputeNumOfAdditionalIterationsRequiredForSuddenChanges();
		newNumIterations = newNumIterations >= extraIterations ? newNumIterations : extraIterations;
		newTimeStep *= static_cast<float>(m_numOfIterations) / newNumIterations;

		enum { MaxIterations = 32 };
		newNumIterations = MMin(MMax(static_cast<int>(newNumIterations), static_cast<int>(m_numOfIterations)), MaxIterations);
		newTimeStep = MMin(MMax(newTimeStep, 0.000001f), m_timeStep);
	}
}




























































































void TRndClothMesh::UpdatePreviousPositionsForBindings(TRndClothMeshSkinnedBinding* pBindings, unsigned int numBindings) // FUNCTION: SHH 0x11035ca0
{
	for (unsigned int i = 0; i < numBindings; ++i)
	{
		TRndClothMeshSkinnedBinding& binding = pBindings[i];
		binding.m_previousPosition = binding.m_finalPosition;
	}
}


inline void TRndClothMesh::InterpolateBindings(TRndClothMeshSkinnedBinding* pBindings, unsigned int numBindings, float lerpAmount) // STUB: SHH 0x11035d00 // The helper matches through its inline consumer; the standalone COMDAT needs its original emitting caller.
{
	for (unsigned int i = 0; i < numBindings; ++i)
	{
		TRndClothMeshSkinnedBinding& binding = pBindings[i];
		MVectorLerp(binding.m_currentPosition, binding.m_previousPosition, binding.m_finalPosition, lerpAmount);
	}
}














































































































void TRndClothMesh::InterpolateAllBindings(float lerpAmount) // FUNCTION: SHH 0x11035d60
{
	InterpolateBindings(m_pAttachmentBindings, m_numOfAttachmentBindings, lerpAmount);
	InterpolateBindings(m_pSphereBindings, m_numOfSphereBindings, lerpAmount);
	InterpolateBindings(m_pCapsuleBindings, m_numOfCapsuleBindings, lerpAmount);
	InterpolateBindings(m_pTaperedCapsuleBindings, m_numOfTaperedCapsuleBindings, lerpAmount);
	InterpolateBindings(m_pTriangleTaperedCapsuleBindings, m_numOfTriangleTaperedCapsuleBindings, lerpAmount);
	UpdateWithCurrentBindingPositions();
}






void TRndClothMesh::AddExternalTaperedCapsule(const TRndClothMeshExternalTaperedCapsule& taperedCapsule) // FUNCTION: SHH 0x11035f70
{
	if (m_numOfExternalTaperedCapsules < sizeof(m_externalTaperedCapsules) / sizeof(m_externalTaperedCapsules[0]))
	{
		m_externalTaperedCapsules[m_numOfExternalTaperedCapsules] = taperedCapsule;
		++m_numOfExternalTaperedCapsules;
	}
}




void TRndClothMesh::InterpolateExternalTaperedCapsuleConstraints(float lerpAmount) // FUNCTION: SHH 0x11035fd0
{
	for (unsigned int i = 0; i < m_numOfExternalTaperedCapsules; ++i)
	{
		TRndClothMeshExternalTaperedCapsule& capsule = m_externalTaperedCapsules[i];
		MVectorLerp(capsule.m_currentPosition0, capsule.m_previousPosition0, capsule.m_finalPosition0, lerpAmount);
		MVectorLerp(capsule.m_currentPosition1, capsule.m_previousPosition1, capsule.m_finalPosition1, lerpAmount);
	}
}















































































































































































bool TRndClothMesh::IsAnAttachmentPoint(unsigned int vertIndex) const // FUNCTION: SHH 0x11036c50
{
	for (unsigned int i = 0; i < m_numOfAttachmentBindings; ++i)
	{
		const TRndClothMeshSkinnedBinding& binding = m_pAttachmentBindings[i];
		if (binding.m_originalPositionIndex == vertIndex)
			return true;
	}
	return false;
}








float TRndClothMesh::LerpFloat(float a, float b, float amount) // FUNCTION: SHH 0x11036cb0
{
	float invAmount = 1.0f - amount;
	return a * invAmount + b * amount;
}









































































































































void TRndClothMesh::ClearCurrentPositionWeights() // FUNCTION: SHH 0x11037770
{
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		TRndClothMeshVector& position = m_pNewPositions[i];
		position.SetW(1.0f);
	}
}
void TRndClothMesh::ResetBindingsToBindPose(TRndClothMeshSkinnedBinding* pBindings, unsigned int numBindings) // FUNCTION: SHH 0x110377d0
{
	for (unsigned int i = 0; i < numBindings; ++i)
	{
		TRndClothMeshSkinnedBinding& binding = pBindings[i];
		binding.m_finalPosition = binding.m_bindPosePosition;
		binding.m_currentPosition = binding.m_bindPosePosition;
		binding.m_previousPosition = binding.m_bindPosePosition;
	}
}



void TRndClothMesh::ResetAllBindingsToBindPose() // FUNCTION: SHH 0x11037870
{
	ResetBindingsToBindPose(m_pAttachmentBindings, m_numOfAttachmentBindings);
	ResetBindingsToBindPose(m_pSphereBindings, m_numOfSphereBindings);
	ResetBindingsToBindPose(m_pCapsuleBindings, m_numOfCapsuleBindings);
	ResetBindingsToBindPose(m_pTaperedCapsuleBindings, m_numOfTaperedCapsuleBindings);
	ResetBindingsToBindPose(m_pTriangleTaperedCapsuleBindings, m_numOfTriangleTaperedCapsuleBindings);
}


















void TRndClothMesh::ResetClothMesh() // FUNCTION: SHH 0x11037910
{
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		const TRndClothMeshVector& position = m_pBindPoseVertices[i];
		m_pNewPositions[i] = position;
		m_pOldPositions[i] = position;
	}
}



























void TRndClothMesh::ApplyAttachmentConstraints() // FUNCTION: SHH 0x11037d50
{
	for (unsigned int i = 0; i < m_numOfAttachmentBindings; ++i)
	{
		const TRndClothMeshSkinnedBinding& binding = m_pAttachmentBindings[i];
		if (binding.m_enabled)
		{
			unsigned int index = binding.m_originalPositionIndex;
			m_pNewPositions[index] = binding.m_currentPosition;
		}
	}
}




void TRndClothMesh::CopyCurrentPositionsToPrevious() // FUNCTION: SHH 0x11037de0
{
	MemCpy(m_pOldPositions, m_pNewPositions, sizeof(TRndClothMeshVector) * m_numOfVertices);
}

template void TArray<TRndClothMeshData_Vertex*>::SetAllocLength(int);
template int TArray<TRndClothMeshData_Vertex*>::Add(TRndClothMeshData_Vertex* const&);
template TRndClothMeshData_Vertex*& TArray<TRndClothMeshData_Vertex*>::At(int);
template void TArray<TRndClothMeshData_Vertex*>::Erase(TRndClothMeshData_Vertex**, TRndClothMeshData_Vertex**);
template TRndClothMeshData_Vertex** TArray<TRndClothMeshData_Vertex*>::Allocate(int);
template TRndClothMeshData_Vertex* const& TArray<TRndClothMeshData_Vertex*>::At(int) const;

template void TArray<TRndClothMeshData_Triangle*>::SetAllocLength(int);
template int TArray<TRndClothMeshData_Triangle*>::Add(TRndClothMeshData_Triangle* const&);
template TRndClothMeshData_Triangle*& TArray<TRndClothMeshData_Triangle*>::At(int);
template void TArray<TRndClothMeshData_Triangle*>::Erase(TRndClothMeshData_Triangle**, TRndClothMeshData_Triangle**);
template TRndClothMeshData_Triangle** TArray<TRndClothMeshData_Triangle*>::Allocate(int);
template TRndClothMeshData_Triangle* const& TArray<TRndClothMeshData_Triangle*>::At(int) const;

template void TArray<TRndClothMeshData_Constraint*>::SetAllocLength(int);
template int TArray<TRndClothMeshData_Constraint*>::Add(TRndClothMeshData_Constraint* const&);
template TRndClothMeshData_Constraint*& TArray<TRndClothMeshData_Constraint*>::At(int);
template void TArray<TRndClothMeshData_Constraint*>::Erase(TRndClothMeshData_Constraint**, TRndClothMeshData_Constraint**);
template TRndClothMeshData_Constraint** TArray<TRndClothMeshData_Constraint*>::Allocate(int);

template void TArray<TRndClothMeshData_Sphere*>::SetAllocLength(int);
template int TArray<TRndClothMeshData_Sphere*>::Add(TRndClothMeshData_Sphere* const&);
template TRndClothMeshData_Sphere*& TArray<TRndClothMeshData_Sphere*>::At(int);
template void TArray<TRndClothMeshData_Sphere*>::Erase(TRndClothMeshData_Sphere**, TRndClothMeshData_Sphere**);
template TRndClothMeshData_Sphere** TArray<TRndClothMeshData_Sphere*>::Allocate(int);

template void TArray<TRndClothMeshData_Capsule*>::SetAllocLength(int);
template int TArray<TRndClothMeshData_Capsule*>::Add(TRndClothMeshData_Capsule* const&);
template TRndClothMeshData_Capsule*& TArray<TRndClothMeshData_Capsule*>::At(int);
template void TArray<TRndClothMeshData_Capsule*>::Erase(TRndClothMeshData_Capsule**, TRndClothMeshData_Capsule**);
void TRndClothMesh::UpdateMinMaxPositions() // FUNCTION: SHH 0x11038170
{
	enum { extent = 5000000 };
	m_vMinPosition = TRndClothMeshVector(extent, extent, extent, extent);
	m_vMaxPosition = TRndClothMeshVector(-extent, -extent, -extent, -extent);

	TRndClothMeshVector* pPosition = m_pNewPositions;
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		const TRndClothMeshVector& position = *pPosition;
		m_vMinPosition = TRndClothMeshVector::Min(m_vMinPosition, position);
		m_vMaxPosition = TRndClothMeshVector::Max(m_vMaxPosition, position);
		++pPosition;
	}
}

template TRndClothMeshData_Capsule** TArray<TRndClothMeshData_Capsule*>::Allocate(int);

template void TArray<TRndClothMeshData_TaperedCapsule*>::SetAllocLength(int);
template int TArray<TRndClothMeshData_TaperedCapsule*>::Add(TRndClothMeshData_TaperedCapsule* const&);
template TRndClothMeshData_TaperedCapsule*& TArray<TRndClothMeshData_TaperedCapsule*>::At(int);
template void TArray<TRndClothMeshData_TaperedCapsule*>::Erase(TRndClothMeshData_TaperedCapsule**, TRndClothMeshData_TaperedCapsule**);
template TRndClothMeshData_TaperedCapsule** TArray<TRndClothMeshData_TaperedCapsule*>::Allocate(int);

// STUB: SHH 0x1102f720 ?SaveToArchive@TRndClothMeshData@@QAEXAAUTArchive@@@Z // The serialized cloth-data field order and archive tags still need reconstruction.
// STUB: SHH 0x110303c0 ?LoadFromArchive@TRndClothMeshData@@QAEXAAUTArchive@@@Z // The archive version branches, typed allocation, and element reads remain open.
// STUB: SHH 0x11031f30 ?VerifyStructSizesCorrect@TRndClothMesh@@SAXXZ // The retail struct-size assertions and their messages still need reconstruction.
// STUB: SHH 0x110326f0 ?CreateFromTemplate@TRndClothMesh@@SAPAU1@PBU1@@Z // The clone operation still needs ownership of copied and shared buffer allocations.
// STUB: SHH 0x11032ca0 ?ExtractAttachmentBindings@TRndClothMesh@@QAEXPBUTRndClothMeshData@@@Z // The attachment record extraction and skinning data layout remain open.
// STUB: SHH 0x110330a0 ?ExtractRenderData@TRndClothMesh@@QAEXPBUTRndClothMeshData@@@Z // The cloth render vertex/triangle extraction paths still need reconstruction.
// STUB: SHH 0x11033480 ?LoadFromArchive@TRndClothMesh@@QAEXAAUTArchive@@@Z // The runtime archive loader still needs version and allocation-path reconstruction.
// STUB: SHH 0x110352d0 ?UpdateGlobalForces@TRndClothMesh@@QAEXM@Z // The wind-vector and gravity packing arithmetic still needs reconstruction.
// STUB: SHH 0x11035730 ?UpdateWithCurrentBindingPositions@TRndClothMesh@@QAEXXZ // The binding updates for the collision primitives still need reconstruction.
// STUB: SHH 0x11036060 ?UpdateInternalCollisionPrimitives@TRndClothMesh@@QAEXPBUTRndDynamicRenderable@@@Z // The skinning inputs and internal collision primitive updates remain open.
// STUB: SHH 0x11036a80 ?UpdateAttachmentPoints@TRndClothMesh@@QAEXPBUTRndDynamicRenderable@@I@Z // Attachment updates still need the typed skinning inputs and binding flags.
// STUB: SHH 0x11036cf0 ?HasChangedSuddenly@TRndClothMesh@@QAE_NXZ // The sudden-change metrics and thresholds still need reconstruction.
// STUB: SHH 0x110370a0 ?ComputeNumOfAdditionalIterationsRequiredForSuddenChanges@TRndClothMesh@@QBEIXZ // The iteration heuristic's joint, radius, and movement thresholds remain open.
// STUB: SHH 0x11037520 ?PrepareClothForSuddenChange@TRndClothMesh@@QAEXI@Z // The position and constraint reset branches still need reconstruction.
// STUB: SHH 0x110379b0 ?TeleportClothMesh@TRndClothMesh@@QAEXABUTMatrix4@@@Z // The pose transform and per-vertex weight updates remain open.
// STUB: SHH 0x11037e20 ?RenderDebugCollisionPrimitives@TRndClothMesh@@QAEXXZ // The debug primitive drawing helpers and geometry accessors still need reconstruction.
// STUB: SHH 0x11038310 ?UpdateParentGeometryBoundingBoxes@TRndClothMesh@@SAXPAUTRndClothDeferredJob@@@Z // The deferred job layout and parent geometry bounds update remain open.
// STUB: SHH 0x11038690 ?UpdateExternalCollisionLists@TRndClothMesh@@SAXPAUTRndClothDeferredJob@@PAUTRndCapsuleContainer@@@Z // The capsule container iteration and collision-group filtering remain open.
// STUB: SHH 0x11039050 ?HandleDeferredReset@TRndClothMesh@@QAEXXZ // The bone-group and parent-renderable accessors need typed declarations.
// STUB: SHH 0x11039120 ?UpdateAllSimulations@TRndClothMesh@@SAXPAUTRndClothDeferredJob@@@Z // The deferred job layout and timed simulation dispatch remain open.
// FUNCTION: SHH 0x1103be50 ??_ETRndClothMeshData_Vertex@@QAEPAXI@Z
// FUNCTION: SHH 0x1103bee0 ??1TRndClothMeshData_Vertex@@QAE@XZ
// FUNCTION: SHH 0x1103bf00 ??_ETRndClothMeshInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x1103bf40 ?GetNumberOfAttachmentBindings@TRndClothMesh@@UBEIXZ
// FUNCTION: SHH 0x1103bf60 ??_ETRndClothMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x1103bfa0 ??0TRndClothMeshExternalTaperedCapsule@@QAE@XZ
// FUNCTION: SHH 0x1103c1d0 ?Min@TRndClothMeshVector@@SA?AU1@ABU1@0@Z
// FUNCTION: SHH 0x1103c370 ?Max@TRndClothMeshVector@@SA?AU1@ABU1@0@Z
// STUB: SHH 0x1103c510 ?SetOrigin@TBoundBox@@QAEXABUTVector@@@Z // The inline copy still needs its original emitting caller.
// STUB: SHH 0x1103c5b0 ?GetCapsule@TRndModel@@QBEPAUTRndCapsule@@G@Z // The inline copy still needs its original emitting caller.
// FUNCTION: SHH 0x1103c630 ?Clear@?$TSList@PAUTRndClothMeshInterface@@@@QAEXXZ
// STUB: SHH 0x1103c6a0 ?Remove@?$TSList@PAUTRndClothMeshInterface@@@@QAE?AUiterator@1@ABQAUTRndClothMeshInterface@@@Z // The shared list or hash expansion differs in this specialization.
// FUNCTION: SHH 0x1103c720 ?PushBack@?$TSList@PAUTRndClothMeshInterface@@@@QAEXABQAUTRndClothMeshInterface@@@Z
// STUB: SHH 0x1103c7b0 ?SetDivisor@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAEXI@Z // The shared list or hash expansion differs in this specialization.
// STUB: SHH 0x1103c8f0 ?Find@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QBEPAU?$THashNodeMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@I@Z // The shared list or hash expansion differs in this specialization.
// STUB: SHH 0x1103c990 ?Remove@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAEXI@Z // The shared list or hash specialization lacks a reconstructed emitting caller.
// STUB: SHH 0x1103ca90 ?Insert@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAEXIUTRndClothSharedResource@TRndClothMeshInterface@@@Z // The shared list or hash expansion differs in this specialization.
// FUNCTION: SHH 0x1103cb60 ?Clear@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAEXXZ
// FUNCTION: SHH 0x1103cc10 ??0?$TArray@PAUTRndClothMeshData_Vertex@@@@QAE@XZ
// STUB: SHH 0x1103cc90 ??1?$TArray@PAUTRndClothMeshData_Vertex@@@@UAE@XZ // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103cd80 ?Clear@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEXXZ
// FUNCTION: SHH 0x1103ce00 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Vertex@@@@UAEXXZ
// STUB: SHH 0x1103ce40 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Vertex@@@@UAEXXZ // The shared container or sequence-helper expansion differs in this specialization.
// STUB: SHH 0x1103cf00 ?Add@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEHABQAUTRndClothMeshData_Vertex@@@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103d060 ??0?$TArray@PAUTRndClothMeshData_Triangle@@@@QAE@XZ
// STUB: SHH 0x1103d0e0 ??1?$TArray@PAUTRndClothMeshData_Triangle@@@@UAE@XZ // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103d1d0 ?Clear@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEXXZ
// FUNCTION: SHH 0x1103d250 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Triangle@@@@UAEXXZ
// STUB: SHH 0x1103d290 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Triangle@@@@UAEXXZ // The shared container or sequence-helper expansion differs in this specialization.
// STUB: SHH 0x1103d350 ?Add@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEHABQAUTRndClothMeshData_Triangle@@@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103d4b0 ??0?$TArray@PAUTRndClothMeshData_Constraint@@@@QAE@XZ
// STUB: SHH 0x1103d530 ??1?$TArray@PAUTRndClothMeshData_Constraint@@@@UAE@XZ // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103d620 ?Clear@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEXXZ
// FUNCTION: SHH 0x1103d6a0 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Constraint@@@@UAEXXZ
// STUB: SHH 0x1103d6e0 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Constraint@@@@UAEXXZ // The shared container or sequence-helper expansion differs in this specialization.
// STUB: SHH 0x1103d7a0 ?Add@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEHABQAUTRndClothMeshData_Constraint@@@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103d900 ??0?$TArray@PAUTRndClothMeshData_Sphere@@@@QAE@XZ
// STUB: SHH 0x1103d980 ??1?$TArray@PAUTRndClothMeshData_Sphere@@@@UAE@XZ // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103da70 ?Clear@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEXXZ
// FUNCTION: SHH 0x1103daf0 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Sphere@@@@UAEXXZ
// STUB: SHH 0x1103db30 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Sphere@@@@UAEXXZ // The shared container or sequence-helper expansion differs in this specialization.
// STUB: SHH 0x1103dbf0 ?Add@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEHABQAUTRndClothMeshData_Sphere@@@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103dd50 ??0?$TArray@PAUTRndClothMeshData_Capsule@@@@QAE@XZ
// STUB: SHH 0x1103ddd0 ??1?$TArray@PAUTRndClothMeshData_Capsule@@@@UAE@XZ // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103dec0 ?Clear@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEXXZ
// FUNCTION: SHH 0x1103df40 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Capsule@@@@UAEXXZ
// STUB: SHH 0x1103df80 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Capsule@@@@UAEXXZ // The shared container or sequence-helper expansion differs in this specialization.
// STUB: SHH 0x1103e040 ?Add@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEHABQAUTRndClothMeshData_Capsule@@@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103e1a0 ??0?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAE@XZ
// STUB: SHH 0x1103e220 ??1?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@UAE@XZ // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103e310 ?Clear@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEXXZ
// FUNCTION: SHH 0x1103e390 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@UAEXXZ
// STUB: SHH 0x1103e3d0 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@UAEXXZ // The shared container or sequence-helper expansion differs in this specialization.
// STUB: SHH 0x1103e490 ?Add@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEHABQAUTRndClothMeshData_TaperedCapsule@@@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103e5f0 ??$array_pool_new@UTRndClothMeshData_Vertex@@@@YAPAUTRndClothMeshData_Vertex@@I@Z
// FUNCTION: SHH 0x1103e700 ??$array_pool_new@UTRndClothMeshData_Triangle@@@@YAPAUTRndClothMeshData_Triangle@@I@Z
// FUNCTION: SHH 0x1103e7f0 ??$array_pool_new@UTRndClothMeshData_Constraint@@@@YAPAUTRndClothMeshData_Constraint@@I@Z
// FUNCTION: SHH 0x1103e8b0 ??$array_pool_new@UTRndClothMeshData_Sphere@@@@YAPAUTRndClothMeshData_Sphere@@I@Z
// FUNCTION: SHH 0x1103e970 ??$array_pool_new@UTRndClothMeshData_Capsule@@@@YAPAUTRndClothMeshData_Capsule@@I@Z
// FUNCTION: SHH 0x1103ea70 ??$array_pool_new@UTRndClothMeshData_TaperedCapsule@@@@YAPAUTRndClothMeshData_TaperedCapsule@@I@Z
// FUNCTION: SHH 0x1103eb70 ??_G?$TArray@PAUTRndClothMeshData_Vertex@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1103ebb0 ??_G?$TArray@PAUTRndClothMeshData_Triangle@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1103ebf0 ??_E?$TArray@PAUTRndClothMeshData_Constraint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1103ec30 ??_E?$TArray@PAUTRndClothMeshData_Sphere@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1103ec70 ??_E?$TArray@PAUTRndClothMeshData_Capsule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1103ecb0 ??_E?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1103ecf0 ??0TRndClothMeshData_Vertex@@QAE@XZ
// STUB: SHH 0x1103ed10 ?Remove@?$TSList@PAUTRndClothMeshInterface@@@@QAE?AUiterator@1@U21@@Z // The shared list or hash expansion differs in this specialization.
// STUB: SHH 0x1103ee20 ?GetNewNode@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@AAEPAU?$THashNodeMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@XZ // The shared list or hash expansion differs in this specialization.
// FUNCTION: SHH 0x1103ef20 ?FreeNode@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@AAEXPAU?$THashNodeMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@@Z
// FUNCTION: SHH 0x1103efc0 ?At@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEAAPAUTRndClothMeshData_Vertex@@H@Z
// FUNCTION: SHH 0x1103f0b0 ?At@?$TArray@PAUTRndClothMeshData_Vertex@@@@QBEABQAUTRndClothMeshData_Vertex@@H@Z
// STUB: SHH 0x1103f1a0 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEXH@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103f350 ?Expand@?$TArray@PAUTRndClothMeshData_Vertex@@@@AAEXH@Z
// FUNCTION: SHH 0x1103f3f0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Vertex@@@@AAEXXZ
// FUNCTION: SHH 0x1103f4a0 ?At@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEAAPAUTRndClothMeshData_Triangle@@H@Z
// FUNCTION: SHH 0x1103f590 ?At@?$TArray@PAUTRndClothMeshData_Triangle@@@@QBEABQAUTRndClothMeshData_Triangle@@H@Z
// STUB: SHH 0x1103f680 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEXH@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103f830 ?Expand@?$TArray@PAUTRndClothMeshData_Triangle@@@@AAEXH@Z
// FUNCTION: SHH 0x1103f8d0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Triangle@@@@AAEXXZ
// FUNCTION: SHH 0x1103f980 ?At@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEAAPAUTRndClothMeshData_Constraint@@H@Z
// STUB: SHH 0x1103fa70 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEXH@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x1103fc20 ?Expand@?$TArray@PAUTRndClothMeshData_Constraint@@@@AAEXH@Z
// FUNCTION: SHH 0x1103fcc0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Constraint@@@@AAEXXZ
// FUNCTION: SHH 0x1103fd70 ?At@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEAAPAUTRndClothMeshData_Sphere@@H@Z
// STUB: SHH 0x1103fe60 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEXH@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x11040010 ?Expand@?$TArray@PAUTRndClothMeshData_Sphere@@@@AAEXH@Z
// FUNCTION: SHH 0x110400b0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Sphere@@@@AAEXXZ
// FUNCTION: SHH 0x11040160 ?At@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEAAPAUTRndClothMeshData_Capsule@@H@Z
// STUB: SHH 0x11040250 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEXH@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x11040400 ?Expand@?$TArray@PAUTRndClothMeshData_Capsule@@@@AAEXH@Z
// FUNCTION: SHH 0x110404a0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Capsule@@@@AAEXXZ
// FUNCTION: SHH 0x11040550 ?At@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEAAPAUTRndClothMeshData_TaperedCapsule@@H@Z
// STUB: SHH 0x11040640 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEXH@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x110407f0 ?Expand@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@AAEXH@Z
// FUNCTION: SHH 0x11040890 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@AAEXXZ
// FUNCTION: SHH 0x11040940 ?Erase@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEXPAPAUTRndClothMeshData_Vertex@@0@Z
// STUB: SHH 0x11040a20 ?Allocate@?$TArray@PAUTRndClothMeshData_Vertex@@@@CAPAPAUTRndClothMeshData_Vertex@@H@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x11040a70 ?Erase@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEXPAPAUTRndClothMeshData_Triangle@@0@Z
// STUB: SHH 0x11040b50 ?Allocate@?$TArray@PAUTRndClothMeshData_Triangle@@@@CAPAPAUTRndClothMeshData_Triangle@@H@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x11040ba0 ?Erase@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEXPAPAUTRndClothMeshData_Constraint@@0@Z
// STUB: SHH 0x11040c80 ?Allocate@?$TArray@PAUTRndClothMeshData_Constraint@@@@CAPAPAUTRndClothMeshData_Constraint@@H@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x11040cd0 ?Erase@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEXPAPAUTRndClothMeshData_Sphere@@0@Z
// STUB: SHH 0x11040db0 ?Allocate@?$TArray@PAUTRndClothMeshData_Sphere@@@@CAPAPAUTRndClothMeshData_Sphere@@H@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x11040e00 ?Erase@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEXPAPAUTRndClothMeshData_Capsule@@0@Z
// STUB: SHH 0x11040ee0 ?Allocate@?$TArray@PAUTRndClothMeshData_Capsule@@@@CAPAPAUTRndClothMeshData_Capsule@@H@Z // The shared container or sequence-helper expansion differs in this specialization.
// FUNCTION: SHH 0x11040f30 ?Erase@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEXPAPAUTRndClothMeshData_TaperedCapsule@@0@Z
// STUB: SHH 0x11041010 ?Allocate@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@CAPAPAUTRndClothMeshData_TaperedCapsule@@H@Z // The shared container or sequence-helper expansion differs in this specialization.
// STUB: SHH 0x11041060 ??0?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAE@XZ // The shared list or hash expansion differs in this specialization.
// FUNCTION: SHH 0x110410c0 ??1?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAE@XZ

template TRndClothMeshData_Vertex* array_pool_new<TRndClothMeshData_Vertex>(unsigned int);
template TRndClothMeshData_Triangle* array_pool_new<TRndClothMeshData_Triangle>(unsigned int);
template TRndClothMeshData_Constraint* array_pool_new<TRndClothMeshData_Constraint>(unsigned int);
template TRndClothMeshData_Sphere* array_pool_new<TRndClothMeshData_Sphere>(unsigned int);
template TRndClothMeshData_Capsule* array_pool_new<TRndClothMeshData_Capsule>(unsigned int);
template TRndClothMeshData_TaperedCapsule* array_pool_new<TRndClothMeshData_TaperedCapsule>(unsigned int);
