#include "RenderAPI.h"
#include "RndSector.h"
#include "rndWorld.h"
#include "RndReflectionPlane.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../../../Standard/StdSimple.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndPortal.h"
#include "RndPortalAgent.h"
#include "System/RndDisplayManager.h"
#include "../system/RndDirectory.h"
#include "../../../Standard/StdArchive.h"
#include "StdFile.h"
#include "../../../StdGlobal/StdGlobalStream.h"
#include "StdDynArray.hpp"
TResource<TRndWorld> TRndWorld::s_world; // GLOBAL: SHH 0x11e0da90
// path: Slayer\Engine\eGraphics\scene\rndWorld.cpp
TRndWorld::TRndWorld() // FUNCTION: SHH 0x110ff750
{
	m_nSectors = 0;
	m_sectors = 0;
	m_bWorldIsDirty = true;
	m_pSectorIsValid = 0;
	m_type = RND_RENDERABLE_WORLD;
	DisableFrustumCulling();
	DisableSectorable();
}



// Unlocks the loaded sectors and frees the sector lists.
TRndWorld::~TRndWorld() // FUNCTION: SHH 0x110ff850
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		if (m_sectors[i].IsPtrValid())
			IStandard->base.pIF->Res()->Unlock(m_sectors[i], true, false);
	}
	delete[] m_pSectorIsValid;
	delete[] m_sectors;
	m_pSectorIsValid = 0;
	m_sectors = 0;
}




// Creates a world from its scene file. Only the names of the sectors and the lightmap switch are kept; the
// other lighting settings are skipped. Resource_Init() loads the sectors afterwards.
void* TRndWorld::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x110ff990
{
	Mem_PushCategory("World", MEMORYGROUP_ENVIRONMENT_ART);
	TRndWorld* pWorld = new TRndWorld;
	pWorld->m_loadedFilename = filename;
	archive.BeginEIFFMode();
	if (archive.version < 0xb0011)
	{
		int nSector;
		TEIFFFileDependency* dSector;
		archive.FileDependencies(nSector, dSector);
		for (int i = 0; i < nSector; ++i)
		{
			pWorld->m_sectorNames.Add(static_cast<const char*>(dSector[i].name));
		}
		delete[] dSector;
		if (archive.version > 0xb0000)
		{
			float ambientSkydomeIntensity;
			float materialIndirectScale;
			archive << ambientSkydomeIntensity;
			archive << materialIndirectScale;
		}
	}
	else
	{
		archive.ChunkBegin("MYSC", 0xffffffff, 0xff, false);
		float ambientSkydomeIntensity;
		float materialIndirectScale;
		archive << ambientSkydomeIntensity;
		archive << materialIndirectScale;
		if (archive.version > 0xb0017)
		{
			float ambientOcclusionContrast;
			float ambientOcclusionSamplingDistance;
			float ambientOcclusionSharpness;
			archive << ambientOcclusionContrast;
			archive << ambientOcclusionSharpness;
			archive << ambientOcclusionSamplingDistance;
		}
		if (archive.version > 0xb0022)
		{
			unsigned int numIndirectBounces;
			archive << numIndirectBounces;
		}
		if (archive.version > 0xb0019)
		{
			bool enableLightmaps;
			archive << enableLightmaps;
			TRndDisplayManager::s_useLightmaps = enableLightmaps;
			float lightmapTexelRatio;
			archive << lightmapTexelRatio;
			bool lightmapCompression;
			archive << lightmapCompression;
			unsigned int lightmapSuperSamplingFactor;
			archive << lightmapSuperSamplingFactor;
		}
		if (archive.version > 0xb0012 && archive.version < 0xb0017)
		{
			unsigned int nameLength = 0;
			char prefixName[1024];
			archive << nameLength;
			archive.Serialize(prefixName, nameLength);
		}
		archive.ChunkEnd("MYSC");
		archive.ChunkBegin("DPND", 0xffffffff, 0xff, false);
		unsigned int numDependencies = 0;
		archive << numDependencies;
		pWorld->m_nSectors = 0;
		for (unsigned int i = 0; i < numDependencies; ++i)
		{
			unsigned int nameLength = 0;
			unsigned short resourceType;
			char dependencyName[1024];
			archive << resourceType;
			archive << nameLength;
			archive.Serialize(dependencyName, nameLength);
			if (resourceType == RESOURCETYPE_SECTOR)
			{
				pWorld->m_nSectors++;
				pWorld->m_sectorNames.Add(static_cast<const char*>(dependencyName));
			}
		}
		archive.ChunkEnd("DPND");
	}
	archive.EndEIFFMode();
	Mem_PopCategory("World");
	return pWorld;
}






























































// Looks up every sector within its stream group, and loads and locks the ones that are not streamed; streamed
// sectors that are not in memory yet are left to the streaming system. Adds the world to the default scene
// list. Aborts if a sector that belongs to no stream group cannot be loaded.
void TRndWorld::Resource_Init(void* pData) // FUNCTION: SHH 0x110ffdd0
{
	TRndWorld* pWorld = static_cast<TRndWorld*>(pData);
	pWorld->m_nSectors = pWorld->m_sectorNames.Length();
	pWorld->m_sectors = new TResource<TRndSector>[pWorld->m_nSectors];
	pWorld->m_pSectorIsValid = new bool[pWorld->m_nSectors];
	for (unsigned int i = 0; i < pWorld->m_nSectors; ++i)
	{
		int streamGroup = IStandard->base.pIF->Stream()->GetStreamGroupIndexFromSectorName(*pWorld->m_sectorNames[i]);
		IStandard->base.pIF->Res()->BeginStreamGroup(streamGroup);
		IStandard->base.pIF->Res()->GetResource(pWorld->m_sectors[i], pWorld->m_sectorNames[i], RESOURCETYPE_SECTOR);
		IStandard->base.pIF->Res()->Lock(pWorld->m_sectors[i], 0);
		IStandard->base.pIF->Res()->EndStreamGroup();
		pWorld->m_pSectorIsValid[i] = false;
		if (pWorld->m_sectors[i].IsPtrValid())
		{
			pWorld->m_pSectorIsValid[i] = true;
		}
		else if (streamGroup == -1)
		{
			Abort(TErrorString("Scene file '%s' refers to sector file '%s', which could not be found", pWorld->m_loadedFilename.GetFilePath(KEEP_EXT), *pWorld->m_sectorNames[i]));
		}
	}
	TRndSceneList* sceneList = TRndScene::GetSceneList(TRndScene::GetDefaultWorldListID());
	if (sceneList)
	{
		sceneList->AddRenderable(pWorld, 0);
	}
}
void TRndWorld::Resource_InitTool(void* pData) // FUNCTION: SHH 0x111001e0
{
	TRndWorld* pWorld = static_cast<TRndWorld*>(pData);
	pWorld->m_nSectors = pWorld->m_sectorNames.Length();
	pWorld->m_sectors = new TResource<TRndSector>[pWorld->m_nSectors];
	pWorld->m_pSectorIsValid = new bool[pWorld->m_nSectors];
	for (unsigned int i = 0; i < pWorld->m_nSectors; ++i)
	{
		pWorld->m_pSectorIsValid[i] = true;
		IStandard->base.pIF->Res()->PreCache(pWorld->m_sectors[i], pWorld->m_sectorNames[i], RESOURCETYPE_SECTOR);
		IStandard->base.pIF->Res()->Lock(pWorld->m_sectors[i], 0);
		if (!pWorld->m_sectors[i].IsPtrValid())
		{
			Abort(TErrorString("Scene file '%s' refers to sector file '%s', which could not be found", pWorld->m_loadedFilename.GetFilePath(KEEP_EXT), *pWorld->m_sectorNames[i]));
		}
	}
}
void TRndWorld::Resource_Unload(void* pData) // FUNCTION: SHH 0x11100510
{
	TRndWorld* pWorld = static_cast<TRndWorld*>(pData);
	if (pWorld)
		TRndDeviceManager::AddDeadRenderable(pWorld);
	s_world.m_pResBase = 0;
}
void TRndWorld::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x11100540
{
	if (archive.IsFileEIFF())
	{
		archive.BeginEIFFMode();
		if (archive.version >= 0xb0015)
		{
			archive.ChunkBegin("MYSC", 0, 0xff, false);
			archive.ChunkEnd("MYSC");
			archive.ChunkBegin("DPND", 0xffffffff, 0xff, false);
			unsigned int numDependencies = 0;
			archive << numDependencies;
			for (unsigned int i = 0; i < numDependencies; ++i)
			{
				unsigned short resourceType = 0xffff;
				archive << resourceType;
				unsigned int nameLength = 0;
				archive << nameLength;
				char nameBuf[1024];
				archive.Serialize(nameBuf, nameLength);
				short streamGroup = -1;
				if (IStandard->base.pIF->Stream() && resourceType == RESOURCETYPE_SECTOR)
				{
					streamGroup = IStandard->base.pIF->Stream()->GetStreamGroupIndexFromSectorName(nameBuf);
				}
				TFileDependency& dependency = fileDependencies.AddAndGet(TFileDependency());
				dependency.m_iStreamGroup = streamGroup;
				dependency.m_iFileType = resourceType;
				dependency.m_strFileName = TIDString(nameBuf);
			}
			archive.ChunkEnd("DPND");
		}
		archive.EndEIFFMode();
	}
}







// Returns a sector by index. If it is not usable yet, returns a null resource, unless bIncludeUnloaded is set.
TResource<TRndSector> TRndWorld::GetSector(unsigned int nIndex, bool bIncludeUnloaded) // FUNCTION: SHH 0x111007b0
{
	ASSERT(nIndex < m_nSectors);
	if (bIncludeUnloaded || m_pSectorIsValid[nIndex])
		return m_sectors[nIndex];
	return TResource<TRndSector>::Null;
}



// Returns the name of a sector's file, which is known even while the sector is not loaded.
const TString& TRndWorld::GetSectorFileName(unsigned int nIndex) // FUNCTION: SHH 0x11100840
{
	ASSERT(nIndex < m_nSectors);
	return m_sectorNames.At(nIndex);

}

// Returns the name stored in the sector itself; the sector must be loaded, as this is not checked.
const TIDString& TRndWorld::GetSectorName(unsigned int nIndex) // FUNCTION: SHH 0x111008a0 // The return-through-sector lookup emits an extra frame slot in retail.
{
	return GetSector(nIndex, false)->m_name;
}

// Finds a loaded sector by the name stored in it; returns a null resource if there is none.
TResource<TRndSector> TRndWorld::GetSectorByName(const TIDString& name) // FUNCTION: SHH 0x111008d0
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pSector && m_pSectorIsValid[i] && pSector->m_name == name)
			return m_sectors[i];
	}
	return TResource<TRndSector>::Null;
}





// Finds a loaded sector by the name of its file; returns a null resource if there is none.
TResource<TRndSector> TRndWorld::GetSectorByFileName(const TIDString& name) // FUNCTION: SHH 0x111009c0
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pSector && m_pSectorIsValid[i])
		{
			if (TIDString(pSector->GetFileName()) == name)
				return m_sectors[i];
		}
	}
	return TResource<TRndSector>::Null;
}






// Does nothing: the world needs no synchronization between threads.
void TRndWorld::SynchronizeForMultiThreading() // FUNCTION: SHH 0x11100b40
{
}














// Marks a sector as unusable, so that lookups skip it, and has the world prepared again before it is next
// drawn.
void TRndWorld::SectorIsInvalid(TRndSector* pInvalidSector) // FUNCTION: SHH 0x11100b50
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pInvalidSector == pSector)
		{
			m_pSectorIsValid[i] = false;
			break;
		}
	}
	SectorValidityHasChanged();
}




// Marks a sector as usable again, and has the world prepared again before it is next drawn.
void TRndWorld::SectorIsValid(TRndSector* pValidSector) // FUNCTION: SHH 0x11100c00
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pValidSector == pSector)
		{
			m_pSectorIsValid[i] = true;
			break;
		}
	}
	SectorValidityHasChanged();
}



// After a change in the loaded sectors, connects portals and impostors to the sectors they name and resets the
// sector cache. Does nothing while no sector has changed, or without a world.
void TRndWorld::PrepareForRendering() // FUNCTION: SHH 0x11100cb0
{
	if (this && m_bWorldIsDirty)
	{
		for (unsigned int i = 0; i < m_nSectors; ++i)
		{
			TRndSector* pSector = m_sectors[i].GetPtr();
			if (pSector && m_pSectorIsValid[i] && pSector->m_type != RND_SECTOR_SKYBOX)
			{
				TRndSectorType sectorType = pSector->m_type;
				if (sectorType == RND_SECTOR_INDOORIMPOSTOR || sectorType == RND_SECTOR_OUTDOORIMPOSTOR)
				{
					for (unsigned int j = 0; j < pSector->m_numSectorsToImpostor; ++j)
					{
						const char* pName = pSector->m_pSectorsToImpostor[j];
						TResource<TRndSector>& pImpostored = pSector->m_pImpostoredSectors[j];
						// Original bug (R36): checks pName[j] instead of pName[0].
						if (!pImpostored.IsPtrValid() && pName && pName[j] != '\0')
						{
							pSector->m_pImpostoredSectors[j] = GetSectorByFileName(TIDString(pName));
						}
						if (pImpostored.IsPtrValid())
						{
							pImpostored->m_smFlags |= 0x10;
						}
					}
				}
				unsigned int numPortals = pSector->m_numPortals;
				TRndPortal* pPortal = pSector->m_pPortals;
				while (numPortals--)
				{
					if (!pPortal->m_pAdjacentSector.IsPtrValid())
					{
						pPortal->m_pAdjacentSector = GetSectorByFileName(TIDString(pPortal->m_pAdjacentSectorName));
					}
					pPortal++;
				}
			}
		}
		ConstructOcclusionGeometry();
		TRndPortalAgent::InvalidateSectorCache();
		m_bWorldIsDirty = false;
	}
}































































// Does nothing: no occlusion geometry is built.
void TRndWorld::ConstructOcclusionGeometry() // FUNCTION: SHH 0x11100fb0
{
}

















































































































































































































































// Updates the level of detail and its blending, as seen by the camera, in every sector that is marked as
// visible and not ghosted. Each of these sectors updates only its first model.
void TRndWorld::CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale) // FUNCTION: SHH 0x11100fc0
{
	for (unsigned int i = 0; i < m_nSectors; ++i)
	{
		TRndSector* pSector = m_sectors[i].GetPtr();
		if (pSector)
			pSector->CalculateLODAndBlendScale(camMtx, verticalScale);
	}
}



// Loads a scene and its sector files straight from disk, for tools that run without the resource manager. With
// setGlobal, it replaces the current world. Returns 0 if the scene cannot be opened; sectors that cannot be
// loaded are only marked as unusable.
TRndWorld* TRndWorld::LoadFromFileForTool(const char* fileName, bool setGlobal) // FUNCTION: SHH 0x11101070
{
	if (setGlobal && s_world.IsPtrValid())
	{
		Resource_Unload(s_world.GetPtr());
		s_world.Free(false);
		s_world = TResource<TRndWorld>::Null;
	}
	TRndWorld* pRndWorld = 0;
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fileName, false);
	if (StdFile::GetError(fileHandle) == 0)
	{
		TArchiveReadFile tArchive(fileHandle, false);
		pRndWorld = static_cast<TRndWorld*>(Resource_Load(tArchive, tArchive.Length(), fileName, 0));
		if (pRndWorld)
		{
			pRndWorld->m_nSectors = pRndWorld->m_sectorNames.Length();
			pRndWorld->m_sectors = new TResource<TRndSector>[pRndWorld->m_nSectors];
			pRndWorld->m_pSectorIsValid = new bool[pRndWorld->m_nSectors];
			for (unsigned int i = 0; i < pRndWorld->m_nSectors; ++i)
			{
				pRndWorld->m_pSectorIsValid[i] = false;
				TRndSector* sector = new TRndSector;
				TString sectorFilename(pRndWorld->m_sectorNames[i]);
				sectorFilename.Append(".sct");
				TString fullSectorFileName;
				bool bFound = TRndDirectory::GetPathOfFilename(fullSectorFileName, sectorFilename);
				fullSectorFileName.Append(sectorFilename);
				if (bFound)
				{
					bool bLoadOk = sector->LoadFromFile(*fullSectorFileName, 0);
					if (bLoadOk)
					{
						pRndWorld->m_sectors[i].Allocate(sector, RESOURCETYPE_SECTOR);
						pRndWorld->m_pSectorIsValid[i] = true;
					}
					else
					{
						delete sector;
					}
				}
				else
				{
					pRndWorld->m_pSectorIsValid[i] = false;
				}
			}
			pRndWorld->m_bWorldIsDirty = true;
		}
		StdFile::Close(fileHandle);
	}
	if (setGlobal)
	{
		s_world.Allocate(pRndWorld, RESOURCETYPE_RENDERSCENE);
	}
	return pRndWorld;
}
























































// Returns the reflection plane with this name from the loaded sectors, or 0 if there is none.
TRndReflectionPlane* TRndWorld::GetReflectionPlane(const TIDString& name) // FUNCTION: SHH 0x11101590 // The resource and validity predicates leave a different stack frame.
{
	for (unsigned int i = 0; i < GetNumOfSectors(); ++i)
	{
		TResource<TRndSector> sector = GetSector(i, false);
		if (sector.IsPtrValid())
		{
			TRndReflectionPlane* pPlane = sector->GetReflectionPlane(name);
			if (pPlane)
				return pPlane;
		}
	}
	return 0;
}
void TRndWorld::SetReflectionPlaneMatrix(const TIDString& name, const TMatrix4& orientation) // FUNCTION: SHH 0x11101630
{
	for (unsigned int i = 0; i < GetNumOfSectors(); ++i)
	{
		TResource<TRndSector> sector = GetSector(i, false);
		if (sector.IsPtrValid())
		{
			TRndReflectionPlane* pPlane = sector->GetReflectionPlane(name);
			if (pPlane)
				pPlane->Setup(orientation, pPlane->m_width, pPlane->m_height);
		}
	}
}












// Returns the matrix of the named reflection plane, or the identity matrix if no loaded sector has it.
TMatrix4 TRndWorld::GetReflectionPlaneMatrix(const TIDString& name) // FUNCTION: SHH 0x11101700
{
	for (unsigned int i = 0; i < GetNumOfSectors(); ++i)
	{
		TResource<TRndSector> sector = GetSector(i, false);
		if (sector.IsPtrValid())
		{
			TRndReflectionPlane* pPlane = sector->GetReflectionPlane(name);
			if (pPlane)
				return pPlane->m_matrix;
		}
	}
	return TMatrix4::IDENTITY;
}













// Clears the temporary render flags of every model in the loaded sectors.
void TRndWorld::ClearTemporaryFlags() // FUNCTION: SHH 0x111017c0
{
	unsigned int nSectors = m_nSectors;
	for (unsigned int i = 0; i < nSectors; ++i)
	{
		TRndSector* pSector = GetSector(i, false).GetPtr();
		if (pSector)
			pSector->ClearTemporaryFlags();
	}
}




// FUNCTION: SHH 0x111020b0
// FUNCTION: SHH 0x11102600
// FUNCTION: SHH 0x11102740

