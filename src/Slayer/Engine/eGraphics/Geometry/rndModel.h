#ifndef RNDMODEL_H
#define RNDMODEL_H

#include "RndRenderable.h"
#include "RndMesh.h"
#include "../../../Standard/StdDynArray.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TRndCapsule;
struct TRndMeshEntry;
struct TArchiveReadFile;
struct TFileDependency;
struct TFileName;

enum TRndEulerRotOrder
{
	RND_EULER_ROT_XYZ = 0,
	RND_EULER_ROT_YZX = 1,
	RND_EULER_ROT_ZXY = 2,
	RND_EULER_ROT_XZY = 3,
	RND_EULER_ROT_YXZ = 4,
	RND_EULER_ROT_ZYX = 5,
	RND_EULER_ROT_NUMCASES = 6
};

struct TRndBoneData
{
	unsigned short m_numBones;
	char** m_pBoneNames;
	TRndEulerRotOrder* m_pBoneEulerRotOrders;
	// The PC archive loader allocates a single matrix buffer.
	TMatrix4* m_pBoneMatrices[1];
	unsigned int m_numBoneGroups;
	unsigned char* m_pBoneGroupIndexCounts;
	unsigned int** m_pBoneGroupIndices;

	void SetMatrix(unsigned int, TMatrix4&);
};

enum TRndPSDDriverBoneOperation
{
	RND_PSD_DRIVER_ROTATE_X = 0,
	RND_PSD_DRIVER_ROTATE_Y = 1,
	RND_PSD_DRIVER_ROTATE_Z = 2,
	RND_PSD_DRIVER_SCALE_X = 3,
	RND_PSD_DRIVER_SCALE_Y = 4,
	RND_PSD_DRIVER_SCALE_Z = 5,
	RND_PSD_DRIVER_TRANSLATE_X = 6,
	RND_PSD_DRIVER_TRANSLATE_Y = 7,
	RND_PSD_DRIVER_TRANSLATE_Z = 8
};

struct TRndPSDDriverBoneEntry
{
	unsigned int m_numTableEntries;
	float* m_pTableEntries;
	float m_minAngle;
	float m_maxAngle;
	float m_ooStep;
	unsigned int m_driverBoneID;
	unsigned int m_blendShapeID;
	TRndPSDDriverBoneOperation m_axis;
};

struct TRndPSDData
{
	unsigned int m_numDriverBoneEntries;
	TRndPSDDriverBoneEntry* m_pDriverBoneEntries;
	// The PC pose data holds one driver-angle buffer.
	float* m_pDriverBoneAngles[1];

	void SetPSDDriverBoneAngle(unsigned int idx, const float angle) { m_pDriverBoneAngles[0][idx] = angle; }
};

struct TRndCapsule
{
	enum
	{
		RND_CAPSULE_MAX_SKINNING_INFLUENCE = 4,
		RND_CAPSULE_NUM_SKINNING_MATRICES_SUPPORTED = 1,
		RND_CAPSULE_BELONGS_TO_MODEL_FLAG = -1,
	};

	TRndCapsule()
		: m_meshIndex(RND_CAPSULE_BELONGS_TO_MODEL_FLAG)
	{
		for (unsigned int i = 0; i < 2; ++i)
		{
			m_previousSkinnedCenter[i] = TVector(0.0f, 0.0f, 0.0f);
			m_skinnedCenter[i] = TVector(0.0f, 0.0f, 0.0f);
		}
	}

	TVector m_center[2];
	float m_radius[2];
	float m_skinningWeights[RND_CAPSULE_MAX_SKINNING_INFLUENCE];
	unsigned int m_skinningIndices[RND_CAPSULE_MAX_SKINNING_INFLUENCE];
	unsigned int m_meshIndex;
	TVector m_previousSkinnedCenter[2];
	TVector m_skinnedCenter[2];

	bool IsAModelCapsule() const { return m_meshIndex == RND_CAPSULE_BELONGS_TO_MODEL_FLAG; }
};

struct TRndModel : public TRndDynamicRenderable
{
	friend struct TParticleSynthSlayerInterface; friend struct TRndKDTreeAgent;
protected:
	char* m_pName;
	TIDString m_name;
	char* m_pFilename;
	unsigned int m_flags;
	TResource<TRndMaterial>* m_pModelMaterials;
	unsigned short m_numModelMaterials;
	unsigned short m_numMeshes;
	TRndMeshStatic* m_pMeshes;
	unsigned short m_numCapsules;
	TRndCapsule* m_pCapsules;
	TResource<TRndModel> m_pTemplate;
	TRndSMData m_lightReceiverExclusionFlags;
	TRndSMData m_shadowCasterExclusionFlags;
	TRndConvexHull m_sunSweep;
	TResource<TRndTexture> m_pLightmap;
	TResource<TRndModel> m_resource;
	friend struct TRndShadowMapAgent; friend struct TRndProcGeometryAgent; friend struct TRndPortalAgent; friend struct TRndMeshStatic; friend struct TRndMeshRef; friend struct TRndClothMesh; friend struct TRndMemImage;
	TRndModel(const TRndModel&);

public:
	const TResource<TRndTexture>& GetLightmap() const { return m_pLightmap; }
	const char* GetName() const { return m_pName; } bool IsSkinned() const { return m_pBoneData != 0; } TRndBoneData* GetBoneData() const { return m_pBoneData; } TRndBlendShapeData* GetBlendShapeData() const { return m_pBlendShapeData; } TRndPSDData* GetPSDData() const { return m_pPSDData; } unsigned int GetNumPSDEntries() const { if (m_pPSDData) return m_pPSDData->m_numDriverBoneEntries; else return 0; }
	const TIDString& GetNameID() const { return m_name; }
	void SetNumMeshes(unsigned short numMeshes);
	static TRndModel* LoadFromArchive(TArchive& archive, bool ignoreMaterials);
	static TRndModel* LoadFromArchiveMemoryImage(TArchive& archive, bool ignoreMaterials);
	TRndModel();
	virtual ~TRndModel();
	virtual void Render();
	virtual void PrepareRender() {} // FUNCTION: SHH 0x110594e0
	virtual void MapUnloadCleanup();
	virtual void SynchronizeForMultiThreading();
	virtual void AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint);
	virtual void RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType);
	virtual void SetReflectionPlane(TRndReflectionPlane* plane);
	virtual void AddStateFlag(unsigned int flag, const unsigned int threadIndex);
	virtual void RemoveStateFlag(unsigned int flag, const unsigned int threadIndex);
	virtual void AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex);
	virtual bool IsCurrentlyVisibleToCamera() const;
	static void* operator new(unsigned int, const char*, int); static void* operator new(unsigned int s); static void* operator new(unsigned int s, void* addr);
	virtual void ClearTemporaryFlags();
	virtual void ClearSceneManagementFlags();
	virtual const TRndSMData* GetLightReceiverExclusionFlags() { return &m_lightReceiverExclusionFlags; } // FUNCTION: SHH 0x110594a0
	virtual const TRndSMData* GetShadowCasterExclusionFlags() { return &m_shadowCasterExclusionFlags; } // FUNCTION: SHH 0x110594c0
	virtual void CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale);
	virtual void VisualHint_Light(const TRndLight* pLight, TRndProjectorLightShaderConstants* pProjectorConstants);
	virtual void SetAsCharacter();
	virtual void MarkForDeletion();
	virtual void SetVisibilityForNormalCameras(bool bIsVisible);
	virtual void SetVisibilityForReflectionCameras(bool bIsVisible);
	virtual void LoadFromArchiveIntermediate(TArchive& archive, bool ignoreMaterials);

	TArray<TRndLight*> m_dExclusionLights;
	void GetMeshEntries(TArray<TRndMeshEntry>& dList) const;
	unsigned short GetNumMeshes() const;
	void CreateFromTemplate(TResource<TRndModel>& pTemplate, char* pszName);
	TRndMeshStatic* GetMesh(unsigned short meshIdx) const; TRndCapsule* GetCapsule(unsigned short capsuleIdx) const { ASSERT(capsuleIdx < m_numCapsules); return &m_pCapsules[capsuleIdx]; } // FUNCTION: SHH 0x1103c5b0
	bool GetMesh(const TIDString& name, unsigned short& meshOut) const;
	void GetRenderableMeshes(unsigned short baseIndex, TArray<unsigned short>& dOut) const;
	bool AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame);
	static TRndModel* LoadFromFileAndReturnNewModel(const char* name);
	static bool LoadFromFileIntoResource(const char* name, TResource<TRndModel>& returnedResource);
	void ReleaseStreamingInstance();
	bool IsInstanced() { return (m_flags & 2) > 0; }
	void CleanUpProceduralGeometryData();
	void MemoryImagePostLoad(bool ignoreMaterials);
	TRndGeometry* FindGeometryStaringAtIndexLocation(unsigned int indexLocation);
	unsigned char* ConvertIndexBufferFromTriStripToTriList(unsigned char* pOriginalIndexBufferData, unsigned int numOriginalIndices, bool index16, unsigned int& convertedLength);
	static void SkinPoint(const TRndBoneData* pBoneData, const unsigned int* pBoneIndices, const float* pSkinningWeights, const unsigned int* pSkinningIndices, unsigned int numInfluences, const TVector* pSrcPos, TVector* pOutPos);
	void SkinCapsules(); bool HasCapsules() const { return m_pCapsules != 0; } unsigned short GetNumCapsules() const { return m_numCapsules; }
	void RenderMeshLink(unsigned short base, unsigned short& linkTo);
	void RenderMeshUnlink(unsigned short base, unsigned short& linkTo);
	void RenderMeshUnlinkAll();
	void Update();
	void SetVisible(bool bActive); // rndmodel.hpp:30
	void EnableHiResSunLighting() { m_flags |= 8; }
	void DisableHiResSunLighting() { m_flags &= ~8; }
	void GetLocalBoundSphere(unsigned short meshIdx, TBoundSphere& sphere) const;
	void GetLocalBoundBox(unsigned short meshIdx, TBoundBox& box) const; const TBoundSphere* GetBoundingSphere() { return &m_boundSphere[0]; } const TBoundBox* GetBoundingBox() { return &m_boundBox[0]; }
	void GetCurrentBoundBox(unsigned short meshIdx, TBoundBox& box) const;
	void ClearPSDs();
	void ProcessPSDs();
	bool SetMaterialVisibility(const TIDString& name, bool visible);
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void Resource_Unload(void* pData);
	static const char* Resource_Stat(void* pData, int bytes, int iter, char* output);
	static void Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies);
};

unsigned int CalcLODBit(float inputScale, float& blendScale);
float CalcLODScale(TRndStaticRenderable* pRenderable, const TMatrix4& camMtx, float yProj);

































// Models allocate on the source-tracked heap (rndmodel.h:234-235).
inline void* TRndModel::operator new(unsigned int s, void* addr) { return addr; }
inline void* TRndModel::operator new(unsigned int s) { return __Mem_Allocate(s, 16, __FILE__, __LINE__); }

#endif
