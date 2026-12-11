#ifndef RNDAGENT_H
#define RNDAGENT_H

#include "RndCamera.h"

// The execution-hint labels below are reconstructed from the agent call sites.
enum
{
	RND_EXEC_ZPREPASS = 0x1,
	RND_EXEC_COLOR = 0x2,
	RND_EXEC_FADING = 0x8, RND_EXEC_CONDITIONAL_CULL = 0, // X360 0x20; zero in the PC build, so the occlusion-query paths never run
	RND_EXEC_PORTAL_INPUT_ONLY = 0x200,
	RND_EXEC_SORT_DYNAMIC = 0x200000,
};

struct TRndSceneList;
struct TRndCameraBase;
struct TRndStaticRenderable;
struct TRndAgent
{
	struct TRndAgentOutput
	{
		TRndSceneList* m_pList[16];
		TRndAgentOutput();
	};
protected:
	unsigned short m_numInputLists;
	unsigned short m_numOutputLists;
	unsigned short m_numOutputPasses;
	unsigned int m_executionHintFlags;
	TRndSceneList** m_pInputLists;
	TRndAgent::TRndAgentOutput* m_pOutputPass;
	unsigned int m_clearFlags;
	TRndSMData m_eyeCameraFlags;
	TRndSMData m_reflectionCameraFlags;
	void InitLists(unsigned int numInputLists, unsigned int numOutputLists, unsigned int numOutputPasses);
	void ClearInputLists();
	void ClearOutputLists();
	void CleanTemporaryRenderableFlags();
	void GetTransformParentLODSMFlags(TRndCameraBase* pCamera, TRndSMData& throwOutFlags);
	void GetMeshLODSMFlags(TRndCameraBase* pCamera, const TRndStaticRenderable* pTransformParent, const TRndSMData& cameraThrowoutFlags, TRndSMData& throwOutFlags, unsigned int& lodActive);
public:
	TRndAgent();
	virtual ~TRndAgent();
	unsigned short GetNumInputLists();
	void SetInputList(unsigned short inputListIdx, TRndSceneList* pList);
	unsigned short GetNumOutputLists();
	TRndSceneList* GetOutputList(unsigned short outputListIdx, unsigned short outputPassIdx);
	virtual void Execute() = 0; // vtbl slot 1
	void SetExecutionHints(const unsigned int hints) { m_executionHintFlags = hints; }
	void SetCameraFlags(TRndSMData& eyeCameraFlags, TRndSMData& reflectionCameraFlags)
	{
		m_eyeCameraFlags = eyeCameraFlags;
		m_reflectionCameraFlags = reflectionCameraFlags;
	}
	void SetClearHint(unsigned int clearFlags) { m_clearFlags = clearFlags; }
	unsigned int GetExecutionHints() { return m_executionHintFlags; }
};

inline TRndAgent::TRndAgentOutput::TRndAgentOutput()
{
	for (unsigned short i = 0; i < 16; ++i)
		m_pList[i] = 0;
}

#endif
