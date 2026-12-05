#ifndef RNDSECTOR_H
#define RNDSECTOR_H

#include "RndScene.h"
#include "../Geometry/RndRenderable.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "../../../Standard/StdIDString.hpp"
#include "../../../Standard/StdColor.h"

enum TRndSectorType
{
	RND_SECTOR_INDOOR = 0,
	RND_SECTOR_OUTDOOR = 1,
	RND_SECTOR_SKYBOX = 2,
	RND_SECTOR_INDOORIMPOSTOR = 3,
	RND_SECTOR_OUTDOORIMPOSTOR = 4,
	RND_SECTOR_NUMTYPES = 5,
};

struct TArchive;
struct TRndOctree
{
	unsigned int m_numNodes;
	void LoadFromArchive(TArchive& archive);
};

struct TRndTexture;
struct TRndPortal;
struct TRndConvexHull;
struct TRndVolumetric;
struct TRndReflectionPlane;
struct TRndImmGeometry;
struct TRndModel;
struct TRndProjectorLight;
struct TRndVertexLight;
struct TRndPixelLight;
struct TRndRadiance;
struct TMatrix4;
struct TArchive;
struct TFileName;
struct TArchiveReadFile;
template <class T> struct TArray;
struct TFileDependency;
struct TRndSector : public TRndStaticRenderable
{
	struct TRndSectorCubemapProbe
	{
		TResource<TRndTexture> m_pCubemapTexture;
		TVector m_position; // check alignment
	};
	TIDString m_name;
	TString m_fileName;
	TString m_prefix;
	unsigned int m_flags;
	TRndSectorType m_type;
	unsigned int m_numSectorsToImpostor;
	char** m_pSectorsToImpostor;
	TResource<TRndSector>* m_pImpostoredSectors;
	unsigned int m_numPortals;
	TRndPortal* m_pPortals;
	unsigned int m_numAntiPortals;
	TRndPortal* m_pAntiPortals;
	unsigned int m_numSectorHulls;
	TRndConvexHull* m_pSectorHulls;
	unsigned int m_numGeneralHulls;
	TRndConvexHull* m_pGeneralHulls;
	unsigned int m_numVolumetrics;
	TRndVolumetric* m_pVolumetrics;
	unsigned int m_numReflectionPlanes;
	TRndReflectionPlane* m_pReflectionPlanes;
	TRndOctree m_octree;
	unsigned int m_smSectorId;
	TRndLinkManager m_smRenderableList;
	TRndSceneLinkManager m_smDynamicLightList;
	TRndSceneLinkManager m_smStaticLightList;
	TRndImmGeometry* m_pPortalGeometry;
	TRndImmGeometry* m_pHullGeometry;
	unsigned int m_numNonInstanceModels;
	unsigned int m_numInstanceModels;
	unsigned int m_numModels;
	TResource<TRndModel>* m_pModels;
	unsigned int m_numProjectorLights;
	TRndProjectorLight* m_pProjectorLights;
	unsigned int m_numVertexLights;
	TRndVertexLight* m_pVertexLights;
	unsigned int m_numPixelLights;
	TRndPixelLight* m_pPixelLights;
	unsigned int m_numCubemapProbes;
	TRndSector::TRndSectorCubemapProbe* m_pCubemapProbes;
	TRndRadiance* m_pRadianceData;
	unsigned __int64 m_mysProcessStamp;
	TRGB m_ambientTint;
	TRGB m_ambientAdd;
	bool m_bApplyAmbientTint;
	bool m_bEnableBeautyLightScaling;
	bool m_bDisableLights;
	TResource<TRndSector> m_resource;
	virtual void Render();
	virtual void PrepareRender();
	virtual void SynchronizeForMultiThreading();
	virtual void CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale);
	virtual void ClearSceneManagementFlags();
	virtual void ClearTemporaryFlags();
	virtual bool RemoveFromAllRenderLists();
	TRndSector();
	virtual ~TRndSector();
	const TIDString& GetName() const { return m_name; }
	const TString& GetFileName() const { return m_fileName; }
	TRndSectorType GetSectorType() const;
	virtual void VisualHint_SetDebugWireFrame(bool w);
	virtual void VisualHint_SetDebugNoTexture(bool t);
	virtual void VisualHint_SetDebugNoLight(bool l);
	bool LoadFromArchive(TArchive& archive, TResource<TRndModel>* pModelList);
	bool LoadFromFile(const char* filename, TResource<TRndModel>* pModelList);
	bool AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame);
	virtual void MarkForDeletion();
	unsigned int GetModelCount();
	TResource<TRndModel>& GetModel(unsigned int nIndex);
	TResource<TRndModel>* GetModels();
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void Resource_Unload(void* pData);
	static void Resource_UnloadStreaming(void* pData);
	static void Resource_InitStreaming(void* pData);
	static void Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies);
	int GetNumProjectors() { return m_numProjectorLights; }
	TRndProjectorLight* GetProjectorLight(const int index);
	TRndProjectorLight* GetProjectorLight(const TIDString& name);
	TRndProjectorLight* GetProjectorLights();
	int GetNumPixelLights() { return m_numPixelLights; }
	TRndPixelLight* GetPixelLight(const int index);
	TRndPixelLight* GetPixelLight(const TIDString& name);
	TRndPixelLight* GetPixelLights();
	int GetNumVertexLights();
	TRndVertexLight* GetVertexLight(const int index);
	TRndVertexLight* GetVertexLight(const TIDString& name);
	TRndVertexLight* GetVertexLights();
	int GetNumSectorCubemapProbes() { return m_numCubemapProbes; }
	const TResource<TRndTexture>& GetClosestCubemap(const TVector& position);
	int GetNumVisibilityHulls() { return m_numSectorHulls; }
	TRndConvexHull* GetVisibilityHull(const int index);
	TRndConvexHull* GetVisibilityHull(const TIDString& name);
	TRndConvexHull* GetVisibilityHulls();
	int GetNumReflectionPlanes();
	TRndReflectionPlane* GetReflectionPlane(const int index);
	TRndReflectionPlane* GetReflectionPlane(const TIDString& name);
	int GetNumGeneralHulls();
	TRndConvexHull* GetGeneralHull(const int index);
	TRndConvexHull* GetGeneralHull(const TIDString& name);
	TRndConvexHull* GetGeneralHulls();
	int GetNumPortals();
	TRndPortal* GetPortal(const int index) const;
	TRndPortal* GetPortal(const TIDString& name) const;
	TRndPortal* GetPortals();
	int GetNumAntiPortals();
	TRndPortal* GetAntiPortal(const int index);
	TRndPortal* GetAntiPortal(const TIDString& name);
	TRndPortal* GetAntiPortals();
	void AdjustAmbientLight(const TRGB& ambTint, const TRGB& ambAdd);
	void EnableBeautyLightScaling(const bool);
	void SetEnabled(bool isEnabled);
};

#endif
