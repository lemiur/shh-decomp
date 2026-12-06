#ifndef RNDCLOTHMESH_H
#define RNDCLOTHMESH_H

#include "RndClothMeshInterface.h"
#include "RndClothMeshStructs.h"
#include "../../../Standard/StdMathMatrix.h"

struct TArchive;
struct TRndVtxFormat;
struct TRndDynamicRenderable;
struct TRndClothDeferredJob;
struct TRndCapsuleContainer;
struct TRndClothMeshData;
struct TRndMeshStatic;
struct TRndGeometry;

struct TRndClothMesh : public TRndClothMeshInterface
{
	virtual void Reset();
	virtual void SetEnabled(bool enable);
	virtual bool GetEnabled() const;
	virtual unsigned int GetNumberOfAttachmentBindings() const { return m_numOfAttachmentBindings; }
	virtual void SetEnableAttachmentBinding(unsigned int bindingIndex, bool enable);
	virtual void SynchronizeForMultithreading();
	TRndClothMesh();
	virtual ~TRndClothMesh();
	void LoadFromArchive(TArchive& archive);
	void MemoryImagePostLoad();
	void MemoryImagePreUnload();
	void RenderToVertexBuffer(unsigned short streamIndex, const TRndVtxFormat* pVtxFormat, void* pVtxBuffer);
	void RenderDebugCollisionPrimitives();
	void Update();
	void UpdateRenderData(bool bNormalizeNormals);
	void PrepareClothForSuddenChange(unsigned int numFixupIterations);
	void TeleportClothMesh(const TMatrix4& worldTransform);
	void ResetClothMesh();
	void HandleDeferredReset();
	void UpdateAttachmentPoints(const TRndDynamicRenderable* pParentRenderable, unsigned int boneGroupID);
	void UpdateInternalCollisionPrimitives(const TRndDynamicRenderable* pParentRenderable);
	static TRndClothMesh* CreateFromTemplate(const TRndClothMesh* pTemplateClothMesh);
	const TRndClothMeshVector& GetMinSimPosition() const;
	const TRndClothMeshVector& GetMaxSimPosition() const;
	void UpdateMinMaxPositions();
	unsigned int GetCollisionGroup() const;
	const TMatrix4& GetPreviousWorldTransform() const;
	void SetPreviousWorldTransform(const TMatrix4& worldTransform);
	static void* AllocMemoryAlignedForCloth(unsigned int sizeInBytesRequested);
	static void FreeMemoryAlignedForCloth(void* pMemoryBlock);
	void AcquireSharedResources(TRndClothMesh* pTemplateClothMesh, bool bIsMemoryImage);
	void ReleaseSharedResources();
	float LerpFloat(float a, float b, float amount);
	void Integrate();
	static void UpdateAllSimulations(TRndClothDeferredJob* pJob);
	static void UpdateParentGeometryBoundingBoxes(TRndClothDeferredJob* pRootJob);
	static void UpdateExternalCollisionLists(TRndClothDeferredJob* pRootJob, TRndCapsuleContainer* pCapsules);
	static void VerifyStructSizesCorrect();
	void UpdateGlobalForces(float deltaTime);
	void GetCurrentIterationsAndTimestep(unsigned int& newNumIterations, float& newTimeStep);
	bool IsAnAttachmentPoint(unsigned int vertIndex) const;
	bool HasChangedSuddenly();
	unsigned int ComputeNumOfAdditionalIterationsRequiredForSuddenChanges() const;
	void ClearCurrentPositionWeights();
	void CopyCurrentPositionsToPrevious();
	void UpdateWithCurrentBindingPositions();
	void InterpolateBindings(TRndClothMeshSkinnedBinding* pBindings, unsigned int numBindings, float lerpAmount);
	void InterpolateAllBindings(float lerpAmount);
	void UpdatePreviousPositionsForBindings(TRndClothMeshSkinnedBinding* pBindings, unsigned int numBindings);
	void ResetBindingsToBindPose(TRndClothMeshSkinnedBinding* pBindings, unsigned int numBindings);
	void ResetAllBindingsToBindPose();
	void ApplyAllConstraints();
	void ApplyAttachmentConstraints();
	void ApplyEdgeConstraints();
	void ApplyStiffConstraints();
	void ApplyBoundConstraints();
	void AddExternalTaperedCapsule(const TRndClothMeshExternalTaperedCapsule& taperedCapsule);
	void InterpolateExternalTaperedCapsuleConstraints(float lerpAmount);
	void ApplyExternalTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint);
	void ApplyExternalTaperedCapsuleConstraints();
	void ApplySphereConstraintsPrivate(const TRndClothMeshSphere* pConstraint);
	void ApplySphereConstraints();
	void ApplyCapsuleConstraintPrivate(const TRndClothMeshCapsule* pConstraint);
	void ApplyCapsuleConstraints();
	void ApplyTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint, bool bCapsuleExitingCorrection);
	void ApplyTaperedCapsuleConstraints();
	void ApplyTriangleTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint);
	void ApplyTriangleTaperedCapsuleConstraints();
	void ExtractAttachmentBindings(const TRndClothMeshData* pClothMeshData);
	void ExtractRenderData(const TRndClothMeshData* pClothMeshData);
	TRndMeshStatic* m_pParentMesh;
	TRndGeometry* m_pGeometry;
	bool m_bInstanced;
	bool m_bIsActive;
	bool m_bSimulationRanOnceAtLeast;
	bool m_bDeferReset;
	unsigned int m_interfaceFlags;
	bool m_bAppliedWithInitialWorldTransform;
	TMatrix4 m_previousWorldTransform;
	unsigned int m_collisionFlags;
	unsigned int m_collisionGroup;
	float m_previousTimeStamp;
	unsigned int m_numOfIterations;
	float m_gravityScalar;
	float m_dampingScalar;
	float m_timeStep;
	float m_stiffness;
	float m_horzStretch;
	float m_vertStretch;
	bool m_bUseWind;
	float m_windVelocity;
	float m_windTurbulence;
	TVector m_windDirection;
	unsigned int m_numOfVertices;
	unsigned int m_numOfAttachmentBindings;
	unsigned int m_numOfSphereBindings;
	unsigned int m_numOfCapsuleBindings;
	unsigned int m_numOfTaperedCapsuleBindings;
	unsigned int m_numOfTriangleTaperedCapsuleBindings;
	unsigned int m_numOfEdgeConstraints;
	unsigned int m_numOfStiffConstraints;
	unsigned int m_numOfBoundConstraints;
	unsigned int m_numOfSphereConstraints;
	unsigned int m_numOfCapsuleConstraints;
	unsigned int m_numOfTaperedCapsuleConstraints;
	unsigned int m_numOfTriangleTaperedCapsuleConstraints;
	TRndClothMeshVector* m_pBindPoseVertices;
	TRndClothMeshVector* m_pOldPositions;
	TRndClothMeshVector* m_pNewPositions;
	TRndClothMeshSkinnedBinding* m_pAttachmentBindings;
	TRndClothMeshSkinnedBinding* m_pSphereBindings;
	TRndClothMeshSkinnedBinding* m_pCapsuleBindings;
	TRndClothMeshSkinnedBinding* m_pTaperedCapsuleBindings;
	TRndClothMeshSkinnedBinding* m_pTriangleTaperedCapsuleBindings;
	TRndClothMeshConstraint* m_pEdgeConstraints;
	TRndClothMeshConstraint* m_pStiffConstraints;
	TRndClothMeshConstraint* m_pBoundConstraints;
	TRndClothMeshSphere* m_pSphereConstraints;
	TRndClothMeshCapsule* m_pCapsuleConstraints;
	TRndClothMeshTaperedCapsule* m_pTaperedCapsuleConstraints;
	TRndClothMeshTaperedCapsule* m_pTriangleTaperedCapsuleConstraints;
	unsigned int m_numOfExternalTaperedCapsules;
	TRndClothMeshExternalTaperedCapsule m_externalTaperedCapsules[32];
	unsigned int m_numOfRenderVertexUVs;
	unsigned int m_numOfRenderTriangles;
	TRndClothMeshVector* m_pNormals;
	TRndClothMeshVector* m_pTangents;
	TRndClothMeshVector* m_pBitangents;
	TRndClothMeshRenderVertexUV* m_pRenderVertexUVs;
	TRndClothMeshRenderTriangle* m_pRenderTriangles;
	TRndClothMeshVector m_vConstants;
	TRndClothMeshVector m_vWindFactor;
	TRndClothMeshVector m_vWindDirection;
	TRndClothMeshVector m_vMinPosition;
	TRndClothMeshVector m_vMaxPosition;
	unsigned int m_numOfCollisionTriangles;
	TRndClothMeshCollisionTriangle* m_pCollisionTriangles;
	static void* operator new(unsigned int s, void* addr) { return addr; }
	static void* operator new(unsigned int s);
	static void* operator new(unsigned int, const char*, int);
};








































































































































































































































































































#include "../../../Standard/StdMem_Track.h"

inline void* TRndClothMesh::operator new(unsigned int s)
{
	return __Mem_Allocate(s, 16, __FILE__, __LINE__);
}
#endif
