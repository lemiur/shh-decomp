#include "RndMesh.h"
#include "RndGeometry.h"
#include "../material/RndMaterial.h"
#include "../system/rndDeviceManager.h"
#include "StdAssert.h"
namespace
{
	enum { MESH_DEFAULT_FLAGS = 0xB38, MESH_VISIBLE = 0x100,
		MESH_HIDE_NORMAL_CAMERAS = 0x8000, MESH_HIDE_REFLECTION_CAMERAS = 0x10000 };
	enum { HAS_VISUAL_HINTS = 0x200000, MESH_SEPARATE_VISIBILITY = 0x2, PC_CURRENT_CAMERA = 127 };
}


TRndMeshStatic::TRndMeshStatic() // STUB: SHH 0x110495a0 // The existing static-renderable constructor access decorates differently from retail, with a separate exception frame difference.
{
	m_type = RND_RENDERABLE_MESH;
	m_pRootSector = 0;

}



TRndMeshStatic::~TRndMeshStatic() // STUB: SHH 0x11049630 // The compiler's base and hull destructor cleanup frame still differs.
{
}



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






bool TRndMesh::IsMeshValidForCamera(TRndCameraBase* pCamera) const // STUB: SHH 0x11049780 // The existing shared header's member access produces a different decorated name from retail.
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


TRndMeshDynamic::TRndMeshDynamic() // STUB: SHH 0x11049810 // The dynamic renderable base-construction exception frame still differs.
{
	m_type = RND_RENDERABLE_MESH;
}


// STUB: SHH 0x11049880 // The model lookup, bounds, diagnostics and geometry reference allocation are unrecovered.

























































// STUB: SHH 0x11049ec0 // The bounds-copy and reference initialization paths are unrecovered.































TRndMeshRef::~TRndMeshRef() // STUB: SHH 0x1104a180 // The array deletion and base destruction result slots still differ.
{
	delete[] m_pGeometries;
}



bool TRndMeshRef::IsCurrentlyVisibleToCamera() const // FUNCTION: SHH 0x1104a230
{
	TRndSMData mask(0);
	mask.SetBit(PC_CURRENT_CAMERA);
	return (m_smFlags & mask) != 0;
}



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



// STUB: SHH 0x1104a360 // Material array ownership and cloth destruction are unrecovered.























TResource<TRndMaterial>& TRndMesh::GetMaterial(unsigned short idx) const // FUNCTION: SHH 0x1104a4c0
{
	ASSERTMSG(idx < m_numGeometries, TString("Invalid material index %d. The number of materials for this mesh is %d!!Trying to get out-of-range material", idx, m_numGeometries));
	ASSERTMSG(m_pMaterials, TString("Materials is NULL for this mesh!! This mesh might not be loaded correctly!"));
	return m_pMaterials[idx];
}



void TRndMesh::SetMaterial(unsigned short idx, TResource<TRndMaterial>& pMaterial) // STUB: SHH 0x1104a660 // The two material resource dereferences and temporary stack allocation still differ.
{
	ASSERTMSG(idx < m_numGeometries, TString("Invalid material index %d. The number of materials for this mesh is %d!!Trying to get out-of-range material", idx, m_numGeometries));
	ASSERTMSG(m_pMaterials, TString("Materials is NULL for this mesh!! This mesh might not be loaded correctly!"));
	ASSERTMSG(pMaterial.IsPtrValid(), TString("Trying to set material to NULL"));

	if (m_pMaterials[idx].IsPtrValid())
		m_pMaterials[idx]->DetachFromRenderable(&m_pGeometries[idx]);

	m_pMaterials[idx] = pMaterial;
	pMaterial->AttachToRenderable(&m_pGeometries[idx]);
}





TRndGeometry* TRndMesh::GetGeometry(unsigned short idx) // STUB: SHH 0x1104a970 // The existing shared header's member access produces a different decorated name from retail.
{
	ASSERTMSG(idx < m_numGeometries, TString("Invalid geometry index %d. The number of geometries for this mesh is %d!!Trying to get out-of-range geometry", idx, m_numGeometries));
	ASSERTMSG(m_pGeometries, TString("Geometry is NULL for this mesh!! This mesh might not be loaded correctly!"));
	return &m_pGeometries[idx];
}



const TRndGeometry* TRndMesh::GetGeometry(unsigned short idx) const // FUNCTION: SHH 0x1104ab20
{
	ASSERTMSG(idx < m_numGeometries, TString("Invalid geometry index %d. The number of geometries for this mesh is %d!!Trying to get out-of-range geometry", idx, m_numGeometries));
	ASSERTMSG(m_pGeometries, TString("Geometry is NULL for this mesh!! This mesh might not be loaded correctly!"));
	return &m_pGeometries[idx];
}




// STUB: SHH 0x1104acd0 // The concrete cloth mesh and its interface hierarchy are still incomplete.






void TRndMeshStatic::Render() // STUB: SHH 0x1104acf0 // The material dereference helper gives the render loop a different frame.
{
	for (unsigned int i = 0; i < m_numGeometries; ++i)
	{
		m_pMaterials[i]->Enable();
		m_pMaterials[i]->Render(&m_pGeometries[i]);
	}
}



void TRndMeshDynamic::Render() // STUB: SHH 0x1104ad70 // The material dereference helper gives the render loop a different frame.
{
	for (unsigned int i = 0; i < m_numGeometries; ++i)
	{
		m_pMaterials[i]->Enable();
		m_pMaterials[i]->Render(&m_pGeometries[i]);
	}
}



void TRndMeshRef::Render() // STUB: SHH 0x1104adf0 // The template material and geometry reference accessors change the loop frame.
{
	for (unsigned int i = 0; i < m_pTemplate->GetNumGeometries(); ++i)
	{
		m_pTemplate->GetMaterialList()[i]->Enable();
		m_pTemplate->GetMaterialList()[i]->Render(&m_pGeometries[i]);
	}
}



// STUB: SHH 0x1104ae90 // The memory-image resource fixups and geometry load callbacks are unrecovered.



















































// STUB: SHH 0x1104b0a0 // Material flags and cloth mesh patching are unrecovered.


































// STUB: SHH 0x1104b1b0 // Archive material resolution, geometry allocation and the cloth path are unrecovered.













































































































































































































































































































































































// STUB: SHH 0x1104c090 // Customized material allocation and ownership are unrecovered.















// STUB: SHH 0x1104c380 // Customized material release and template restoration are unrecovered.












// STUB: SHH 0x1104fad0 // Pool allocation and cloth and geometry copy semantics are unrecovered.

































































void TRndMesh::CreatePlatformSpecificBlendShapeData() // STUB: SHH 0x1104c5d0 // The existing shared header's member access produces a different decorated name from retail.
{















}



void TRndMesh::DestroyPlatformSpecificBlendShapeData() // STUB: SHH 0x1104c5e0 // The existing shared header's member access produces a different decorated name from retail.
{






}



// STUB: SHH 0x1104c5f0 // Geometry reference allocation and inherited render-state copying are unrecovered.



























void TRndMeshRef::MapUnloadCleanup() // STUB: SHH 0x1104c840 // The geometry access and visual hint cleanup loop still differ.
{
	for (int i = 0; i < sizeof(m_visualHints) / sizeof(m_visualHints[0]); ++i)
		m_visualHints[i].OnMapUnload();
	for (unsigned short i = 0; i < m_pTemplate->GetNumGeometries(); ++i)
		m_pGeometries[i].MapUnloadCleanup();
}






// STUB: SHH 0x1104c8d0 // The model parent, bounds and static geometry initialization are unrecovered.





























































// STUB: SHH 0x1104cdf0 // The model parent, bounds and dynamic geometry initialization are unrecovered.























































// STUB: SHH 0x1104d300 // Template material ownership and restoration are unrecovered.













void TRndMeshStatic::AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint) // STUB: SHH 0x1104d570 // The matched-material branch and hint flag helper allocations still differ.
{
	m_stateFlags[0] += HAS_VISUAL_HINTS;
	if (pMaterial.IsPtrValid())
	{
		const TResource<TRndMaterial>* pMaterials = m_pMaterials;
		TRndGeometry* pGeom = m_pGeometries;
		unsigned short nGeometries = m_numGeometries;
		while (nGeometries--)
		{
			if (*pMaterials == pMaterial)
			{
				pGeom->m_stateFlags[0] += HAS_VISUAL_HINTS;
				pGeom->m_visualHints[0].Add(pHint);
				break;
			}
			++pGeom;
			++pMaterials;
		}
	}
	else
		m_visualHints[0].Add(pHint);
}












void TRndMeshStatic::RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType) // STUB: SHH 0x1104d670 // The per-material removal path has a different helper frame.
{
	const TResource<TRndMaterial>* pMaterials = m_pMaterials;
	TRndGeometry* pGeom = m_pGeometries;
	unsigned short nGeometries = m_numGeometries;
	while (nGeometries--)
	{
		if (!pMaterial.IsPtrValid())
			pGeom->m_visualHints[0].Remove(hintType);
		else if (*pMaterials == pMaterial)
		{
			pGeom->m_visualHints[0].Remove(hintType);
			break;
		}
		++pGeom;
		++pMaterials;
	}
	m_visualHints[0].Remove(hintType);
}









void TRndMeshStatic::SetReflectionPlane(TRndReflectionPlane* plane) // FUNCTION: SHH 0x1104d7a0
{
	m_pReflectionPlane = plane;
	for (int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].SetReflectionPlane(plane);
}



void TRndMeshStatic::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1104d810
{
































}



void TRndMeshStatic::AddStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104d820
{
	m_stateFlags[threadIndex] += flag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].AddStateFlag(flag, threadIndex);



}



void TRndMeshStatic::RemoveStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104d8a0
{
	m_stateFlags[threadIndex] -= flag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].RemoveStateFlag(flag, threadIndex);



}



void TRndMeshStatic::AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104d920
{
	m_stateFlags[threadIndex] -= removeFlag;
	m_stateFlags[threadIndex] += addFlag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].AddAndRemoveStateFlag(addFlag, removeFlag, threadIndex);



}


void TRndMeshStatic::SetVisibilityForNormalCameras(bool bIsVisible) // FUNCTION: SHH 0x1104d9c0
{
	if (bIsVisible)
		m_flags &= ~MESH_HIDE_NORMAL_CAMERAS;
	else
		m_flags |= MESH_HIDE_NORMAL_CAMERAS;
}


void TRndMeshStatic::SetVisibilityForReflectionCameras(bool bIsVisible) // FUNCTION: SHH 0x1104da00
{
	if (bIsVisible)
		m_flags &= ~MESH_HIDE_REFLECTION_CAMERAS;
	else
		m_flags |= MESH_HIDE_REFLECTION_CAMERAS;
}



bool TRndMeshDynamic::AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame) // STUB: SHH 0x1104da40 // The shared scene-list access decorates differently, and render-list flag inlining still differs.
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



void TRndMeshDynamic::AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint) // STUB: SHH 0x1104dae0 // The matched-material branch and hint flag helper allocations still differ.
{
	m_stateFlags[0] += HAS_VISUAL_HINTS;
	if (pMaterial.IsPtrValid())
	{
		const TResource<TRndMaterial>* pMaterials = m_pMaterials;
		TRndGeometry* pGeom = m_pGeometries;
		unsigned short nGeometries = m_numGeometries;
		while (nGeometries--)
		{
			if (*pMaterials == pMaterial)
			{
				pGeom->m_stateFlags[0] += HAS_VISUAL_HINTS;
				pGeom->m_visualHints[0].Add(pHint);
				break;
			}
			++pGeom;
			++pMaterials;
		}
	}
	else
		m_visualHints[0].Add(pHint);
}












void TRndMeshDynamic::RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType) // STUB: SHH 0x1104dbe0 // The per-material removal path has a different helper frame.
{
	const TResource<TRndMaterial>* pMaterials = m_pMaterials;
	TRndGeometry* pGeom = m_pGeometries;
	unsigned short nGeometries = m_numGeometries;
	while (nGeometries--)
	{
		if (!pMaterial.IsPtrValid())
			pGeom->m_visualHints[0].Remove(hintType);
		else if (*pMaterials == pMaterial)
		{
			pGeom->m_visualHints[0].Remove(hintType);
			break;
		}
		++pGeom;
		++pMaterials;
	}
	m_visualHints[0].Remove(hintType);
}












void TRndMeshDynamic::AddStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104dd10
{
	m_stateFlags[threadIndex] += flag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].AddStateFlag(flag, threadIndex);



}



void TRndMeshDynamic::RemoveStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104dd90
{
	m_stateFlags[threadIndex] -= flag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].RemoveStateFlag(flag, threadIndex);



}



void TRndMeshDynamic::AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex) // FUNCTION: SHH 0x1104de10
{
	m_stateFlags[threadIndex] -= removeFlag;
	m_stateFlags[threadIndex] += addFlag;
	for (unsigned int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].AddAndRemoveStateFlag(addFlag, removeFlag, threadIndex);



}



void TRndMeshDynamic::SetReflectionPlane(TRndReflectionPlane* plane) // FUNCTION: SHH 0x1104deb0
{
	m_pReflectionPlane = plane;
	for (int i = 0; i < m_numGeometries; ++i)
		m_pGeometries[i].SetReflectionPlane(plane);
}


void TRndMeshDynamic::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1104df20
{

}






bool TRndMeshRef::AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame) // STUB: SHH 0x1104df30 // The shared scene-list method access decorates differently from retail.
{

	TRndSceneList* pList = TRndScene::GetSceneList(groupBitVector);
	if (pList)
	{
		pList->AddRenderable(this, addPerFrame);
		return true;
	}
	return false;


}



void TRndMeshRef::AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint) // STUB: SHH 0x1104df70 // The template geometry and resource comparison helper allocations still differ.
{
	m_stateFlags[0] += HAS_VISUAL_HINTS;
	if (pMaterial.IsPtrValid())
	{
		const TResource<TRndMaterial>* pMaterials = m_pTemplate->GetMaterialList();
		TRndGeometryRef* pGeom = m_pGeometries;
		unsigned short nGeometries = m_pTemplate->GetNumGeometries();
		while (nGeometries--)
		{
			if (*pMaterials == pMaterial)
			{
				pGeom->m_stateFlags[0] += HAS_VISUAL_HINTS;
				pGeom->m_visualHints[0].Add(pHint);
				break;
			}
			++pGeom;
			++pMaterials;
		}
	}
	else
		m_visualHints[0].Add(pHint);
}












void TRndMeshRef::MarkForDeletion() // FUNCTION: SHH 0x1104e080
{
	TRndDeviceManager::AddDeadRenderable(this);
}



void TRndMeshRef::RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType) // STUB: SHH 0x1104e0a0 // Reference geometry removal and the template query helper frame still differ.
{
	const TResource<TRndMaterial>* pMaterials = m_pTemplate->GetMaterialList();
	TRndGeometryRef* pGeom = m_pGeometries;
	unsigned short nGeometries = m_pTemplate->GetNumGeometries();
	while (nGeometries--)
	{
		if (!pMaterial.IsPtrValid())
			pGeom->m_visualHints[0].Remove(hintType);
		else if (*pMaterials == pMaterial)
		{
			pGeom->m_visualHints[0].Remove(hintType);
			break;
		}
		++pGeom;
		++pMaterials;
	}
	m_visualHints[0].Remove(hintType);
}











void TRndMeshRef::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1104e1d0
{























































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1104f5c0 ??_GTRndMeshStatic@@UAEPAXI@Z
// STUB: SHH 0x1104f6d0 // The generated deleting destructor still differs in its cleanup path. ??_ETRndMeshDynamic@@UAEPAXI@Z
// FUNCTION: SHH 0x1104f840 ??_ETRndMeshRef@@UAEPAXI@Z
// FUNCTION: SHH 0x1104f880 ??_GTRndMesh@@UAEPAXI@Z
// STUB: SHH 0x1104f970 // The relevant class lifetime path has yet to emit this deleting destructor. ??_ETRndGeometry@@UAEPAXI@Z
// STUB: SHH 0x1104fa30 // The relevant class lifetime path has yet to emit this deleting destructor. ??_ETRndGeometryRef@@UAEPAXI@Z
// STUB: SHH 0x1104ff30 // The geometry construction or copy path that emits this symbol is incomplete. ??4TRndGeometry@@QAEAAU0@ABU0@@Z
// STUB: SHH 0x11050150 // The definition or original call that emits this symbol is unrecovered. ??4TRndRenderable@@QAEAAU0@ABU0@@Z
// STUB: SHH 0x11050280 // The definition or original call that emits this symbol is unrecovered. ??4TRndVisualHintManager@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x110505a0 ??_ETRndMeshStatic@@WDE@AEPAXI@Z
// FUNCTION: SHH 0x110505b0 ??_ETRndMeshDynamic@@WEA@AEPAXI@Z

// STUB: SHH 0x1104f4f0 // The mesh initialization path has not emitted the inline hull lifetime method. ??0TRndConvexHull@@QAE@XZ
// STUB: SHH 0x1104f600 // The mesh initialization path has not emitted the inline hull lifetime method. ??1TRndConvexHull@@QAE@XZ
// STUB: SHH 0x1104f7b0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?ClearSkinningFlags@TRndRenderable@@QAEXXZ
// STUB: SHH 0x1104f8c0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?SetParent@TRndRenderable@@QAEXPBUTRndStaticRenderable@@@Z
// STUB: SHH 0x1104fa00 // The geometry-reference lifetime path and compiler emission are incomplete. ??1TRndGeometryRef@@UAE@XZ
// STUB: SHH 0x11050320 // The source allocation site that emits this pool specialization is incomplete. ??$pool_new@UTRndClothMesh@@@@YAPAUTRndClothMesh@@XZ
// STUB: SHH 0x110503d0 // The source allocation site that emits this pool specialization is incomplete. ??$array_pool_new@UTRndGeometry@@@@YAPAUTRndGeometry@@I@Z
// STUB: SHH 0x110504e0 // The source allocation site that emits this pool specialization is incomplete. ??$array_pool_new@U?$TResource@UTRndMaterial@@@@@@YAPAU?$TResource@UTRndMaterial@@@@I@Z
