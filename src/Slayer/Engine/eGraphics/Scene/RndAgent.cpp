#include "RenderAPI.h"
#include "RndAgent.h"
#include "Geometry/rndRenderable.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMem_Track.h"
TRndAgent::TRndAgent() // FUNCTION: SHH 0x110dd680
{
	m_numInputLists = 0;
	m_numOutputLists = 0;
	m_pOutputPass = 0;
	m_numOutputPasses = 0;
	m_pInputLists = 0;
	m_executionHintFlags = 0;
	m_clearFlags = 0;
	m_eyeCameraFlags.SetBits(0);
	m_reflectionCameraFlags.SetBits(0);
}
// path: Slayer\Engine\eGraphics\scene\RndAgent.cpp






// Deletes the output lists of every pass. The input lists belong to other agents or to the scene, so they are
// only forgotten.
TRndAgent::~TRndAgent() // FUNCTION: SHH 0x110dd740
{
	for (unsigned int i = 0; i < m_numOutputPasses; ++i)
	{
		for (unsigned int j = 0; j < m_numOutputLists; ++j)
			delete m_pOutputPass[i].m_pList[j];
	}
	delete[] m_pOutputPass;
	delete[] m_pInputLists;
}


// Makes room for the agent's input lists, which are attached later with SetInputList, and creates its own
// output lists for every pass. An agent can have no output at all.
void TRndAgent::InitLists(unsigned int numInputLists, unsigned int numOutputLists, unsigned int numOutputPasses) // FUNCTION: SHH 0x110dd800
{
	m_numInputLists = static_cast<unsigned short>(numInputLists);
	m_numOutputLists = 0;
	m_numOutputPasses = 0;

	m_pInputLists = new TRndSceneList*[numInputLists];

	for (unsigned int i = 0; i < numInputLists; ++i)
		m_pInputLists[i] = 0;

	if (numOutputPasses && numOutputLists)
	{
		m_numOutputLists = static_cast<unsigned short>(numOutputLists);
		m_numOutputPasses = static_cast<unsigned short>(numOutputPasses);
		m_pOutputPass = new TRndAgentOutput[numOutputPasses];
		for (unsigned int j = 0; j < numOutputPasses; ++j)
		{
			for (unsigned int k = 0; k < numOutputLists; ++k)
				m_pOutputPass[j].m_pList[k] = new TRndSceneList;
		}
	}
}



// Detaches all input lists from the agent. The lists themselves are not emptied.
void TRndAgent::ClearInputLists() // FUNCTION: SHH 0x110dda20
{
	for (unsigned short i = 0; i < m_numInputLists; ++i)
	{
		m_pInputLists[i] = 0;
	}
}


// Empties all output lists of all passes, ready for the next run of the agent.
void TRndAgent::ClearOutputLists() // FUNCTION: SHH 0x110dda70
{
	for (unsigned int i = 0; i < m_numOutputPasses; ++i)
	{
		for (unsigned int j = 0; j < m_numOutputLists; ++j)
			m_pOutputPass[i].m_pList[j]->Clear();
	}
}

// Returns how many input lists the agent takes.
unsigned short TRndAgent::GetNumInputLists() // FUNCTION: SHH 0x110ddae0
{
	return m_numInputLists;
}
void TRndAgent::SetInputList(unsigned short inputListIdx, TRndSceneList* pList) // FUNCTION: SHH 0x110ddb00
{
	ASSERTMSG(inputListIdx < m_numInputLists, TString("Trying to access out-of-range agent input list"));
	m_pInputLists[inputListIdx] = pList;
}


// Returns how many output lists each pass of the agent has.
unsigned short TRndAgent::GetNumOutputLists() // FUNCTION: SHH 0x110ddbf0
{
	return m_numOutputLists;
}


// Returns one output list of one pass. Asserts if either index is out of range.
TRndSceneList* TRndAgent::GetOutputList(unsigned short outputListIdx, unsigned short outputPassIdx) // FUNCTION: SHH 0x110ddc10
{
	ASSERTMSG(outputPassIdx < m_numOutputPasses, TString("Trying to access out-of-range agent output pass"));
	ASSERTMSG(outputListIdx < m_numOutputLists, TString("Trying to access out-of-range agent output list"));

	return m_pOutputPass[outputPassIdx].m_pList[outputListIdx];
}

// Clears the flags that are only valid for one frame on every renderable in the input lists.
void TRndAgent::CleanTemporaryRenderableFlags() // FUNCTION: SHH 0x110dddb0
{
	for (unsigned int i = 0; i < m_numInputLists; ++i)
	{
		TRndSceneLink* pLink = m_pInputLists[i]->m_renderableList.GetHead();
		while (pLink)
		{
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
			pRenderable->ClearTemporaryFlags();
			pLink = pLink->m_pNext;
		}
	}
}


// Chooses the camera bits that an object's scene management flags are tested against when levels of detail are
// picked for pCamera. That is normally the camera's own bit. For point lights it is every eye and reflection
// camera.
void TRndAgent::GetTransformParentLODSMFlags(TRndCameraBase* pCamera, TRndSMData& throwOutFlags) // FUNCTION: SHH 0x110dde20
{
	throwOutFlags.SetBits(0);
	throwOutFlags.SetBit(pCamera->GetID());
	if (pCamera->IsLight() && !pCamera->IsProjector())
	{
		throwOutFlags = m_eyeCameraFlags;
		throwOutFlags |= m_reflectionCameraFlags;
	}
}
















// Chooses the camera bits that the meshes of one model are tested against. For a projector light these are the
// eye cameras if one of them sees the model, or else the reflection cameras, so the light uses the same level
// of detail. If neither sees it, the camera's own bits apply and lodActive allows only the first level. For
// other cameras lodActive is left alone.
void TRndAgent::GetMeshLODSMFlags(TRndCameraBase* pCamera, const TRndStaticRenderable* pTransformParent, const TRndSMData& cameraThrowoutFlags, TRndSMData& throwOutFlags, unsigned int& lodActive) // FUNCTION: SHH 0x110ddf20
{
	if (pCamera->IsProjector())
	{
		lodActive = ~0U;
		if (pTransformParent->GetSceneManagementFlags() & m_eyeCameraFlags)
			throwOutFlags = m_eyeCameraFlags;
		else if (pTransformParent->GetSceneManagementFlags() & m_reflectionCameraFlags)
			throwOutFlags = m_reflectionCameraFlags;
		else
		{
			throwOutFlags = cameraThrowoutFlags;
			lodActive = 1;
		}
	}
	else
		throwOutFlags = cameraThrowoutFlags;
}
























// FUNCTION: SHH 0x110de2f0
