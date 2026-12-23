// path: Slayer\Engine\eGraphics\scene\RndSector.cpp
#include "RenderAPI.h"
#include "RndSector.h"
#include "RndPortal.h"
#include "RndVolumetric.h"
#include "RndReflectionPlane.h"
#include "RndPortalAgent.h"
#include "RndShadowMapAgent.h"
#include "../system/rndDeviceManager.h"
#include "StdFile.h"
#include "Scene/RndLight.hpp"
#include "rndWorld.h"
TRndSector::TRndSector() // FUNCTION: SHH 0x110f5830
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
#include "Geometry/RndImm.h"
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
#include "../Geometry/RndGeometry.h"
#include "../system/RndDirectory.h"
// Adds the sector to a scene list and has all cached sector data rebuilt. Always returns false.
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
#include "../../../StdGlobal/StdGlobalParams.h"
#include <string.h>

#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdTrivialMemoryPool.h"
bool TRndSector::LoadFromArchive(TArchive& archive, TResource<TRndModel>* pModelList) // FUNCTION: SHH 0x110f64e0
{
	archive.BeginEIFFMode();
	archive.ChunkBegin("SCTR", 0xffffffff, 0xff, false);


	if (archive.version > 0xb0001)
	{
		static char s_name[256];
		unsigned int nameLen;
		archive << nameLen;




		archive.Serialize(s_name, nameLen);

		m_name = TIDString(s_name);


		const char* pArchiveName = archive.GetName();
		int i = 0;
		int nameStart = 0;
		int nameEnd = 0;
		while (1)
		{
			char c = pArchiveName[i];
			if (c)
			{
				if (c == '\\')
					nameStart = i + 1;
				else if (c == '.')
					nameEnd = i;
			}
			else
				break;
			++i;
		}
		char archiveName[255];
		int j;
		for (j = nameStart; j < nameEnd; ++j)
			archiveName[j - nameStart] = pArchiveName[j];
		archiveName[j - nameStart] = 0;
		m_fileName = archiveName;
	}
	if (archive.version > 0xb0016)
	{
		unsigned int filenameLen;
		archive << filenameLen;

		char filename[1024];
		archive.Serialize(filename, filenameLen);

		m_fileName = filename;
	}


	const char* pFileName = m_fileName.GetBufPtr();
	int prefixLen = 0;
	while (pFileName[prefixLen] != '_' && pFileName[prefixLen] != 0)
		++prefixLen;
	char prefix[512];
	for (unsigned int i = 0; i < prefixLen + 1; ++i)
		prefix[i] = m_fileName.GetBufPtr()[i];
	prefix[prefixLen + 1] = 0;
	m_prefix = prefix;











	if (archive.version > 0xb0000)
	{
		unsigned int sectorType;
		archive << sectorType;
		m_type = (TRndSectorType)sectorType;
	}
	else
	{
		bool isOutdoors;
		archive << isOutdoors;
		if (isOutdoors)
			m_type = RND_SECTOR_OUTDOOR;
		bool isSkyBox;
		archive << isSkyBox;
		if (isSkyBox)
			m_type = RND_SECTOR_SKYBOX;
	}


	if (archive.version > 0xb0001 && (m_type == RND_SECTOR_INDOORIMPOSTOR || m_type == RND_SECTOR_OUTDOORIMPOSTOR))
	{
		if (archive.version > 0xb000a)
			archive << m_numSectorsToImpostor;
		if (m_numSectorsToImpostor)
		{
			m_pSectorsToImpostor = new char*[m_numSectorsToImpostor];
			m_pImpostoredSectors = new TResource<TRndSector>[m_numSectorsToImpostor];




			for (unsigned int i = 0; i < m_numSectorsToImpostor; ++i)
			{
				unsigned int nameLen;
				archive << nameLen;
				char tempName[512];
				archive.Serialize(tempName, nameLen);

				TString tempFilename = m_prefix + TString(tempName);

				char firstFewChars[1024];
				memcpy(firstFewChars, tempName, m_prefix.Length());

				firstFewChars[m_prefix.Length()] = 0;



				if (StrCmp(firstFewChars, m_prefix.GetBufPtr()) == 0)
				{


					m_pSectorsToImpostor[i] = new char[StrLen(tempName) + 1];


					StrCpy(m_pSectorsToImpostor[i], tempName);
				}
				else
				{
					m_pSectorsToImpostor[i] = new char[StrLen(tempFilename.GetBufPtr()) + 1];
					StrCpy(m_pSectorsToImpostor[i], *tempFilename);
				}
			}
		}
	}






































	archive << m_numPortals;
	if (m_numPortals)
	{
		m_pPortals = array_pool_new<TRndPortal>(m_numPortals);
		for (unsigned int i = 0; i < m_numPortals; ++i)
			m_pPortals[i].LoadFromArchive(archive);
	}
	if (archive.version > 0xb0001)
	{
		archive << m_numAntiPortals;
		m_pAntiPortals = array_pool_new<TRndPortal>(m_numAntiPortals);
		for (unsigned int i = 0; i < m_numAntiPortals; ++i)
			m_pAntiPortals[i].LoadFromArchive(archive);
	}
	archive << m_numSectorHulls;
	if (m_numSectorHulls)
	{
		m_pSectorHulls = array_pool_new<TRndConvexHull>(m_numSectorHulls);
		for (unsigned int i = 0; i < m_numSectorHulls; ++i)
			m_pSectorHulls[i].LoadFromArchive(archive);
	}
	if (archive.version > 0xb0001)
	{
		archive << m_numGeneralHulls;
		if (m_numGeneralHulls)
		{
			m_pGeneralHulls = new TRndConvexHull[m_numGeneralHulls];
			for (unsigned int i = 0; i < m_numGeneralHulls; ++i)
				m_pGeneralHulls[i].LoadFromArchive(archive);
		}
	}
	if (archive.version > 0xb001a)
	{
		archive << m_numVolumetrics;
		if (m_numVolumetrics)
		{
			m_pVolumetrics = new TRndVolumetric[m_numVolumetrics];
			for (unsigned int i = 0; i < m_numVolumetrics; ++i)
				m_pVolumetrics[i].LoadFromArchive(archive);
		}
	}
	if (archive.version > 0xb0025)
	{
		archive << m_numReflectionPlanes;
		if (m_numReflectionPlanes)
		{
			m_pReflectionPlanes = new TRndReflectionPlane[m_numReflectionPlanes];
			for (unsigned int i = 0; i < m_numReflectionPlanes; ++i)
			{
				m_pReflectionPlanes[i].LoadFromArchive(archive);
				m_pReflectionPlanes[i].m_pParentSector = this;
			}
		}
	}
	m_numNonInstanceModels = 0;
	m_numInstanceModels = 0;
	if (archive.version > 0xb0032)
	{
		archive << m_numNonInstanceModels;
		archive << m_numInstanceModels;
	}
	else
	{
		unsigned int numModelsOldVersion;
		archive << numModelsOldVersion;
		bool containsNonInstanceModel;
		archive << containsNonInstanceModel;
		if (containsNonInstanceModel)
			m_numNonInstanceModels = 1;
		m_numInstanceModels = numModelsOldVersion - m_numNonInstanceModels;
	}
	m_numModels = m_numNonInstanceModels + m_numInstanceModels;
	ASSERTMSG(m_numModels < 1024, "Too many Models existed in the sector!!!\n");
	m_pModels = array_pool_new<TResource<TRndModel> >(m_numModels);



	unsigned int numUniqueNames;

	archive << numUniqueNames;
	char* uniqueNames = array_pool_new<char>(numUniqueNames * 64);


	archive.Serialize(uniqueNames, numUniqueNames * 64);
	unsigned int* modelIndices = array_pool_new<unsigned int>(m_numModels);


	archive.Serialize(modelIndices, m_numModels * sizeof(unsigned int));

	TResource<TRndModel>* model = 0;

	if (pModelList)
		model = pModelList;
	else
		model = array_pool_new<TResource<TRndModel> >(numUniqueNames);

	for (unsigned int i = 0; i < numUniqueNames; ++i)
	{
		char name[65];
		StrNCpy(name, &uniqueNames[i * 64], 64);
		name[64] = 0;
		if (!pModelList)
		{
			if (TResourceManager::s_bUseResourceManager)
			{
				IStandard->base.pIF->Res()->PreCache(model[i], name, RESOURCETYPE_MODEL, 0);



				IStandard->base.pIF->Res()->Lock(model[i].m_pResBase, 0);
				if (!model[i].IsPtrValid())
					IStandard->base.pAbort(TErrorString("Sector file %s couldn't open sub-model file %s, thus the map can't be loaded", archive.GetName(), name).GetBuffer());
			}
			else
			{
				TString path, fullFilename;
				TString correctedName(name);
				bool found = TRndDirectory::GetPathOfFilename(path, TString(name));
				ASSERTMSG(found, TString("Could not find MDL"));
				fullFilename = path + TString(name);

				TFileName filename(fullFilename, LOWERCASE);
				TString newFilename(filename.GetFullFilePath());




				if (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages))
					newFilename.Path_ReplaceExtension("pc_mdl");




				model[i].Allocate(RESOURCETYPE_MODEL);
				TRndModel::LoadFromFileIntoResource(*newFilename, model[i]);
			}
		}


		if (model[i]->m_flags & 0x20)

			m_flags |= 4;



		model[i].GetPtr()->DisableSectorable();


		if (m_type == RND_SECTOR_SKYBOX)
		{


			TResource<TRndModel> pModel = model[i];
			pModel->m_flags |= 4;
			pModel->DisableFrustumCulling();
			for (unsigned short j = 0; j < pModel->m_numMeshes; ++j)
			{
				TRndMeshStatic* pMesh = &pModel->m_pMeshes[j];

				pMesh->SetTransformParent(&*pModel);

				pMesh->m_flags |= 0x400;
				pMesh->m_flags &= ~0x18;

				pMesh->m_lodBitField = 0xffffffff;

				for (unsigned short k = 0; k < pMesh->m_numGeometries; ++k)
				{
					TRndMaterial& material = *pMesh->m_pMaterials[k];

					pMesh->m_pGeometries[k].SetTransformParent(&*pModel);


					if (material.m_sortingGroup != 1 && (material.m_sortingGroup < 0x12 || material.m_sortingGroup > 0x19))
						material.m_sortingGroup = 0x19;


					pMesh->m_pGeometries[k].m_stateFlags += 0x20000000;
				}
			}
		}
	}

	for (unsigned int i = 0; i < m_numModels; ++i)
	{


		if (i < m_numNonInstanceModels)

			m_pModels[i] = model[i];

		else
		{

			m_pModels[i].Allocate(RESOURCETYPE_MODEL);
			m_pModels[i]->CreateFromTemplate(model[modelIndices[i]], 0);
		}



		TMatrix4 worldMatrix;
		worldMatrix.Serialize(archive);
		m_pModels[i]->SetWorldTransform(worldMatrix, TVector::ZERO);



		unsigned int numStreamOverrides;
		archive << numStreamOverrides;
		for (unsigned int j = 0; j < numStreamOverrides; ++j)
		{
		}















		unsigned int numMeshes = m_pModels[i]->m_numMeshes;
		TRndMeshStatic* pMeshes = m_pModels[i]->m_pMeshes;

		for (unsigned int k = 0; k < numMeshes; ++k)

			pMeshes[k].m_pRootSector = this;
	}



	if (archive.version > 0xb0025)
	{
		unsigned int numReflectionPlaneAssociations;
		archive << numReflectionPlaneAssociations;

		for (unsigned int i = 0; i < numReflectionPlaneAssociations; ++i)
		{
			unsigned int modelID;

			if (archive.version > 0xb0032)
				archive << modelID;
			else
				modelID = 0;
			unsigned int meshID;
			archive << meshID;
			unsigned int reflectionPlaneID;
			archive << reflectionPlaneID;
			ASSERTMSG(modelID < m_numModels, TErrorString("Sector '%s' reflection plane referencing a model that doesn't exist!", m_fileName));
			ASSERTMSG(meshID < m_pModels[modelID]->m_numMeshes, TErrorString("Sector '%s' reflection plane data out of step with the model '%s'!", m_fileName, m_pModels[modelID]->m_pFilename));

			TRndMeshStatic* pMesh = &m_pModels[modelID]->m_pMeshes[meshID];
			pMesh->m_pReflectionPlane = &m_pReflectionPlanes[reflectionPlaneID];
			for (unsigned int j = 0; j < pMesh->m_numGeometries; ++j)
				pMesh->m_pGeometries[j].m_pReflectionPlane = &m_pReflectionPlanes[reflectionPlaneID];
		}
	}


	archive << m_octree.m_numNodes;
	m_pRadianceData = pool_new<TRndRadiance>();
	m_pRadianceData->LoadFromArchive(archive);
	if (m_type == RND_SECTOR_SKYBOX || m_type == RND_SECTOR_OUTDOORIMPOSTOR || m_type == RND_SECTOR_INDOORIMPOSTOR)
	{
		delete m_pRadianceData;
		m_pRadianceData = 0;
	}

	bool isLevelStreaming = false;
	TTrivialMemoryPool::Enable();
	TTrivialMemoryPool* pPool = TTrivialMemoryPool::GetActiveMemoryPool();
	if (pPool && pPool->m_overview.m_poolUseType == PoolUse_LevelStreaming)
		isLevelStreaming = true;
	TTrivialMemoryPool::Disable();


	archive << m_numProjectorLights;

	if (m_numProjectorLights)
	{

		m_pProjectorLights = array_pool_new<TRndProjectorLight>(m_numProjectorLights);


		TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_PROJECTORREGISTRY));
		for (unsigned int i = 0; i < m_numProjectorLights; ++i)

		{


			m_pProjectorLights[i].LoadFromArchive(archive, false);

			if (m_type == RND_SECTOR_SKYBOX)

			{


				if (TRndDeviceManager::s_clientParams.m_enableSunlight)

				{

					m_pProjectorLights[i].m_transformability = RND_LIGHT_TRANFORMABILITY_STATIC;
					m_pProjectorLights[i].m_technique = RND_LIGHT_TECHNIQUE_PROJECTOR;
					m_pProjectorLights[i].m_flags |= 0xb2;



					TRndShadowMapAgent::UnregisterProjector(&m_pProjectorLights[i]);
				}

			}

			else



				m_pProjectorLights[i].SetParentSector(this);







			if (isLevelStreaming)

				TRndShadowMapAgent::UnregisterProjector(&m_pProjectorLights[i]);



		}
	}



	archive << m_numVertexLights;

	if (m_numVertexLights)
	{
		m_pVertexLights = array_pool_new<TRndVertexLight>(m_numVertexLights);
		for (unsigned int i = 0; i < m_numVertexLights; ++i)
		{
			m_pVertexLights[i].LoadFromArchive(archive);
			m_pVertexLights[i].SetParentSector(this);
		}
	}
	if (archive.version > 0xb000b)
	{
		archive << m_numPixelLights;

		if (m_numPixelLights)
		{
			m_pPixelLights = array_pool_new<TRndPixelLight>(m_numPixelLights);
			for (unsigned int i = 0; i < m_numPixelLights; ++i)
			{
				m_pPixelLights[i].LoadFromArchive(archive);
				m_pPixelLights[i].SetParentSector(this);
			}
		}
	}
	if (archive.version > 0xb0011)
		archive << m_mysProcessStamp;
	if (archive.version > 0xb0013)
	{
		unsigned int meshSplitPolycountThreshold;
		archive << meshSplitPolycountThreshold;
	}
	if (archive.version > 0xb0008)
	{
		for (unsigned int i = 0; i < m_numProjectorLights; ++i)
		{

			unsigned int numEntries;
			archive << numEntries;
			if (numEntries)
			{
				m_pProjectorLights[i].m_objectCache.m_mysProcessStamp = m_mysProcessStamp;
				m_pProjectorLights[i].m_objectCache.m_numStaticObjects = numEntries;
				m_pProjectorLights[i].m_objectCache.m_pStaticObjects = array_pool_new<TRndLightObjectCacheElement>(numEntries);
			}

			for (unsigned int j = 0; j < numEntries; ++j)
			{
				unsigned int sectorNameLength;
				archive << sectorNameLength;
				char SectorName[128];
				archive.Serialize(SectorName, sectorNameLength);

				m_pProjectorLights[i].m_objectCache.m_pStaticObjects[j].m_sectorName = TIDString(SectorName);
				unsigned int modelID;
				archive << modelID;
				m_pProjectorLights[i].m_objectCache.m_pStaticObjects[j].m_modelIndex = modelID;
				unsigned int meshID;
				archive << meshID;
				m_pProjectorLights[i].m_objectCache.m_pStaticObjects[j].m_meshIndex = meshID;
			}
		}
	}


	if (archive.version > 0xb000d)
	{
		for (unsigned int i = 0; i < m_numPixelLights; ++i)
		{

			unsigned int numEntries;
			archive << numEntries;
			if (numEntries)
			{
				m_pPixelLights[i].m_objectCache.m_mysProcessStamp = m_mysProcessStamp;
				m_pPixelLights[i].m_objectCache.m_numStaticObjects = numEntries;
				m_pPixelLights[i].m_objectCache.m_pStaticObjects = array_pool_new<TRndLightObjectCacheElement>(numEntries);
			}

			for (unsigned int j = 0; j < numEntries; ++j)
			{


				unsigned int sectorNameLength;
				archive << sectorNameLength;
				char SectorName[128];
				archive.Serialize(SectorName, sectorNameLength);



				m_pPixelLights[i].m_objectCache.m_pStaticObjects[j].m_sectorName = TIDString(SectorName);
				unsigned int modelID;
				archive << modelID;
				m_pPixelLights[i].m_objectCache.m_pStaticObjects[j].m_modelIndex = modelID;
				unsigned int meshID;
				archive << meshID;
				m_pPixelLights[i].m_objectCache.m_pStaticObjects[j].m_meshIndex = meshID;
			}
		}
	}

	if (archive.version >= 0xb0011)
	{
		unsigned int flags;

		archive << flags;

		m_flags |= flags;
	}
	else
		m_flags |= 1;



	if (archive.version >= 0xb0024)
	{

		archive << m_numCubemapProbes;


		if (m_numCubemapProbes > 0)

			m_pCubemapProbes = new TRndSectorCubemapProbe[m_numCubemapProbes];



		for (unsigned int i = 0; i < m_numCubemapProbes; ++i)
		{


			unsigned int cubemapNameLength;

			archive << cubemapNameLength;
			char pCubemapName[128];


			archive.Serialize(pCubemapName, cubemapNameLength);


			TString cubemapFilename = pCubemapName;
			archive << m_pCubemapProbes[i].m_position;



			m_pCubemapProbes[i].m_pCubemapTexture = TRndTexture::CreateFromAsset(cubemapFilename.GetBufPtr());
		}

	}
	if (uniqueNames)

		delete[] uniqueNames;

	if (modelIndices)



		delete[] modelIndices;
	if (model)




	{
		delete model;

		model = 0;


	}
	archive.ChunkEnd("SCTR");


	archive.EndEIFFMode();
	TVector vMin(0.0f, 0.0f, 0.0f);
	TVector vMax(0.0f, 0.0f, 0.0f);

	unsigned int numModels = m_numModels;
	TResource<TRndModel>* pModels = m_pModels;
	while (numModels--)


	{
		TResource<TRndModel> pModel = *pModels;
		TVector vModelMin = pModel->m_boundBox[0].m_vMin;

		TVector vModelMax = pModel->m_boundBox[0].m_vMax;
		if (vModelMin.x < vMin.x) vMin.x = vModelMin.x;
		if (vModelMin.y < vMin.y) vMin.y = vModelMin.y;
		if (vModelMin.z < vMin.z) vMin.z = vModelMin.z;
		if (vModelMax.x < vMin.x) vMin.x = vModelMax.x;
		if (vModelMax.y < vMin.y) vMin.y = vModelMax.y;
		if (vModelMax.z < vMin.z) vMin.z = vModelMax.z;
		if (vModelMin.x > vMax.x) vMax.x = vModelMin.x;
		if (vModelMin.y > vMax.y) vMax.y = vModelMin.y;
		if (vModelMin.z > vMax.z) vMax.z = vModelMin.z;
		if (vModelMax.x > vMax.x) vMax.x = vModelMax.x;
		if (vModelMax.y > vMax.y) vMax.y = vModelMax.y;
		if (vModelMax.z > vMax.z) vMax.z = vModelMax.z;
		++pModels;
	}





	for (int i = 0; i < 1; ++i)
	{
		m_boundBox[i].m_vMin = vMin;
		m_boundBox[i].m_vMax = vMax;
	}


	TVector center = (vMin + vMax) * 0.5f;
	TVector extent = vMax - center;
	float radius = MSqrt(extent.LengthSquared());
	for (int i = 0; i < 1; ++i)
	{
		m_boundSphere[i].m_center = center;
		m_boundSphere[i].m_radius = radius;
	}

	if ((m_type == RND_SECTOR_OUTDOORIMPOSTOR || m_type == RND_SECTOR_INDOORIMPOSTOR) && m_numSectorsToImpostor == 0)
	{
		for (unsigned int i = 0; i < m_numModels; ++i)
		{
			TResource<TRndModel> pModel = m_pModels[i];
			for (int j = 0; j < pModel->m_numMeshes; ++j)
			{
				TRndMeshStatic* pMesh = &pModel->m_pMeshes[j];
				pMesh->m_flags &= ~0x78;
			}
		}
		m_flags |= 2;
	}
	if (m_flags & 2)
		m_flags &= ~4;



	return true;
}
#include "StdFileError.h"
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

// Resource manager callback: creates a sector and loads it from its level file.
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

// Resource manager callback: queues the sector for deletion by the renderer.
void TRndSector::Resource_Unload(void* pData) // FUNCTION: SHH 0x110f9c80
{
	TRndSector* pSector = static_cast<TRndSector*>(pData);
	pSector->MarkForDeletion();
}


// Streaming callback: queues a sector that was streamed out for deletion by the renderer.
void TRndSector::Resource_UnloadStreaming(void* pData) // FUNCTION: SHH 0x110f9ca0
{
	TRndSector* pSector = static_cast<TRndSector*>(pData);
	pSector->MarkForDeletion();
}

// Streaming callback for a sector that has finished loading: registers its projector lights, which were left
// out while loading, and makes the sector visible in the world.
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

// Turns debug wireframe drawing on or off for all models of the sector.
void TRndSector::VisualHint_SetDebugWireFrame(bool w) // FUNCTION: SHH 0x110fa220 // The model wireframe update loop still has a smaller frame around resource access.
{
	for (unsigned int i = 0; i < m_numModels; ++i)
	{
		m_pModels[i]->VisualHint_SetDebugWireFrame(w);
	}
}


// Turns debug drawing without textures on or off for all models of the sector.
void TRndSector::VisualHint_SetDebugNoTexture(bool t) // FUNCTION: SHH 0x110fa280 // The model texture-disable loop still has a smaller frame around resource access.
{
	for (unsigned int i = 0; i < m_numModels; ++i)
	{
		m_pModels[i]->VisualHint_SetDebugNoTexture(t);
	}
}

// Turns debug drawing without lighting on or off for all models. It also keeps the sector's static lights from
// being gathered while it is on.
void TRndSector::VisualHint_SetDebugNoLight(bool l) // FUNCTION: SHH 0x110fa2e0 // The effect or render-list state propagation path is incomplete.
{
	m_bDisableLights = l;
	for (unsigned int i = 0; i < m_numModels; ++i)
	{
		m_pModels[i]->VisualHint_SetDebugNoLight(l);
	}
}


// Returns the number of models in the sector, instanced ones included.
unsigned int TRndSector::GetModelCount() // FUNCTION: SHH 0x110fa350
{
	return m_numModels;
}


// Returns one of the sector's models. Asserts if the index is out of range.
TResource<TRndModel>& TRndSector::GetModel(unsigned int nIndex) // FUNCTION: SHH 0x110fa370
{
	ASSERT(nIndex < m_numModels);
	return m_pModels[nIndex];
}

// Returns a projector light by its index in the sector.
TRndProjectorLight* TRndSector::GetProjectorLight(const int index) // FUNCTION: SHH 0x110fa3d0
{
	ASSERT(index < m_numProjectorLights);
	return &m_pProjectorLights[index];

}

// Finds a projector light by name; null if the sector has none with that name.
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

// Returns a per-vertex light by its index in the sector.
TRndVertexLight* TRndSector::GetVertexLight(const int index) // FUNCTION: SHH 0x110fa4a0
{
	ASSERT(index < m_numVertexLights);
	return &m_pVertexLights[index];

}

// Finds a per-vertex light by name; null if the sector has none with that name.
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
// Returns a per-pixel light by its index in the sector.
TRndPixelLight* TRndSector::GetPixelLight(const int index) // FUNCTION: SHH 0x110fa570
{
	ASSERT(index < m_numPixelLights);
	return &m_pPixelLights[index];

}

// Finds a per-pixel light by name; null if the sector has none with that name.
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

// Returns the reflection cubemap of the probe nearest to a position, or a null texture if there are no probes.
// The search starts at the second probe, so the first one is only used when no other is in reach.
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

// Returns one of the hulls that define the sector's space. Hull 0 encloses the whole sector, the others are its
// parts.
TRndConvexHull* TRndSector::GetVisibilityHull(const int index) // FUNCTION: SHH 0x110fa710
{
	ASSERT(index < m_numSectorHulls);
	return &m_pSectorHulls[index];

}

// Finds one of the hulls that define the sector's space by name; null if there is none.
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

// Returns a reflection plane by its index in the sector.
TRndReflectionPlane* TRndSector::GetReflectionPlane(const int index) // FUNCTION: SHH 0x110fa860
{
	ASSERT(index < m_numReflectionPlanes);
	return &m_pReflectionPlanes[index];

}

// Finds a reflection plane by name; null if the sector has none with that name.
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
// Returns a general-purpose hull by index; these hulls play no part in the visibility tests.
TRndConvexHull* TRndSector::GetGeneralHull(const int index) // FUNCTION: SHH 0x110fa9b0
{
	ASSERT(index < m_numGeneralHulls);
	return &m_pGeneralHulls[index];

}

// Finds a general-purpose hull by name; null if the sector has none with that name.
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



// Returns one of the portals that lead to neighbouring sectors.
TRndPortal* TRndSector::GetPortal(const int index) const // FUNCTION: SHH 0x110fab00
{
	ASSERT(index < m_numPortals);
	return &m_pPortals[index];

}

// Finds a portal by name; null if the sector has none with that name.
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

// Returns one of the sector's anti-portals, which hide what is behind them.
TRndPortal* TRndSector::GetAntiPortal(const int index) // FUNCTION: SHH 0x110fac50
{
	ASSERT(index < m_numAntiPortals);
	return &m_pAntiPortals[index];

}

// Finds an anti-portal by name; null if the sector has none with that name.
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

// Switches the sector off in the world, then takes it off all scene lists.
bool TRndSector::RemoveFromAllRenderLists() // FUNCTION: SHH 0x110fada0
{
	SetEnabled(false);
	return TRndRenderable::RemoveFromAllRenderLists();


}

// Shows or hides the sector in the world. Hiding also frees its light links and unregisters its projectors.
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

// Unregisters the sector's projector lights and queues the sector to be deleted later by the renderer.
void TRndSector::MarkForDeletion() // FUNCTION: SHH 0x110faf60
{
	for (unsigned int i = 0; i < m_numProjectorLights; ++i)
	{
		TRndShadowMapAgent::UnregisterProjector(&m_pProjectorLights[i]);
	}
	TRndDeviceManager::AddDeadRenderable(this);



}

// Tints the ambient light of everything in the sector: multiplied by ambTint, plus ambAdd. White and black (the
// neutral values) switch the tint off.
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

// Meant to update the level of detail of every model, but only ever updates the first one.
void TRndSector::CalculateLODAndBlendScale(const TMatrix4& camMtx, const float verticalScale) // FUNCTION: SHH 0x110fb130
{
	// Flag name inferred from the sector LOD traversal.
	enum { SECTOR_LOD_VISIBLE = 0x81 };
	if (!IsGhosted() && (m_smFlags & SECTOR_LOD_VISIBLE))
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

// Does nothing.
void TRndSector::SynchronizeForMultiThreading() // FUNCTION: SHH 0x110fb1c0
{














































































}

// Clears the temporary state flags of all models in the sector.
void TRndSector::ClearTemporaryFlags() // FUNCTION: SHH 0x110fb1d0 // The model flag update loop still has a smaller frame around resource access.
{
	for (unsigned int i = 0; i < m_numModels; ++i)
	{
		m_pModels[i]->ClearTemporaryFlags();
	}
}

// Resets what the last frame found out: visibility flags, movable lights and the objects in the sector.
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



// Does nothing: a sector is not drawn itself, only its models are.
inline void TRndSector::PrepareRender() // FUNCTION: SHH 0x110fca80
{
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x110fca90 ??_GTRndSector@@UAEPAXI@Z
// FUNCTION: SHH 0x110fcad0 ??_ETRndPortal@@QAEPAXI@Z
// FUNCTION: SHH 0x110fcc10 ??_ETRndConvexHull@@QAEPAXI@Z
// FUNCTION: SHH 0x110fcca0 ??_ETRndReflectionPlane@@QAEPAXI@Z
// FUNCTION: SHH 0x110fd870 ??_ETRndVolumetric@@UAEPAXI@Z
// FUNCTION: SHH 0x110fe8d0 ??_ETRndProjectorLight@@UAEPAXI@Z
// FUNCTION: SHH 0x110fe980 ??_ETRndVertexLight@@UAEPAXI@Z
// FUNCTION: SHH 0x110fea10 ??_ETRndPixelLight@@UAEPAXI@Z
// FUNCTION: SHH 0x110feaa0 ??0TRndLightObjectCacheElement@@QAE@XZ

// Additional functions owned by this object.
// FUNCTION: SHH 0x110fcb60 ??1TRndPortal@@QAE@XZ








// FUNCTION: SHH 0x110fd9d0 ??D?$TResource@UTRndMaterial@@@@QAEAAUTRndMaterial@@XZ
// FUNCTION: SHH 0x110fda80 ?Allocate@?$TResource@UTRndSector@@@@QAE_NPAUTRndSector@@W4RESOURCETYPE@@@Z // The typed resource lookup, archive read, or streaming ownership path is incomplete.
// FUNCTION: SHH 0x110fdbc0 ?Free@?$TResource@UTRndSector@@@@QAE_N_N@Z

// FUNCTION: SHH 0x110fde60 ??$array_pool_new@UTRndPortal@@@@YAPAUTRndPortal@@I@Z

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









