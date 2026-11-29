// RndMesh.h -- a model's meshes. Partial: TRndMesh, and TRndMeshStatic as far as this tree uses it.
#ifndef RNDMESH_H
#define RNDMESH_H

#include "../../../Standard/StdIDString.hpp"

template <class T> struct TResource;
struct TRndMaterial;
struct TRndGeometry;
struct TRndMeshStatic;
struct TRndClothMesh;
struct TRndCameraBase;
struct TRndClothMeshInterface;
struct TRndMesh {
	// vfptr /* +0x000 */, 1-slot vtable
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

// Partial: the second base (TRndStaticRenderable, at +0x34 in the X360 build) and the members are not declared yet;
// nothing here may depend on the layout.
struct TRndMeshStatic : public TRndMesh /* +0x0 */
{
};

#endif
