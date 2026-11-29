#ifndef RNDSCENE_H
#define RNDSCENE_H

enum TRndSceneLinkType {
	RND_SCENELINK_NULL = 0,
	RND_SCENELINK_CAMERA = 1,
	RND_SCENELINK_RENDERABLE = 2,
	RND_SCENELINK_MATERIAL = 3,
	RND_SCENELINK_LIGHT = 4,
	RND_SCENELINK_REFLECTIONPLANE = 5,
	RND_SCENELINK_LIGHT_BATCH = 6,
	RND_SCENELINK_STATIC_LIGHT = 7,
	RND_SCENELINK_DYNAMIC_LIGHT = 8,
	RND_SCENELINK_CONDITIONAL_NODE = 9,
	RND_SCENELINK_NUMTYPES = 10,
}; // sizeof 0x4

enum TRndRenderableType {
	RND_RENDERABLE_VOID = 0,
	RND_RENDERABLE_MODEL = 1,
	RND_RENDERABLE_MESH = 2,
	RND_RENDERABLE_MESH_REF = 3,
	RND_RENDERABLE_GEOMETRY = 4,
	RND_RENDERABLE_IMMBATCH = 5,
	RND_RENDERABLE_VOLUMETRIC = 6,
	RND_RENDERABLE_PARTICLEGROUP = 7,
	RND_RENDERABLE_INSTANCEDIMMBATCH = 8,
	RND_RENDERABLE_SECTOR = 9,
	RND_RENDERABLE_WORLD = 10,
	RND_RENDERABLE_NUMTYPES = 11,
	RND_RENDERABLE_ALIGN = 255,
}; // sizeof 0x4


struct TRndLink;
struct TRndLinkManager
{
private:
	static TRndLink* s_pLink;
	static TRndLink** s_ppLink;
	static TRndLink** s_ppNextLink;
	TRndLink* m_pHead;
	TRndLink** m_ppTail;
public:
	bool IsEmpty();
	void Clear();
	TRndLinkManager();
	void AddLink(TRndLink* link);
	void CreateAndAddLink(const void*);
	TRndLink* RemoveLink(TRndLink*);
	TRndLink* RemoveLink(void*);
	TRndLink* GetHead();
	TRndLink** GetTailRef();
	void RestoreTail(TRndLink**);
	void AppendList(TRndLinkManager&);
	TRndLink* BeginIterator();
	void EndIterator();
	TRndLink* GetElement();
	TRndLink* NextElement();
	void DeleteElement();
	TRndLinkManager& operator=(TRndLinkManager&);
	TRndLinkManager& operator+=(TRndLinkManager&);
	TRndLinkManager& operator-=(TRndLinkManager&);
};

struct TRndSceneLink
{
	void* m_pData;
	TRndSceneLink* m_pNext;
	TRndSceneLinkType m_type;

	TRndSceneLink();
};

struct TRndSceneLinkManager {
private:
	static TRndSceneLink* s_pLink;
	static TRndSceneLink** s_ppLink;
	static TRndSceneLink** s_ppNextLink;
	TRndSceneLink* m_pHead; /* +0x000 */
	TRndSceneLink** m_ppTail; /* +0x004 */
	bool IsEmpty();
	void Clear(); // rndscene.cpp:91
	TRndSceneLinkManager(); // rndscene.h:171
	void AddLink(TRndSceneLink* link); // rndscene.h:174
	void CreateAndAddLink(const void* pData, const TRndSceneLinkType); // rndscene.cpp:321
	TRndSceneLink* RemoveLink(void* pData); // rndscene.cpp:413
	TRndSceneLink* RemoveLink(TRndSceneLink* pDeleteLink); // rndscene.cpp:381
	public:
	TRndSceneLink* GetHead() { return m_pHead; } // rndscene.h:185
private:
	TRndSceneLink** GetTailRef();
	void RestoreTail(TRndSceneLink**);
	void AppendList(TRndSceneLinkManager& other); // rndscene.h:188
	TRndSceneLink* BeginIterator(); // rndscene.h:191
	void EndIterator(); // rndscene.h:192
	TRndSceneLink* GetElement();
	TRndSceneLink* NextElement(); // rndscene.h:194
	void DeleteElement(); // rndscene.h:195
	TRndSceneLinkManager& operator=(TRndSceneLinkManager& other); // rndscene.h:199
	TRndSceneLinkManager& operator+=(TRndSceneLinkManager& other); // rndscene.h:215
	TRndSceneLinkManager& operator-=(TRndSceneLinkManager&);
}; // sizeof 0x8

struct TRndCamera;
struct TRndRenderable;
struct TRndMaterial;
struct TRndSceneLink;
struct TRndSceneList {
	friend struct TRndMeshDynamic;
	friend struct TRndMeshRef;
	// vfptr /* +0x000 */, 1-slot vtable
private:
	TRndSceneList& operator=(TRndSceneList& other); // rndscene.cpp:353
	TRndSceneList& operator+=(TRndSceneList& other); // rndscene.cpp:367
public:
	TRndSceneLinkManager m_persistentRenderableList; /* +0x004 */
	TRndSceneLinkManager m_renderableList; /* +0x00C */
	TRndSceneLinkManager m_cameraList; /* +0x014 */
	TRndSceneLinkManager m_lightList; /* +0x01C */
	TRndSceneLinkManager m_reflectionPlaneList; /* +0x024 */
	TRndSceneLinkManager m_persistentLightList; /* +0x02C */
	unsigned int m_listVectorBit; /* +0x034 */
	TRndSceneList(); // rndscene.cpp:62
	virtual ~TRndSceneList(); // vtbl slot 0, rndscene.cpp:75
private:
	void SyncToRenderer(TRndSceneList& inputList); // rndscene.cpp:808
	void SyncFromRenderer(); // rndscene.cpp:749
	void AddCamera(const TRndCamera* pCamera); // rndscene.cpp:100
	bool AddRenderable(TRndRenderable* pRenderable, unsigned int addPerFrame); // rndscene.cpp:173
	void AddLight(const void* pLight, TRndSceneLinkType type); // rndscene.h:346
	void AddReflectionPlane(const void* pReflectionPlane, TRndSceneLinkType type); // rndscene.h:347
	bool AddPersistentLight(const void* pLight); // rndscene.cpp:144
	void AddMaterial(TRndMaterial* pMaterial); // rndscene.h:349
	void AddConditionalNode(unsigned int nodeID, bool bSurvey, bool bBegin, TRndSceneLink* pOccludedLink); // rndscene.cpp:224
public:
	void Clear(); // rndscene.cpp:81
	void RemoveCamera(TRndCamera* pCamera); // rndscene.cpp:124
	void RemoveRenderable(TRndRenderable* pRenderable); // rndscene.cpp:250
	void RemoveAllRenderables(TRndRenderableType renderableType); // rndscene.cpp:289
}; // sizeof 0x38

struct TRndCamera;
struct TRndCameraCache
{
	TRndCamera* m_pCamera;
	TRndCameraCache* m_pNext;
	bool m_complete;
	TRndSceneList m_pDynamic;
	TRndSceneList m_pStatic;
	TRndSceneList m_pSkybox;
	TRndSceneList m_pStaticAndDynamic;
	TRndSceneList m_pVolumetric;
	TRndSceneList m_pMotionBlur;
	TRndCameraCache();
	~TRndCameraCache();
};

struct TRndAgent;
struct TRndScene {
	friend struct TRndFont;
	struct TRndAgentInput {
		unsigned int m_ownerID; /* +0x000 */
		TRndAgent* m_pAgent; /* +0x004 */
		TRndSceneList m_inputList[2]; /* +0x008 */
		bool m_bClearZ[2]; /* +0x078 */
		bool m_bEnabled[2]; /* +0x07A */
		bool m_bPreviousEnabled; /* +0x07C */
		TRndAgentInput(); // rndscene.cpp:43
		~TRndAgentInput(); // rndscene.cpp:57
	}; // sizeof 0x80
private:
	TRndScene();
	~TRndScene();
	static TRndScene::TRndAgentInput m_agentInput[32];
	static unsigned short m_numActiveLists;
	static short m_debug3DList;
	static short m_debug2DList;
	static unsigned short m_defaultWorldId;
	static unsigned short m_defaultScreenFXID;
	static unsigned short m_defaultUI2DId;
	static unsigned short m_defaultUI3DId;
	static unsigned short m_defaultUI2DPost3DId;
	static unsigned short m_loadingScreenId;
	static void Init(); // rndscene.cpp:464
	static void Shutdown(); // rndscene.cpp:572
	static void PreProcessRenderListsForMultiThreading(); // rndscene.cpp:911
	static void PostProcessRenderListsForMultiThreading(unsigned int optionalThreadID); // rndscene.cpp:974
	static void PatchReflectionPlanePointers(); // rndscene.cpp:943
	static void CleanAll(); // rndscene.cpp:586
	static void OnMapUnload(); // rndscene.cpp:484
public:
	static bool IsListOwnedByThisThread(unsigned int group); // rndscene.h:444
	static void ExecuteAll(); // rndscene.cpp:597
	static void Execute(unsigned short idx, bool clearWhenDone); // rndscene.cpp:611
	static TRndSceneList* GetSceneList(unsigned int group); // rndscene.h:456
	static TRndAgent* GetAgent(unsigned int group); // rndscene.h:473
	static void DisableAllActiveLists(); // rndscene.h:479
	static void RestoreAllActiveLists(); // rndscene.h:487
	static void SetActive(unsigned short group, bool bIsActive); // rndscene.h:495
	static void SetDepthClearActive(unsigned short, bool);
	static void SetThreadOwnership(unsigned short group); // rndscene.cpp:685
	static void SetNumActiveLists(unsigned short numActiveLists); // rndscene.cpp:694
	static unsigned short GetNumActiveLists(); // rndscene.h:510
	static bool AssignAgent(unsigned short listIdx, unsigned int agentId, bool bSetDefaultOwnerThread); // rndscene.cpp:651
	static void Set3DDebugList(short);
	static void Set2DDebugList(short);
	static void SetDefaultWorldListID(unsigned short id); // rndscene.h:515
	static void SetDefaultUI2DListID(unsigned short id); // rndscene.h:516
	static void SetDefaultUI3DListID(unsigned short id); // rndscene.h:517
	static void SetDefaultUI2DPost3DListID(unsigned short id); // rndscene.h:518
	static void SetDefaultScreenFXListID(unsigned short id); // rndscene.h:519
	static void SetLoadingScreenListID(unsigned short id); // rndscene.h:520
	static short Get3DDebugList(); // rndscene.h:522
	static short Get2DDebugList(); // rndscene.h:523
	static unsigned short GetDefaultWorldListID(); // rndscene.h:524
	static unsigned short GetDefaultUI2DListID() { return m_defaultUI2DId; } // rndscene.h:525
	static unsigned short GetDefaultUI3DListID(); // rndscene.h:526
	static unsigned short GetDefaultUI2DPost3DListID(); // rndscene.h:527
	static unsigned short GetDefaultScreenFXListID(); // rndscene.h:528
	static unsigned short GetLoadingScreenListID(); // rndscene.h:529
}; // sizeof 0x1

inline unsigned short TRndScene::GetNumActiveLists()
{
	return m_numActiveLists;
}

#endif
