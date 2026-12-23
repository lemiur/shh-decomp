// RndMesh.h -- a model's meshes. Partial: TRndMesh, and TRndMeshStatic as far as this tree uses it.
#ifndef RNDMESH_H
#define RNDMESH_H

#include "../../../Standard/StdIDString.hpp"
#include "Geometry/rndRenderable.h"

template <class T> struct TResource;
struct TRndMaterial;
struct TRndGeometry;
struct TRndMeshStatic;
struct TArchive;
struct TRndClothMesh;
struct TRndCameraBase;
struct TRndClothMeshInterface;
struct TRndMesh {
	// vfptr /* +0x000 */, 1-slot vtable
	friend struct TRndModel; friend struct TRndGeometry;
	friend struct TRndProcGeometryAgent; friend struct TRndSortingAgent;
	friend struct TRndMeshRef; friend struct TRndKDTreeAgent; friend struct TRndSector;
protected:
	char* m_pName; /* +0x004 */
	TIDString m_name; /* +0x008 */
	unsigned int m_flags; /* +0x014 */
	float m_shadowmapDepthBias; /* +0x018 */
	float m_sortBias; /* +0x01C */
	unsigned short m_numGeometries; /* +0x020 */
	TResource<TRndMaterial>* m_pMaterials; /* +0x024 */
	TRndGeometry* m_pGeometries; /* +0x028 */
	const TRndMeshStatic* m_pTemplate; /* +0x02C */
	TRndMesh(const TRndMesh&);
public:
	TRndMesh(); // rndmesh.cpp:175
protected:
	TRndClothMesh* m_pClothMesh; /* +0x030 */
public:
	bool IsMeshValidForCamera(TRndCameraBase* pCamera) const; // rndmesh.cpp:46
	void CreatePlatformSpecificBlendShapeData(); // rndmesh.cpp:855
	void DestroyPlatformSpecificBlendShapeData(); // rndmesh.cpp:876
	virtual ~TRndMesh(); // vtbl slot 0, rndmesh.cpp:198
	friend struct TRndDecalAgent;























































































	const TRndMeshStatic* GetTemplate() const; // rndmesh.h:124

	const TIDString& GetNameID() const; // rndmesh.h:126
	const char* GetName() const; // rndmesh.h:127

	unsigned short GetNumGeometries() const; // rndmesh.h:129
	TResource<TRndMaterial>& GetMaterial(unsigned short idx) const; // rndmesh.cpp:222
	const TRndGeometry* GetGeometry(unsigned short idx) const; // rndmesh.cpp:257
	// Public on PC (retail ?GetGeometry@TRndMesh@@QAE...); the X360 PDB records it private.
	TRndGeometry* GetGeometry(unsigned short idx); // rndmesh.cpp:248
public:
	TRndClothMeshInterface* GetClothMeshInterface(); // rndmesh.cpp:267
public:
	void SetFlags(unsigned int);
	unsigned int GetFlags(unsigned int flags) const; // rndmesh.h:137
	TRndGeometry* GetGeometryList() const; // rndmesh.h:139


	TResource<TRndMaterial>* GetMaterialList() const; // rndmesh.h:142
	void SetMaterial(unsigned short idx, TResource<TRndMaterial>& pMaterial); // rndmesh.cpp:231
	void EnableMaterialCustomization(); // rndmesh.cpp:760
	void DisableMaterialCustomization(); // rndmesh.cpp:776
	void _CreateFromTemplate(const TRndMeshStatic* pTemplate); // rndmesh.cpp:789
	void RestoreMaterialsFromTemplate(); // rndmesh.cpp:1047
}; // sizeof 0x34

struct TRndSector;
struct TPlane;

#include "scene/RndConvexHull.h"
// A mesh that belongs to a model and moves with it.
struct TRndMeshStatic : public TRndMesh, public TRndStaticRenderable
{
private:
	TRndSector* m_pRootSector;
	TRndConvexHull m_sunSweep;
	friend struct TRndModel; friend struct TRndGeometry;
	friend struct TRndProcGeometryAgent; friend struct TRndSortingAgent; friend struct TRndSector;

public:
	TRndMeshStatic();
	void LoadFromArchive(TArchive& archive, TResource<TRndMaterial>* ppParentModelMaterials, bool ignoreMaterials);
	void MemoryImagePostLoad();
	void SetupFlagsAndPatchClothMeshes();
	void CreateFromTemplate(const TRndMeshStatic* pTemplate, const TResource<TRndModel>& pParentModel);
	bool IsValidForCurrentCamera(TRndCameraBase* pCamera) const { return IsInvisible() ? false : IsMeshValidForCamera(pCamera); }
	virtual ~TRndMeshStatic();
	virtual void Render();
	virtual void PrepareRender();
	virtual void AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint);
	virtual void RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType);
	virtual void SynchronizeForMultiThreading();
	virtual void AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex);
	virtual void AddStateFlag(unsigned int flag, const unsigned int threadIndex);
	virtual void RemoveStateFlag(unsigned int flag, const unsigned int threadIndex);
	virtual void SetVisibilityForNormalCameras(bool bIsVisible);
	virtual void SetVisibilityForReflectionCameras(bool bIsVisible);
	virtual bool IsCurrentlyVisibleToCamera() const;
	virtual void SetReflectionPlane(TRndReflectionPlane* plane);
};
// A mesh with a transform of its own, which is culled and assigned to sectors separately from its model.
struct TRndMeshDynamic : public TRndMesh, public TRndDynamicRenderable
{
	virtual void Render(); // override, rndmesh.cpp:285
	virtual void PrepareRender();
	void CreateFromTemplate(const TRndMeshStatic* pTemplate, const TResource<TRndModel>& pParentModel); // rndmesh.cpp:991
	virtual void AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint); // override, rndmesh.cpp:1247
	virtual void RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType); // override, rndmesh.cpp:1282
	virtual void SynchronizeForMultiThreading(); // override, rndmesh.cpp:1358
	virtual void AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex); // override, rndmesh.cpp:1337
	virtual void AddStateFlag(unsigned int flag, const unsigned int threadIndex); // override, rndmesh.cpp:1313
	virtual void RemoveStateFlag(unsigned int flag, const unsigned int threadIndex); // override, rndmesh.cpp:1325
	TRndMeshDynamic(); // rndmesh.cpp:63
	virtual ~TRndMeshDynamic();
	bool AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame); // rndmesh.cpp:1226
	virtual void SetReflectionPlane(TRndReflectionPlane* plane); // override, rndmesh.cpp:1350
};

struct TRndGeometryRef;
struct TRndMeshRef : public TRndDynamicRenderable
{
	friend struct TRndModel; friend struct TRndGeometry; friend struct TRndSortingAgent;
private:
	const TRndMesh* m_pTemplate;
	TRndGeometryRef* m_pGeometries;
public:
	TRndGeometryRef* GetGeometryList() const;
	TRndGeometryRef* GetGeometry(unsigned short idx) const;
	virtual void Render(); // override, rndmesh.cpp:296
	virtual void PrepareRender();
	void CreateFromTemplate(const TRndMeshStatic* pTemplate); // rndmesh.cpp:888
	virtual void AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint); // override, rndmesh.cpp:1384
	virtual void RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType); // override, rndmesh.cpp:1426
	virtual void SynchronizeForMultiThreading(); // override, rndmesh.cpp:1456
	virtual ~TRndMeshRef(); // override, rndmesh.cpp:159
	virtual void MapUnloadCleanup(); // override, rndmesh.cpp:916
	bool AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame); // rndmesh.cpp:1368
	const TIDString& GetNameID() const { return m_pTemplate->GetNameID(); }
	const char* GetName() const;
	TRndMeshRef(const char* modelName, const char* meshName); // rndmesh.cpp:69
	TRndMeshRef(const TRndMeshStatic* pMesh); // rndmesh.cpp:127
	virtual void MarkForDeletion(); // override, rndmesh.cpp:1419
	virtual bool IsCurrentlyVisibleToCamera() const; // override, rndmesh.cpp:166
};
// Returns the mesh name in the form that is fast to compare.
inline const TIDString& TRndMesh::GetNameID() const { return m_name; }
inline unsigned int TRndMesh::GetFlags(unsigned int flags) const { return m_flags & flags; }
// Returns the mesh this one is an instance of, or NULL for an original mesh.
inline const TRndMeshStatic* TRndMesh::GetTemplate() const { return m_pTemplate; }
inline const char* TRndMesh::GetName() const { return m_pName; }
inline unsigned short TRndMesh::GetNumGeometries() const { return m_numGeometries; }
inline TRndGeometry* TRndMesh::GetGeometryList() const { return m_pGeometries; }
inline TResource<TRndMaterial>* TRndMesh::GetMaterialList() const { return m_pMaterials; }
// Nothing to prepare here: the world matrix is set for each geometry separately.
inline void TRndMeshStatic::PrepareRender() {} // FUNCTION: SHH 0x1104f5b0
inline void TRndMeshDynamic::PrepareRender() {} // FUNCTION: SHH 0x1104f6c0
inline void TRndMeshRef::PrepareRender() {} // FUNCTION: SHH 0x1104f830
inline TRndMeshDynamic::~TRndMeshDynamic() {} // FUNCTION: SHH 0x1104f710

#endif
