#ifndef RNDSCENE_H
#define RNDSCENE_H

#include "../../../Standard/StdAssert.h"
#include "../../../StdOS/StdThreading.h"

enum { RND_SCENE_MAX_LISTS = 32, RND_INVALID_LISTID = 0xffff };
static const unsigned int RND_INVALID_OWNERID = -1;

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

// One entry of a TRndLinkManager list.
struct TRndLink
{
	void* m_pData;
	TRndLink* m_pNext;
	TRndLink();
};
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
	void Clear() { m_pHead = 0; m_ppTail = &m_pHead; }
	TRndLinkManager() { m_pHead = 0; m_ppTail = &m_pHead; }
	void AddLink(TRndLink* link);
	void CreateAndAddLink(const void*);
	TRndLink* RemoveLink(TRndLink*);
	TRndLink* RemoveLink(void*);
	TRndLink* GetHead();
	TRndLink** GetTailRef();
	void RestoreTail(TRndLink**);
	void AppendList(TRndLinkManager&);
	TRndLink* BeginIterator() { s_pLink = m_pHead; s_ppLink = &m_pHead; s_ppNextLink = s_pLink ? &s_pLink->m_pNext : s_ppLink; return s_pLink; }
	void EndIterator() { m_ppTail = s_pLink ? m_ppTail : s_ppLink; }
	TRndLink* GetElement();
	TRndLink* NextElement() { s_ppLink = s_ppNextLink; s_pLink = *s_ppLink; s_ppNextLink = s_pLink ? &s_pLink->m_pNext : 0; return s_pLink; }
	void DeleteElement();
	TRndLinkManager& operator=(TRndLinkManager&);
	TRndLinkManager& operator+=(TRndLinkManager&);
	TRndLinkManager& operator-=(TRndLinkManager&);
};
// One entry of a scene list: an object, light, camera, material or marker, with its kind.
struct TRndSceneLink
{
	void* m_pData;
	TRndSceneLink* m_pNext;
	TRndSceneLinkType m_type;

	TRndSceneLink() { m_pNext = 0; }
};
// Adds a link at the end of the list.
inline void TRndLinkManager::AddLink(TRndLink* link)
{
	ASSERTMSG(link, "There is no link!");

	link->m_pNext = *m_ppTail;

	*m_ppTail = link;
	m_ppTail = &link->m_pNext;
}
// A list of scene links. The iterator is static, so only one list can be iterated at a time.
struct TRndSceneLinkManager {
private: friend struct TRndScene;
	static TRndSceneLink* s_pLink;
	static TRndSceneLink** s_ppLink;
	static TRndSceneLink** s_ppNextLink;
	TRndSceneLink* m_pHead; /* +0x000 */
	TRndSceneLink** m_ppTail; /* +0x004 */
public:
	bool IsEmpty();
	void Clear(); // rndscene.cpp:91
	TRndSceneLinkManager() { m_pHead = 0; m_ppTail = &m_pHead; } // rndscene.h:171
	void AddLink(TRndSceneLink* link)
	{
		link->m_pNext = *m_ppTail;
		*m_ppTail = link;
		m_ppTail = &link->m_pNext;
	}
	void CreateAndAddLink(const void* pData, const TRndSceneLinkType); // rndscene.cpp:321
	TRndSceneLink* RemoveLink(void* pData); // rndscene.cpp:413
	TRndSceneLink* RemoveLink(TRndSceneLink* pDeleteLink); // rndscene.cpp:381
	TRndSceneLink* GetHead() { return m_pHead; } // rndscene.h:185
	TRndSceneLink** GetTailRef() { return m_ppTail; }
	void RestoreTail(TRndSceneLink**);
	void AppendList(TRndSceneLinkManager& other) { if (other.m_pHead) { *m_ppTail = other.m_pHead; m_ppTail = other.m_ppTail; } } // rndscene.h:188
	TRndSceneLink* BeginIterator()
	{
		s_pLink = m_pHead;
		s_ppLink = &m_pHead;
		s_ppNextLink = s_pLink ? &s_pLink->m_pNext : s_ppLink;
		return s_pLink;
	}
	void EndIterator()
	{
		m_ppTail = s_pLink ? m_ppTail : s_ppLink;
	}
	TRndSceneLink* GetElement();
	TRndSceneLink* NextElement()
	{
		s_ppLink = s_ppNextLink;
		s_pLink = *s_ppLink;
		s_ppNextLink = s_pLink ? &s_pLink->m_pNext : 0;
		return s_pLink;
	}
	void DeleteElement()
	{
		*s_ppLink = s_pLink->m_pNext;
		s_ppNextLink = s_ppLink;
	}
	TRndSceneLinkManager& operator=(TRndSceneLinkManager& other)
	{
		if (other.m_pHead)
		{
			m_pHead = other.m_pHead;
			m_ppTail = other.m_ppTail;
		}
		else
		{
			m_pHead = 0;
			m_ppTail = &m_pHead;
		}
		return *this;
	}
	TRndSceneLinkManager& operator+=(TRndSceneLinkManager& other)
	{
		if (other.m_pHead)
		{
			*m_ppTail = other.m_pHead;
			m_ppTail = other.m_ppTail;
		}
		return *this;
	}
	TRndSceneLinkManager& operator-=(TRndSceneLinkManager&);
}; // sizeof 0x8
// A link with two targets, which can be removed without searching the list.
struct TRndSceneLinkPair
{
	void* m_pData1;
	void* m_pData2;
	TRndSceneLinkType m_type;
	TRndSceneLinkPair* m_pNext;
	TRndSceneLinkPair** m_ppThis;
	TRndSceneLinkPair() { m_pNext = 0; m_ppThis = 0; m_pData2 = 0; }
};
// A list of link pairs. A light uses one to remember in which sectors' lists it was entered.
struct TRndSceneLinkPairManager
{
private:
	TRndSceneLinkPair* m_pHead;
	TRndSceneLinkPair** m_ppTail;
public:
	bool IsEmpty();
	void Clear() { m_pHead = 0; m_ppTail = &m_pHead; }
	TRndSceneLinkPairManager() { Clear(); }
	void AddLink(TRndSceneLinkPair* link)
	{
		link->m_ppThis = m_ppTail;
		*m_ppTail = link;
		m_ppTail = &link->m_pNext;
	}
	void CreateAndAddLink(const void* pData1, const void* pData2, TRndSceneLinkType type);
	void RemoveLink(TRndSceneLinkPair* link);
	TRndSceneLinkPair* GetHead() { return m_pHead; }
	TRndSceneLinkPairManager& operator=(TRndSceneLinkPairManager& other);
	TRndSceneLinkPairManager& operator+=(TRndSceneLinkPairManager& other);
};

struct TRndCamera;
struct TRndRenderable;
struct TRndMaterial;
struct TRndSceneLink;
struct TRndSceneList {
	friend struct TRndMeshDynamic;
	friend struct TRndMeshRef;
	// vfptr /* +0x000 */, 1-slot vtable
public:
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
public:
	void SyncToRenderer(TRndSceneList& inputList); // rndscene.cpp:808
	void SyncFromRenderer(); // rndscene.cpp:749
	void AddCamera(const TRndCamera* pCamera); // rndscene.cpp:100
	bool AddRenderable(TRndRenderable* pRenderable, unsigned int addPerFrame); // rndscene.cpp:173
	void AddLight(const void* pLight, TRndSceneLinkType type) { m_lightList.CreateAndAddLink(pLight, type); } // rndscene.h:346
	void AddReflectionPlane(const void* pReflectionPlane, TRndSceneLinkType type) { m_reflectionPlaneList.CreateAndAddLink(pReflectionPlane, type); } // rndscene.h:347
	bool AddPersistentLight(const void* pLight); // rndscene.cpp:144
	void AddMaterial(TRndMaterial* pMaterial) { m_renderableList.CreateAndAddLink(pMaterial, RND_SCENELINK_MATERIAL); } // rndscene.h:349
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
		enum { NUM_INPUT_LISTS = 1 };
		TRndSceneList m_inputList[NUM_INPUT_LISTS];
		bool m_bClearZ[NUM_INPUT_LISTS];
		bool m_bEnabled[NUM_INPUT_LISTS];
		bool m_bPreviousEnabled;
		TRndAgentInput(); // rndscene.cpp:43
		~TRndAgentInput(); // rndscene.cpp:57
	}; // sizeof 0x44
private:
	TRndScene();
	~TRndScene();
	static TRndScene::TRndAgentInput m_agentInput[RND_SCENE_MAX_LISTS];
	static unsigned short m_numActiveLists;
	static short m_debug3DList;
	static short m_debug2DList;
	static unsigned short m_defaultWorldId;
	static unsigned short m_defaultScreenFXID;
	static unsigned short m_defaultUI2DId;
	static unsigned short m_defaultUI3DId;
	static unsigned short m_defaultUI2DPost3DId;
	static unsigned short m_loadingScreenId;
public:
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
	static void DisableAllActiveLists() { for (unsigned short i = 0; i < m_numActiveLists; i++) SetActive(i, false); } // rndscene.h:479
	static void RestoreAllActiveLists() { for (unsigned short i = 0; i < m_numActiveLists; i++) SetActive(i, m_agentInput[i].m_bPreviousEnabled); } // rndscene.h:487
	static void SetActive(unsigned short group, bool bIsActive); // rndscene.h:495
	static void SetDepthClearActive(unsigned short, bool);
	static void SetThreadOwnership(unsigned short group); // rndscene.cpp:685
	static void SetNumActiveLists(unsigned short numActiveLists); // rndscene.cpp:694
	static unsigned short GetNumActiveLists(); // rndscene.h:510
	static bool AssignAgent(unsigned short listIdx, unsigned int agentId, bool bSetDefaultOwnerThread); // rndscene.cpp:651
	static void Set3DDebugList(short);
	static void Set2DDebugList(short);
	static void SetDefaultWorldListID(unsigned short id) { m_defaultWorldId = id; } // rndscene.h:515
	static void SetDefaultUI2DListID(unsigned short id) { m_defaultUI2DId = id; } // rndscene.h:516
	static void SetDefaultUI3DListID(unsigned short id) { m_defaultUI3DId = id; } // rndscene.h:517
	static void SetDefaultUI2DPost3DListID(unsigned short id) { m_defaultUI2DPost3DId = id; } // rndscene.h:518
	static void SetDefaultScreenFXListID(unsigned short id) { m_defaultScreenFXID = id; } // rndscene.h:519
	static void SetLoadingScreenListID(unsigned short id) { m_loadingScreenId = id; } // rndscene.h:520
	static short Get3DDebugList() { return m_debug3DList; } // rndscene.h:522
	static short Get2DDebugList() { return m_debug2DList; } // rndscene.h:523
	static unsigned short GetDefaultWorldListID() { return m_defaultWorldId; } // rndscene.h:524
	static unsigned short GetDefaultUI2DListID() { return m_defaultUI2DId; } // rndscene.h:525
	static unsigned short GetDefaultUI3DListID() { return m_defaultUI3DId; } // rndscene.h:526
	static unsigned short GetDefaultUI2DPost3DListID() { return m_defaultUI2DPost3DId; } // rndscene.h:527
	static unsigned short GetDefaultScreenFXListID() { return m_defaultScreenFXID; } // rndscene.h:528
	static unsigned short GetLoadingScreenListID() { return m_loadingScreenId; } // rndscene.h:529
}; // sizeof 0x1
// Returns the number of active scene lists, including the two debug lists that SetNumActiveLists() adds.
inline unsigned short TRndScene::GetNumActiveLists()
{
	return m_numActiveLists;
}
// Takes a link pair out of the list. The pair is not freed.
inline void TRndSceneLinkPairManager::RemoveLink(TRndSceneLinkPair* link)
{
	TRndSceneLinkPair* pNextLink = link->m_pNext;
	TRndSceneLinkPair** ppLink = link->m_ppThis;
	*link->m_ppThis = pNextLink;
	if (pNextLink)
	{
		pNextLink->m_ppThis = ppLink;
	}
	else
	{
		m_ppTail = ppLink;
	}
}




































































































// Returns true if the calling thread owns the list and may change it. An invalid list ID gives false.
inline bool TRndScene::IsListOwnedByThisThread(unsigned int group) // FUNCTION: SHH 0x110e2af0
{
	ASSERT((group<RND_SCENE_MAX_LISTS) || (group==RND_INVALID_LISTID));
	if (group == RND_INVALID_LISTID)
	{
		return false;
	}
	return m_agentInput[group].m_ownerID == Threading_GetCurrentThreadId();
}


// Returns the scene list with the given number, where cameras, objects and lights are added for drawing.
inline TRndSceneList* TRndScene::GetSceneList(unsigned int group) // FUNCTION: SHH 0x107d6080
{
	ASSERT(group<RND_SCENE_MAX_LISTS);
	TRndAgentInput& agentInput = m_agentInput[group];
	int threadIndex = 0;
	TRndSceneList* pList = &agentInput.m_inputList[threadIndex];
	return pList;
}








// Returns the agent that draws the list, or null if none was assigned.
inline TRndAgent* TRndScene::GetAgent(unsigned int group)
{
	ASSERT(group<RND_SCENE_MAX_LISTS);
	return m_agentInput[group].m_pAgent;
}
















// Turns drawing of a list on or off and remembers the previous state for RestoreAllActiveLists().
inline void TRndScene::SetActive(unsigned short group, bool bIsActive) // FUNCTION: SHH 0x10197590
{
	ASSERT(group<RND_SCENE_MAX_LISTS);
	m_agentInput[group].m_bPreviousEnabled = m_agentInput[group].m_bEnabled[0];
	m_agentInput[group].m_bEnabled[0] = bIsActive;
}

#endif
