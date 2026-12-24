#include "RenderAPI.h"
#include "Scene/RndCamera.hpp"
#include "RndAgent.h"
#include "Geometry/rndRenderable.h"
#include "RndPortalAgent.h"
#include "RndWorldAgent.h"
#include "RndSimpleWorldAgent.h"
#include "RndUIAgent.h"
#include "RndSector.h"
#include "Geometry/rndModel.h"
#include "../Geometry/RndMesh.h"
#include "System/RndDisplayManager.h"
#include "../system/RndDeviceManager.h"
#include "System/RndMemory.h"
#include "../../../Standard/StdMem_Track.h"
TRndSceneLink* TRndSceneLinkManager::s_pLink = 0; // GLOBAL: SHH 0x11e0ced0
TRndSceneLink** TRndSceneLinkManager::s_ppLink = 0; // GLOBAL: SHH 0x11e0ced4
TRndSceneLink** TRndSceneLinkManager::s_ppNextLink = 0; // GLOBAL: SHH 0x11e0ced8
TRndLink* TRndLinkManager::s_pLink = 0; TRndLink** TRndLinkManager::s_ppLink = 0; TRndLink** TRndLinkManager::s_ppNextLink = 0;
TRndScene::TRndAgentInput TRndScene::m_agentInput[RND_SCENE_MAX_LISTS]; // GLOBAL: SHH 0x11e0cef0
short TRndScene::m_debug3DList = -1; // GLOBAL: SHH 0x11900f6c
short TRndScene::m_debug2DList = -1; // GLOBAL: SHH 0x11900f70
TRndCameraCache::TRndCameraCache() // FUNCTION: SHH 0x110f3120
{
	m_pCamera = 0;
	m_pNext = 0;
	m_complete = false;
}
// path: Slayer\Engine\eGraphics\scene\RndScene.cpp
TRndCameraCache::~TRndCameraCache() // FUNCTION: SHH 0x110f31d0
{
	m_pCamera = 0;
	m_pNext = 0;
	m_complete = false;
}

unsigned short TRndScene::m_defaultWorldId = 0xFFFF; unsigned short TRndScene::m_defaultUI2DId = 0xFFFF; unsigned short TRndScene::m_defaultUI3DId = 0xFFFF;
unsigned short TRndScene::m_defaultUI2DPost3DId = 0xFFFF; unsigned short TRndScene::m_defaultScreenFXID = 0xFFFF; unsigned short TRndScene::m_loadingScreenId = 0xFFFF;
static unsigned int s_numSynchronizeElements = 0; unsigned short TRndScene::m_numActiveLists = 0; // GLOBAL: SHH 0x11e0ceec
// Starts as an enabled list with no agent and no owner thread.
TRndScene::TRndAgentInput::TRndAgentInput() // FUNCTION: SHH 0x110f3280
{
	m_pAgent = 0;
	for (int i = 0; i < NUM_INPUT_LISTS; ++i)
	{
		m_bClearZ[i] = false;
		m_bEnabled[i] = true;
	}
	m_bPreviousEnabled = true;
	m_ownerID = RND_INVALID_OWNERID;
}


// Nothing to release beyond the members; TRndScene::Shutdown() deletes the agent.
TRndScene::TRndAgentInput::~TRndAgentInput() // FUNCTION: SHH 0x110f3300
{ }


// Starts empty, with no bit of its own yet; TRndScene::Init() gives each scene list its bit.
TRndSceneList::TRndSceneList() // FUNCTION: SHH 0x110f3320
{
	m_listVectorBit = 0;
	m_cameraList.Clear();
	m_renderableList.Clear();
	m_persistentRenderableList.Clear();
	m_lightList.Clear();
	m_reflectionPlaneList.Clear();
	m_persistentLightList.Clear();
}


// Nothing to release beyond the members; the links and objects in the lists are not deleted.
TRndSceneList::~TRndSceneList() // FUNCTION: SHH 0x110f3430
{

}

// Empties the per-frame lists. Persistent renderables and persistent lights stay.
void TRndSceneList::Clear() // FUNCTION: SHH 0x110f3450
{
	m_renderableList.Clear();
	m_cameraList.Clear();
	m_lightList.Clear();
	m_reflectionPlaneList.Clear();
}


// Forgets all links without freeing them; links added per frame live in the stack pool.
void TRndSceneLinkManager::Clear() // FUNCTION: SHH 0x110f3490
{

	m_pHead = 0;
	m_ppTail = &m_pHead;
}


// Adds a camera for this frame. Does nothing if it is already in the list.
void TRndSceneList::AddCamera(const TRndCamera* pCamera) // FUNCTION: SHH 0x110f34b0
{

	TRndSceneLink* head = m_cameraList.GetHead();


	ASSERTMSG(pCamera, TString("Tried to add NULL camera to scene list"));
	while (head)
	{
		if (head->m_pData == pCamera)
		{
			return;
		}
		head = head->m_pNext;
	}
	TRndSceneLink* pNewSceneLink = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
	pNewSceneLink->m_pData = const_cast<TRndCamera*>(pCamera);
	pNewSceneLink->m_type = RND_SCENELINK_CAMERA;
	m_cameraList.AddLink(pNewSceneLink);


}


// Takes a camera off this frame's list.
void TRndSceneList::RemoveCamera(TRndCamera* pCamera) // FUNCTION: SHH 0x110f3600
{
	TRndSceneLink* pLink = m_cameraList.BeginIterator();
	while (pLink)
	{
		if (pLink->m_pData == pCamera)
		{
			m_cameraList.DeleteElement();
		}
		pLink = m_cameraList.NextElement();
	}
	m_cameraList.EndIterator();




}


// Adds a light that stays in the list from frame to frame. Returns false if it is already there.
bool TRndSceneList::AddPersistentLight(const void* pLight) // FUNCTION: SHH 0x110f3710
{
	TRndSceneLink* pCurrent = m_persistentLightList.GetHead();
	while (pCurrent)
	{
		if (pCurrent->m_pData == pLight)
		{
			return false;
		}
		pCurrent = pCurrent->m_pNext;
	}
	TRndSceneLink* pLink = new TRndSceneLink;
	if (pLink)
	{
		pLink->m_pData = const_cast<void*>(pLight);
		pLink->m_type = RND_SCENELINK_LIGHT;
		m_persistentLightList.AddLink(pLink);
		return true;
	}
	return false;





}

// Adds an object for this frame only, or for good if addPerFrame is 0. The object then looks up its sectors
// again. Returns false if the object is already in this list.
bool TRndSceneList::AddRenderable(TRndRenderable* pRenderable, unsigned int addPerFrame) // FUNCTION: SHH 0x110f37e0
{
	if (!(pRenderable->m_renderListFlags & m_listVectorBit))
	{




		ASSERTMSG(pRenderable, TString("Tried to add NULL renderable to scene list"));

		TRndSceneLink* pNewSceneLink;
		TRndSceneLinkManager* pLinker;
		if (addPerFrame)
		{
			pNewSceneLink = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
			pLinker = &m_renderableList;
		}
		else
		{
			pNewSceneLink = new TRndSceneLink;
			pLinker = &m_persistentRenderableList;
			pRenderable->m_persistentListFlags |= m_listVectorBit;
		}

		pNewSceneLink->m_pData = pRenderable;
		pNewSceneLink->m_type = RND_SCENELINK_RENDERABLE;
		pLinker->AddLink(pNewSceneLink);

		pRenderable->m_renderListFlags |= m_listVectorBit;
		if (m_listVectorBit != 0)
		{
			TRndDynamicRenderable* pTransformParent = const_cast<TRndDynamicRenderable*>(pRenderable->m_pTransformParent);
			if (pTransformParent)
				pTransformParent->m_currentSectors.Clear();
		}

		return true;
	}

	return false;







}

// Adds a marker that begins or ends an occlusion test (bSurvey) or the drawing that depends on its result. The
// renderer ignores these markers, and pOccludedLink is not used.
void TRndSceneList::AddConditionalNode(unsigned int nodeID, bool bSurvey, bool bBegin, TRndSceneLink* pOccludedLink) // FUNCTION: SHH 0x110f39e0
{
	TRndSceneLink* pLink = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
	if (pLink)
	{
		TRndConditionalNode* pNode = static_cast<TRndConditionalNode*>(TRndStackPool::Alloc(sizeof(TRndConditionalNode), RND_MEM_ALIGN_16));
		if (pNode)
		{
			pNode->m_id = nodeID;
			pNode->m_bSurvey = bSurvey;
			pNode->m_bBegin = bBegin;
			pLink->m_pData = pNode;
			pLink->m_type = RND_SCENELINK_CONDITIONAL_NODE;
			m_renderableList.AddLink(pLink);
		}
	}






}


// Takes an object off the list, whether it was added for one frame or for good. The object is not deleted.
void TRndSceneList::RemoveRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110f3a80
{
	unsigned int persistentRenderList = pRenderable->m_persistentListFlags.Flags();
	unsigned int tempRenderList = pRenderable->m_renderListFlags.Flags() & ~persistentRenderList;

	tempRenderList &= m_listVectorBit;
	persistentRenderList &= m_listVectorBit;

	if (persistentRenderList)
	{
		TRndSceneLink* pLink = m_persistentRenderableList.RemoveLink(pRenderable);
		delete pLink;
	}
	else
	{
		TRndSceneLink* pLink = m_renderableList.BeginIterator();
		while (pLink)
		{
			if (pLink->m_pData == pRenderable)
			{
				m_renderableList.DeleteElement();
			}
			pLink = m_renderableList.NextElement();
		}
		m_renderableList.EndIterator();
	}

	pRenderable->m_renderListFlags &= ~m_listVectorBit;
	pRenderable->m_persistentListFlags &= ~m_listVectorBit;






}

// Takes all persistent objects of one type off the list. The objects are not deleted, and those that were added
// for this frame only stay.
void TRndSceneList::RemoveAllRenderables(TRndRenderableType renderableType) // FUNCTION: SHH 0x110f3c30
{
	TRndSceneLink* pRemoved;
	do
	{
		TRndSceneLink* pLink = m_persistentRenderableList.GetHead();
		pRemoved = 0;
		while (pLink)
		{
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
			if (pRenderable->GetRenderableType() == renderableType)
			{
				pRemoved = m_persistentRenderableList.RemoveLink(static_cast<void*>(pRenderable));
				delete pRemoved;
				pRenderable->m_renderListFlags &= ~m_listVectorBit;
				pRenderable->m_persistentListFlags &= ~m_listVectorBit;
				break;
			}
			pLink = pLink->m_pNext;
		}
	} while (pRemoved);







}


// Adds a link that lasts for this frame only. If the stack pool is full, nothing is added.
void TRndSceneLinkManager::CreateAndAddLink(const void* pData, const TRndSceneLinkType type) // FUNCTION: SHH 0x110f3d00
{
	TRndSceneLink* pLink = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
	if (pLink)
	{
		pLink->m_pData = const_cast<void*>(pData);
		pLink->m_pNext = 0;
		pLink->m_type = type;
		AddLink(pLink);
	}


}


// Adds a link between two things that lasts for this frame only. If the stack pool is full, nothing is added.
void TRndSceneLinkPairManager::CreateAndAddLink(const void* pData1, const void* pData2, const TRndSceneLinkType type) // FUNCTION: SHH 0x110f3d70
{
	TRndSceneLinkPair* pLink = static_cast<TRndSceneLinkPair*>(TRndStackPool::Alloc(sizeof(TRndSceneLinkPair), RND_MEM_ALIGN_16));
	if (pLink)
	{
		pLink->m_pData1 = const_cast<void*>(pData1);
		pLink->m_pData2 = const_cast<void*>(pData2);
		pLink->m_pNext = 0;
		pLink->m_type = type;
		AddLink(pLink);
	}


}

// Makes this list show the same objects as the other one. The links are shared, not copied.
TRndSceneList& TRndSceneList::operator=(TRndSceneList& other) // FUNCTION: SHH 0x110f3de0
{
	m_persistentRenderableList = other.m_persistentRenderableList;
	m_renderableList = other.m_renderableList;
	m_cameraList = other.m_cameraList;
	m_lightList = other.m_lightList;
	m_reflectionPlaneList = other.m_reflectionPlaneList;
	m_persistentLightList = other.m_persistentLightList;
	m_listVectorBit = other.m_listVectorBit;
	return *this;

}

// Appends the other list's objects to this one. The links are shared, not copied.
TRndSceneList& TRndSceneList::operator+=(TRndSceneList& other) // FUNCTION: SHH 0x110f3fa0
{
	m_persistentRenderableList += other.m_persistentRenderableList;
	m_renderableList += other.m_renderableList;
	m_cameraList += other.m_cameraList;
	m_lightList += other.m_lightList;
	m_reflectionPlaneList += other.m_reflectionPlaneList;
	m_persistentLightList += other.m_persistentLightList;
	m_listVectorBit |= other.m_listVectorBit;
	return *this;

}

// Takes a link out of the list and returns it to the caller to free; null if it is not in the list.
TRndSceneLink* TRndSceneLinkManager::RemoveLink(TRndSceneLink* pDeleteLink) // FUNCTION: SHH 0x110f4100
{
	TRndSceneLink* pLink = m_pHead;
	TRndSceneLink** ppLink = &m_pHead;
	while (pLink)
	{
		TRndSceneLink* pNext = pLink->m_pNext;
		if (pLink == pDeleteLink)
		{
			if (pLink->m_type == RND_SCENELINK_RENDERABLE)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
				if (pRenderable->m_type == RND_RENDERABLE_SECTOR)
				{
					TRndPortalAgent::InvalidateSectorCache();
				}
			}
			*ppLink = pNext;
			if (!pNext)
			{
				m_ppTail = ppLink;
			}
			break;
		}
		ppLink = &pLink->m_pNext;
		pLink = pNext;
	}
	return pLink;

}

// Takes out the first link to the given object and returns it for the caller to free; null if none.
TRndSceneLink* TRndSceneLinkManager::RemoveLink(void* pData) // FUNCTION: SHH 0x110f4190
{
	TRndSceneLink* pLink = m_pHead;
	TRndSceneLink** ppLink = &m_pHead;
	while (pLink)
	{
		TRndSceneLink* pNext = pLink->m_pNext;
		if (pLink->m_pData == pData)
		{
			if (pLink->m_type == RND_SCENELINK_RENDERABLE)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pData);
				if (pRenderable->m_type == RND_RENDERABLE_SECTOR)
				{
					TRndPortalAgent::InvalidateSectorCache();
				}
			}
			*ppLink = pNext;
			if (!pNext)
			{
				m_ppTail = ppLink;
			}
			break;
		}
		ppLink = &pLink->m_pNext;
		pLink = pNext;
	}
	return pLink;

}



















// Resets all 32 scene lists: enabled, without an agent, no depth clear, and each with its own bit in the flags
// that tell an object which lists it is in.
void TRndScene::Init() // FUNCTION: SHH 0x110f4220
{
	m_numActiveLists = 0;
	for (unsigned short i = 0; i < RND_SCENE_MAX_LISTS; ++i)
	{
		m_agentInput[i].m_pAgent = 0;
		for (int j = 0; j < TRndAgentInput::NUM_INPUT_LISTS; ++j)
		{
			m_agentInput[i].m_inputList[j].m_listVectorBit = 1U << i;
			m_agentInput[i].m_bClearZ[j] = false;
			m_agentInput[i].m_bEnabled[j] = true;
		}
	}
}



// Removes every persistent object and light that was allocated in the level heap from all lists before that
// heap goes away. Models, meshes and particle groups that should have been freed by now are reported and
// deleted; leftover sectors and worlds are only reported.
void TRndScene::OnMapUnload() // FUNCTION: SHH 0x110f42d0
{
	for (unsigned short i = 0; i < RND_SCENE_MAX_LISTS; ++i)
	{
		TRndAgentInput& agentInput = m_agentInput[i];
		TRndSceneList* pSceneList = &agentInput.m_inputList[0];

		TRndSceneLink* runner = pSceneList->m_persistentRenderableList.GetHead();
		while (runner)
		{
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(runner->m_pData);
			TRndSceneLink* pNext = runner->m_pNext;

			pRenderable->MapUnloadCleanup();
			if (!Mem_DataIsInGlobalHeap(runner) || !Mem_DataIsInGlobalHeap(pRenderable))
			{
				unsigned int listFlag = 1 << i;
				pSceneList->m_persistentRenderableList.RemoveLink(runner);
				pRenderable->m_persistentListFlags &= ~listFlag;
				pRenderable->m_renderListFlags &= ~listFlag;
				delete runner;

				if (!Mem_DataIsInGlobalHeap(pRenderable))
				{
					switch (pRenderable->GetRenderableType())
					{
					case RND_RENDERABLE_SECTOR:
						Warning(WARNING_Programming, TErrorString("SECTOR '%s' still in level heap!", static_cast<TRndSector*>(pRenderable)->m_name.ToCharPtr()));
						break;
					case RND_RENDERABLE_MODEL:
						Warning(WARNING_Programming, TErrorString("MODEL '%s' still in level heap! Deleting.", static_cast<TRndModel*>(pRenderable)->GetNameID().ToCharPtr()));
						pRenderable->MarkForDeletion();
						break;
					case RND_RENDERABLE_MESH_REF:
						Warning(WARNING_Programming, TErrorString("MESH_REF '%s' still in level heap! Deleting.", static_cast<TRndMeshRef*>(pRenderable)->GetNameID().ToCharPtr()));
						pRenderable->MarkForDeletion();
						break;
					case RND_RENDERABLE_IMMBATCH:
						Warning(WARNING_Programming, "IMM mesh still in level heap! Deleting.");
						pRenderable->MarkForDeletion();
						break;
					case RND_RENDERABLE_PARTICLEGROUP:
						Warning(WARNING_Programming, "Particle group still in level heap! Deleting.");
						pRenderable->MarkForDeletion();
						break;
					case RND_RENDERABLE_WORLD:
						Warning(WARNING_Programming, "World still in level heap! Deleting.");
						break;
					}
				}
			}
			runner = pNext;
		}

		runner = pSceneList->m_persistentLightList.GetHead();
		while (runner)
		{
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(runner->m_pData);
			TRndSceneLink* pNext = runner->m_pNext;
			if (!Mem_DataIsInGlobalHeap(runner) || !Mem_DataIsInGlobalHeap(pRenderable))
			{
				pSceneList->m_persistentLightList.RemoveLink(runner);
				delete runner;
			}
			runner = pNext;
		}
	}


















}


// Deletes the agents of all scene lists.
void TRndScene::Shutdown() // FUNCTION: SHH 0x110f4790
{
	for (unsigned short i = 0; i < RND_SCENE_MAX_LISTS; ++i)
	{
		if (m_agentInput[i].m_pAgent)
		{
			delete m_agentInput[i].m_pAgent;
			m_agentInput[i].m_pAgent = 0;
		}
	}
}


// Throws away everything that was added to the active lists for this frame, without drawing it.
void TRndScene::CleanAll() // FUNCTION: SHH 0x110f4810
{
	for (unsigned short i = 0; i < m_numActiveLists; ++i)
	{
		m_agentInput[i].m_inputList[0].Clear();
	}

}


// Draws all active scene lists in order and empties their per-frame content.
void TRndScene::ExecuteAll() // FUNCTION: SHH 0x110f4850
{
	for (unsigned short i = 0; i < m_numActiveLists; ++i)
	{
		Execute(i, true);
	}





}

// Runs the list's agent on its per-frame and persistent objects, if enabled and owned by the render thread.
void TRndScene::Execute(unsigned short idx, bool clearWhenDone) // FUNCTION: SHH 0x110f4890
{
	Mem_PushCategory("UNKNOWN", MEMORYGROUP_RENDERER_SYSTEM);


	ASSERTMSG(TRndDisplayManager::IsRendering() == TRUE, "Cannot execute a list outside of BeginRendering!");

	TRndAgentInput& agentInput = m_agentInput[idx];
	TRndSceneList* pSceneList = &agentInput.m_inputList[0];

	if (agentInput.m_ownerID == TRndDeviceManager::GetOwnerThread() && agentInput.m_bEnabled[0])
	{
		*pSceneList->m_renderableList.m_ppTail = pSceneList->m_persistentRenderableList.m_pHead;
		*pSceneList->m_lightList.m_ppTail = pSceneList->m_persistentLightList.m_pHead;






		ASSERTMSG(agentInput.m_pAgent, TString("No agent assigned for this list"));

		agentInput.m_pAgent->SetClearHint(agentInput.m_bClearZ[0] ? 0x10 : 0);
		agentInput.m_pAgent->SetInputList(0, pSceneList);
		agentInput.m_pAgent->Execute();
	}

	if (clearWhenDone)
		pSceneList->Clear();

	Mem_PopCategory("UNKNOWN");





}

// Creates the agent that draws a list: 0 is the world, 1 the simple world, 2 the UI. False for a bad index.
bool TRndScene::AssignAgent(unsigned short listIdx, unsigned int agentId, bool bSetDefaultOwnerThread) // FUNCTION: SHH 0x110f4aa0
{
	if (listIdx >= RND_SCENE_MAX_LISTS)
		return false;

	TRndAgentInput& renderList = m_agentInput[listIdx];
	ASSERTMSG(renderList.m_pAgent==NULL, TString("Agent already assigned for this list"));

	switch (agentId)
	{
	case 0:
		renderList.m_pAgent = new TRndWorldAgent;
		break;
	case 1:
		renderList.m_pAgent = new TRndSimpleWorldAgent;
		break;
	case 2:
		renderList.m_pAgent = new TRndUIAgent;
		break;
	default:
		ASSERT("Unknown Agent!!!\n");
		break;
	}

	if (bSetDefaultOwnerThread)
		renderList.m_ownerID = Threading_GetCurrentThreadId();

	return true;


}


// Makes the calling thread the owner of a list. Asserts if another thread already owns it.
void TRndScene::SetThreadOwnership(unsigned short group) // FUNCTION: SHH 0x110f4d00
{
	ASSERT(group<RND_SCENE_MAX_LISTS);
	ASSERTMSG(((m_agentInput[group].m_ownerID == RND_INVALID_OWNERID) || (m_agentInput[group].m_ownerID == Threading_GetCurrentThreadId())), "This list is already owned by another thread!");
	m_agentInput[group].m_ownerID = Threading_GetCurrentThreadId();


}

// Sets the number of scene lists and adds two more after them, for 3D and 2D debug drawing.
void TRndScene::SetNumActiveLists(unsigned short numActiveLists) // FUNCTION: SHH 0x110f4e00
{
	m_numActiveLists = numActiveLists + 2;
	AssignAgent(numActiveLists, 1, true);
	AssignAgent(numActiveLists + 1, 2, true);
	m_debug3DList = numActiveLists;
	m_debug2DList = numActiveLists + 1;



}

// Takes the object off every scene list it is in. False if a list belongs to another thread and was skipped.
bool TRndRenderable::RemoveFromAllRenderLists() // FUNCTION: SHH 0x110f4e50
{
	unsigned int persistentMask = m_persistentListFlags.Flags();
	unsigned int currentListFlags = m_renderListFlags.Flags();
	unsigned int tempListFlags = ~persistentMask & currentListFlags;
	unsigned int group = 0;
	bool bRemovedFromAll = true;

	while (tempListFlags)
	{
		if (tempListFlags & 1)
		{
			if (TRndScene::IsListOwnedByThisThread(group))
				TRndScene::GetSceneList(group)->RemoveRenderable(this);
			else
				bRemovedFromAll = false;
		}
		++group;
		tempListFlags >>= 1;
	}

	group = 0;
	while (persistentMask)
	{
		if (persistentMask & 1)
		{
			if (TRndScene::IsListOwnedByThisThread(group))
				TRndScene::GetSceneList(group)->RemoveRenderable(this);
			else
				bRemovedFromAll = false;
		}
		++group;
		persistentMask >>= 1;
	}

	return bRemovedFromAll;



}

// Does nothing.
void TRndSceneList::SyncFromRenderer() // FUNCTION: SHH 0x110f4f40
{






















































}

// Does nothing; inputList is not read.
void TRndSceneList::SyncToRenderer(TRndSceneList& inputList) // FUNCTION: SHH 0x110f4f50
{


































































































}

// Does nothing.
void TRndScene::PreProcessRenderListsForMultiThreading() // FUNCTION: SHH 0x110f4f60
{




























}
// Makes every object in the active lists look up its replacement reflection plane again.
void TRndScene::PatchReflectionPlanePointers() // FUNCTION: SHH 0x110f4f70
{
	for (unsigned short i = 0; i < m_numActiveLists; ++i)
	{
		TRndAgentInput& renderList = m_agentInput[i];
		TRndSceneLink* pLink = renderList.m_inputList[0].m_renderableList.GetHead();
		if (pLink)
		{
			while (pLink)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
				pRenderable->PatchReflectionPlanePointer();
				pLink = pLink->m_pNext;
			}
		}
		pLink = renderList.m_inputList[0].m_persistentRenderableList.GetHead();
		if (pLink)
		{
			while (pLink)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
				pRenderable->PatchReflectionPlanePointer();
				pLink = pLink->m_pNext;
			}
		}
	}


}

// Does nothing; the thread ID is ignored.
void TRndScene::PostProcessRenderListsForMultiThreading(unsigned int optionalThreadID) // FUNCTION: SHH 0x110f5020
{




















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x110f57f0 ??_GTRndSceneList@@UAEPAXI@Z

// Additional functions owned by this object.
