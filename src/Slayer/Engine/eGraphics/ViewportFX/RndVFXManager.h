#ifndef RNDVFXMANAGER_H
#define RNDVFXMANAGER_H

enum TRndVFXType
{
	RND_VFX_INVALID = 0,
	RND_VFX_HEATHAZE = 1,
	RND_VFX_CINEMAFILTERS = 2,
	RND_VFX_DEPTHOFFIELD = 3,
	RND_VFX_MOTIONBLUR = 4,
	RND_VFX_FOG = 5,
	RND_VFX_NUMTYPES = 6,
};

struct TRndImmGeometry;
struct TRndTexture;
struct TRectangle;
struct TRndVFX
{
protected:
	static TRndVFX* s_pFXList;
	static TRndVFX** s_ppFXList;
	static bool s_bRefreshAll;
	static float s_currentDepthCoeffs[4];
	TRndVFX* m_pNext;
	TRndVFX** m_ppThis;
	TRndVFXType m_type;
	bool m_bIsEnabled;
	bool m_bRenderedThisFrame;
	virtual void PreRenderUpdateState();
	bool IsEnabled();
public:
	static TRndImmGeometry* GetQuadMesh();
	static void CopyBuffer(TRndTexture* pSrc, TRndTexture* pDest, TRectangle* pSrcRect, TRectangle* pDestRect, unsigned int rtIdx);
	static void DrawQuad(float minU, float minV, float maxU, float maxV);
	static void DrawQuadArray(float minU, float minV, float maxU, float maxV);
	static void InitCommon();
	static void ReleaseCommon();
protected:
	void Register();
	void UnRegister();
	static void PrepareAllForRendering();
public:
	TRndVFX();
	virtual ~TRndVFX();
	static void Init();
	static void ShutDown();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void Render() = 0;
	virtual void Release();
	virtual void SetActive(const bool bEnabled);
	TRndVFXType GetType();
};

#endif
