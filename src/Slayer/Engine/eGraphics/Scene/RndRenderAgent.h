#ifndef RNDRENDERAGENT_H
#define RNDRENDERAGENT_H

#include "RndAgent.h"
#include "../RndMode.h"
#include "../../../Standard/StdSimple.h"

enum TRndRenderAgentList
{
	RND_RENDERAGENTLIST_ZPREPASS_OPAQUE = 0,
	RND_RENDERAGENTLIST_ZPREPASS_TRANSPARENT = 1,
	RND_RENDERAGENTLIST_CONDITIONALS = 2,
	RND_RENDERAGENTLIST_OPAQUES = 3,
	RND_RENDERAGENTLIST_SKYBOXOPAQUE = 4,
	RND_RENDERAGENTLIST_SKYBOXTRANSPARENT = 5,
	RND_RENDERAGENTLIST_TRANSPARENTS = 6,
	RND_RENDERAGENTLIST_FADING_OPAQUE_ZPREPASS = 7,
	RND_RENDERAGENTLIST_FADING_OPAQUE = 8,
	RND_RENDERAGENTLIST_FADING_TRANSPARENT_ZPREPASS = 9,
	RND_RENDERAGENTLIST_FADING_TRANSPARENT = 10,
	RND_NUM_RENDERAGENTLISTS = 11,
};

struct TRndTexture;
struct TRndSceneList;
struct TRndRenderAgent : public TRndAgent
{
	struct TRenderHint
	{
		TRndMode m_mode;
		bool m_bSkyBoxFudge;
	};
private:
	TRndRenderAgent::TRenderHint m_renderHint[RND_NUM_RENDERAGENTLISTS];
	bool m_bRenderDataExists;
	float m_cameraDepthMin;
	float m_cameraDepthMax;
	TRectangle m_cameraViewport;
	TRndTexture* m_pSavedRenderTarget;
	void PushRenderingMode(const TRndRenderAgent::TRenderHint& listRenderHint, unsigned int zprePassValidityFlag);
	void PopRenderingMode(const TRndRenderAgent::TRenderHint& listRenderHint, unsigned int zprePassValidityFlag);
public:
	TRndRenderAgent();
	virtual ~TRndRenderAgent();
	virtual void Execute();
	bool DidWeRenderAnything() { return m_bRenderDataExists; }
	void SetRenderableInputList(const unsigned int idx, TRndSceneList* pList, const TRndMode mode, const bool bSkyBoxFudge);
};

#endif
