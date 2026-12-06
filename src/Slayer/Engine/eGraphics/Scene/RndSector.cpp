#include "RndSector.h"
#include "RndPortal.h"
#include "RndVolumetric.h"
#include "RndReflectionPlane.h"
#include "RndPortalAgent.h"
#include "../Geometry/RndModel.h"
#include "RndShadowMapAgent.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdFile.h"
#include "RndLight.hpp"
#include "rndWorld.h"
#include "../../../Standard/StdCriticalSection.h"
TRndSector::TRndSector() // STUB: SHH 0x110f5830 // Instructions agree; the frame is 0x48 against 0x54: retail reserves three more dwords for the declined TRndStaticRenderable constructor (TRndDynamicRenderable 0x10fe9180 is short by the same 12 bytes).
{
	m_type = RND_SECTOR_INDOOR;
	m_numPortals = 0;
	m_pPortals = 0;
	m_flags = 0;
	m_numAntiPortals = 0;
	m_pAntiPortals = 0;
	m_numModels = 0;
	m_pModels = 0;
	m_numProjectorLights = 0;
	m_pProjectorLights = 0;
	m_numPixelLights = 0;
	m_pPixelLights = 0;
	m_numVertexLights = 0;
	m_pVertexLights = 0;
	m_numCubemapProbes = 0;
	m_pCubemapProbes = 0;
	m_numSectorHulls = 0;
	m_pSectorHulls = 0;
	m_numGeneralHulls = 0;
	m_pGeneralHulls = 0;
	m_numVolumetrics = 0;
	m_pVolumetrics = 0;
	m_numReflectionPlanes = 0;
	m_pReflectionPlanes = 0;
	SetRenderableType(RND_RENDERABLE_SECTOR);
	m_smStaticLightList.Clear();
	m_smDynamicLightList.Clear();
	m_smFlags.SetBits(0x80);
	m_pPortalGeometry = 0;
	m_pHullGeometry = 0;
	m_pRadianceData = 0;
	m_numSectorsToImpostor = 0;
	m_pSectorsToImpostor = 0;
	m_pImpostoredSectors = 0;
	m_smSectorId = 0;
	m_mysProcessStamp = 0;
	m_ambientTint = TRGB(1.0f, 1.0f, 1.0f);
	m_ambientAdd = TRGB(0.0f, 0.0f, 0.0f);
	m_bApplyAmbientTint = false;
	m_bEnableBeautyLightScaling = false;
	m_bDisableLights = false;
	m_resource.Allocate(this, RESOURCETYPE_SECTOR);
	DisableFrustumCulling();
	DisableSectorable();













}
#include "../../../StdGlobal/EGInterface.h"
#include "../Geometry/RndIMM.h"
#include "RndRadiance.h"
TRndSector::~TRndSector() // FUNCTION: SHH 0x110f5c80
{
	TRndPortalAgent::FreeCachedSectorLight(m_resource.GetPtr(), true);

	if (m_pPortals)
	{
		delete[] m_pPortals;
		m_pPortals = 0;
		m_numPortals = 0;
	}
	if (m_pAntiPortals)
	{
		delete[] m_pAntiPortals;
		m_pAntiPortals = 0;
		m_numAntiPortals = 0;
	}
	if (m_pModels)
	{
		for (unsigned int i = 0; i < m_numModels; ++i)
		{
			if (m_pModels[i].IsPtrValid())
			{
				if (m_pModels[i].GetResourceBase()->m_flags & RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD)
					m_pModels[i].Free(false);
				else
					IStandard->base.pIF->Res()->Unlock(m_pModels[i]);
				m_pModels[i].m_pResBase = 0;
			}
		}
		delete[] m_pModels;
		m_pModels = 0;
	}
	if (m_pProjectorLights)
	{
		for (int i = 0; i < m_numProjectorLights; ++i)
			m_pProjectorLights[i].UnlockForEdit();
		delete[] m_pProjectorLights;
		m_pProjectorLights = 0;
	}
	if (m_pVertexLights)
	{
		delete[] m_pVertexLights;
		m_pVertexLights = 0;
	}
	if (m_pPixelLights)
	{
		delete[] m_pPixelLights;
		m_pPixelLights = 0;
	}
	if (m_pSectorHulls)
	{
		delete[] m_pSectorHulls;
		m_pSectorHulls = 0;
	}
	if (m_pGeneralHulls)
	{
		delete[] m_pGeneralHulls;
		m_pGeneralHulls = 0;
	}
	if (m_pVolumetrics)
	{
		delete[] m_pVolumetrics;
		m_pVolumetrics = 0;
	}
	if (m_pReflectionPlanes)
	{
		delete[] m_pReflectionPlanes;
		m_pReflectionPlanes = 0;
	}
	delete m_pRadianceData;
	if (m_pPortalGeometry)
	{
		m_pPortalGeometry->MarkForDeletion();
		m_pPortalGeometry = 0;
	}
	if (m_pHullGeometry)
	{
		m_pHullGeometry->MarkForDeletion();
		m_pHullGeometry = 0;
	}
	if (m_pCubemapProbes)
	{
		delete[] m_pCubemapProbes;
		m_pCubemapProbes = 0;
	}
	m_resource.Free(true);




























}



bool TRndSector::AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame) // FUNCTION: SHH 0x110f64a0
{
	TRndSceneList* pList = TRndScene::GetSceneList(groupBitVector);
	if (pList)
	{
		pList->AddRenderable(this, addPerFrame);
		TRndPortalAgent::InvalidateSectorCache();
	}
	return false;




}



#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdTrivialMemoryPool.h"
bool TRndSector::LoadFromArchive(TArchive& archive, TResource<TRndModel>* pModelList) // STUB: SHH 0x110f64e0 // Sector archive reads still need the typed light, portal, model, and hull allocation paths.
{
	return false;




















































































































































































































































































































































































































































































































































































































































































































































































}
enum { STDFILE_SUCCESS = 0 };
bool TRndSector::LoadFromFile(const char* filename, TResource<TRndModel>* pModelList) // FUNCTION: SHH 0x110f9a90
{
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, filename, false);
	ASSERTMSG(StdFile::GetError(fileHandle) == STDFILE_SUCCESS, TString("Couldnt open sector file"));
	TArchiveReadFile tArchive(fileHandle, false);
	LoadFromArchive(tArchive, pModelList);
	StdFile::Close(fileHandle);
	return true;








}
void TRndSector::Render() // FUNCTION: SHH 0x110f9c20
{
}


void* TRndSector::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x110f9c30
{
	Mem_PushCategory("Sectors", MEMORYGROUP_ENVIRONMENT_ART);
	TRndSector* sector = pool_new<TRndSector>();
	if (sector)
	{
		sector->LoadFromArchive(archive, 0);
	}
	Mem_PopCategory("Sectors");
	return sector;

}


void TRndSector::Resource_Unload(void* pData) // FUNCTION: SHH 0x110f9c80
{
	TRndSector* pSector = static_cast<TRndSector*>(pData);
	pSector->MarkForDeletion();
}



void TRndSector::Resource_UnloadStreaming(void* pData) // FUNCTION: SHH 0x110f9ca0
{
	TRndSector* pSector = static_cast<TRndSector*>(pData);
	pSector->MarkForDeletion();
}



void TRndSector::Resource_InitStreaming(void* pData) // FUNCTION: SHH 0x110f9cc0
{
	TRndSector* pSector = static_cast<TRndSector*>(pData);
	for (unsigned int i = 0; i < pSector->m_numProjectorLights; ++i)
	{
		TRndShadowMapAgent::RegisterProjector(&pSector->m_pProjectorLights[i], true, -1, false);
	}
	pSector->SetEnabled(true);



}

#include "StdDynArray.hpp"
void TRndSector::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x110f9d20
{
	TFileName path;
	TFileName filename(archive.GetName());

	if (TResourceManager::s_bUseResourceManager && IStandard->base.pIF->Res()->QueryPath(filename.GetFile(REMOVE_EXT), RESOURCETYPE_TEXTURE, path))
	{
		TFileDependency& fileDependency = fileDependencies.AddAndGet(TFileDependency());
		fileDependency.m_iFileType = RESOURCETYPE_TEXTURE;
		fileDependency.m_strFileName = TIDString(filename.GetFile(REMOVE_EXT));
		fileDependency.m_iStreamGroup = IStandard->base.pIF->Res()->QueryStreamingGroup();
	}

	if (archive.IsFileEIFF())
	{
		archive.BeginEIFFMode();
		if (archive.version >= 0xB0015)
		{
			archive.ChunkBegin("SCTR", 0, 255, false);
			archive.ChunkEnd("SCTR");
			archive.ChunkBegin("DPND", -1, 255, false);
			unsigned int numDependencies = 0;
			archive << numDependencies;
			for (int i = 0; i < numDependencies; ++i)
			{
				unsigned short resourceType = 0xffff;
				archive << resourceType;
				char nameBuf[1024];
				unsigned int nameLength = 0;
				archive << nameLength;
				archive.Serialize(nameBuf, nameLength);
				TFileDependency& fileDependency = fileDependencies.AddAndGet(TFileDependency());
				fileDependency.m_iStreamGroup = (resourceType == RESOURCETYPE_TEXTURE) ? -1 : IStandard->base.pIF->Res()->QueryStreamingGroup();
				fileDependency.m_iFileType = resourceType;
				fileDependency.m_strFileName = TIDString(nameBuf);
			}
			archive.ChunkEnd("DPND");
		}
		archive.EndEIFFMode();
	}

	if (TResourceManager::s_bUseResourceManager && IStandard->base.pIF->Res()->QueryPath(filename.GetFile(REMOVE_EXT), RESOURCETYPE_NAVMESH_DATA, path))
	{
		TFileDependency& fileDependency = fileDependencies.AddAndGet(TFileDependency());
		fileDependency.m_iStreamGroup = -1;
		fileDependency.m_iFileType = RESOURCETYPE_NAVMESH_DATA;
		fileDependency.m_strFileName = TIDString(filename.GetFile(REMOVE_EXT));
	}























}


void TRndSector::VisualHint_SetDebugWireFrame(bool w) // FUNCTION: SHH 0x110fa220 // The model wireframe update loop still has a smaller frame around resource access.
{
	for (unsigned int i = 0; i < m_numModels; ++i)
	{
		m_pModels[i]->VisualHint_SetDebugWireFrame(w);
	}
}



void TRndSector::VisualHint_SetDebugNoTexture(bool t) // FUNCTION: SHH 0x110fa280 // The model texture-disable loop still has a smaller frame around resource access.
{
	for (unsigned int i = 0; i < m_numModels; ++i)
	{
		m_pModels[i]->VisualHint_SetDebugNoTexture(t);
	}
}



void TRndSector::VisualHint_SetDebugNoLight(bool l) // FUNCTION: SHH 0x110fa2e0 // The effect or render-list state propagation path is incomplete.
{
	m_bDisableLights = l;
	for (unsigned int i = 0; i < m_numModels; ++i)
	{
		m_pModels[i]->VisualHint_SetDebugNoLight(l);
	}
}



unsigned int TRndSector::GetModelCount() // FUNCTION: SHH 0x110fa350
{
	return m_numModels;
}



TResource<TRndModel>& TRndSector::GetModel(unsigned int nIndex) // FUNCTION: SHH 0x110fa370
{
	ASSERT(nIndex < m_numModels);
	return m_pModels[nIndex];
}


TRndProjectorLight* TRndSector::GetProjectorLight(const int index) // FUNCTION: SHH 0x110fa3d0
{
	ASSERT(index < m_numProjectorLights);
	return &m_pProjectorLights[index];

}


TRndProjectorLight* TRndSector::GetProjectorLight(const TIDString& name) // FUNCTION: SHH 0x110fa430
{
	for (unsigned int i = 0; i < m_numProjectorLights; ++i)
	{
		TRndProjectorLight* pLight = &m_pProjectorLights[i];
		if (pLight->Name() == name)
		{
			return pLight;
		}
	}
	return 0;
}


TRndVertexLight* TRndSector::GetVertexLight(const int index) // FUNCTION: SHH 0x110fa4a0
{
	ASSERT(index < m_numVertexLights);
	return &m_pVertexLights[index];

}


TRndVertexLight* TRndSector::GetVertexLight(const TIDString& name) // FUNCTION: SHH 0x110fa500
{
	for (unsigned int i = 0; i < m_numVertexLights; ++i)
	{
		TRndVertexLight* pLight = &m_pVertexLights[i];
		if (pLight->Name() == name)
		{
			return pLight;
		}
	}
	return 0;
}

TRndPixelLight* TRndSector::GetPixelLight(const int index) // FUNCTION: SHH 0x110fa570
{
	ASSERT(index < m_numPixelLights);
	return &m_pPixelLights[index];

}


TRndPixelLight* TRndSector::GetPixelLight(const TIDString& name) // FUNCTION: SHH 0x110fa5d0
{
	for (unsigned int i = 0; i < m_numPixelLights; ++i)
	{
		TRndPixelLight* pLight = &m_pPixelLights[i];
		if (pLight->Name() == name)
		{
			return pLight;
		}
	}
	return 0;
}



const TResource<TRndTexture>& TRndSector::GetClosestCubemap(const TVector& position) // FUNCTION: SHH 0x110fa640
{
	if (m_numCubemapProbes > 0)
	{
		unsigned int bestIdx = 0;
		float minDistance = 999999.0f;
		for (unsigned int i = 1; i < m_numCubemapProbes; ++i)
		{
			float distance = (m_pCubemapProbes[i].m_position - position).Length();
			if (distance < minDistance)
			{
				minDistance = distance;
				bestIdx = i;
			}
		}
		return m_pCubemapProbes[bestIdx].m_pCubemapTexture;
	}
	else
	{
		return TResource<TRndTexture>::Null;
	}




}



TRndConvexHull* TRndSector::GetVisibilityHull(const int index) // FUNCTION: SHH 0x110fa710
{
	ASSERT(index < m_numSectorHulls);
	return &m_pSectorHulls[index];

}


TRndConvexHull* TRndSector::GetVisibilityHull(const TIDString& name) // FUNCTION: SHH 0x110fa770
{
	for (unsigned int i = 0; i < m_numSectorHulls; ++i)
	{
		TRndConvexHull* pElement = &m_pSectorHulls[i];
		if (pElement->Name() == name)
		{
			return pElement;
		}
	}
	return 0;
}


TRndReflectionPlane* TRndSector::GetReflectionPlane(const int index) // FUNCTION: SHH 0x110fa860
{
	ASSERT(index < m_numReflectionPlanes);
	return &m_pReflectionPlanes[index];

}


TRndReflectionPlane* TRndSector::GetReflectionPlane(const TIDString& name) // FUNCTION: SHH 0x110fa8c0
{
	for (unsigned int i = 0; i < m_numReflectionPlanes; ++i)
	{
		TRndReflectionPlane* pElement = &m_pReflectionPlanes[i];
		if (pElement->Name() == name)
		{
			return pElement;
		}
	}
	return 0;
}

TRndConvexHull* TRndSector::GetGeneralHull(const int index) // FUNCTION: SHH 0x110fa9b0
{
	ASSERT(index < m_numGeneralHulls);
	return &m_pGeneralHulls[index];

}


TRndConvexHull* TRndSector::GetGeneralHull(const TIDString& name) // FUNCTION: SHH 0x110faa10
{
	for (unsigned int i = 0; i < m_numGeneralHulls; ++i)
	{
		TRndConvexHull* pElement = &m_pGeneralHulls[i];
		if (pElement->Name() == name)
		{
			return pElement;
		}
	}
	return 0;
}




TRndPortal* TRndSector::GetPortal(const int index) const // FUNCTION: SHH 0x110fab00
{
	ASSERT(index < m_numPortals);
	return &m_pPortals[index];

}


TRndPortal* TRndSector::GetPortal(const TIDString& name) const // FUNCTION: SHH 0x110fab60
{
	for (unsigned int i = 0; i < m_numPortals; ++i)
	{
		TRndPortal* pElement = &m_pPortals[i];
		if (pElement->Name() == name)
		{
			return pElement;
		}
	}
	return 0;
}


TRndPortal* TRndSector::GetAntiPortal(const int index) // FUNCTION: SHH 0x110fac50
{
	ASSERT(index < m_numAntiPortals);
	return &m_pAntiPortals[index];

}


TRndPortal* TRndSector::GetAntiPortal(const TIDString& name) // FUNCTION: SHH 0x110facb0
{
	for (unsigned int i = 0; i < m_numAntiPortals; ++i)
	{
		TRndPortal* pElement = &m_pAntiPortals[i];
		if (pElement->Name() == name)
		{
			return pElement;
		}
	}
	return 0;
}


bool TRndSector::RemoveFromAllRenderLists() // FUNCTION: SHH 0x110fada0
{
	SetEnabled(false);
	return TRndRenderable::RemoveFromAllRenderLists();


}


void TRndSector::SetEnabled(bool isEnabled) // FUNCTION: SHH 0x110fadc0 // The world resource checks and registry lock reserve a different inline frame.
{
	if (isEnabled)
	{
		if (TRndWorld::GetWorld().IsPtrValid())
		{
			TRndWorld::GetWorld()->SectorIsValid(this);
		}
	}
	else
	{
		{
			TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_PROJECTORREGISTRY));
			for (unsigned int i = 0; i < m_numProjectorLights; ++i)
			{
				TRndPortalAgent::CleanLightCache(&m_pProjectorLights[i]);
				TRndShadowMapAgent::UnregisterProjector(&m_pProjectorLights[i]);
			}
		}

		for (unsigned int i = 0; i < m_numPixelLights; ++i)
		{
			TRndPortalAgent::CleanLightCache(&m_pPixelLights[i]);
		}
		if (TRndWorld::GetWorld().IsPtrValid())
		{
			TRndWorld::GetWorld()->SectorIsInvalid(this);
		}
		TRndPortalAgent::FreeCachedSectorLight(this, true);
	}
}


void TRndSector::MarkForDeletion() // FUNCTION: SHH 0x110faf60
{
	for (unsigned int i = 0; i < m_numProjectorLights; ++i)
	{
		TRndShadowMapAgent::UnregisterProjector(&m_pProjectorLights[i]);
	}
	TRndDeviceManager::AddDeadRenderable(this);



}



void TRndSector::AdjustAmbientLight(const TRGB& ambTint, const TRGB& ambAdd) // FUNCTION: SHH 0x110fafc0
{
	if (ambTint != TRGB(1.0f, 1.0f, 1.0f) || ambAdd != TRGB(0.0f, 0.0f, 0.0f))
	{
		m_bApplyAmbientTint = true;
		m_ambientTint = ambTint;
		m_ambientAdd = ambAdd;
	}
	else
		m_bApplyAmbientTint = false;
}


void TRndSector::CalculateLODAndBlendScale(const TMatrix4& camMtx, const float verticalScale) // STUB: SHH 0x110fb130 // Retail inlines a predicate for state bit 0x4. The shared IsInvisible helper tests mask 0x6.
{
	// Flag names inferred from the sector LOD traversal.
	enum { HIDDEN_SECTOR = 0x4, SECTOR_LOD_VISIBLE = 0x81 };
	if (!static_cast<bool>(m_stateFlags & HIDDEN_SECTOR) && (m_smFlags & SECTOR_LOD_VISIBLE))
	{
		unsigned int numModels = m_numModels;
		TResource<TRndModel>* ppModel = m_pModels;
		while (numModels--)
		{
			// R36: Retail leaves the model pointer on the first entry.
			TResource<TRndModel>& pModel = *ppModel;
			pModel->CalculateLODAndBlendScale(camMtx, verticalScale);
		}
	}
}


void TRndSector::SynchronizeForMultiThreading() // FUNCTION: SHH 0x110fb1c0
{














































































}


void TRndSector::ClearTemporaryFlags() // FUNCTION: SHH 0x110fb1d0 // The model flag update loop still has a smaller frame around resource access.
{
	for (unsigned int i = 0; i < m_numModels; ++i)
	{
		m_pModels[i]->ClearTemporaryFlags();
	}
}


void TRndSector::ClearSceneManagementFlags() // FUNCTION: SHH 0x110fb230
{
	unsigned int numModels = m_numModels;
	TResource<TRndModel>* ppModel = m_pModels;

	while (numModels--)
	{
		(*ppModel)->ClearSceneManagementFlags();
		++ppModel;
	}

	// Mask of the sector visibility bits cleared when the scene is reset.
	for (unsigned int i = 0; i < m_numVolumetrics; ++i)
	{
		m_pVolumetrics[i].m_smFlags.SetBits(0);
	}
	for (unsigned int i = 0; i < m_numReflectionPlanes; ++i)
	{
		m_pReflectionPlanes[i].m_smFlags.SetBits(0);
	}
	enum { SECTOR_VISIBILITY_RESET_FLAGS = 0x3e43 };
	m_smFlags &= ~SECTOR_VISIBILITY_RESET_FLAGS;
	m_smDynamicLightList.Clear();
	m_smRenderableList.Clear();
	m_conditionalRenderID = 0xff;
}

// FUNCTION: SHH 0x110fe960 ??_FTRndProjectorLight@@QAEXXZ




void TRndSector::PrepareRender() // FUNCTION: SHH 0x110fca80
{
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x110fca90 ??_GTRndSector@@UAEPAXI@Z
// FUNCTION: SHH 0x110fcad0 ??_ETRndPortal@@QAEPAXI@Z
// FUNCTION: SHH 0x110fcc10 ??_ETRndConvexHull@@QAEPAXI@Z
// FUNCTION: SHH 0x110fcca0 ??_ETRndReflectionPlane@@QAEPAXI@Z
// STUB: SHH 0x110fd870 ??_ETRndVolumetric@@UAEPAXI@Z // The compiler-generated function needs its original owning class lifetime path.
// FUNCTION: SHH 0x110fe8d0 ??_ETRndProjectorLight@@UAEPAXI@Z
// FUNCTION: SHH 0x110fe980 ??_ETRndVertexLight@@UAEPAXI@Z
// FUNCTION: SHH 0x110fea10 ??_ETRndPixelLight@@UAEPAXI@Z
// FUNCTION: SHH 0x110feaa0 ??0TRndLightObjectCacheElement@@QAE@XZ

// Additional functions owned by this object.
// FUNCTION: SHH 0x110fcb60 ??1TRndPortal@@QAE@XZ

// STUB: SHH 0x110fcd90 ??0TRndReflectionPlane@@QAE@XZ // The sector data, bounds, or renderer ownership path is incomplete.
// STUB: SHH 0x110fce40 ?CommonInitialize@TRndReflectionPlane@@QAEXXZ // The sector data, bounds, or renderer ownership path is incomplete.
// STUB: SHH 0x110fcfc0 ?LoadFromArchive@TRndReflectionPlane@@QAEXAAUTArchive@@@Z // The typed resource lookup, archive read, or streaming ownership path is incomplete.
// STUB: SHH 0x110fd120 ??6@YAAAUTArchive@@AAU0@AAUTPlane@@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110fd190 ??6@YAAAUTArchive@@AAU0@AAUTVectorP@@@Z // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x110fd1f0 ?RecalculateBounds@TRndReflectionPlane@@QAEXXZ // The sector data, bounds, or renderer ownership path is incomplete.
// STUB: SHH 0x110fd430 ?LoadFromArchive@TRndPortal@@QAEXAAUTArchive@@@Z // The typed resource lookup, archive read, or streaming ownership path is incomplete.
// STUB: SHH 0x110fd9d0 ??D?$TResource@UTRndMaterial@@@@QAEAAUTRndMaterial@@XZ // The typed resource lookup, archive read, or streaming ownership path is incomplete.
// FUNCTION: SHH 0x110fda80 ?Allocate@?$TResource@UTRndSector@@@@QAE_NPAUTRndSector@@W4RESOURCETYPE@@@Z // The typed resource lookup, archive read, or streaming ownership path is incomplete.
// FUNCTION: SHH 0x110fdbc0 ?Free@?$TResource@UTRndSector@@@@QAE_N_N@Z
template bool TResource<TRndSector>::Free(bool);
// FUNCTION: SHH 0x110fde60 ??$array_pool_new@UTRndPortal@@@@YAPAUTRndPortal@@I@Z
// STUB: SHH 0x110fdf70 ??0TRndPortal@@QAE@XZ // The portal hull, sector visibility, or traversal path is incomplete.
// FUNCTION: SHH 0x110fe190 ??$array_pool_new@UTRndConvexHull@@@@YAPAUTRndConvexHull@@I@Z
// FUNCTION: SHH 0x110fe290 ??$array_pool_new@U?$TResource@UTRndModel@@@@@@YAPAU?$TResource@UTRndModel@@@@I@Z
// FUNCTION: SHH 0x110fe350 ??$pool_new@UTRndRadiance@@@@YAPAUTRndRadiance@@XZ
// FUNCTION: SHH 0x110fe3f0 ??$array_pool_new@UTRndProjectorLight@@@@YAPAUTRndProjectorLight@@I@Z
// FUNCTION: SHH 0x110fe500 ??$array_pool_new@UTRndVertexLight@@@@YAPAUTRndVertexLight@@I@Z
// FUNCTION: SHH 0x110fe610 ??$array_pool_new@UTRndPixelLight@@@@YAPAUTRndPixelLight@@I@Z
// FUNCTION: SHH 0x110fe720 ??$array_pool_new@UTRndLightObjectCacheElement@@@@YAPAUTRndLightObjectCacheElement@@I@Z
// FUNCTION: SHH 0x110fe820 ??$pool_new@UTRndSector@@@@YAPAUTRndSector@@XZ

#include "RndRadiance.h"
#include "../../../Standard/StdTrivialMemoryPool.h"

template TRndPortal* array_pool_new<TRndPortal>(unsigned int);
template TRndConvexHull* array_pool_new<TRndConvexHull>(unsigned int);
template TResource<TRndModel>* array_pool_new<TResource<TRndModel>>(unsigned int);
template TRndProjectorLight* array_pool_new<TRndProjectorLight>(unsigned int);
template TRndVertexLight* array_pool_new<TRndVertexLight>(unsigned int);
template TRndPixelLight* array_pool_new<TRndPixelLight>(unsigned int);
template TRndLightObjectCacheElement* array_pool_new<TRndLightObjectCacheElement>(unsigned int);
template TRndRadiance* pool_new<TRndRadiance>();
