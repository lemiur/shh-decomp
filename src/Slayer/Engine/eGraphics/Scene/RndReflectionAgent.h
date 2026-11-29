#ifndef RNDREFLECTIONAGENT_H
#define RNDREFLECTIONAGENT_H

#include "RndAgent.h"
#include "RndConvexHull.h"
#include "../../../Standard/StdMem_Track.h"

struct TRndCamera;
struct TRndTexture;
struct TRndCameraCache;
struct TRndReflectionPlane;
struct TPlane;
struct TRndReflectionPlaneSectorInfo
{
	TRndReflectionPlane* m_pReflectionPlane;
	TPlane* m_pPlanes;
	TRndConvexHull m_convexHull;
	~TRndReflectionPlaneSectorInfo() // STUB: SHH 0x111273a0 // VC8 emits an exception-unwind frame around the plane array free.
	{
		if (m_pPlanes)
		{
			delete[] m_pPlanes;
			m_pPlanes = 0;
		}
	}
};
struct TRndReflectionAgent : public TRndAgent
{
	TRndReflectionAgent();
	virtual ~TRndReflectionAgent();
	virtual void Execute();
	TRndCameraCache* InsertReflectionCameras(TRndCameraCache* pCameraCache, TRndReflectionPlaneSectorInfo** ppReflectionPlaneSectorInfo);
	void CleanupData(TRndCameraCache* pCameraCache, TRndReflectionPlaneSectorInfo** ppReflectionPlaneSectorInfo);
	static void BeginFrame();
	static void LoadShaders();
	static void UnloadShaders();
	static void PreAllocateTextures();
};

TRndTexture* GetReflectionTexture(TRndCamera* pCamera);

#endif
