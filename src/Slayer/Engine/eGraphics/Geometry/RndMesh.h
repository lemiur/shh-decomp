// RndMesh.h -- a model's meshes. Partial: TRndMesh, and TRndMeshStatic as far as this tree uses it.
#ifndef RNDMESH_H
#define RNDMESH_H

#include "../../../Standard/StdIDString.hpp"
#include "RndRenderable.h"

template <class T> struct TResource;
struct TRndMaterial;
struct TRndGeometry;
struct TRndMeshStatic;
struct TRndClothMesh;
struct TRndCameraBase;
struct TRndClothMeshInterface;
struct TRndMesh {
	// vfptr /* +0x000 */, 1-slot vtable
	friend struct TRndModel;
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
	bool IsMeshValidForCamera(TRndCameraBase* pCamera) const; // rndmesh.cpp:46
	void CreatePlatformSpecificBlendShapeData(); // rndmesh.cpp:855
	void DestroyPlatformSpecificBlendShapeData(); // rndmesh.cpp:876
public:
	virtual ~TRndMesh(); // vtbl slot 0, rndmesh.cpp:198
























































































	const TRndMeshStatic* GetTemplate() const; // rndmesh.h:124

	const TIDString& GetNameID() const; // rndmesh.h:126
	const char* GetName() const; // rndmesh.h:127

	unsigned short GetNumGeometries() const; // rndmesh.h:129
	TResource<TRndMaterial>& GetMaterial(unsigned short idx) const; // rndmesh.cpp:222
	const TRndGeometry* GetGeometry(unsigned short idx) const; // rndmesh.cpp:257
private:
	TRndGeometry* GetGeometry(unsigned short idx); // rndmesh.cpp:248
public:
	TRndClothMeshInterface* GetClothMeshInterface(); // rndmesh.cpp:267
private:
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

// The model and mesh embed this hull. Its declaration belongs with the scene hull methods.
struct TRndConvexHull
{
protected:
	unsigned short m_memoryOwned;
private:
	unsigned short m_numPlanes;
	TPlane* m_pPlanes;
	TIDString m_name;
	unsigned short m_numVertices;
	unsigned short m_planeFlags;
	TVector* m_pVertices;
	TBoundSphere m_bound;

	TRndConvexHull& operator=(const TRndConvexHull&);
public:
	TRndConvexHull();
	~TRndConvexHull();
	void LoadFromArchive(TArchive& archive);
};

struct TRndMeshStatic : public TRndMesh, public TRndStaticRenderable
{
private:
	TRndSector* m_pRootSector;
	TRndConvexHull m_sunSweep;
	friend struct TRndModel;

public:
	TRndMeshStatic();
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

inline const TIDString& TRndMesh::GetNameID() const { return m_name; }
inline unsigned int TRndMesh::GetFlags(unsigned int flags) const { return m_flags & flags; }

#endif
