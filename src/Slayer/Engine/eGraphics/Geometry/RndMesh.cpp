#include "RenderAPI.h"
#include "RndGeometry.h"
#include "Material/RndMaterial.h"
#include "../system/rndDeviceManager.h"
#include "StdAssert.h"
namespace
{
	enum { MESH_DEFAULT_FLAGS = 0xB38, MESH_VISIBLE = 0x100,
		MESH_HIDE_NORMAL_CAMERAS = 0x8000, MESH_HIDE_REFLECTION_CAMERAS = 0x10000 };
	enum { HAS_VISUAL_HINTS = 0x200000, MESH_SEPARATE_VISIBILITY = 0x2, PC_CURRENT_CAMERA = 127, RND_MESH_FLAG_IS_INSTANCE = 0x1, RND_MESH_FLAG_USES_CUSTOMIZED_MATERIAL = 0x4 };
}
#include "RndClothMesh.h"
#include <new>
TRndMeshStatic::TRndMeshStatic() // FUNCTION: SHH 0x110495a0
{
	SetRenderableType(RND_RENDERABLE_MESH);

	m_pRootSector = 0;
}
#include "Geometry/rndModel.h"

// Nothing to release beyond the members and what TRndMesh frees.
TRndMeshStatic::~TRndMeshStatic() // FUNCTION: SHH 0x11049630
{
}

// Returns whether any view or reflection camera has seen this mesh this frame, not only the current one. A mesh
// without its own visibility data uses the result of its model.
bool TRndMeshStatic::IsCurrentlyVisibleToCamera() const // FUNCTION: SHH 0x110496c0
{
	if (m_flags & MESH_SEPARATE_VISIBILITY)
	{
		TRndSMData mask(0);
		mask.SetBit(PC_CURRENT_CAMERA);
		return (m_smFlags & mask) != 0;
	}
	return m_pParent->IsCurrentlyVisibleToCamera();
}




// Returns false if this mesh is hidden from the given kind of camera: normal, reflection or any. Lights ignore
// the general visibility flag, so a mesh can be invisible and still cast a shadow.
bool TRndMesh::IsMeshValidForCamera(TRndCameraBase* pCamera) const // FUNCTION: SHH 0x11049780
{
	if (!pCamera->IsLight() && !(m_flags & MESH_VISIBLE))
		return false;

	bool bReflection = pCamera->IsReflection();
	if (!bReflection && (m_flags & MESH_HIDE_NORMAL_CAMERAS))
		return false;
	if (bReflection == true && (m_flags & MESH_HIDE_REFLECTION_CAMERAS))
		return false;
	return true;



}

// Only sets the renderable type; CreateFromTemplate() does the real setup.
TRndMeshDynamic::TRndMeshDynamic() // FUNCTION: SHH 0x11049810
{
	SetRenderableType(RND_RENDERABLE_MESH);
}

#include "../../../StdGlobal/EGInterface.h"
TRndMeshRef::TRndMeshRef(const char* modelName, const char* meshName) // FUNCTION: SHH 0x11049880
{
	m_lodBitField = 0xffffffff;
	m_lodScale = 1.0f;
	m_pTemplate = 0;
	m_pGeometries = 0;
	SetRenderableType(RND_RENDERABLE_MESH_REF);
	if (TResourceManager::s_bUseResourceManager)
	{
		TResource<TRndModel> pTemplate;
		IStandard->base.pIF->Res()->GetResource(pTemplate, modelName, RESOURCETYPE_MODEL);
		IStandard->base.pIF->Res()->Lock(pTemplate);




		ASSERTMSG(pTemplate.IsPtrValid(), TString("Model '%s' does not exist!", modelName));
		if (pTemplate.IsPtrValid())
		{
			unsigned short numMeshes = pTemplate->m_numMeshes;
			TRndMeshStatic* pMesh = pTemplate->m_pMeshes;
			TIDString name(meshName);
			for (unsigned short i = 0; i < numMeshes; i++)
			{
				if (pMesh->GetNameID() == name)
				{
					TBoundBox boundBox;
					TBoundSphere boundSphere;
					pMesh->GetBoundBox(boundBox);
					pMesh->GetBoundSphere(boundSphere);
					InitBoundSphereAndBoundBox(boundSphere, boundBox);
					SetTemplateBoundSphere(boundSphere);
					CreateFromTemplate(pMesh);
					break;
				}
				pMesh++;
			}










			ASSERTMSG(m_pTemplate, TString("Mesh '%s' does not exist!", meshName));
		}
	}
	SetAsStatic();
	ClearSkinningFlags();
}



// Creates a reference to the template of an existing mesh. It draws the same geometry and materials at a
// position of its own, with no level of detail limits and no skinning.
TRndMeshRef::TRndMeshRef(const TRndMeshStatic* pMesh) // FUNCTION: SHH 0x11049ec0
{
	m_lodBitField = 0xffffffff;
	m_lodScale = 1.0f;
	m_pTemplate = 0;
	m_pGeometries = 0;
	SetRenderableType(RND_RENDERABLE_MESH_REF);
	const TRndMeshStatic* pTemplate = pMesh->GetTemplate();
	TBoundBox bbox;
	TBoundSphere bsphere;
	pTemplate->GetBoundBox(bbox);
	pTemplate->GetBoundSphere(bsphere);
	InitBoundSphereAndBoundBox(bsphere, bbox);
	SetTemplateBoundSphere(bsphere);
	CreateFromTemplate(pTemplate);








	ASSERT(m_pTemplate);
	SetAsStatic();
	ClearSkinningFlags();
}




// Deletes the geometry references. The template mesh with the real vertex data is not touched.
TRndMeshRef::~TRndMeshRef() // FUNCTION: SHH 0x1104a180
{
	delete[] m_pGeometries;
}


// Returns whether any view or reflection camera has seen this reference this frame, not only the current one.
bool TRndMeshRef::IsCurrentlyVisibleToCamera() const // FUNCTION: SHH 0x1104a230
{
	TRndSMData mask(0);
	mask.SetBit(PC_CURRENT_CAMERA);
	return (m_smFlags & mask) != 0;
}


// Starts as an empty mesh that is visible, receives light and casts shadows.
TRndMesh::TRndMesh() // FUNCTION: SHH 0x1104a2d0
{
	m_pName = 0;
	m_flags = MESH_DEFAULT_FLAGS;
	m_shadowmapDepthBias = 0.0f;
	m_sortBias = 0.0f;
	m_numGeometries = 0;
	m_pGeometries = 0;
	m_pMaterials = 0;
	m_pTemplate = 0;
	m_pClothMesh = 0;








}

// Frees the geometry and the cloth. The name and the materials are freed only by the original mesh, because
// instances share them.
TRndMesh::~TRndMesh() // FUNCTION: SHH 0x1104a360
{

	if (m_pName && !(m_flags & RND_MESH_FLAG_IS_INSTANCE))
	{
		delete[] m_pName;
	}
	if (m_pGeometries)
	{
		delete[] m_pGeometries;
		m_pGeometries = 0;
		if (!(m_flags & RND_MESH_FLAG_IS_INSTANCE))
		{
			delete[] m_pMaterials;
		}
		m_pMaterials = 0;
	}
	if (m_pClothMesh)
		delete m_pClothMesh;
	DestroyPlatformSpecificBlendShapeData();
}


// Returns the material of one geometry. Every geometry has exactly one material, with the same index.
TResource<TRndMaterial>& TRndMesh::GetMaterial(unsigned short idx) const // FUNCTION: SHH 0x1104a4c0
{
	ASSERTMSG(idx < m_numGeometries, TString("Invalid material index %d. The number of materials for this mesh is %d!!Trying to get out-of-range material", idx, m_numGeometries));
	ASSERTMSG(m_pMaterials, TString("Materials is NULL for this mesh!! This mesh might not be loaded correctly!"));
	return m_pMaterials[idx];
}

// Replaces the material of one geometry. On an instance this changes the list it shares with its template,
// unless EnableMaterialCustomization() was called first.
void TRndMesh::SetMaterial(unsigned short idx, TResource<TRndMaterial>& pMaterial) // FUNCTION: SHH 0x1104a660
{
	ASSERTMSG(idx < m_numGeometries, TString("Invalid material index %d. The number of materials for this mesh is %d!!Trying to get out-of-range material", idx, m_numGeometries));
	ASSERTMSG(m_pMaterials, TString("Materials is NULL for this mesh!! This mesh might not be loaded correctly!"));
	ASSERTMSG(pMaterial.IsPtrValid(), TString("Trying to set material to NULL"));

	if (m_pMaterials[idx].IsPtrValid())
		m_pMaterials[idx]->DetachFromRenderable(&m_pGeometries[idx]);

	m_pMaterials[idx] = pMaterial;
	pMaterial->AttachToRenderable(&m_pGeometries[idx]);
}




// Returns one geometry of this mesh; an index out of range asserts.
TRndGeometry* TRndMesh::GetGeometry(unsigned short idx) // FUNCTION: SHH 0x1104a970
{
	ASSERTMSG(idx < m_numGeometries, TString("Invalid geometry index %d. The number of geometries for this mesh is %d!!Trying to get out-of-range geometry", idx, m_numGeometries));
	ASSERTMSG(m_pGeometries, TString("Geometry is NULL for this mesh!! This mesh might not be loaded correctly!"));
	return &m_pGeometries[idx];
}


// Returns one geometry of this mesh for reading; an index out of range asserts.
const TRndGeometry* TRndMesh::GetGeometry(unsigned short idx) const // FUNCTION: SHH 0x1104ab20
{
	ASSERTMSG(idx < m_numGeometries, TString("Invalid geometry index %d. The number of geometries for this mesh is %d!!Trying to get out-of-range geometry", idx, m_numGeometries));
	ASSERTMSG(m_pGeometries, TString("Geometry is NULL for this mesh!! This mesh might not be loaded correctly!"));
	return &m_pGeometries[idx];
}



// Returns the cloth simulation of this mesh, or NULL if it is not made of cloth.
TRndClothMeshInterface* TRndMesh::GetClothMeshInterface() // FUNCTION: SHH 0x1104acd0
{
	return m_pClothMesh;
}


// Draws every geometry of the mesh at once, each with its own material.
void TRndMeshStatic::Render() // FUNCTION: SHH 0x1104acf0 // The material dereference helper gives the render loop a different frame.
{
	for (unsigned int i = 0; i < m_numGeometries; ++i)
	{
		m_pMaterials[i]->Enable();
		m_pMaterials[i]->Render(&m_pGeometries[i]);
	}
}


// Draws every geometry of the mesh at once, each with its own material.
void TRndMeshDynamic::Render() // FUNCTION: SHH 0x1104ad70 // The material dereference helper gives the render loop a different frame.
{
	for (unsigned int i = 0; i < m_numGeometries; ++i)
	{
		m_pMaterials[i]->Enable();
		m_pMaterials[i]->Render(&m_pGeometries[i]);
	}
}


// Draws the geometry references, using the materials of the template mesh.
void TRndMeshRef::Render() // FUNCTION: SHH 0x1104adf0
{
	for (unsigned int i = 0; i < m_pTemplate->m_numGeometries; ++i)
	{
		m_pTemplate->m_pMaterials[i]->Enable();
		m_pTemplate->m_pMaterials[i]->Render(&m_pGeometries[i]);
	}
}

// Finishes a mesh that was loaded as part of a memory image: turns the stored material indices into the
// materials of the model, and completes its geometries and cloth.
void TRndMeshStatic::MemoryImagePostLoad() // FUNCTION: SHH 0x1104ae90
{
	m_name = TIDString(m_pName);
	bool bHasBlendShapes = false;
	TRndModel* pModel = static_cast<TRndModel*>(const_cast<TRndStaticRenderable*>(m_pParent));
	if (pModel->m_flags & 0x80)
		m_flags |= RND_MESH_FLAG_IS_INSTANCE;

	for (unsigned int i = 0; i < m_numGeometries; ++i)
	{
		m_pMaterials[i] = pModel->m_pModelMaterials[reinterpret_cast<unsigned int>(m_pMaterials[i].m_pResBase)];
		TRndGeometry* pGeom = &m_pGeometries[i];
		pGeom->SetParent(this);
		pGeom->MemoryImagePostLoad();
		if (m_pMaterials[i].GetPtr())
			m_pMaterials[i]->AttachToRenderable(pGeom);
		if (m_pGeometries[i].m_blendShapeData.m_numBlendShapes)
			bHasBlendShapes = true;
	}
	if (m_pClothMesh)
	{
		SetupFlagsAndPatchClothMeshes();
		m_pClothMesh->MemoryImagePostLoad();
	}
	if (m_flags & 0x20000)
		SetIsAWeatherBlocker();
	if (bHasBlendShapes)
		CreatePlatformSpecificBlendShapeData();
}






















// Marks a cloth mesh and everything above it as needing new vertices every frame, and connects the cloth to its
// geometry. Its vertices are in world space, so it is not skinned. Does nothing for other meshes.
void TRndMeshStatic::SetupFlagsAndPatchClothMeshes() // FUNCTION: SHH 0x1104b0a0
{
	if (m_pClothMesh)
	{
		m_stateFlags += 0x4000a00;
		m_stateFlags -= 0x1000;
		TRndRenderable* pParent = const_cast<TRndStaticRenderable*>(m_pParent);
		while (pParent)
		{
			pParent->m_stateFlags += 0xa00;
			pParent = const_cast<TRndStaticRenderable*>(pParent->m_pParent);
		}






		ASSERT(m_numGeometries == 1);
		m_pGeometries[0].m_stateFlags += 0x4000a00;
		m_pGeometries[0].m_stateFlags -= 0x1000;
		m_pClothMesh->m_pParentMesh = this;
		m_pClothMesh->m_pGeometry = m_pGeometries;
	}
}







// Reads one mesh from a model file: name, level of detail, lighting and shadow options, mirror visibility,
// lightmap use, bounds, cloth and geometries. Each geometry gets its material from ppParentModelMaterials,
// unless ignoreMaterials is set. Many options are missing in older file versions.
void TRndMeshStatic::LoadFromArchive(TArchive& archive, TResource<TRndMaterial>* ppParentModelMaterials, bool ignoreMaterials) // FUNCTION: SHH 0x1104b1b0
{
	unsigned int meshTag;
	archive << meshTag;
	unsigned int nameLength;
	archive << nameLength;
	if (m_pName)
		delete[] m_pName;
	m_pName = array_pool_new<char>(nameLength);
	archive.Serialize(m_pName, nameLength);
	m_name = TIDString(m_pName);
	unsigned int bitField;
	archive << bitField;
	if (archive.version > 0xb0013)
	{
		archive << m_lodScale;
	}
	if (archive.version > 0xb0001)
	{
		bool lodDecidedByParent;
		archive << lodDecidedByParent;
		if (lodDecidedByParent)
			m_flags |= 0x800;
	}
	if (archive.version > 0xb0003)
	{
		if (bitField == 0xff)
			m_lodBitField = 0xffffffff;
		else
			m_lodBitField = bitField;
	}
	if (archive.version > 0xb0000)
	{
		bool isCameraVisible;
		archive << isCameraVisible;
		if (isCameraVisible)
			m_flags |= 0x100;
		else
			m_flags &= ~0x100;
		if (archive.version > 0xb002f)
		{
			unsigned int mirrorGroup;
			archive << mirrorGroup;
			int mirrorRenderGroup = static_cast<int>(mirrorGroup);
			switch (mirrorRenderGroup)
			{
			case 0:
				m_flags &= ~0x8000;
				m_flags &= ~0x10000;
				break;
			case 1:
				m_flags &= ~0x8000;
				m_flags |= 0x10000;
				break;
			case 2:
				m_flags &= ~0x10000;
				m_flags |= 0x8000;
				break;
			default:





















				ASSERTMSG(FALSE, "Unknown mirror render mode!");
				break;
			}
		}
		bool isRTLightReceiver;
		archive << isRTLightReceiver;
		if (isRTLightReceiver)
			m_flags |= 0x10;
		else
			m_flags &= ~0x10;
		bool isRTShadowCaster;
		archive << isRTShadowCaster;
		if (isRTShadowCaster)
			m_flags |= 0x8;
		else
			m_flags &= ~0x8;
		bool isRTSunLightReceiver;
		archive << isRTSunLightReceiver;
		if (isRTSunLightReceiver)
			m_flags |= 0x20;
		else
			m_flags &= ~0x20;
		if (!(m_flags & 2))
			m_flags |= 0x20;
		if (archive.version > 0xb0013)
		{
			bool isVtxSunlightReceiver;
			archive << isVtxSunlightReceiver;
			if (isVtxSunlightReceiver)
				m_flags |= 0x40;
			else
				m_flags &= ~0x40;
			unsigned int sunlightTechUlong;
			archive << sunlightTechUlong;
			bool usesHighQualityShadowmapping;
			archive << usesHighQualityShadowmapping;
			if (usesHighQualityShadowmapping)
				m_flags |= 0x80;
			else
				m_flags &= ~0x80;
		}
		if (archive.version > 0xb0029)
		{
			bool canBeFogged;
			archive << canBeFogged;
			if (canBeFogged)
				m_stateFlags += 0x2000;
			else
				m_stateFlags -= 0x2000;
		}
		else
		{
			m_stateFlags += 0x2000;
		}
		if (m_pParent)
		{
			TRndRenderable* pParent = const_cast<TRndStaticRenderable*>(m_pParent);
			if (m_stateFlags & 0x2000)
				pParent->m_stateFlags += 0x2000;
			else
				pParent->m_stateFlags -= 0x2000;
		}
		bool isPPLightReceiver;
		archive << isPPLightReceiver;
		bool isPPShadowCaster;
		archive << isPPShadowCaster;
	}
	else
	{
		bool isShadowCaster;
		archive << isShadowCaster;
		if (isShadowCaster)
			m_flags |= 0x8;
		else
			m_flags &= ~0x8;
		m_flags |= 0x10;
		bool isSunLightReceiver;
		archive << isSunLightReceiver;
		if (isSunLightReceiver)
			m_flags |= 0x20;
	}
	if (archive.version >= 0xb0034)
	{
		bool isWeatherOccluder;
		archive << isWeatherOccluder;
		if (isWeatherOccluder)
			m_flags |= 0x20000;
		else
			m_flags &= ~0x20000;
	}
	if (archive.version > 0xb0019)
	{
		bool isUsingLightmaps;
		archive << isUsingLightmaps;
		if (isUsingLightmaps)
			m_flags |= 0x1000;
		unsigned int lightmapUsageTypeUlong;
		archive << lightmapUsageTypeUlong;
		int lightmapUsage = static_cast<int>(lightmapUsageTypeUlong);
		if (lightmapUsage == 2)
			m_flags |= 0x4000;
		else if (lightmapUsage == 1)
			m_flags |= 0x2000;
		float lightmapQuality;
		archive << lightmapQuality;
	}
	archive << m_shadowmapDepthBias;
	archive << m_sortBias;
	if (archive.version > 0xb0009)
	{
		bool doPreserveAsIndividualObject;
		archive << doPreserveAsIndividualObject;
	}
	TBoundSphere sphere;
	TBoundBox box;
	archive << sphere.m_center.x;
	archive << sphere.m_center.y;
	archive << sphere.m_center.z;
	archive << sphere.m_radius;
	archive << box.m_vMin.x;
	archive << box.m_vMin.y;
	archive << box.m_vMin.z;
	archive << box.m_vMax.x;
	archive << box.m_vMax.y;
	archive << box.m_vMax.z;
	InitBoundSphereAndBoundBox(sphere, box);
	if (archive.version > 0xb0015)
	{
		unsigned int numOfClothMeshes;
		archive << numOfClothMeshes;
		if (numOfClothMeshes == 1)
		{
			m_pClothMesh = pool_new<TRndClothMesh>();
			m_stateFlags += 0x800;
			m_pClothMesh->LoadFromArchive(archive);
		}
	}
	archive << m_numGeometries;
	m_pGeometries = array_pool_new<TRndGeometry>(m_numGeometries);
	m_pMaterials = array_pool_new<TResource<TRndMaterial> >(m_numGeometries);
	bool bUsesBlendShapes = false;
	for (unsigned short i = 0; i < m_numGeometries; i++)
	{
		m_pMaterials[i] = 0;
		m_pGeometries[i].SetTransformParent(GetTransformParent());
		m_pGeometries[i].SetParent(this);
		m_pGeometries[i].LoadFromArchive(archive);
		if (m_pGeometries[i].m_blendShapeData.m_numBlendShapes)
			bUsesBlendShapes = true;
		if (m_flags & 2)
			m_pGeometries[i].SetAsStaticProp();
		else
			m_pGeometries[i].SetAsProp();
	}
	if (m_pClothMesh)
		SetupFlagsAndPatchClothMeshes();
	if (bUsesBlendShapes)
		CreatePlatformSpecificBlendShapeData();
	for (unsigned short i = 0; i < m_numGeometries; i++)
	{
		unsigned int materialID;
		archive << materialID;
		if (!ignoreMaterials)
		{
			m_pMaterials[i] = ppParentModelMaterials[materialID];
			m_pMaterials[i]->AttachToRenderable(&m_pGeometries[i]);
		}
	}
	if (archive.version > 0xb0000)
	{
		unsigned int numColors;
		archive << numColors;
		unsigned int colors[2048];
		while (numColors)
		{
			unsigned int numColorsToRead = (numColors < 2048) ? numColors : 2048;
			archive.Serialize(colors, numColorsToRead * sizeof(unsigned int));
			numColors -= numColorsToRead;
		}
	}
	if (m_flags & 0x20000)
		SetIsAWeatherBlocker();
	if (m_flags & 2)
		SetAsStaticProp();
	else
		SetAsProp();
	if (m_pParent)
	{
		TRndRenderable* pParent = const_cast<TRndStaticRenderable*>(m_pParent);
		while (pParent)
		{
			pParent = const_cast<TRndStaticRenderable*>(pParent->m_pParent);
		}
	}
}
























































































// Gives this instance its own copy of the template's material list, so that SetMaterial() no longer affects
// other instances. An oddity: it never sets the flag that DisableMaterialCustomization() and
// RestoreMaterialsFromTemplate() check in their asserts.
void TRndMesh::EnableMaterialCustomization() // FUNCTION: SHH 0x1104c090
{ ASSERTMSG((m_flags & RND_MESH_FLAG_USES_CUSTOMIZED_MATERIAL)==0, TString("Material customization is already enabled"));
	ASSERTMSG(m_pMaterials, TString("Cannot enable material customization on an unitialized object"));
	ASSERTMSG(m_pTemplate, TString("m_pTemplate is NULL"));

	m_pMaterials = new TResource<TRndMaterial>[m_numGeometries];
	for (unsigned short i = 0; i < m_numGeometries; ++i)
		m_pMaterials[i] = m_pTemplate->GetMaterial(i);
}






// Deletes this instance's own material list and goes back to sharing the list of the template.
void TRndMesh::DisableMaterialCustomization() // FUNCTION: SHH 0x1104c380
{ ASSERTMSG((m_flags & RND_MESH_FLAG_USES_CUSTOMIZED_MATERIAL)!=0, TString("Material customization is already disabled"));
	ASSERTMSG(m_pMaterials, TString("Cannot disable material customization on an unitialized object"));
	ASSERTMSG(m_pTemplate, TString("m_pTemplate is NULL"));

	delete[] m_pMaterials;
	m_pMaterials = m_pTemplate->GetMaterialList();
}



// Makes this mesh an instance of a template. Vertices, indices, name and materials are shared with the
// template; the geometry objects are copied, and a cloth gets its own simulation.
inline void TRndMesh::_CreateFromTemplate(const TRndMeshStatic* pTemplate) // FUNCTION: SHH 0x1104fad0
{
	m_flags = pTemplate->m_flags;
	m_pName = const_cast<char*>(pTemplate->GetName());
	m_name = pTemplate->m_name;
	m_shadowmapDepthBias = pTemplate->m_shadowmapDepthBias;
	m_sortBias = pTemplate->m_sortBias;
	m_numGeometries = pTemplate->GetNumGeometries();
	if (pTemplate->m_pClothMesh)
		m_pClothMesh = TRndClothMesh::CreateFromTemplate(pTemplate->m_pClothMesh);
	else
		m_pClothMesh = 0;

	m_pGeometries = new TRndGeometry[m_numGeometries];
	TRndGeometry* pSrcGeom = pTemplate->m_pGeometries;
	for (unsigned short i = 0; i < m_numGeometries; ++i)
	{
		m_pGeometries[i] = pSrcGeom[i];
		m_pGeometries[i].m_pVtxStreams = new TRndVtxStream[m_pGeometries[i].m_numVtxStreams];
		for (unsigned int j = 0; j < m_pGeometries[i].m_numVtxStreams; ++j)
			m_pGeometries[i].m_pVtxStreams[j] = pSrcGeom[i].m_pVtxStreams[j];
		m_pGeometries[i].SetFlags(1);
	}
	m_pMaterials = pTemplate->GetMaterialList();
	for (unsigned short i = 0; i < m_numGeometries; ++i)
		m_pMaterials[i]->AttachToRenderable(&m_pGeometries[i]);
	m_flags |= RND_MESH_FLAG_IS_INSTANCE;
	m_pTemplate = pTemplate;
}



































// Does nothing on PC.
void TRndMesh::CreatePlatformSpecificBlendShapeData() // FUNCTION: SHH 0x1104c5d0
{















}


// Does nothing on PC.
void TRndMesh::DestroyPlatformSpecificBlendShapeData() // FUNCTION: SHH 0x1104c5e0
{






}

// Creates one geometry reference for each geometry of the template and connects them to its materials. The
// references are not skinned and never get new vertices.
void TRndMeshRef::CreateFromTemplate(const TRndMeshStatic* pTemplate) // FUNCTION: SHH 0x1104c5f0
{
	m_pTemplate = pTemplate;
	m_pGeometries = new TRndGeometryRef[pTemplate->m_numGeometries];
	CopyFlags(pTemplate);
	AddStateFlag(0x80, 0);
	AddStateFlag(0x1000000, 0);
	for (unsigned short i = 0; i < pTemplate->m_numGeometries; ++i)
	{
		m_pGeometries[i].SetParent(this);
		m_pGeometries[i].SetTransformParent(this);
		m_pGeometries[i].SetTemplate(&pTemplate->m_pGeometries[i]);
		pTemplate->m_pMaterials[i]->AttachToRenderable(&m_pGeometries[i]);
		m_pGeometries[i].ClearSkinningFlags();
	}
	m_stateFlags -= 0x200;
}









// Deletes the persistent visual hints of this mesh and of all its geometries when the map is unloaded, except
// those in the global heap.
void TRndMeshRef::MapUnloadCleanup() // FUNCTION: SHH 0x1104c840
{
	unsigned short iGeom;
	for (int hintIdx = 0; hintIdx < static_cast<int>(sizeof(m_visualHints) / sizeof(m_visualHints[0])); ++hintIdx)
		m_visualHints[hintIdx].OnMapUnload();
	for (iGeom = 0; iGeom < m_pTemplate->m_numGeometries; ++iGeom)
		m_pGeometries[iGeom].MapUnloadCleanup();

}


// Makes this mesh an instance of a template mesh inside the given model. The geometries move with the model,
// and the fog setting is passed on to the model and the geometries.
void TRndMeshStatic::CreateFromTemplate(const TRndMeshStatic* pTemplate, const TResource<TRndModel>& pParentModel) // FUNCTION: SHH 0x1104c8d0
{
	CopyFlags(pTemplate);
	m_lodBitField = pTemplate->m_lodBitField;
	m_lodScale = pTemplate->m_lodScale;
	TBoundBox boundBox;
	TBoundSphere boundSphere;
	pTemplate->GetBoundSphere(boundSphere);
	pTemplate->GetBoundBox(boundBox);
	InitBoundSphereAndBoundBox(boundSphere, boundBox);
	if (pParentModel.IsPtrValid())
	{
		SetTransformParent(pParentModel.GetPtr());
		SetParent(pParentModel.GetPtr());
	}
	_CreateFromTemplate(pTemplate);
	for (unsigned short i = 0; i < m_numGeometries; ++i)
	{
		m_pGeometries[i].SetParent(this);
		m_pGeometries[i].SetTransformParent(GetTransformParent());
	}
	if (m_pClothMesh)
	{
		m_pClothMesh->m_pParentMesh = this;












		ASSERT(m_numGeometries == 1);
		m_pClothMesh->m_pGeometry = m_pGeometries;
	}
	TRndStaticRenderable* pParent = const_cast<TRndStaticRenderable*>(m_pParent);
	if (m_stateFlags & 0x2000)
	{
		if (pParent)
			pParent->m_stateFlags += 0x2000;
		for (unsigned short i = 0; i < m_numGeometries; ++i)
			m_pGeometries[i].m_stateFlags += 0x2000;
	}
	else
	{
		if (pParent)
			pParent->m_stateFlags -= 0x2000;
		for (unsigned short i = 0; i < m_numGeometries; ++i)
			m_pGeometries[i].m_stateFlags -= 0x2000;
	}
}






// Makes this mesh an instance of a template mesh that can move on its own: the geometries follow the mesh
// instead of the model, and it is culled and assigned to sectors separately.
void TRndMeshDynamic::CreateFromTemplate(const TRndMeshStatic* pTemplate, const TResource<TRndModel>& pParentModel) // FUNCTION: SHH 0x1104cdf0
{
	CopyFlags(pTemplate);
	m_lodBitField = pTemplate->m_lodBitField;
	m_lodScale = pTemplate->m_lodScale;
	TBoundBox boundBox;
	TBoundSphere boundSphere;
	pTemplate->GetBoundBox(boundBox);
	pTemplate->GetBoundSphere(boundSphere);
	InitBoundSphereAndBoundBox(boundSphere, boundBox);
	SetTemplateBoundSphere(boundSphere);
	if (pParentModel.IsPtrValid())
	{
		SetParent(pParentModel.GetPtr());
	}
	_CreateFromTemplate(pTemplate);
	for (unsigned short i = 0; i < m_numGeometries; ++i)
	{
		m_pGeometries[i].SetParent(this);
		m_pGeometries[i].SetTransformParent(this);
	}
	TRndStaticRenderable* pParent = const_cast<TRndStaticRenderable*>(m_pParent);
	if (m_stateFlags & 0x2000)
	{
		if (pParent)
			pParent->m_stateFlags += 0x2000;
		for (unsigned short i = 0; i < m_numGeometries; ++i)
			m_pGeometries[i].m_stateFlags += 0x2000;
	}
	else
	{
		if (pParent)
			pParent->m_stateFlags -= 0x2000;
		for (unsigned short i = 0; i < m_numGeometries; ++i)
			m_pGeometries[i].m_stateFlags -= 0x2000;
	}
	EnableFrustumCulling();
	MakeSectorable();
}
















// Undoes all SetMaterial() calls on an instance with its own material list, and keeps that list.
void TRndMesh::RestoreMaterialsFromTemplate() // FUNCTION: SHH 0x1104d300
{ ASSERTMSG((m_flags & RND_MESH_FLAG_USES_CUSTOMIZED_MATERIAL)!=0, TString("Cannot restore materials. Call EnableMaterialCustomization first"));
	ASSERTMSG(m_pTemplate, TString("m_pTemplate is NULL"));
	ASSERTMSG(m_pMaterials, TString("m_pMaterials is NULL"));

	for (unsigned short i = 0; i < m_numGeometries; ++i)
		m_pMaterials[i] = m_pTemplate->GetMaterial(i);
}



// Adds a render override, such as a tint or an extra light, to the first geometry that uses the given material.
// Without a material the hint applies to the whole mesh.
void TRndMeshStatic::AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint) // FUNCTION: SHH 0x1104d570
{
	const unsigned int threadIdx = 0;
	m_stateFlags += HAS_VISUAL_HINTS;
	if (pMaterial.IsPtrValid())
	{
		TResource<TRndMaterial>* ppMaterials = m_pMaterials;
		TRndGeometry* pGeometry = m_pGeometries;
		unsigned short numMaterials = m_numGeometries;
		while (numMaterials--)
		{
			if (*ppMaterials == pMaterial)
			{
				pGeometry->m_stateFlags += HAS_VISUAL_HINTS;
				pGeometry->m_visualHints[threadIdx].Add(pHint);
				break;
			}
			++pGeometry;
			++ppMaterials;
		}
	}
	else
	{
		m_visualHints[threadIdx].Add(pHint);
	}
}









// Drops all visual hints, whatever their type, from the first geometry that uses the given material, or from
// all geometries if no material is given, and in both cases from the mesh itself. The type only selects which
// persistent hints are also deleted; the others are just unlinked.
void TRndMeshStatic::RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType) // FUNCTION: SHH 0x1104d670
{
	TResource<TRndMaterial>* ppMaterials = m_pMaterials;
	TRndGeometry* pGeometry = m_pGeometries;
	unsigned short numMaterials = m_numGeometries;
	const unsigned int threadIdx = 0;
	while (numMaterials--)
	{
		if (!pMaterial.IsPtrValid())
			pGeometry->m_visualHints[threadIdx].Remove(hintType);
		else if (*ppMaterials == pMaterial)
		{
			pGeometry->m_visualHints[threadIdx].Remove(hintType);
			break;
		}
		++pGeometry;
		++ppMaterials;
	}
	m_visualHints[threadIdx].Remove(hintType);
}








// Chooses the reflection plane that the mesh and all its geometries take their mirror image from.
void TRndMeshStatic::SetReflectionPlane(TRndReflectionPlane* plane) // FUNCTION: SHH 0x1104d7a0
{
	m_pReflectionPlane = plane;
	for (int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].SetReflectionPlane(plane);
}


// Does nothing on PC.
void TRndMeshStatic::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1104d810
{
































}


// Sets state flags on this mesh and on all its geometries.
void TRndMeshStatic::AddStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104d820
{
	m_stateFlags[threadIndex] += flag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].AddStateFlag(flag, threadIndex);



}


// Clears state flags on this mesh and on all its geometries.
void TRndMeshStatic::RemoveStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104d8a0
{
	m_stateFlags[threadIndex] -= flag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].RemoveStateFlag(flag, threadIndex);



}


// Clears one set of state flags and then sets another, on this mesh and on all its geometries.
void TRndMeshStatic::AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104d920
{
	m_stateFlags[threadIndex] -= removeFlag;
	m_stateFlags[threadIndex] += addFlag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].AddAndRemoveStateFlag(addFlag, removeFlag, threadIndex);



}

// Shows or hides the mesh for all cameras except reflection cameras.
void TRndMeshStatic::SetVisibilityForNormalCameras(bool bIsVisible) // FUNCTION: SHH 0x1104d9c0
{
	if (bIsVisible)
		m_flags &= ~MESH_HIDE_NORMAL_CAMERAS;
	else
		m_flags |= MESH_HIDE_NORMAL_CAMERAS;
}

// Shows or hides the mesh in reflections.
void TRndMeshStatic::SetVisibilityForReflectionCameras(bool bIsVisible) // FUNCTION: SHH 0x1104da00
{
	if (bIsVisible)
		m_flags &= ~MESH_HIDE_REFLECTION_CAMERAS;
	else
		m_flags |= MESH_HIDE_REFLECTION_CAMERAS;
}

// Adds the mesh to the render list with index groupBitVector. An oddity: it marks the mesh as listed first, so
// AddRenderable() takes it for already added and skips it.
bool TRndMeshDynamic::AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame) // FUNCTION: SHH 0x1104da40
{

	TRndSceneList* pList = TRndScene::GetSceneList(groupBitVector);
	if (pList)
	{
		unsigned int flags = 1U << groupBitVector;
		m_renderListFlags |= flags;
		if (!addPerFrame)
			m_persistentListFlags |= flags;
		pList->AddRenderable(this, addPerFrame);
		return true;
	}
	return false;



}

// Adds a render override to the first geometry that uses the given material, or to the whole mesh if no
// material is given.
void TRndMeshDynamic::AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint) // FUNCTION: SHH 0x1104dae0
{
	const unsigned int threadIdx = 0;
	m_stateFlags += HAS_VISUAL_HINTS;
	if (pMaterial.IsPtrValid())
	{
		TResource<TRndMaterial>* ppMaterials = m_pMaterials;
		TRndGeometry* pGeometry = m_pGeometries;
		unsigned short numMaterials = m_numGeometries;
		while (numMaterials--)
		{
			if (*ppMaterials == pMaterial)
			{
				pGeometry->m_stateFlags += HAS_VISUAL_HINTS;
				pGeometry->m_visualHints[threadIdx].Add(pHint);
				break;
			}
			++pGeometry;
			++ppMaterials;
		}
	}
	else
	{
		m_visualHints[threadIdx].Add(pHint);
	}
}










// Drops all visual hints, whatever their type, from the first geometry with the given material (or from all
// geometries), and always from the mesh itself. The type only selects which persistent hints are also deleted.
void TRndMeshDynamic::RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType) // FUNCTION: SHH 0x1104dbe0
{
	TResource<TRndMaterial>* ppMaterials = m_pMaterials;
	TRndGeometry* pGeometry = m_pGeometries;
	unsigned short numMaterials = m_numGeometries;
	const unsigned int threadIdx = 0;
	while (numMaterials--)
	{
		if (!pMaterial.IsPtrValid())
			pGeometry->m_visualHints[threadIdx].Remove(hintType);
		else if (*ppMaterials == pMaterial)
		{
			pGeometry->m_visualHints[threadIdx].Remove(hintType);
			break;
		}
		++pGeometry;
		++ppMaterials;
	}
	m_visualHints[threadIdx].Remove(hintType);
}











// Sets state flags on this mesh and on all its geometries.
void TRndMeshDynamic::AddStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104dd10
{
	m_stateFlags[threadIndex] += flag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].AddStateFlag(flag, threadIndex);



}


// Clears state flags on this mesh and on all its geometries.
void TRndMeshDynamic::RemoveStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104dd90
{
	m_stateFlags[threadIndex] -= flag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].RemoveStateFlag(flag, threadIndex);



}


// Clears one set of state flags and then sets another, on this mesh and on all its geometries.
void TRndMeshDynamic::AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104de10
{
	m_stateFlags[threadIndex] -= removeFlag;
	m_stateFlags[threadIndex] += addFlag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].AddAndRemoveStateFlag(addFlag, removeFlag, threadIndex);



}


// Chooses the reflection plane that the mesh and all its geometries take their mirror image from.
void TRndMeshDynamic::SetReflectionPlane(TRndReflectionPlane* plane) // FUNCTION: SHH 0x1104deb0
{
	m_pReflectionPlane = plane;
	for (int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].SetReflectionPlane(plane);
}

// Does nothing on PC.
void TRndMeshDynamic::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1104df20
{

}




// Adds the reference to the render list with index groupBitVector, for this frame only if addPerFrame is set,
// otherwise until it is removed.
bool TRndMeshRef::AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame) // FUNCTION: SHH 0x1104df30
{

	TRndSceneList* pList = TRndScene::GetSceneList(groupBitVector);
	if (pList)
	{
		pList->AddRenderable(this, addPerFrame);
		return true;
	}
	return false;


}

// Adds a render override to the geometry reference whose template uses the given material, or to the whole
// reference if no material is given. Other references to the same mesh are not affected.
void TRndMeshRef::AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint) // FUNCTION: SHH 0x1104df70
{
	const unsigned int threadIdx = 0;
	m_stateFlags += HAS_VISUAL_HINTS;
	if (pMaterial.IsPtrValid())
	{
		const TRndMesh* pTemplate = m_pTemplate;
		const TResource<TRndMaterial>* ppMaterials = pTemplate->GetMaterialList();
		unsigned short numMaterials = pTemplate->GetNumGeometries();
		TRndGeometryRef* pGeometry = m_pGeometries;
		while (numMaterials--)
		{
			if (*ppMaterials == pMaterial)
			{
				pGeometry->m_stateFlags += HAS_VISUAL_HINTS;
				pGeometry->m_visualHints[threadIdx].Add(pHint);
				break;
			}
			++pGeometry;
			++ppMaterials;
		}
	}
	else
	{
		m_visualHints[threadIdx].Add(pHint);
	}
}











// Queues the reference for deletion by the device manager instead of deleting it at once.
void TRndMeshRef::MarkForDeletion() // FUNCTION: SHH 0x1104e080
{
	TRndDeviceManager::AddDeadRenderable(this);
}

// Drops all visual hints, whatever their type, from the first geometry reference with the given material (or
// from all of them), and always from the mesh reference itself.
void TRndMeshRef::RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType) // FUNCTION: SHH 0x1104e0a0
{
	const unsigned int threadIdx = 0;
	const TRndMesh* pTemplate = m_pTemplate;
	const TResource<TRndMaterial>* ppMaterials = pTemplate->GetMaterialList();
	unsigned short numMaterials = pTemplate->GetNumGeometries();
	TRndGeometryRef* pGeometry = m_pGeometries;
	while (numMaterials--)
	{
		if (!pMaterial.IsPtrValid())
			pGeometry->m_visualHints[threadIdx].Remove(hintType);
		else if (*ppMaterials == pMaterial)
		{
			pGeometry->m_visualHints[threadIdx].Remove(hintType);
			break;
		}
		++pGeometry;
		++ppMaterials;
	}
	m_visualHints[threadIdx].Remove(hintType);
}










// Does nothing on PC.
void TRndMeshRef::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1104e1d0
{























































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1104f5c0 ??_GTRndMeshStatic@@UAEPAXI@Z
// FUNCTION: SHH 0x1104f6d0
// FUNCTION: SHH 0x1104f840 ??_ETRndMeshRef@@UAEPAXI@Z
// FUNCTION: SHH 0x1104f880 ??_GTRndMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x1104f970 ??_ETRndGeometry@@UAEPAXI@Z
// FUNCTION: SHH 0x1104fa30 ??_ETRndGeometryRef@@UAEPAXI@Z
// FUNCTION: SHH 0x1104ff30 ??4TRndGeometry@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x11050150 ??4TRndRenderable@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x11050280 ??4TRndVisualHintManager@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x110505a0 ??_ETRndMeshStatic@@WDE@AEPAXI@Z
// FUNCTION: SHH 0x110505b0 ??_ETRndMeshDynamic@@WEA@AEPAXI@Z


// FUNCTION: SHH 0x1104f600 ??1TRndConvexHull@@QAE@XZ
// FUNCTION: SHH 0x1104f7b0 ?ClearSkinningFlags@TRndRenderable@@QAEXXZ
// FUNCTION: SHH 0x1104f8c0 ?SetParent@TRndRenderable@@QAEXPBUTRndStaticRenderable@@@Z
// FUNCTION: SHH 0x1104fa00 ??1TRndGeometryRef@@UAE@XZ
// FUNCTION: SHH 0x11050320 ??$pool_new@UTRndClothMesh@@@@YAPAUTRndClothMesh@@XZ
// FUNCTION: SHH 0x110503d0 ??$array_pool_new@UTRndGeometry@@@@YAPAUTRndGeometry@@I@Z
// FUNCTION: SHH 0x110504e0 ??$array_pool_new@U?$TResource@UTRndMaterial@@@@@@YAPAU?$TResource@UTRndMaterial@@@@I@Z

#include "StdTrivialMemoryPool.h"



