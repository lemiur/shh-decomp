#ifndef RNDDRIVER_DX9_H
#define RNDDRIVER_DX9_H

#include "../../RndMode.h"

struct TRndVShader;
struct TRndPShader;
struct TRndTexture;

// Static shader interface used by materials.
struct TRndDriver
{
private:
	static TRndMode m_currentRenderMode;
	static void ResetPlatform();
	static void InitPlatform();
	static void EndScene();
	static bool m_bRenderingScene;
	friend struct TRndCameraState;
public:
	static void ShutDown();
	static TRndMode GetRenderMode() { return m_currentRenderMode; }
	static void SetVertexShader(TRndVShader* pShader);
	static void SetPixelShader(TRndPShader* pShader);
	static void DisableTexture(unsigned int stage);
	static void DepthTest_Push();
	static void DepthTest_Set(unsigned int enable, unsigned int compare);
	static void DepthTest_Pop();
	static void RenderStates_PopAll();
	static bool GetFrameBufferDimension(unsigned int& width, unsigned int& height);
	static void SetPixelShaderConstant(unsigned int registerID, const float* pConstantData, int offset, int count, int elementSize);
	static void SetVertexShaderConstant(unsigned int registerID, const float* pConstantData, int offset, int count, int elementSize);
	static void SetPixelShaderVPOSToUVScaleConstant(unsigned int registerID, unsigned int bufferHeight,
		unsigned int windowWidth, unsigned int windowHeight);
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

struct TRndFrameBuffer
{
	friend struct TRndPlatformDriver;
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
	TRndFrameBuffer();
	TRndFrameBuffer(TRndTexture* pTexture, const bool bUseBoundDepth);
};


































































































































inline TRndFrameBuffer::TRndFrameBuffer(TRndTexture* pTexture, const bool bUseBoundDepth) // STUB: SHH 0x11076410 // Execute needs Standard TSList before it can instantiate this inline helper.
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

struct TRndPlatformDriver
{
	friend struct TRndDriver;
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
	static bool m_gammaRampChanged;
	static TRndSampler m_samplers[20];
	static TRndXBoxCopyStates m_copyStates;
	static void CheckRenderTargetsAgainstTextures();
};

enum
{
	RND_MAX_TEXTURE_SAMPLERS = 20,
	RND_MAX_FRAMEBUFFER_TARGETS = 5
};

#endif
