#ifndef RNDDRIVER_DX9_H
#define RNDDRIVER_DX9_H

#include "../../RndMode.h"

struct TRndVShader;
struct TRndPShader;
struct TRndTexture;
struct TVector4;
struct TRndColor;
struct TColor;
struct TRndStateValue;
union _StateVal;
enum TRndSamplerState;
struct TRndVertexBufferResource;
struct _D3DVIEWPORT9;
struct tagRECT;

// Static shader interface used by materials.
struct TRndIndexBufferResource;
struct IDirect3DVertexDeclaration9;
struct TRndDriver
{
private:
	static TRndMode m_currentRenderMode;
	static void InitPlatform();
	static void ResetPlatform();
	static void InternalPush(unsigned int state);
	static bool InternalPop(unsigned int state);
	static bool InternalSet(unsigned int state, unsigned int value);
	static const _StateVal& Current(unsigned int state);
	static void BeginScene(bool bEnableAntiAliasing); static void EndScene();
	static bool m_bRenderingScene;
	friend struct TRndCameraState;
	static TRndStateValue m_states[]; static void SetFrameBuffer(const struct TRndFrameBuffer& newFrameBuffer);
	static void SetViewport(const int x, const int y, const int width, const int height, const float minz, const float maxz);
	static void SetScissor(const int x, const int y, const int width, const int height);
	public: static void DepthFunc_Pop(); private:
public:
	static void DepthFunc_Set(unsigned int val);
	static void DepthTest_Push();
	static void DepthTest_Pop();
	static void DepthTest_Set(unsigned int enable, unsigned int compare);
	static void BlendEnable_Push(); static void BlendEnable_Pop();
	static void BlendEnable_Set(unsigned int isEnabled);
	static void BlendFunc_Push();
	static void BlendFunc_Pop();
	static void BlendFunc_Set(unsigned int srcColEquation, unsigned int colOp, unsigned int destColEquation, unsigned int srcAlphaEquation, unsigned int alphaOp, unsigned int destAlphaEquation);
	static void SeparateAlphaBlendEnable_Pop();
	static void SeparateAlphaBlendEnable_Set(unsigned int isEnabled);
	static void AlphaTestEnable_Push(); static void AlphaTestEnable_Pop();
	static void AlphaTestEnable_Set(unsigned int isEnabled);
	static void AlphaFunc_Pop();
	static void AlphaFunc_Set(unsigned int compareMode, float ref);
	static void ColorWrite_Pop();
	static void ColorWrite_Set(unsigned int rtidx, unsigned int mask);
	static void FillMode_Push(); static void FillMode_Pop();
	static void FillMode_Set(unsigned int mode);
	static void CullMode_Pop();
	static void CullMode_Set(unsigned int mode);
	static void ZBias_Pop();
	static void ZBias_Set(float offset, float slope);
	static void BlendColor_Pop();
	static void BlendColor_Set(const TRndColor& color);
	static void StencilTestEnable_Pop();
	static void StencilTestEnable_Set(unsigned int isEnabled);
	static void StencilFunc_Pop();
	static void StencilFunc_Set(unsigned int testFunc, unsigned int ref, unsigned int refMask);
	static void StencilOp_Pop();
	static void StencilOp_Set(unsigned int stencilFail, unsigned int stencilPassZFail, unsigned int zPass);
	static void StencilWriteMask_Pop();
	static void StencilWriteMask_Set(unsigned int writeMask); static void PointSpriteEnable_Set(const unsigned int isEnabled);
	static bool Init();
	static void Reset(); static void SetInvertCulling(bool invert);
	static void ShutDown();
	static void RenderStates_SetToDefault();
	static void RenderStates_PushAll();
	static void RenderStates_PopAll();
	static void SetVertexShaderConstant(unsigned int registerID, const float* pConstantData, int offset, int count, int elementSize); static void SetVertexShaderMatrix4x4(const unsigned int registerID, const float* pConstantData, const int offset, const int count) { SetVertexShaderConstant(registerID, pConstantData, offset, count, 4); } static void SetVertexShaderMatrix4x3(const unsigned int registerID, const float* pConstantData, const int offset, const int count) { SetVertexShaderConstant(registerID, pConstantData, offset, count, 3); }
	static void SetPixelShaderConstant(unsigned int registerID, const float* pConstantData, int offset, int count, int elementSize); static void SetPixelShaderMatrix4x3(const unsigned int registerID, const float* pConstantData, const int offset, const int count) { SetPixelShaderConstant(registerID, pConstantData, offset, count, 3); }
	static void SetPixelShaderVPOSToUVScaleConstant(unsigned int registerID, unsigned int bufferHeight,
		unsigned int windowWidth, unsigned int windowHeight); static void SetDepthTexture(unsigned int samplerStage, TRndTexture* pTexture, bool bPS3UseRawTexture);
	static void SetTexture(unsigned int stage, TRndTexture* pTexture);
	static void DisableTexture(unsigned int stage);
	static void SetSamplerState(unsigned int stage, TRndSamplerState state, int value); static void SetVertexTexture(unsigned int stage, TRndTexture* pTexture); static void DisableVertexTexture(unsigned int stage); static void SetVertexSamplerState(unsigned int stage, TRndSamplerState state, int value);
	static void ClearFrameBuffer(unsigned int clearFlags, TColor color, float depth, unsigned int stencil);
	static void SetVertexShader(TRndVShader* pShader);
	static void SetPixelShader(TRndPShader* pShader);
	static void SetVertexDeclaration(IDirect3DVertexDeclaration9* pVtxDecl);
	static void SetStreamSource(const unsigned char streamNum, TRndVertexBufferResource* pVB, unsigned int offset, unsigned short stride);
	static void SetStreamSourceFreq(const unsigned char streamNum, unsigned int freq);
	static void SetIndices(TRndIndexBufferResource* pIB);
	static void DrawPrimitive(unsigned int primType, unsigned int startVertex, unsigned int primCount);
	static void DrawIndexedPrimitive(unsigned int primType, int baseVertexIndex, unsigned int minVertexIndex, unsigned int numVertices, unsigned int startIndex, unsigned int primCount); static TRndTexture* GetTexture(unsigned int samplerStage); static TRndTexture* GetRenderTarget(unsigned int rtIdx);
	static bool GetFrameBufferDimension(unsigned int& width, unsigned int& height);
	static void EnableClipPlane(unsigned int planeID, const TVector4& plane); static void DisableClipPlane(unsigned int planeID); static unsigned int GetNewQueryIndex(); private: static void EnqueueGammaRampChange(const struct TRndGammaRamp& ramp); public:
	static void ApplyQueuedGammaChangeIfAny(); static void SetRenderMode(TRndMode mode) { m_currentRenderMode = mode; }
	static TRndMode GetRenderMode() { return m_currentRenderMode; }
};

enum eRndCubeFaceID
{
	RND_CUBEFACE_FIRST = 0,
	RND_CUBEFACE_POSITIVE_X = 0,
	RND_CUBEFACE_NEGATIVE_X = 1,
	RND_CUBEFACE_POSITIVE_Y = 2,
	RND_CUBEFACE_NEGATIVE_Y = 3,
	RND_CUBEFACE_POSITIVE_Z = 4,
	RND_CUBEFACE_NEGATIVE_Z = 5,
	RND_CUBEFACE_ALIGN = -1
};
// The surfaces drawn to: up to four colour targets (slots 0 to 3) and a depth buffer (slot 4).
struct TRndFrameBuffer
{
	friend struct TRndPlatformDriver; friend struct TRndDriver; friend struct TRndCameraState;
	union TRenderTarget
	{
		struct
		{
			TRndTexture* m_pTexture;
			unsigned short m_faceID;
			unsigned short m_mipLevel;
		};
		unsigned __int64 m_description;

		void Clear() { m_description = 0; }
		TRenderTarget() { m_description = 0; }
	};

private:
	unsigned int m_bufferSetFlags;
	TRenderTarget m_buffer[5];

public:
	void Clear()
	{
		m_bufferSetFlags = 0;
		m_buffer[0].Clear();
		m_buffer[1].Clear();
		m_buffer[2].Clear();
		m_buffer[3].Clear();
		m_buffer[4].Clear();
	}

	void SetRenderTarget(unsigned int idx, TRndTexture* pTexture, unsigned int mipLevel,
		eRndCubeFaceID faceID, bool bUseBoundDepth);
	TRndFrameBuffer() { Clear(); }
	TRndFrameBuffer(TRndTexture* pTexture, const bool bUseBoundDepth = true);
};
































































































































// Makes the texture colour target 0, with its depth buffer if bUseBoundDepth is set. A depth texture is only
// used as depth.
inline TRndFrameBuffer::TRndFrameBuffer(TRndTexture* pTexture, const bool bUseBoundDepth) // FUNCTION: SHH 0x11076410
{
	Clear();
	SetRenderTarget(0, pTexture, 0, RND_CUBEFACE_FIRST, bUseBoundDepth);
}

enum TRndSamplerState
{
	RND_SMP_ADDRESSU = 0x10,
	RND_SMP_ADDRESSV = 0x21,
	RND_SMP_ADDRESSW = 0x32,
	RND_SMP_BORDERCOLOR = 0x43,
	RND_SMP_MAGFILTER = 0x54,
	RND_SMP_MINFILTER = 0x65,
	RND_SMP_MIPFILTER = 0x76,
	RND_SMP_MIPLODBIAS = 0x87,
	RND_SMP_MAXMIPLEVEL = 0x98,
	RND_SMP_MAXANISOTROPY = 0xa9
};

struct TRndTexture;
struct TRndSampler
{
	TRndTexture* m_pTexture;
	unsigned int m_state[10];
	TRndSampler() : m_pTexture(0)
	{
		for (int i = 0; i < int(sizeof(m_state) / sizeof(m_state[0])); ++i)
			m_state[i] = unsigned(-1);
	}
};

struct IDirect3DVertexDeclaration9;
struct TRndVShader;
struct TRndPShader;
struct TRndXBoxCopyStates
{
	TRndSampler m_samplerStates;
	TRndSamplerState m_stateName[10];
	IDirect3DVertexDeclaration9* m_pVtxDecl;
	TRndVShader* m_pVShader;
	TRndPShader* m_pPShader;
	unsigned int m_prevFrameBufferFlags;
	TRndXBoxCopyStates();
};
inline TRndXBoxCopyStates::TRndXBoxCopyStates() // FUNCTION: SHH 0x11160dc0
	: m_pVtxDecl(0), m_pVShader(0), m_pPShader(0), m_prevFrameBufferFlags(0)
{
	m_stateName[0] = RND_SMP_ADDRESSU;
	m_stateName[1] = RND_SMP_ADDRESSV;
	m_stateName[2] = RND_SMP_ADDRESSW;
	m_stateName[3] = RND_SMP_BORDERCOLOR;
	m_stateName[4] = RND_SMP_MAGFILTER;
	m_stateName[5] = RND_SMP_MINFILTER;
	m_stateName[6] = RND_SMP_MIPFILTER;
	m_stateName[7] = RND_SMP_MIPLODBIAS;
	m_stateName[8] = RND_SMP_MAXMIPLEVEL;
	m_stateName[9] = RND_SMP_MAXANISOTROPY;
}

struct IDirect3DDevice9;
struct TRndGammaRamp;
// The driver's copy of the Direct3D device state: shaders, samplers, frame buffer, viewport and clip planes.
struct TRndPlatformDriver
{
	friend struct TRndDriver; friend struct TRndCameraState;
	friend struct TRndDeviceManager;
protected:
	static IDirect3DVertexDeclaration9* m_pVtxDecl;
	static TRndVShader* m_pVShader;
	static TRndPShader* m_pPShader;
	static unsigned int m_depthEnableMask;
	static unsigned int m_colourEnableMask;
	static TRndFrameBuffer m_frameBuffer;
	static unsigned int m_frameBufferFlags;
	static unsigned int m_frameBufferWriteable;
	static IDirect3DDevice9* m_pDriverStack[4];
	static unsigned int m_curDriver;
	static unsigned int m_sceneDepth;
	static bool m_bAllowAntiAliasing;
	static unsigned int m_queryIndex;
	static unsigned int m_clipPlaneFlags;
	static TRndGammaRamp m_lastGammaRamp;
	static bool m_gammaRampChanged; static bool m_invertCulling;
	static TRndSampler m_samplers[20];
	static TRndXBoxCopyStates m_copyStates;
	static _D3DVIEWPORT9 m_currentViewport;
	static tagRECT m_currentScissor;
	static void CheckRenderTargetsAgainstTextures();
public:
	static void ResetQueryCount() { m_queryIndex = 0; }
};

enum
{
	RND_MAX_TEXTURE_SAMPLERS = 20,
	RND_MAX_FRAMEBUFFER_TARGETS = 5, RND_MAX_QUERIES = 64
};

#endif
