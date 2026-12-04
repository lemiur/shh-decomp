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
	friend struct TRndCamera;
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
	virtual void PreRenderUpdateState() {} // FUNCTION: SHH 0x1081b280
	bool IsEnabled() { return m_bIsEnabled; }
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
	virtual void Release() {} // FUNCTION: SHH 0x11160950
	virtual void SetActive(const bool bEnabled) { m_bIsEnabled = bEnabled; } // FUNCTION: SHH 0x1081b290
	TRndVFXType GetType() { return m_type; }
};

struct TRndVFXLink
{
protected:
	static TRndVFXLink* s_pFXList;
	static TRndVFXLink* s_pNextFX;
	TRndVFXLink()
	{
		m_pFX = 0;
		m_pNextFree = 0;
		m_pNext = 0;
	}
	TRndVFXLink* m_pNextFree;
public:
	TRndVFX* m_pFX;
	TRndVFXLink* m_pNext;
	static void Init();
	static void ShutDown();
	static TRndVFXLink* Alloc(TRndVFX* pFX);
	void Free();
};

#endif
