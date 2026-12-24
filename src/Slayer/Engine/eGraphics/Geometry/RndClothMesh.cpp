#include "RenderAPI.h"
#include "RndClothMesh.h"
#include "RndClothMeshData.hpp"
#include "Slayer\Standard\StdHashMulti.h"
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
// include: c:\slayer\PC
#include "../../../Standard/StdRandom.h"
#include "../../../Standard/StdTimer.h"
#include "Geometry/rndRenderable.h"
#include "RndGeometry.h"
#include "RndMesh.h"
#include "Geometry/rndModel.h"
struct TRndClothDeferredJob
{
	TRndClothMesh* m_pMesh;
	const TRndDynamicRenderable* m_pParentRenderable;
	TRndGeometry* m_pGeometry;
	unsigned short m_numIterations;
	bool m_bTeleported;
	TRndClothDeferredJob* m_pNext;
};

#include "Scene/RndScene.h"
#include "../Helpers/Rnd3DPrim.h"
#include "../../../Standard/PC/StdMathMatrix_pc.hpp"
bool TRndClothMeshInterface::m_bEnableRenderCollisionPrimitives;















// Has no state of its own; an instanced cloth mesh joins the list of live cloths in CreateFromTemplate().
TRndClothMeshInterface::TRndClothMeshInterface() // FUNCTION: SHH 0x11030e50
{
}


// Takes this cloth mesh off the list of live cloths.
TRndClothMeshInterface::~TRndClothMeshInterface() // FUNCTION: SHH 0x11030e70
{
	RemoveClothMeshFromList(this);
}

// Adds a cloth mesh to the list that is synchronized every frame. Templates are ignored; only instances are
// listed.
void TRndClothMeshInterface::AddClothMeshToList(TRndClothMeshInterface* pClothMesh) // FUNCTION: SHH 0x11030e90
{
	if (static_cast<TRndClothMesh*>(pClothMesh)->m_bInstanced)
		m_currentListOfInterfaces.PushBack(pClothMesh);
}








// Takes an instanced cloth mesh off the list of live cloths. Templates are never on it, so they are ignored.
void TRndClothMeshInterface::RemoveClothMeshFromList(TRndClothMeshInterface* pClothMesh) // FUNCTION: SHH 0x11030ec0
{
	if (static_cast<TRndClothMesh*>(pClothMesh)->m_bInstanced)
		m_currentListOfInterfaces.Remove(pClothMesh);
}








// Turns cloth simulation on and sizes the table of shared cloth data.
void TRndClothMeshInterface::Init() // FUNCTION: SHH 0x11030ef0
{
	for (unsigned int i = 0; i < sizeof(m_bGlobalClothEnable) / sizeof(m_bGlobalClothEnable[0]); ++i)
		m_bGlobalClothEnable[i] = true;

	m_sharedResourcesHash.SetDivisor(1001);
}






// Forgets all listed cloth meshes and shared cloth data.
void TRndClothMeshInterface::Shutdown() // FUNCTION: SHH 0x11030f30
{
	ClearAllLists();
}


// Turns cloth simulation back on for the next map and forgets the cloth meshes and shared data of the old one.
void TRndClothMeshInterface::OnMapUnload() // FUNCTION: SHH 0x11030f40
{
	for (unsigned int i = 0; i < sizeof(m_bGlobalClothEnable) / sizeof(m_bGlobalClothEnable[0]); ++i)
		m_bGlobalClothEnable[i] = true;
	ClearAllLists();
}








// Empties the list of live cloths and the table of shared data. It does not free the shared arrays themselves.
void TRndClothMeshInterface::ClearAllLists() // FUNCTION: SHH 0x11030f80
{
	m_currentListOfInterfaces.Clear();
	m_sharedResourcesHash.Clear();
}



// Applies the reset, enable and attachment requests that were made on each live cloth mesh since the last call.
void TRndClothMeshInterface::SynchronizeAllForMultithreading() // FUNCTION: SHH 0x11030fa0
{
	enum { GameBuffer = 0, SimulationBuffer = 0 };
	// PC shares the enable flag between the game and simulation buffers.
	m_bGlobalClothEnable[SimulationBuffer] = m_bGlobalClothEnable[GameBuffer];

	for (TSList<TRndClothMeshInterface*>::iterator iter = m_currentListOfInterfaces.begin(); iter != m_currentListOfInterfaces.end(); ++iter)
	{
		TRndClothMeshInterface* pInterface = *iter;
		pInterface->SynchronizeForMultithreading();
	}
}

// Adds one reference to a shared cloth array, registering it on first use, and returns the same pointer.
void* TRndClothMeshInterface::AcquireSharedResource(void* pResource, bool bDeleteOnRelease) // FUNCTION: SHH 0x11031010
{
	unsigned int hashKey = reinterpret_cast<unsigned int>(pResource) >> 4;
	if (!m_sharedResourcesHash.Contains(hashKey))
		m_sharedResourcesHash.Insert(hashKey, TRndClothSharedResource(0, pResource, bDeleteOnRelease));

	TRndClothSharedResource& sharedResource = m_sharedResourcesHash.Find(hashKey)->GetRef();
	++sharedResource.m_refCount;
	return pResource;
}







// Drops one reference to a shared cloth array. When the last one is gone, the array is freed if it was
// registered with bDeleteOnRelease, and forgotten.
void TRndClothMeshInterface::ReleaseSharedResource(void* pResource) // FUNCTION: SHH 0x110310b0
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
				TRndClothMesh::FreeMemoryAlignedForCloth(sharedResource.m_pData);
			m_sharedResourcesHash.Remove(hashKey);
		}
	}
}







// Turns the simulation of all cloth in the game on or off at once.
void TRndClothMeshInterface::SetEnabledAllClothMeshes(bool enable) // FUNCTION: SHH 0x110311e0
{
	m_bGlobalClothEnable[0] = enable;
}


// Returns whether cloth simulation is switched on for the whole game.
bool TRndClothMeshInterface::GetEnabledAllClothMeshes() // FUNCTION: SHH 0x110311f0
{
	return m_bGlobalClothEnable[0];
}



// Allocates cloth memory aligned to 16 bytes, for vector data. Release it with FreeMemoryAlignedForCloth().
void* TRndClothMesh::AllocMemoryAlignedForCloth(unsigned int sizeInBytesRequested) // FUNCTION: SHH 0x11031200
{
	TTrivialMemoryPool::Enable();

	void* pMemoryBlock = __Mem_Allocate(sizeInBytesRequested, 16, __FILE__, __LINE__);
	TTrivialMemoryPool::Disable();
	return pMemoryBlock;
}



// Frees a block that came from AllocMemoryAlignedForCloth().
void TRndClothMesh::FreeMemoryAlignedForCloth(void* pMemoryBlock) // FUNCTION: SHH 0x11031230
{
	Mem_Free(pMemoryBlock);
}


// Starts as an active but empty cloth: no vertices, no constraints, no wind and no gravity. It counts as a
// template until CreateFromTemplate() marks a copy as an instance.
TRndClothMesh::TRndClothMesh() // FUNCTION: SHH 0x11031250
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
	m_windDirection = TRndClothMeshVector(0.0f, 0.0f, 0.0f, 0.0f);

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










// Drops the references to the arrays shared with other instances and frees the arrays that belong to this cloth
// alone.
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























// Points this cloth at the template's read-only arrays (bind pose, constraints, triangles, texture coordinates)
// and adds a reference to each. Arrays inside a memory image are not freed when the last reference goes.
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

























// Drops this cloth's references to the arrays it shares with other instances of the same template.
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

#define CLOTH_SIZE_ERROR "Cloth mesh structure sizes have changed. It's used in mem images and the size change will invalidate them."
// Asserts that the cloth structures still have the sizes that saved memory images were built with.
void TRndClothMesh::VerifyStructSizesCorrect() // FUNCTION: SHH 0x11031f30 // The retail assertions require a fresh cloth layout and byte check.
{

	ASSERTMSG(sizeof( struct TRndClothMesh ) == 4016, CLOTH_SIZE_ERROR);



	// The original repeats the external capsule and render triangle size checks.
	ASSERTMSG(sizeof( TRndClothMeshExternalTaperedCapsule ) == 112, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshVector ) == 16, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshSkinnedBinding ) == 112, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshConstraint ) == 16, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshSphere ) == 16, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshCapsule ) == 32, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshTaperedCapsule ) == 32, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshExternalTaperedCapsule ) == 112, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshRenderVertexUV ) == 16, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshRenderTriangle ) == 16, CLOTH_SIZE_ERROR);
	ASSERTMSG(sizeof( TRndClothMeshRenderTriangle ) == 16, CLOTH_SIZE_ERROR);
}
#undef CLOTH_SIZE_ERROR


// Asks for the cloth to return to its bind pose. The request takes effect after the next synchronization.
void TRndClothMesh::Reset() // FUNCTION: SHH 0x11032490
{
	m_interfaceFlags |= CLOTH_RESET_REQUEST;
}


// Asks for this cloth's simulation to be switched on or off at the next synchronization.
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


// Returns whether this cloth is simulated. A request made with SetEnabled() shows only after synchronization.
bool TRndClothMesh::GetEnabled() const // FUNCTION: SHH 0x11032510
{
	return m_bIsActive;
}


// Asks for one attachment point to be pinned or released at the next synchronization. A released point no
// longer follows the skeleton.
void TRndClothMesh::SetEnableAttachmentBinding(unsigned int bindingIndex, bool enable) // FUNCTION: SHH 0x11032530
{
	ASSERT(bindingIndex < m_numOfAttachmentBindings);
	m_interfaceFlags |= CLOTH_BINDING_REQUEST;
	m_pAttachmentBindings[bindingIndex].m_updateFlag |= CLOTH_BINDING_REQUEST;
	m_pAttachmentBindings[bindingIndex].m_enabledBuffered = enable;
}


// Applies the requests made since the last call: reset, enable or disable, and attachment changes. A reset goes
// first and postpones the others to the next call.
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























// Creates a live cloth from a loaded template and adds it to the list of live cloths. The constant arrays are
// shared with the template; positions, bindings, collision shapes and normals are copied. The caller owns the
// result.
TRndClothMesh* TRndClothMesh::CreateFromTemplate(const TRndClothMesh* pTemplateClothMesh) // FUNCTION: SHH 0x110326f0
{
	ASSERTMSG(!pTemplateClothMesh->m_bInstanced, "This should only be called by templates!");


	TRndClothMesh* pNewClothMesh = new TRndClothMesh();


	MemCpy(pNewClothMesh, pTemplateClothMesh, sizeof(TRndClothMesh));


	pNewClothMesh->m_bInstanced = true;


	pNewClothMesh->AcquireSharedResources(const_cast<TRndClothMesh*>(pTemplateClothMesh), false);


	if (pTemplateClothMesh->m_numOfVertices > 0)
	{
		pNewClothMesh->m_pOldPositions = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
		pNewClothMesh->m_pNewPositions = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
		MemCpy(pNewClothMesh->m_pOldPositions, pTemplateClothMesh->m_pOldPositions, sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
		MemCpy(pNewClothMesh->m_pNewPositions, pTemplateClothMesh->m_pNewPositions, sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
	}

	if (pTemplateClothMesh->m_numOfAttachmentBindings > 0)
	{
		pNewClothMesh->m_pAttachmentBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfAttachmentBindings);
		MemCpy(pNewClothMesh->m_pAttachmentBindings, pTemplateClothMesh->m_pAttachmentBindings, sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfAttachmentBindings);
	}

	if (pTemplateClothMesh->m_numOfSphereBindings > 0)
	{
		pNewClothMesh->m_pSphereBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfSphereBindings);
		MemCpy(pNewClothMesh->m_pSphereBindings, pTemplateClothMesh->m_pSphereBindings, sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfSphereBindings);
	}

	if (pTemplateClothMesh->m_numOfCapsuleBindings > 0)
	{
		pNewClothMesh->m_pCapsuleBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfCapsuleBindings);
		MemCpy(pNewClothMesh->m_pCapsuleBindings, pTemplateClothMesh->m_pCapsuleBindings, sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfCapsuleBindings);
	}

	if (pTemplateClothMesh->m_numOfTaperedCapsuleBindings > 0)
	{
		pNewClothMesh->m_pTaperedCapsuleBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfTaperedCapsuleBindings);
		MemCpy(pNewClothMesh->m_pTaperedCapsuleBindings, pTemplateClothMesh->m_pTaperedCapsuleBindings, sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfTaperedCapsuleBindings);
	}

	if (pTemplateClothMesh->m_numOfTriangleTaperedCapsuleBindings > 0)
	{
		pNewClothMesh->m_pTriangleTaperedCapsuleBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfTriangleTaperedCapsuleBindings);
		MemCpy(pNewClothMesh->m_pTriangleTaperedCapsuleBindings, pTemplateClothMesh->m_pTriangleTaperedCapsuleBindings, sizeof(TRndClothMeshSkinnedBinding) * pTemplateClothMesh->m_numOfTriangleTaperedCapsuleBindings);
	}

	if (pTemplateClothMesh->m_numOfSphereConstraints > 0)
	{
		pNewClothMesh->m_pSphereConstraints = (TRndClothMeshSphere*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSphere) * pTemplateClothMesh->m_numOfSphereConstraints);
		MemCpy(pNewClothMesh->m_pSphereConstraints, pTemplateClothMesh->m_pSphereConstraints, sizeof(TRndClothMeshSphere) * pTemplateClothMesh->m_numOfSphereConstraints);
	}

	if (pTemplateClothMesh->m_numOfCapsuleConstraints > 0)
	{
		pNewClothMesh->m_pCapsuleConstraints = (TRndClothMeshCapsule*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshCapsule) * pTemplateClothMesh->m_numOfCapsuleConstraints);
		MemCpy(pNewClothMesh->m_pCapsuleConstraints, pTemplateClothMesh->m_pCapsuleConstraints, sizeof(TRndClothMeshCapsule) * pTemplateClothMesh->m_numOfCapsuleConstraints);
	}

	if (pTemplateClothMesh->m_numOfTaperedCapsuleConstraints > 0)
	{
		pNewClothMesh->m_pTaperedCapsuleConstraints = (TRndClothMeshTaperedCapsule*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshTaperedCapsule) * pTemplateClothMesh->m_numOfTaperedCapsuleConstraints);
		MemCpy(pNewClothMesh->m_pTaperedCapsuleConstraints, pTemplateClothMesh->m_pTaperedCapsuleConstraints, sizeof(TRndClothMeshTaperedCapsule) * pTemplateClothMesh->m_numOfTaperedCapsuleConstraints);
	}

	if (pTemplateClothMesh->m_numOfTriangleTaperedCapsuleConstraints > 0)
	{
		pNewClothMesh->m_pTriangleTaperedCapsuleConstraints = (TRndClothMeshTaperedCapsule*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshTaperedCapsule) * pTemplateClothMesh->m_numOfTriangleTaperedCapsuleConstraints);
		MemCpy(pNewClothMesh->m_pTriangleTaperedCapsuleConstraints, pTemplateClothMesh->m_pTriangleTaperedCapsuleConstraints, sizeof(TRndClothMeshTaperedCapsule) * pTemplateClothMesh->m_numOfTriangleTaperedCapsuleConstraints);
	}

	if (pTemplateClothMesh->m_numOfVertices > 0)
	{
		pNewClothMesh->m_pNormals = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
		pNewClothMesh->m_pTangents = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
		pNewClothMesh->m_pBitangents = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
		MemCpy(pNewClothMesh->m_pNormals, pTemplateClothMesh->m_pNormals, sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
		MemCpy(pNewClothMesh->m_pTangents, pTemplateClothMesh->m_pTangents, sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
		MemCpy(pNewClothMesh->m_pBitangents, pTemplateClothMesh->m_pBitangents, sizeof(TRndClothMeshVector) * pTemplateClothMesh->m_numOfVertices);
	}

	pNewClothMesh->SetEnabled(pTemplateClothMesh->m_bIsActive);
	AddClothMeshToList(pNewClothMesh);
	return pNewClothMesh;
}















// Copies the four bone weights and bone indices of one point from the loaded data into a binding.
static inline void CopySkinningWeightsAndIndices(const float* pSrcWeights, const int* pSrcIndices, float* pDstWeights, unsigned int* pDstIndices)
{
	for (unsigned int i = 0; i < 4; ++i)
	{
		pDstWeights[i] = pSrcWeights[i];
		pDstIndices[i] = pSrcIndices[i];
	}
}




// Builds the list of pinned vertices, the ones that follow the skeleton instead of the simulation. Every point
// starts enabled in its bind pose.
void TRndClothMesh::ExtractAttachmentBindings(const TRndClothMeshData* pClothMeshData) // FUNCTION: SHH 0x11032ca0
{
	ASSERT(m_pAttachmentBindings == NULL);
	ASSERT(m_numOfAttachmentBindings == 0);

	unsigned int numAttachments = 0;
	for (unsigned int i = 0; i < (unsigned int)pClothMeshData->Vertices.Length(); ++i)
	{
		if (pClothMeshData->Vertices[i]->IsBoundVertex)
			++numAttachments;
	}

	m_pAttachmentBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * numAttachments);
	for (unsigned int i = 0; i < (unsigned int)pClothMeshData->Vertices.Length(); ++i)
	{
		if (pClothMeshData->Vertices[i]->IsBoundVertex)
		{
			CopySkinningWeightsAndIndices(pClothMeshData->Vertices[i]->SkinningWeights, pClothMeshData->Vertices[i]->SkinningIndices,
				m_pAttachmentBindings[m_numOfAttachmentBindings].m_skinningWeights, m_pAttachmentBindings[m_numOfAttachmentBindings].m_skinningIndices);

			m_pAttachmentBindings[m_numOfAttachmentBindings].m_bindPosePosition = TRndClothMeshVector(pClothMeshData->Vertices[i]->VertexInModelSpace);
			m_pAttachmentBindings[m_numOfAttachmentBindings].m_finalPosition = m_pAttachmentBindings[m_numOfAttachmentBindings].m_bindPosePosition;
			m_pAttachmentBindings[m_numOfAttachmentBindings].m_currentPosition = m_pAttachmentBindings[m_numOfAttachmentBindings].m_bindPosePosition;
			m_pAttachmentBindings[m_numOfAttachmentBindings].m_previousPosition = m_pAttachmentBindings[m_numOfAttachmentBindings].m_bindPosePosition;
			m_pAttachmentBindings[m_numOfAttachmentBindings].m_originalPositionIndex = i;
			m_pAttachmentBindings[m_numOfAttachmentBindings].m_enabled = true;
			m_pAttachmentBindings[m_numOfAttachmentBindings].m_updateFlag = 0;

			++m_numOfAttachmentBindings;
		}
	}
}










// Allocates the normals and tangents, and copies the texture coordinates, render triangles and collision
// triangles from the loaded data. Then computes the first normals and tangents.
void TRndClothMesh::ExtractRenderData(const TRndClothMeshData* pClothMeshData) // FUNCTION: SHH 0x110330a0
{
	TTrivialMemoryPool::Enable();

	ASSERT(pClothMeshData != NULL);



	m_pNormals = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * m_numOfVertices);
	m_pTangents = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * m_numOfVertices);
	m_pBitangents = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * m_numOfVertices);

	MemSet(m_pNormals, 0, sizeof(TRndClothMeshVector) * m_numOfVertices);
	MemSet(m_pTangents, 0, sizeof(TRndClothMeshVector) * m_numOfVertices);
	MemSet(m_pBitangents, 0, sizeof(TRndClothMeshVector) * m_numOfVertices);



	m_numOfRenderVertexUVs = pClothMeshData->Vertices.Length();
	m_pRenderVertexUVs = (TRndClothMeshRenderVertexUV*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshRenderVertexUV) * m_numOfRenderVertexUVs);
	for (unsigned int i = 0; i < m_numOfRenderVertexUVs; ++i)
	{
		m_pRenderVertexUVs[i].m_s = pClothMeshData->Vertices[i]->UV[0];
		m_pRenderVertexUVs[i].m_t = pClothMeshData->Vertices[i]->UV[1];
	}



	m_numOfRenderTriangles = pClothMeshData->Triangles.Length();
	m_pRenderTriangles = new TRndClothMeshRenderTriangle[m_numOfRenderTriangles];
	for (unsigned int i = 0; i < m_numOfRenderTriangles; ++i)
	{
		m_pRenderTriangles[i].m_indices[0] = pClothMeshData->Triangles[i]->Indices[0];
		m_pRenderTriangles[i].m_indices[1] = pClothMeshData->Triangles[i]->Indices[1];
		m_pRenderTriangles[i].m_indices[2] = pClothMeshData->Triangles[i]->Indices[2];
	}



	m_numOfCollisionTriangles = pClothMeshData->CollisionTriangles.Length();
	m_pCollisionTriangles = new TRndClothMeshCollisionTriangle[m_numOfCollisionTriangles];
	for (unsigned int i = 0; i < m_numOfCollisionTriangles; ++i)
	{
		m_pCollisionTriangles[i].m_indices[0] = pClothMeshData->CollisionTriangles[i]->Indices[0];
		m_pCollisionTriangles[i].m_indices[1] = pClothMeshData->CollisionTriangles[i]->Indices[1];
		m_pCollisionTriangles[i].m_indices[2] = pClothMeshData->CollisionTriangles[i]->Indices[2];
	}



	UpdateRenderData(true);

	TTrivialMemoryPool::Disable();
}

// Loads a cloth template: simulation settings, wind, vertices, pinned points, distance constraints and
// collision shapes. Only the tapered capsules stop the cloth; spheres and plain capsules have no effect.
void TRndClothMesh::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x11033480
{

	TRndClothMeshData clothMeshData;
	clothMeshData.LoadFromArchive(archive);

	m_bIsActive = clothMeshData.IsClothMeshActive;
	m_numOfIterations = clothMeshData.NumIterations;
	m_gravityScalar = clothMeshData.Gravity;
	m_dampingScalar = clothMeshData.Damping;
	m_timeStep = clothMeshData.TimeStep;
	m_stiffness = clothMeshData.Stiffness;
	m_horzStretch = clothMeshData.HorzStretch;
	m_vertStretch = clothMeshData.VertStretch;
	m_bUseWind = clothMeshData.UseWind;
	m_windDirection = clothMeshData.WindDirection;
	m_windVelocity = clothMeshData.WindVelocity;
	m_windTurbulence = clothMeshData.WindTurbulence;
	m_collisionFlags = clothMeshData.CollisionFlags;
	m_collisionGroup = clothMeshData.CollisionGroup;




	m_numOfVertices = clothMeshData.Vertices.Length();

	m_pBindPoseVertices = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * m_numOfVertices);
	m_pOldPositions = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * m_numOfVertices);
	m_pNewPositions = (TRndClothMeshVector*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshVector) * m_numOfVertices);

	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		TRndClothMeshVector packedVertex(clothMeshData.Vertices[i]->VertexInModelSpace);

		m_pBindPoseVertices[i] = packedVertex;
		m_pOldPositions[i] = packedVertex;
		m_pNewPositions[i] = packedVertex;
	}


	ExtractAttachmentBindings(&clothMeshData);


	m_numOfEdgeConstraints = clothMeshData.EdgeConstraints.Length();

	m_pEdgeConstraints = (TRndClothMeshConstraint*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshConstraint) * m_numOfEdgeConstraints);

	for (unsigned int i = 0; i < (unsigned int)clothMeshData.EdgeConstraints.Length(); ++i)
	{
		m_pEdgeConstraints[i].m_distance = clothMeshData.EdgeConstraints[i]->Distance;
		m_pEdgeConstraints[i].m_index0 = clothMeshData.EdgeConstraints[i]->VertexIndices[0];
		m_pEdgeConstraints[i].m_index1 = clothMeshData.EdgeConstraints[i]->VertexIndices[1];
		m_pEdgeConstraints[i].m_bias0 = clothMeshData.EdgeConstraints[i]->Bias[0];
		m_pEdgeConstraints[i].m_bias1 = clothMeshData.EdgeConstraints[i]->Bias[1];
	}


	m_numOfStiffConstraints = clothMeshData.StiffConstraints.Length();

	m_pStiffConstraints = (TRndClothMeshConstraint*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshConstraint) * m_numOfStiffConstraints);

	for (unsigned int i = 0; i < (unsigned int)clothMeshData.StiffConstraints.Length(); ++i)
	{
		m_pStiffConstraints[i].m_distance = clothMeshData.StiffConstraints[i]->Distance;
		m_pStiffConstraints[i].m_index0 = clothMeshData.StiffConstraints[i]->VertexIndices[0];
		m_pStiffConstraints[i].m_index1 = clothMeshData.StiffConstraints[i]->VertexIndices[1];
		m_pStiffConstraints[i].m_bias0 = clothMeshData.StiffConstraints[i]->Bias[0];
		m_pStiffConstraints[i].m_bias1 = clothMeshData.StiffConstraints[i]->Bias[1];
	}


	m_numOfBoundConstraints = clothMeshData.BoundConstraints.Length();
	if (m_numOfBoundConstraints > 0)
	{

		m_pBoundConstraints = (TRndClothMeshConstraint*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshConstraint) * m_numOfBoundConstraints);

		for (unsigned int i = 0; i < (unsigned int)clothMeshData.BoundConstraints.Length(); ++i)
		{
			m_pBoundConstraints[i].m_distance = clothMeshData.BoundConstraints[i]->Distance;
			m_pBoundConstraints[i].m_index0 = clothMeshData.BoundConstraints[i]->VertexIndices[0];
			m_pBoundConstraints[i].m_index1 = clothMeshData.BoundConstraints[i]->VertexIndices[1];
			m_pBoundConstraints[i].m_bias0 = clothMeshData.BoundConstraints[i]->Bias[0];
			m_pBoundConstraints[i].m_bias1 = clothMeshData.BoundConstraints[i]->Bias[1];
		}
	}


	m_numOfSphereConstraints = clothMeshData.Spheres.Length();

	m_numOfSphereBindings = m_numOfSphereConstraints;
	if (m_numOfSphereConstraints > 0)
	{
		m_pSphereConstraints = (TRndClothMeshSphere*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSphere) * m_numOfSphereConstraints);
		m_pSphereBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * m_numOfSphereBindings);

		for (unsigned int i = 0; i < (unsigned int)clothMeshData.Spheres.Length(); ++i)
		{

			m_pSphereConstraints[i].m_radius = clothMeshData.Spheres[i]->Radius;


			m_pSphereBindings[i].m_bindPosePosition = TRndClothMeshVector(clothMeshData.Spheres[i]->CenterPosition);
			m_pSphereBindings[i].m_finalPosition = m_pSphereBindings[i].m_bindPosePosition;
			m_pSphereBindings[i].m_originalPositionIndex = i;


			CopySkinningWeightsAndIndices(clothMeshData.Spheres[i]->SkinningWeights, clothMeshData.Spheres[i]->SkinningIndices,
				m_pSphereBindings[i].m_skinningWeights, m_pSphereBindings[i].m_skinningIndices);




		}
	}



	m_numOfCapsuleConstraints = clothMeshData.Capsules.Length();
	m_numOfCapsuleBindings = m_numOfCapsuleConstraints * 2;
	if (m_numOfCapsuleConstraints > 0)
	{
		m_pCapsuleConstraints = (TRndClothMeshCapsule*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshCapsule) * m_numOfCapsuleConstraints);
		m_pCapsuleBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * m_numOfCapsuleBindings);

		for (unsigned int i = 0; i < (unsigned int)clothMeshData.Capsules.Length(); ++i)
		{

			m_pCapsuleConstraints[i].m_radius = clothMeshData.Capsules[i]->Radius;

			unsigned int bindingIndex = i * 2;




			m_pCapsuleBindings[bindingIndex].m_bindPosePosition = TRndClothMeshVector(clothMeshData.Capsules[i]->CenterPositions[0]);
			m_pCapsuleBindings[bindingIndex].m_finalPosition = m_pCapsuleBindings[bindingIndex].m_bindPosePosition;
			m_pCapsuleBindings[bindingIndex].m_originalPositionIndex = i;
			CopySkinningWeightsAndIndices(clothMeshData.Capsules[i]->SkinningWeights[0], clothMeshData.Capsules[i]->SkinningIndices[0],
				m_pCapsuleBindings[bindingIndex].m_skinningWeights, m_pCapsuleBindings[bindingIndex].m_skinningIndices);



			m_pCapsuleBindings[bindingIndex + 1].m_bindPosePosition = TRndClothMeshVector(clothMeshData.Capsules[i]->CenterPositions[1]);
			m_pCapsuleBindings[bindingIndex + 1].m_finalPosition = m_pCapsuleBindings[bindingIndex + 1].m_bindPosePosition;
			m_pCapsuleBindings[bindingIndex + 1].m_originalPositionIndex = i;
			CopySkinningWeightsAndIndices(clothMeshData.Capsules[i]->SkinningWeights[1], clothMeshData.Capsules[i]->SkinningIndices[1],
				m_pCapsuleBindings[bindingIndex + 1].m_skinningWeights, m_pCapsuleBindings[bindingIndex + 1].m_skinningIndices);

		}
	}



	m_numOfTaperedCapsuleConstraints = clothMeshData.TaperedCapsules.Length();
	m_numOfTaperedCapsuleBindings = m_numOfTaperedCapsuleConstraints * 2;
	if (m_numOfTaperedCapsuleConstraints > 0)
	{
		m_pTaperedCapsuleConstraints = (TRndClothMeshTaperedCapsule*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshTaperedCapsule) * m_numOfTaperedCapsuleConstraints);
		m_pTaperedCapsuleBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * m_numOfTaperedCapsuleBindings);

		for (unsigned int i = 0; i < (unsigned int)clothMeshData.TaperedCapsules.Length(); ++i)
		{

			m_pTaperedCapsuleConstraints[i].m_radius0 = clothMeshData.TaperedCapsules[i]->Radius[0];
			m_pTaperedCapsuleConstraints[i].m_radius1 = clothMeshData.TaperedCapsules[i]->Radius[1];

			unsigned int bindingIndex = i * 2;




			m_pTaperedCapsuleBindings[bindingIndex].m_bindPosePosition = TRndClothMeshVector(clothMeshData.TaperedCapsules[i]->CenterPositions[0]);
			m_pTaperedCapsuleBindings[bindingIndex].m_finalPosition = m_pTaperedCapsuleBindings[bindingIndex].m_bindPosePosition;
			m_pTaperedCapsuleBindings[bindingIndex].m_originalPositionIndex = i;
			CopySkinningWeightsAndIndices(clothMeshData.TaperedCapsules[i]->SkinningWeights[0], clothMeshData.TaperedCapsules[i]->SkinningIndices[0],
				m_pTaperedCapsuleBindings[bindingIndex].m_skinningWeights, m_pTaperedCapsuleBindings[bindingIndex].m_skinningIndices);



			m_pTaperedCapsuleBindings[bindingIndex + 1].m_bindPosePosition = TRndClothMeshVector(clothMeshData.TaperedCapsules[i]->CenterPositions[1]);
			m_pTaperedCapsuleBindings[bindingIndex + 1].m_finalPosition = m_pTaperedCapsuleBindings[bindingIndex + 1].m_bindPosePosition;
			m_pTaperedCapsuleBindings[bindingIndex + 1].m_originalPositionIndex = i;
			CopySkinningWeightsAndIndices(clothMeshData.TaperedCapsules[i]->SkinningWeights[1], clothMeshData.TaperedCapsules[i]->SkinningIndices[1],
				m_pTaperedCapsuleBindings[bindingIndex + 1].m_skinningWeights, m_pTaperedCapsuleBindings[bindingIndex + 1].m_skinningIndices);

		}
	}



	m_numOfTriangleTaperedCapsuleConstraints = clothMeshData.TriangleTaperedCapsules.Length();
	m_numOfTriangleTaperedCapsuleBindings = m_numOfTriangleTaperedCapsuleConstraints * 2;
	if (m_numOfTriangleTaperedCapsuleConstraints > 0)
	{
		m_pTriangleTaperedCapsuleConstraints = (TRndClothMeshTaperedCapsule*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshTaperedCapsule) * m_numOfTriangleTaperedCapsuleConstraints);
		m_pTriangleTaperedCapsuleBindings = (TRndClothMeshSkinnedBinding*)AllocMemoryAlignedForCloth(sizeof(TRndClothMeshSkinnedBinding) * m_numOfTriangleTaperedCapsuleBindings);

		for (unsigned int i = 0; i < (unsigned int)clothMeshData.TriangleTaperedCapsules.Length(); ++i)
		{

			m_pTriangleTaperedCapsuleConstraints[i].m_radius0 = clothMeshData.TriangleTaperedCapsules[i]->Radius[0];
			m_pTriangleTaperedCapsuleConstraints[i].m_radius1 = clothMeshData.TriangleTaperedCapsules[i]->Radius[1];

			unsigned int bindingIndex = i * 2;




			m_pTriangleTaperedCapsuleBindings[bindingIndex].m_bindPosePosition = TRndClothMeshVector(clothMeshData.TriangleTaperedCapsules[i]->CenterPositions[0]);
			m_pTriangleTaperedCapsuleBindings[bindingIndex].m_finalPosition = m_pTriangleTaperedCapsuleBindings[bindingIndex].m_bindPosePosition;
			m_pTriangleTaperedCapsuleBindings[bindingIndex].m_originalPositionIndex = i;
			CopySkinningWeightsAndIndices(clothMeshData.TriangleTaperedCapsules[i]->SkinningWeights[0], clothMeshData.TriangleTaperedCapsules[i]->SkinningIndices[0],
				m_pTriangleTaperedCapsuleBindings[bindingIndex].m_skinningWeights, m_pTriangleTaperedCapsuleBindings[bindingIndex].m_skinningIndices);



			m_pTriangleTaperedCapsuleBindings[bindingIndex + 1].m_bindPosePosition = TRndClothMeshVector(clothMeshData.TriangleTaperedCapsules[i]->CenterPositions[1]);
			m_pTriangleTaperedCapsuleBindings[bindingIndex + 1].m_finalPosition = m_pTriangleTaperedCapsuleBindings[bindingIndex + 1].m_bindPosePosition;
			m_pTriangleTaperedCapsuleBindings[bindingIndex + 1].m_originalPositionIndex = i;
			CopySkinningWeightsAndIndices(clothMeshData.TriangleTaperedCapsules[i]->SkinningWeights[1], clothMeshData.TriangleTaperedCapsules[i]->SkinningIndices[1],
				m_pTriangleTaperedCapsuleBindings[bindingIndex + 1].m_skinningWeights, m_pTriangleTaperedCapsuleBindings[bindingIndex + 1].m_skinningIndices);
		}
	}

	ResetAllBindingsToBindPose();


	ExtractRenderData(&clothMeshData);


	UpdateMinMaxPositions();



	SetEnabled(m_bIsActive);


	AcquireSharedResources(this, false);








}

// Finishes a cloth that was loaded as part of a memory image. Its shared arrays live in the image, so they are
// never freed one by one.
void TRndClothMesh::MemoryImagePostLoad() // FUNCTION: SHH 0x11035280
{
	SetEnabled(m_bIsActive);
	AcquireSharedResources(this, true);
}

















// Detaches the cloth from the live list and the shared data before its memory image is unloaded.
void TRndClothMesh::MemoryImagePreUnload() // FUNCTION: SHH 0x110352b0
{
	RemoveClothMeshFromList(this);
	ReleaseSharedResources();
}








// Prepares the forces of the next simulation step: wind, with a random change in strength up to half the
// turbulence either way, plus gravity and damping. Without wind only the last two apply.
void TRndClothMesh::UpdateGlobalForces(float deltaTime) // FUNCTION: SHH 0x110352d0
{
	if (m_bUseWind)
	{
		float windVelocity = TRandom::RandInRange(m_windVelocity - m_windTurbulence / 2.0f, m_windVelocity + m_windTurbulence / 2.0f);
		m_vWindDirection = TRndClothMeshVector(m_windDirection);
		m_vWindFactor = TRndClothMeshVector(m_windDirection * (windVelocity * deltaTime));
	}
	else
	{
		m_vWindFactor = TRndClothMeshVector(0.0f, 0.0f, 0.0f, 0.0f);
		m_vWindDirection = m_vWindFactor;
	}
	m_vConstants.x = m_gravityScalar * (m_timeStep * m_timeStep);
	m_vConstants.y = m_dampingScalar;
	m_vConstants.z = 0.5f;
}















// Returns the larger of two iteration counts.
static inline unsigned int MaxClothIterations(unsigned int a, unsigned int b)
{
	return a >= b ? a : b;
}

// Adds iterations (up to 32) with smaller steps if the frame time grew by over 16 ms since the last call.
void TRndClothMesh::GetCurrentIterationsAndTimestep(unsigned int& newNumIterations, float& newTimeStep) // FUNCTION: SHH 0x11035540
{
	newNumIterations = m_numOfIterations;
	newTimeStep = m_timeStep;

	float currentTimeStamp = TRndDeviceManager::GetTimeDeltaMs();
	float delta = currentTimeStamp - m_previousTimeStamp;
	m_previousTimeStamp = currentTimeStamp;
	if (delta > 16.0f)
	{
		int numOfFrames = MCeiling(delta / 16.0f);

		newNumIterations = numOfFrames * m_numOfIterations;

		unsigned int numCollisionIterations = ComputeNumOfAdditionalIterationsRequiredForSuddenChanges();
		newNumIterations = MaxClothIterations(newNumIterations, numCollisionIterations);
		newTimeStep *= static_cast<float>(m_numOfIterations) / newNumIterations;

		enum { MaxIterations = 32 };
		newNumIterations = MClamp(static_cast<int>(newNumIterations), static_cast<int>(m_numOfIterations), MaxIterations);
		newTimeStep = MClamp(newTimeStep, 0.000001f, m_timeStep);


	}
}















// Moves the collision spheres and capsules to the current positions of the bone-bound points that define them.
void TRndClothMesh::UpdateWithCurrentBindingPositions() // FUNCTION: SHH 0x11035730
{
	for (unsigned int i = 0; i < m_numOfSphereBindings; ++i)
	{
		TRndClothMeshSkinnedBinding& binding = m_pSphereBindings[i];
		const TRndClothMeshVector& pos = binding.m_currentPosition;
		TRndClothMeshSphere& sphere = m_pSphereConstraints[binding.m_originalPositionIndex];
		sphere.m_centerX = pos.x;
		sphere.m_centerY = pos.y;
		sphere.m_centerZ = pos.z;
	}
	for (unsigned int i = 0; i < m_numOfCapsuleBindings; i += 2)
	{
		TRndClothMeshSkinnedBinding& binding0 = m_pCapsuleBindings[i];
		TRndClothMeshSkinnedBinding& binding1 = m_pCapsuleBindings[i + 1];
		TVector pos0 = binding0.m_currentPosition;
		TVector pos1 = binding1.m_currentPosition;
		TRndClothMeshCapsule& capsule = m_pCapsuleConstraints[binding0.m_originalPositionIndex];
		capsule.m_center0X = pos0.x;
		capsule.m_center0Y = pos0.y;
		capsule.m_center0Z = pos0.z;
		capsule.m_center1X = pos1.x;
		capsule.m_center1Y = pos1.y;
		capsule.m_center1Z = pos1.z;
	}
	for (unsigned int i = 0; i < m_numOfTaperedCapsuleBindings; i += 2)
	{
		TRndClothMeshSkinnedBinding& binding0 = m_pTaperedCapsuleBindings[i];
		TRndClothMeshSkinnedBinding& binding1 = m_pTaperedCapsuleBindings[i + 1];
		TVector pos0 = binding0.m_currentPosition;
		TVector pos1 = binding1.m_currentPosition;
		TRndClothMeshTaperedCapsule& capsule = m_pTaperedCapsuleConstraints[binding0.m_originalPositionIndex];
		capsule.m_center0X = pos0.x;
		capsule.m_center0Y = pos0.y;
		capsule.m_center0Z = pos0.z;
		capsule.m_center1X = pos1.x;
		capsule.m_center1Y = pos1.y;
		capsule.m_center1Z = pos1.z;
	}
	for (unsigned int i = 0; i < m_numOfTriangleTaperedCapsuleBindings; i += 2)
	{
		TRndClothMeshSkinnedBinding& binding0 = m_pTriangleTaperedCapsuleBindings[i];
		TRndClothMeshSkinnedBinding& binding1 = m_pTriangleTaperedCapsuleBindings[i + 1];
		TVector pos0 = binding0.m_currentPosition;
		TVector pos1 = binding1.m_currentPosition;
		TRndClothMeshTaperedCapsule& capsule = m_pTriangleTaperedCapsuleConstraints[binding0.m_originalPositionIndex];
		capsule.m_center0X = pos0.x;
		capsule.m_center0Y = pos0.y;
		capsule.m_center0Z = pos0.z;
		capsule.m_center1X = pos1.x;
		capsule.m_center1Y = pos1.y;
		capsule.m_center1Z = pos1.z;
	}
}





























static inline void InterpolateBindingsInlined(TRndClothMeshSkinnedBinding* __restrict pBindings, unsigned int numBindings, float lerpAmount);
// Remembers where the points were at the end of the last frame, as the start for interpolation.
void TRndClothMesh::UpdatePreviousPositionsForBindings(TRndClothMeshSkinnedBinding* pBindings, unsigned int numBindings) // FUNCTION: SHH 0x11035ca0
{
	for (unsigned int i = 0; i < numBindings; ++i)
	{
		TRndClothMeshSkinnedBinding& binding = pBindings[i];
		binding.m_previousPosition = binding.m_finalPosition;
	}
}



// Moves each point between its previous position (lerpAmount 0) and its final position (lerpAmount 1).
static inline void InterpolateBindingsInlined(TRndClothMeshSkinnedBinding* __restrict pBindings, unsigned int numBindings, float lerpAmount)
{
	for (unsigned int i = 0; i < numBindings; ++i)
	{
		TRndClothMeshSkinnedBinding& binding = pBindings[i];
		MVectorLerp(binding.m_currentPosition, binding.m_previousPosition, binding.m_finalPosition, lerpAmount);
	}
}
// Moves each point between its previous position (lerpAmount 0) and its final position (lerpAmount 1).
void TRndClothMesh::InterpolateBindings(TRndClothMeshSkinnedBinding* pBindings, unsigned int numBindings, float lerpAmount) // FUNCTION: SHH 0x11035d00
{
	InterpolateBindingsInlined(pBindings, numBindings, lerpAmount);
}



























































































// Moves the pinned points and collision shapes part of the way from last frame's pose to this frame's pose.
// lerpAmount runs from 0 to 1, so fast movement is spread over the simulation iterations.
void TRndClothMesh::InterpolateAllBindings(float lerpAmount) // FUNCTION: SHH 0x11035d60
{
	InterpolateBindingsInlined(m_pAttachmentBindings, m_numOfAttachmentBindings, lerpAmount);
	InterpolateBindingsInlined(m_pSphereBindings, m_numOfSphereBindings, lerpAmount);
	InterpolateBindingsInlined(m_pCapsuleBindings, m_numOfCapsuleBindings, lerpAmount);
	InterpolateBindingsInlined(m_pTaperedCapsuleBindings, m_numOfTaperedCapsuleBindings, lerpAmount);
	InterpolateBindingsInlined(m_pTriangleTaperedCapsuleBindings, m_numOfTriangleTaperedCapsuleBindings, lerpAmount);
	UpdateWithCurrentBindingPositions();
}




// Adds a collision capsule of another cloth or of a model, which can be the one this cloth belongs to. The
// capsule is silently dropped when the fixed-size list is full.
void TRndClothMesh::AddExternalTaperedCapsule(const TRndClothMeshExternalTaperedCapsule& taperedCapsule) // FUNCTION: SHH 0x11035f70
{
	if (m_numOfExternalTaperedCapsules < sizeof(m_externalTaperedCapsules) / sizeof(m_externalTaperedCapsules[0]))
	{
		m_externalTaperedCapsules[m_numOfExternalTaperedCapsules] = taperedCapsule;
		++m_numOfExternalTaperedCapsules;
	}
}



// Moves the capsules of other objects part of the way from their previous to their final position.
void TRndClothMesh::InterpolateExternalTaperedCapsuleConstraints(float lerpAmount) // FUNCTION: SHH 0x11035fd0
{
	for (unsigned int i = 0; i < m_numOfExternalTaperedCapsules; ++i)
	{
		TRndClothMeshExternalTaperedCapsule& capsule = m_externalTaperedCapsules[i];
		MVectorLerp(capsule.m_currentPosition0, capsule.m_previousPosition0, capsule.m_finalPosition0, lerpAmount);
		MVectorLerp(capsule.m_currentPosition1, capsule.m_previousPosition1, capsule.m_finalPosition1, lerpAmount);
	}
}




// Poses this cloth's own collision spheres and capsules for the new frame, following one bone each if the
// parent is skinned, or just the parent's transform if not. Does nothing without a parent.
void TRndClothMesh::UpdateInternalCollisionPrimitives(const TRndDynamicRenderable* pParentRenderable) // FUNCTION: SHH 0x11036060
{	TTimerManager::PushTimer(__FILE__, __LINE__, "Cloth_UpdateInternalCollisionPrimitives");
	const unsigned int numSkinningInfluences = 1;
	if (pParentRenderable)
	{
		const TMatrix4& worldTransform = pParentRenderable->GetWorldTransform();
		bool isSkinned = false;
		const TRndBoneData* pBoneData = pParentRenderable->m_pBoneData;
		if (pBoneData)
			isSkinned = true;

		UpdatePreviousPositionsForBindings(m_pSphereBindings, m_numOfSphereBindings);
		UpdatePreviousPositionsForBindings(m_pCapsuleBindings, m_numOfCapsuleBindings);
		UpdatePreviousPositionsForBindings(m_pTaperedCapsuleBindings, m_numOfTaperedCapsuleBindings);
		UpdatePreviousPositionsForBindings(m_pTriangleTaperedCapsuleBindings, m_numOfTriangleTaperedCapsuleBindings);

		for (unsigned int i = 0; i < m_numOfSphereBindings; ++i)
		{
			TRndClothMeshSkinnedBinding* pBinding = &m_pSphereBindings[i];
			const TRndClothMeshVector& srcPos = pBinding->m_bindPosePosition;
			TRndClothMeshVector newPos = worldTransform * srcPos;
			if (isSkinned)
				TRndModel::SkinPoint(pBoneData, 0, pBinding->m_skinningWeights, pBinding->m_skinningIndices, numSkinningInfluences, &srcPos, &newPos);
			pBinding->m_finalPosition = newPos;
		}

		for (unsigned int i = 0; i < m_numOfCapsuleBindings; i += 2)
		{
			TRndClothMeshSkinnedBinding* pBinding0 = &m_pCapsuleBindings[i];
			TRndClothMeshSkinnedBinding* pBinding1 = &m_pCapsuleBindings[i + 1];
			const TRndClothMeshVector& srcPos0 = pBinding0->m_bindPosePosition;
			const TRndClothMeshVector& srcPos1 = pBinding1->m_bindPosePosition;
			TRndClothMeshVector newPos0 = worldTransform * srcPos0;
			TRndClothMeshVector newPos1 = worldTransform * srcPos1;
			if (isSkinned)
			{
				TRndModel::SkinPoint(pBoneData, 0, pBinding0->m_skinningWeights, pBinding0->m_skinningIndices, numSkinningInfluences, &srcPos0, &newPos0);
				TRndModel::SkinPoint(pBoneData, 0, pBinding1->m_skinningWeights, pBinding1->m_skinningIndices, numSkinningInfluences, &srcPos1, &newPos1);
			}
			pBinding0->m_finalPosition = newPos0;
			pBinding1->m_finalPosition = newPos1;
		}

		for (unsigned int i = 0; i < m_numOfTaperedCapsuleBindings; i += 2)
		{
			TRndClothMeshSkinnedBinding* pBinding0 = &m_pTaperedCapsuleBindings[i];
			TRndClothMeshSkinnedBinding* pBinding1 = &m_pTaperedCapsuleBindings[i + 1];
			const TRndClothMeshVector& srcPos0 = pBinding0->m_bindPosePosition;
			const TRndClothMeshVector& srcPos1 = pBinding1->m_bindPosePosition;
			TRndClothMeshVector newPos0 = worldTransform * srcPos0;
			TRndClothMeshVector newPos1 = worldTransform * srcPos1;
			if (isSkinned)
			{
				TRndModel::SkinPoint(pBoneData, 0, pBinding0->m_skinningWeights, pBinding0->m_skinningIndices, numSkinningInfluences, &srcPos0, &newPos0);
				TRndModel::SkinPoint(pBoneData, 0, pBinding1->m_skinningWeights, pBinding1->m_skinningIndices, numSkinningInfluences, &srcPos1, &newPos1);
			}
			pBinding0->m_finalPosition = newPos0;
			pBinding1->m_finalPosition = newPos1;
		}

		for (unsigned int i = 0; i < m_numOfTriangleTaperedCapsuleBindings; i += 2)
		{
			TRndClothMeshSkinnedBinding* pBinding0 = &m_pTriangleTaperedCapsuleBindings[i];
			TRndClothMeshSkinnedBinding* pBinding1 = &m_pTriangleTaperedCapsuleBindings[i + 1];
			const TRndClothMeshVector& srcPos0 = pBinding0->m_bindPosePosition;
			const TRndClothMeshVector& srcPos1 = pBinding1->m_bindPosePosition;
			TRndClothMeshVector newPos0 = worldTransform * srcPos0;
			TRndClothMeshVector newPos1 = worldTransform * srcPos1;
			if (isSkinned)
			{
				TRndModel::SkinPoint(pBoneData, 0, pBinding0->m_skinningWeights, pBinding0->m_skinningIndices, numSkinningInfluences, &srcPos0, &newPos0);
				TRndModel::SkinPoint(pBoneData, 0, pBinding1->m_skinningWeights, pBinding1->m_skinningIndices, numSkinningInfluences, &srcPos1, &newPos1);
			}
			pBinding0->m_finalPosition = newPos0;
			pBinding1->m_finalPosition = newPos1;
		}
	}









































	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Computes where the pinned vertices should be this frame, from the parent's transform or, when boneGroupID is
// valid, from its bones. Released points are skipped.
void TRndClothMesh::UpdateAttachmentPoints(const TRndDynamicRenderable* pParentRenderable, unsigned int boneGroupID) // FUNCTION: SHH 0x11036a80 // MATCH-PENDING: R17, grouped matrix products preserve 0x111253a0 only with an unconfirmed TVector(n) conversion in one TPlane::Compute branch.
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "Cloth_UpdateAttachmentPoints");

	if (pParentRenderable)
	{

		const TMatrix4& worldTransform = pParentRenderable->GetWorldTransform();


		UpdatePreviousPositionsForBindings(m_pAttachmentBindings, m_numOfAttachmentBindings);


		for (unsigned int vertIndex = 0; vertIndex < m_numOfAttachmentBindings; ++vertIndex)
		{

			TRndClothMeshSkinnedBinding* pVertBinding = &m_pAttachmentBindings[vertIndex];


			if (!pVertBinding->m_enabled)
				continue;


			pVertBinding->m_finalPosition = worldTransform * m_pBindPoseVertices[pVertBinding->m_originalPositionIndex];


			if (boneGroupID != 0xffffffff)
			{

				const TRndClothMeshVector& srcVert = m_pBindPoseVertices[pVertBinding->m_originalPositionIndex];
				TRndClothMeshVector& newVert = pVertBinding->m_finalPosition;
				const TRndBoneData* pBoneData = pParentRenderable->GetBoneData();
				const unsigned int* pBoneIndices = pBoneData->m_pBoneGroupIndices[boneGroupID];


				TRndModel::SkinPoint(pBoneData, pBoneIndices, pVertBinding->m_skinningWeights, pVertBinding->m_skinningIndices, 4, &srcVert, &newVert);
			}
		}
	}

	TTimerManager::PopTimer(__FILE__, __LINE__);
}



// Returns true if the given vertex has an attachment binding, even one that is currently disabled.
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







// Blends from a to b; an amount of 0 gives a and 1 gives b.
float TRndClothMesh::LerpFloat(float a, float b, float amount) // FUNCTION: SHH 0x11036cb0
{
	float invAmount = 1.0f - amount;
	return a * invAmount + b * amount;
}

// Returns true if any collision sphere or capsule moved more than 5 units this frame. Only the first end of
// each capsule is checked.
bool TRndClothMesh::HasChangedSuddenly() // FUNCTION: SHH 0x11036cf0
{

	float maxLength = -999999.0f;
	TVector vec;
	for (unsigned int i = 0; i < m_numOfSphereBindings; ++i)
	{

		TRndClothMeshSkinnedBinding* pBinding = &m_pSphereBindings[i];
		vec = pBinding->m_finalPosition - pBinding->m_previousPosition;
		maxLength = MathMax(maxLength, vec.Length());
	}

	for (unsigned int i = 0; i < m_numOfCapsuleBindings; i += 2)
	{

		TRndClothMeshSkinnedBinding* pBinding = &m_pCapsuleBindings[i];
		vec = pBinding->m_finalPosition - pBinding->m_previousPosition;
		maxLength = MathMax(maxLength, vec.Length());
	}

	for (unsigned int i = 0; i < m_numOfTaperedCapsuleBindings; i += 2)
	{

		TRndClothMeshSkinnedBinding* pBinding = &m_pTaperedCapsuleBindings[i];
		vec = pBinding->m_finalPosition - pBinding->m_previousPosition;
		maxLength = MathMax(maxLength, vec.Length());
	}

	for (unsigned int i = 0; i < m_numOfTriangleTaperedCapsuleBindings; i += 2)
	{

		TRndClothMeshSkinnedBinding* pBinding = &m_pTriangleTaperedCapsuleBindings[i];
		vec = pBinding->m_finalPosition - pBinding->m_previousPosition;
		maxLength = MathMax(maxLength, vec.Length());
	}



	const float maxDistanceThreshold = 5.0f;
	if (maxLength > maxDistanceThreshold)

		return true;

	else
		return false;
}

// Returns the largest movement of any tapered capsule end this frame, as a multiple of its radius, rounded
// down. The caller uses it as a number of iterations. Spheres and plain capsules are ignored.
unsigned int TRndClothMesh::ComputeNumOfAdditionalIterationsRequiredForSuddenChanges() const // FUNCTION: SHH 0x110370a0
{
	unsigned int iterationsSpheres = 0, iterationsCapsules = 0, iterationsTaperedCapsules = 0, iterationsTriangleTaperedCapsules = 0;


	for (unsigned int i = 0; i < m_numOfTaperedCapsuleBindings; i += 2)
	{

		TRndClothMeshSkinnedBinding* pBinding0 = &m_pTaperedCapsuleBindings[i];
		TRndClothMeshSkinnedBinding* pBinding1 = &m_pTaperedCapsuleBindings[i + 1];
		float displacement0 = (pBinding0->m_finalPosition - pBinding0->m_previousPosition).Length();
		float displacement1 = (pBinding1->m_finalPosition - pBinding1->m_previousPosition).Length();


		const TRndClothMeshTaperedCapsule* pTaperedCapsule = &m_pTaperedCapsuleConstraints[i / 2];
		unsigned int iter0 = (unsigned int)(displacement0 / (pTaperedCapsule->m_radius0));
		unsigned int iter1 = (unsigned int)(displacement1 / (pTaperedCapsule->m_radius1));


		unsigned int maxIter = (iter0 >= iter1) ? iter0 : iter1;
		iterationsTaperedCapsules = (iterationsTaperedCapsules >= maxIter) ? iterationsTaperedCapsules : maxIter;
	}


	for (unsigned int i = 0; i < m_numOfTriangleTaperedCapsuleBindings; i += 2)
	{

		TRndClothMeshSkinnedBinding* pBinding0 = &m_pTriangleTaperedCapsuleBindings[i];
		TRndClothMeshSkinnedBinding* pBinding1 = &m_pTriangleTaperedCapsuleBindings[i + 1];
		float displacement0 = (pBinding0->m_finalPosition - pBinding0->m_previousPosition).Length();
		float displacement1 = (pBinding1->m_finalPosition - pBinding1->m_previousPosition).Length();


		const TRndClothMeshTaperedCapsule* pTriangleTaperedCapsule = &m_pTriangleTaperedCapsuleConstraints[i / 2];
		unsigned int iter0 = (unsigned int)(displacement0 / (pTriangleTaperedCapsule->m_radius0));
		unsigned int iter1 = (unsigned int)(displacement1 / (pTriangleTaperedCapsule->m_radius1));


		unsigned int maxIter = (iter0 >= iter1) ? iter0 : iter1;
		iterationsTriangleTaperedCapsules = (iterationsTriangleTaperedCapsules >= maxIter) ? iterationsTriangleTaperedCapsules : maxIter;
	}


	unsigned int maxIterations = (iterationsSpheres >= iterationsCapsules) ? iterationsSpheres : iterationsCapsules;
	maxIterations = (maxIterations >= iterationsTaperedCapsules) ? maxIterations : iterationsTaperedCapsules;
	maxIterations = (maxIterations >= iterationsTriangleTaperedCapsules) ? maxIterations : iterationsTriangleTaperedCapsules;

	return maxIterations;
}





// Drags the pinned vertices to their new places in small steps, then rebuilds the old positions so that each
// vertex keeps the speed it had before. This stops a sudden move from adding energy to the cloth.
void TRndClothMesh::PrepareClothForSuddenChange(unsigned int numFixupIterations) // FUNCTION: SHH 0x11037520
{
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		m_pOldPositions[i] = TRndClothMeshVector(m_pNewPositions[i] - m_pOldPositions[i]);
	}
	for (unsigned int i = 0; i < numFixupIterations; ++i)
	{
		float lerpAmount = (float)(i + 1) / (float)numFixupIterations;
		InterpolateAllBindings(lerpAmount);
		ApplyAttachmentConstraints();
	}
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		m_pOldPositions[i] = TRndClothMeshVector(m_pNewPositions[i] - m_pOldPositions[i]);
	}
}









// Sets the weight of every vertex back to 1 before the collision tests of an iteration. The weight scales
// gravity in Integrate().
void TRndClothMesh::ClearCurrentPositionWeights() // FUNCTION: SHH 0x11037770
{
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		TRndClothMeshVector& position = m_pNewPositions[i];
		position.SetW(1.0f);
	}
}
// Puts the given points back in their bind pose, with no movement left over from earlier frames.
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

// Puts the pinned points and all collision shapes back in their bind pose.
void TRndClothMesh::ResetAllBindingsToBindPose() // FUNCTION: SHH 0x11037870
{
	ResetBindingsToBindPose(m_pAttachmentBindings, m_numOfAttachmentBindings);
	ResetBindingsToBindPose(m_pSphereBindings, m_numOfSphereBindings);
	ResetBindingsToBindPose(m_pCapsuleBindings, m_numOfCapsuleBindings);
	ResetBindingsToBindPose(m_pTaperedCapsuleBindings, m_numOfTaperedCapsuleBindings);
	ResetBindingsToBindPose(m_pTriangleTaperedCapsuleBindings, m_numOfTriangleTaperedCapsuleBindings);
}
















// Puts all vertices back in their bind pose, in model space and at rest. The caller then has to move them to
// the world with TeleportClothMesh().
void TRndClothMesh::ResetClothMesh() // FUNCTION: SHH 0x11037910
{
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		const TRndClothMeshVector& position = m_pBindPoseVertices[i];
		m_pNewPositions[i] = position;
		m_pOldPositions[i] = position;
	}
}
// Places the given points at their transformed bind pose at once, with nothing to interpolate.
static void TeleportBindings(const TMatrix4& worldTransform, TRndClothMeshSkinnedBinding* pBindings, unsigned int numBindings) // FUNCTION: SHH 0x11037be0 static TeleportBindings
{
	for (unsigned int i = 0; i < numBindings; ++i)
	{
		TRndClothMeshSkinnedBinding& binding = pBindings[i];
		TVector pos = worldTransform * binding.m_bindPosePosition;
		binding.m_previousPosition = pos;
		binding.m_currentPosition = pos;
		binding.m_finalPosition = pos;
	}
}
// Moves the whole cloth from model space to the given world transform in one jump, without adding speed.
void TRndClothMesh::TeleportClothMesh(const TMatrix4& worldTransform) // FUNCTION: SHH 0x110379b0
{
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		TRndClothMeshVector& newPos = m_pNewPositions[i];
		TRndClothMeshVector& oldPos = m_pOldPositions[i];
		newPos = worldTransform * newPos;
		oldPos = worldTransform * oldPos;
	}
	TeleportBindings(worldTransform, m_pAttachmentBindings, m_numOfAttachmentBindings);
	TeleportBindings(worldTransform, m_pSphereBindings, m_numOfSphereBindings);
	TeleportBindings(worldTransform, m_pCapsuleBindings, m_numOfCapsuleBindings);
	TeleportBindings(worldTransform, m_pTaperedCapsuleBindings, m_numOfTaperedCapsuleBindings);
	TeleportBindings(worldTransform, m_pTriangleTaperedCapsuleBindings, m_numOfTriangleTaperedCapsuleBindings);
}
// Puts every enabled pinned vertex exactly where its bone or parent holds it.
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

// Makes the old positions equal to the new ones, which stops all movement of the cloth.
void TRndClothMesh::CopyCurrentPositionsToPrevious() // FUNCTION: SHH 0x11037de0
{
	MemCpy(m_pOldPositions, m_pNewPositions, sizeof(TRndClothMeshVector) * m_numOfVertices);
}





// Would draw the cloth's own tapered capsules as blue wireframes on the 3D debug list, but the debug option it
// tests is never switched on, so it does nothing.
void TRndClothMesh::RenderDebugCollisionPrimitives() // FUNCTION: SHH 0x11037e20
{
	if (!m_bEnableRenderCollisionPrimitives)
		return;

	short debugList = TRndScene::Get3DDebugList();

	for (unsigned int i = 0; i < m_numOfTaperedCapsuleConstraints; ++i)
	{
		const TRndClothMeshTaperedCapsule& capsule = m_pTaperedCapsuleConstraints[i];
		TRnd3DPrim::Capsule(TVector(capsule.m_center0X, capsule.m_center0Y, capsule.m_center0Z), TVector(capsule.m_center1X, capsule.m_center1Y, capsule.m_center1Z), capsule.m_radius0, capsule.m_radius1, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), 16, 16, true, false, debugList);
	}

	for (unsigned int i = 0; i < m_numOfTriangleTaperedCapsuleConstraints; ++i)
	{
		const TRndClothMeshTaperedCapsule& capsule = m_pTriangleTaperedCapsuleConstraints[i];
		TRnd3DPrim::Capsule(TVector(capsule.m_center0X, capsule.m_center0Y, capsule.m_center0Z), TVector(capsule.m_center1X, capsule.m_center1Y, capsule.m_center1Z), capsule.m_radius0, capsule.m_radius1, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), 16, 16, true, false, debugList);
	}
}




// Recomputes the smallest and largest vertex coordinates, from which the cloth's bounding volumes are made.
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







// Gives the geometry and mesh of every simulated cloth new bounds that fit the moved vertices. The box is
// relative to the parent's position, the sphere is in world space. A model that has no other mesh gets the same
// bounds.
void TRndClothMesh::UpdateParentGeometryBoundingBoxes(TRndClothDeferredJob* pRootJob) // FUNCTION: SHH 0x11038310
{
	TRndClothDeferredJob* pCurrentJob = pRootJob;
	while (pCurrentJob)
	{
		TRndClothMesh* pClothMesh = pCurrentJob->m_pMesh;
		TRndGeometry* pGeometry = pCurrentJob->m_pGeometry;
		const TRndDynamicRenderable* pParentRenderable = pCurrentJob->m_pParentRenderable;


		ASSERT(pParentRenderable != NULL);
		const TVector& origin = pParentRenderable->GetWorldTransform().rl;
		TVector vMin = pClothMesh->m_vMinPosition - origin;
		TVector vMax = pClothMesh->m_vMaxPosition - origin;

		TBoundBox boundBoxUntransformed(vMin, vMax);
		TBoundSphere boundSphereTransformed;
		{
			TBoundBox boundBoxTransformed(pClothMesh->m_vMinPosition, pClothMesh->m_vMaxPosition);
			boundBoxTransformed.ToSphere(boundSphereTransformed);
		}


		pGeometry->m_boundData.m_boundBox = boundBoxUntransformed;
		pGeometry->m_boundData.m_boundSphere = boundSphereTransformed;

		if (pClothMesh->m_pParentMesh)
		{

			pClothMesh->m_pParentMesh->SetBoundBox(boundBoxUntransformed);
			pClothMesh->m_pParentMesh->SetBoundSphere(boundSphereTransformed);


			if (pClothMesh->m_pParentMesh->m_pParent)
			{
				TRndModel* pParentModel = (TRndModel*)pClothMesh->m_pParentMesh->m_pParent;
				if (pParentModel->m_numMeshes == 1)
				{
					pParentModel->SetBoundBox(boundBoxUntransformed);
					pParentModel->SetBoundSphere(boundSphereTransformed);
				}
			}
		}


		pCurrentJob = pCurrentJob->m_pNext;
	}
}
// One entry in the list of models whose capsules can collide with cloth.
struct TRndCapsuleContainer
{
	TRndModel* m_pModel;
	TRndCapsuleContainer* m_pNext;
};
// Gives each cloth with collision flag 4 the capsules of the cloths and models whose boxes touch its own.
void TRndClothMesh::UpdateExternalCollisionLists(TRndClothDeferredJob* pRootJob, TRndCapsuleContainer* pCapsules) // FUNCTION: SHH 0x11038690
{
	TRndCapsuleContainer* pCurrentCapsule = pCapsules;
	while (pCurrentCapsule)
	{
		pCurrentCapsule->m_pModel->SkinCapsules();
		pCurrentCapsule = pCurrentCapsule->m_pNext;
	}

	TRndClothDeferredJob* pCurrentJob = pRootJob;
	while (pCurrentJob)
	{
		TRndClothMesh* pCurrentClothMesh = pCurrentJob->m_pMesh;
		if ((pCurrentClothMesh->m_collisionFlags & 4) == 0)
		{
			pCurrentJob = pCurrentJob->m_pNext;
			continue;
		}
		pCurrentClothMesh->m_numOfExternalTaperedCapsules = 0;

		TRndClothDeferredJob* pNeighborJob = pRootJob;
		while (pNeighborJob)
		{
			if (pCurrentJob != pNeighborJob)
			{
				TBoundBox clothGeometryBoundBox0 = pCurrentJob->m_pGeometry->m_boundData.m_boundBox;
				TBoundBox clothGeometryBoundBox1 = pNeighborJob->m_pGeometry->m_boundData.m_boundBox;
				clothGeometryBoundBox0.SetOrigin(pCurrentJob->m_pParentRenderable->GetWorldTransform().rl);
				clothGeometryBoundBox1.SetOrigin(pNeighborJob->m_pParentRenderable->GetWorldTransform().rl);
				if (clothGeometryBoundBox0.CollidesWith(clothGeometryBoundBox1, 0.0f))
				{
					TRndClothMesh* pNeighborClothMesh = pNeighborJob->m_pMesh;
					for (unsigned int i = 0; i < pNeighborClothMesh->m_numOfTaperedCapsuleConstraints; ++i)
					{
						TRndClothMeshTaperedCapsule* pNeighborCapsule = &pNeighborClothMesh->m_pTaperedCapsuleConstraints[i];
						TRndClothMeshSkinnedBinding* pBinding0 = &pNeighborClothMesh->m_pTaperedCapsuleBindings[i];
						TRndClothMeshSkinnedBinding* pBinding1 = &pNeighborClothMesh->m_pTaperedCapsuleBindings[i + 1];
						TRndClothMeshExternalTaperedCapsule taperedCapsule;
						taperedCapsule.m_radius0 = pNeighborCapsule->m_radius0;
						taperedCapsule.m_radius1 = pNeighborCapsule->m_radius1;
						taperedCapsule.m_previousPosition0 = pBinding0->m_previousPosition;
						taperedCapsule.m_currentPosition0 = pBinding0->m_currentPosition;
						taperedCapsule.m_finalPosition0 = pBinding0->m_finalPosition;
						taperedCapsule.m_previousPosition1 = pBinding1->m_previousPosition;
						taperedCapsule.m_currentPosition1 = pBinding1->m_currentPosition;
						taperedCapsule.m_finalPosition1 = pBinding1->m_finalPosition;
						pCurrentClothMesh->AddExternalTaperedCapsule(taperedCapsule);
					}
				}
			}
			pNeighborJob = pNeighborJob->m_pNext;
		}

		TRndCapsuleContainer* pCurrentCapsule = pCapsules;
		while (pCurrentCapsule)
		{
			TRndModel* pCurrentModel = pCurrentCapsule->m_pModel;
			TBoundBox modelBoundBox;
			modelBoundBox = *pCurrentModel->GetBoundingBox();
			modelBoundBox.SetOrigin(pCurrentModel->GetWorldTransform().rl);
			TBoundBox clothGeometryBoundBox = pCurrentJob->m_pGeometry->m_boundData.m_boundBox;
			clothGeometryBoundBox.SetOrigin(pCurrentJob->m_pParentRenderable->GetWorldTransform().rl);
			TRndMeshStatic* pParentMesh = pCurrentClothMesh->m_pParentMesh;
			TRndModel* pParentModel = (TRndModel*)pParentMesh->m_pParent;
			if (modelBoundBox.CollidesWith(clothGeometryBoundBox, 0.0f))
			{
				for (unsigned int i = 0; i < pCurrentModel->GetNumCapsules(); ++i)
				{
					TRndCapsule* pModelCapsule = pCurrentModel->GetCapsule((unsigned short)i);
					if (!pModelCapsule->IsAModelCapsule() && pCurrentModel == pParentModel)
					{
						unsigned short meshIndex = (unsigned short)pModelCapsule->m_meshIndex;
						if (pParentMesh == pCurrentModel->GetMesh(meshIndex))
							continue;
					}
					TRndClothMeshExternalTaperedCapsule taperedCapsule;
					taperedCapsule.m_radius0 = pModelCapsule->m_radius[0];
					taperedCapsule.m_radius1 = pModelCapsule->m_radius[1];
					taperedCapsule.m_previousPosition0 = pModelCapsule->m_skinnedCenter[0];
					taperedCapsule.m_currentPosition0 = pModelCapsule->m_skinnedCenter[0];
					taperedCapsule.m_finalPosition0 = pModelCapsule->m_skinnedCenter[0];
					taperedCapsule.m_previousPosition1 = pModelCapsule->m_skinnedCenter[1];
					taperedCapsule.m_currentPosition1 = pModelCapsule->m_skinnedCenter[1];
					taperedCapsule.m_finalPosition1 = pModelCapsule->m_skinnedCenter[1];
					pCurrentClothMesh->AddExternalTaperedCapsule(taperedCapsule);
				}
			}
			pCurrentCapsule = pCurrentCapsule->m_pNext;
		}
		pCurrentJob = pCurrentJob->m_pNext;
	}
}












































// Carries out a reset that was asked for with Reset(): puts the cloth back in its bind pose at its last world
// position, at rest, and turns every attachment point on again.
void TRndClothMesh::HandleDeferredReset() // FUNCTION: SHH 0x11039050
{
	if (m_bDeferReset)
	{
		m_bDeferReset = false;
		ResetClothMesh();
		ResetAllBindingsToBindPose();
		TeleportClothMesh(m_previousWorldTransform);
		for (unsigned int i = 0; i < m_numOfAttachmentBindings; ++i)
		{
			m_pAttachmentBindings[i].m_enabled = true;
			m_pAttachmentBindings[i].m_updateFlag = 0;
		}
		UpdateAttachmentPoints(m_pParentMesh->GetTransformParent(), m_pGeometry->GetBoneGroupID());
		InterpolateAllBindings(1.0f);
		ApplyAttachmentConstraints();
	}
}












// Simulates every queued cloth for one frame and then rebuilds its normals and tangents. A cloth that was
// teleported first gets 16 iterations to settle, then loses the speed it gained and is simulated as usual. A
// cloth that is switched off is skipped, except that its normals and tangents are rebuilt the first time.
void TRndClothMesh::UpdateAllSimulations(TRndClothDeferredJob* pJob) // FUNCTION: SHH 0x11039120
{
	while (pJob != NULL)
	{
		TRndClothMesh* pClothMesh = pJob->m_pMesh;
		float timeStepSave = pClothMesh->m_timeStep;
		bool bTeleported = pJob->m_bTeleported;

		TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshUpdate");
		do
		{
			if (!pClothMesh->m_bIsActive || !TRndClothMeshInterface::GetEnabledAllClothMeshes())
				break;





			TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshUpdateTimestepGlobalForces");
			unsigned int numIterations;
			float timeStep;
			pClothMesh->GetCurrentIterationsAndTimestep(numIterations, timeStep);
			if (!bTeleported)
				pClothMesh->UpdateGlobalForces(timeStep);
			else
				numIterations = 16;
			float ooNumIterations = 1.0f / (float)numIterations;











			TTimerManager::PopTimer(__FILE__, __LINE__);
			for (unsigned int i = 0; i < numIterations; ++i)
			{
				float lerpAmount = (float)(i + 1) * ooNumIterations;






				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshInterpolateBindings");
				pClothMesh->InterpolateAllBindings(lerpAmount);



				TTimerManager::PopTimer(__FILE__, __LINE__);

				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshExternalTaperedCapsules");
				pClothMesh->InterpolateExternalTaperedCapsuleConstraints(lerpAmount);



				TTimerManager::PopTimer(__FILE__, __LINE__);

				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshClearPositionWeights");
				pClothMesh->ClearCurrentPositionWeights();



				TTimerManager::PopTimer(__FILE__, __LINE__);


				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshInternalCollisionConstraints");
				pClothMesh->ApplyTriangleTaperedCapsuleConstraints();
				pClothMesh->ApplyTaperedCapsuleConstraints();











				TTimerManager::PopTimer(__FILE__, __LINE__);


				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshExternalCollisionConstraints");
				if (pClothMesh->m_collisionFlags & 4)
					pClothMesh->ApplyExternalTaperedCapsuleConstraints();



				TTimerManager::PopTimer(__FILE__, __LINE__);


				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshIntegrate");
				pClothMesh->Integrate();



				TTimerManager::PopTimer(__FILE__, __LINE__);


				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshEdgeConstraints0");
				pClothMesh->ApplyEdgeConstraints();



				TTimerManager::PopTimer(__FILE__, __LINE__);


				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshStiffConstraints");
				pClothMesh->ApplyStiffConstraints();



				TTimerManager::PopTimer(__FILE__, __LINE__);


				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshEdgeConstraints1");
				pClothMesh->ApplyEdgeConstraints();



				TTimerManager::PopTimer(__FILE__, __LINE__);


				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshAttachmentConstraints");
				pClothMesh->ApplyAttachmentConstraints();



				TTimerManager::PopTimer(__FILE__, __LINE__);

				TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshBoundConstraints");
				pClothMesh->ApplyBoundConstraints();


				TTimerManager::PopTimer(__FILE__, __LINE__);
			}
			if (bTeleported)
			{
				bTeleported = false;
				pClothMesh->CopyCurrentPositionsToPrevious();
			}
			else
			{
				break;
			}
		} while (true);




		TTimerManager::PopTimer(__FILE__, __LINE__);
		pClothMesh->HandleDeferredReset();











		TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshUpdateRenderData");
		if (pClothMesh->m_bIsActive || !pClothMesh->m_bSimulationRanOnceAtLeast)
			pClothMesh->UpdateRenderData(false);






		TTimerManager::PopTimer(__FILE__, __LINE__);
		pClothMesh->m_bSimulationRanOnceAtLeast = true;
		pClothMesh->RenderDebugCollisionPrimitives();
		pJob = pJob->m_pNext;
	}
}

// FUNCTION: SHH 0x1103be50 ??_ETRndClothMeshData_Vertex@@QAEPAXI@Z
// FUNCTION: SHH 0x1103bee0 ??1TRndClothMeshData_Vertex@@QAE@XZ
// FUNCTION: SHH 0x1103bf00 ??_ETRndClothMeshInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x1103bf40 ?GetNumberOfAttachmentBindings@TRndClothMesh@@UBEIXZ
// FUNCTION: SHH 0x1103bf60 ??_ETRndClothMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x1103bfa0 ??0TRndClothMeshExternalTaperedCapsule@@QAE@XZ
// FUNCTION: SHH 0x1103c1d0 ?Min@TRndClothMeshVector@@SA?AU1@ABU1@0@Z
// FUNCTION: SHH 0x1103c370 ?Max@TRndClothMeshVector@@SA?AU1@ABU1@0@Z
// FUNCTION: SHH 0x1103c630 ?Clear@?$TSList@PAUTRndClothMeshInterface@@@@QAEXXZ
// FUNCTION: SHH 0x1103c6a0 ?Remove@?$TSList@PAUTRndClothMeshInterface@@@@QAE?AUiterator@1@ABQAUTRndClothMeshInterface@@@Z
// FUNCTION: SHH 0x1103c720 ?PushBack@?$TSList@PAUTRndClothMeshInterface@@@@QAEXABQAUTRndClothMeshInterface@@@Z
// FUNCTION: SHH 0x1103c7b0 ?SetDivisor@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAEXI@Z
// FUNCTION: SHH 0x1103c8f0 ?Find@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QBEPAU?$THashNodeMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@I@Z
// FUNCTION: SHH 0x1103cb60 ?Clear@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAEXXZ
// FUNCTION: SHH 0x1103cc10 ??0?$TArray@PAUTRndClothMeshData_Vertex@@@@QAE@XZ
// FUNCTION: SHH 0x1103cc90 ??1?$TArray@PAUTRndClothMeshData_Vertex@@@@UAE@XZ
// FUNCTION: SHH 0x1103cd80 ?Clear@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEXXZ
// FUNCTION: SHH 0x1103ce00 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Vertex@@@@UAEXXZ
// FUNCTION: SHH 0x1103ce40 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Vertex@@@@UAEXXZ
// FUNCTION: SHH 0x1103cf00 ?Add@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEHABQAUTRndClothMeshData_Vertex@@@Z
// FUNCTION: SHH 0x1103d060 ??0?$TArray@PAUTRndClothMeshData_Triangle@@@@QAE@XZ
// FUNCTION: SHH 0x1103d0e0 ??1?$TArray@PAUTRndClothMeshData_Triangle@@@@UAE@XZ
// FUNCTION: SHH 0x1103d1d0 ?Clear@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEXXZ
// FUNCTION: SHH 0x1103d250 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Triangle@@@@UAEXXZ
// FUNCTION: SHH 0x1103d290 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Triangle@@@@UAEXXZ
// FUNCTION: SHH 0x1103d350 ?Add@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEHABQAUTRndClothMeshData_Triangle@@@Z
// FUNCTION: SHH 0x1103d4b0 ??0?$TArray@PAUTRndClothMeshData_Constraint@@@@QAE@XZ
// FUNCTION: SHH 0x1103d530 ??1?$TArray@PAUTRndClothMeshData_Constraint@@@@UAE@XZ
// FUNCTION: SHH 0x1103d620 ?Clear@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEXXZ
// FUNCTION: SHH 0x1103d6a0 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Constraint@@@@UAEXXZ
// FUNCTION: SHH 0x1103d6e0 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Constraint@@@@UAEXXZ
// FUNCTION: SHH 0x1103d7a0 ?Add@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEHABQAUTRndClothMeshData_Constraint@@@Z
// FUNCTION: SHH 0x1103d900 ??0?$TArray@PAUTRndClothMeshData_Sphere@@@@QAE@XZ
// FUNCTION: SHH 0x1103d980 ??1?$TArray@PAUTRndClothMeshData_Sphere@@@@UAE@XZ
// FUNCTION: SHH 0x1103da70 ?Clear@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEXXZ
// FUNCTION: SHH 0x1103daf0 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Sphere@@@@UAEXXZ
// FUNCTION: SHH 0x1103db30 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Sphere@@@@UAEXXZ
// FUNCTION: SHH 0x1103dbf0 ?Add@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEHABQAUTRndClothMeshData_Sphere@@@Z
// FUNCTION: SHH 0x1103dd50 ??0?$TArray@PAUTRndClothMeshData_Capsule@@@@QAE@XZ
// FUNCTION: SHH 0x1103ddd0 ??1?$TArray@PAUTRndClothMeshData_Capsule@@@@UAE@XZ
// FUNCTION: SHH 0x1103dec0 ?Clear@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEXXZ
// FUNCTION: SHH 0x1103df40 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_Capsule@@@@UAEXXZ
// FUNCTION: SHH 0x1103df80 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_Capsule@@@@UAEXXZ
// FUNCTION: SHH 0x1103e040 ?Add@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEHABQAUTRndClothMeshData_Capsule@@@Z
// FUNCTION: SHH 0x1103e1a0 ??0?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAE@XZ
// FUNCTION: SHH 0x1103e220 ??1?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@UAE@XZ
// FUNCTION: SHH 0x1103e310 ?Clear@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEXXZ
// FUNCTION: SHH 0x1103e390 ?OnHeapSwitch@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@UAEXXZ
// FUNCTION: SHH 0x1103e3d0 ?OnHeapReset@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@UAEXXZ
// FUNCTION: SHH 0x1103e490 ?Add@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEHABQAUTRndClothMeshData_TaperedCapsule@@@Z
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
// FUNCTION: SHH 0x1103ed10 ?Remove@?$TSList@PAUTRndClothMeshInterface@@@@QAE?AUiterator@1@U21@@Z
// FUNCTION: SHH 0x1103ef20 ?FreeNode@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@AAEXPAU?$THashNodeMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@@Z
// FUNCTION: SHH 0x1103efc0 ?At@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEAAPAUTRndClothMeshData_Vertex@@H@Z
// FUNCTION: SHH 0x1103f0b0 ?At@?$TArray@PAUTRndClothMeshData_Vertex@@@@QBEABQAUTRndClothMeshData_Vertex@@H@Z
// FUNCTION: SHH 0x1103f1a0 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEXH@Z
// FUNCTION: SHH 0x1103f350 ?Expand@?$TArray@PAUTRndClothMeshData_Vertex@@@@AAEXH@Z
// FUNCTION: SHH 0x1103f3f0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Vertex@@@@AAEXXZ
// FUNCTION: SHH 0x1103f4a0 ?At@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEAAPAUTRndClothMeshData_Triangle@@H@Z
// FUNCTION: SHH 0x1103f590 ?At@?$TArray@PAUTRndClothMeshData_Triangle@@@@QBEABQAUTRndClothMeshData_Triangle@@H@Z
// FUNCTION: SHH 0x1103f680 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEXH@Z
// FUNCTION: SHH 0x1103f830 ?Expand@?$TArray@PAUTRndClothMeshData_Triangle@@@@AAEXH@Z
// FUNCTION: SHH 0x1103f8d0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Triangle@@@@AAEXXZ
// FUNCTION: SHH 0x1103f980 ?At@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEAAPAUTRndClothMeshData_Constraint@@H@Z
// FUNCTION: SHH 0x1103fa70 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEXH@Z
// FUNCTION: SHH 0x1103fc20 ?Expand@?$TArray@PAUTRndClothMeshData_Constraint@@@@AAEXH@Z
// FUNCTION: SHH 0x1103fcc0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Constraint@@@@AAEXXZ
// FUNCTION: SHH 0x1103fd70 ?At@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEAAPAUTRndClothMeshData_Sphere@@H@Z
// FUNCTION: SHH 0x1103fe60 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEXH@Z
// FUNCTION: SHH 0x11040010 ?Expand@?$TArray@PAUTRndClothMeshData_Sphere@@@@AAEXH@Z
// FUNCTION: SHH 0x110400b0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Sphere@@@@AAEXXZ
// FUNCTION: SHH 0x11040160 ?At@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEAAPAUTRndClothMeshData_Capsule@@H@Z
// FUNCTION: SHH 0x11040250 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEXH@Z
// FUNCTION: SHH 0x11040400 ?Expand@?$TArray@PAUTRndClothMeshData_Capsule@@@@AAEXH@Z
// FUNCTION: SHH 0x110404a0 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_Capsule@@@@AAEXXZ
// FUNCTION: SHH 0x11040550 ?At@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEAAPAUTRndClothMeshData_TaperedCapsule@@H@Z
// FUNCTION: SHH 0x11040640 ?SetAllocLength@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEXH@Z
// FUNCTION: SHH 0x110407f0 ?Expand@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@AAEXH@Z
// FUNCTION: SHH 0x11040890 ?MoveToNewBuffer@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@AAEXXZ
// FUNCTION: SHH 0x11040940 ?Erase@?$TArray@PAUTRndClothMeshData_Vertex@@@@QAEXPAPAUTRndClothMeshData_Vertex@@0@Z
// FUNCTION: SHH 0x11040a20 ?Allocate@?$TArray@PAUTRndClothMeshData_Vertex@@@@CAPAPAUTRndClothMeshData_Vertex@@H@Z
// FUNCTION: SHH 0x11040a70 ?Erase@?$TArray@PAUTRndClothMeshData_Triangle@@@@QAEXPAPAUTRndClothMeshData_Triangle@@0@Z
// FUNCTION: SHH 0x11040b50 ?Allocate@?$TArray@PAUTRndClothMeshData_Triangle@@@@CAPAPAUTRndClothMeshData_Triangle@@H@Z
// FUNCTION: SHH 0x11040ba0 ?Erase@?$TArray@PAUTRndClothMeshData_Constraint@@@@QAEXPAPAUTRndClothMeshData_Constraint@@0@Z
// FUNCTION: SHH 0x11040c80 ?Allocate@?$TArray@PAUTRndClothMeshData_Constraint@@@@CAPAPAUTRndClothMeshData_Constraint@@H@Z
// FUNCTION: SHH 0x11040cd0 ?Erase@?$TArray@PAUTRndClothMeshData_Sphere@@@@QAEXPAPAUTRndClothMeshData_Sphere@@0@Z
// FUNCTION: SHH 0x11040db0 ?Allocate@?$TArray@PAUTRndClothMeshData_Sphere@@@@CAPAPAUTRndClothMeshData_Sphere@@H@Z
// FUNCTION: SHH 0x11040e00 ?Erase@?$TArray@PAUTRndClothMeshData_Capsule@@@@QAEXPAPAUTRndClothMeshData_Capsule@@0@Z
// FUNCTION: SHH 0x11040ee0 ?Allocate@?$TArray@PAUTRndClothMeshData_Capsule@@@@CAPAPAUTRndClothMeshData_Capsule@@H@Z
// FUNCTION: SHH 0x11040f30 ?Erase@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@QAEXPAPAUTRndClothMeshData_TaperedCapsule@@0@Z
// FUNCTION: SHH 0x11041010 ?Allocate@?$TArray@PAUTRndClothMeshData_TaperedCapsule@@@@CAPAPAUTRndClothMeshData_TaperedCapsule@@H@Z
// FUNCTION: SHH 0x110410c0 ??1?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAE@XZ
// FUNCTION: SHH 0x1103c990 ?Remove@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAEXI@Z
// FUNCTION: SHH 0x1103ca90 ?Insert@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAEXIUTRndClothSharedResource@TRndClothMeshInterface@@@Z
// FUNCTION: SHH 0x1103ee20 ?GetNewNode@?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@AAEPAU?$THashNodeMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@XZ
// FUNCTION: SHH 0x11041060 ??0?$THashMulti@UTRndClothSharedResource@TRndClothMeshInterface@@@@QAE@XZ
