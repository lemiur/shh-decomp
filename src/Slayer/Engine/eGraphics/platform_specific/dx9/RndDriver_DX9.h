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
public:
	static TRndMode GetRenderMode() { return m_currentRenderMode; }
	static void SetVertexShader(TRndVShader* pShader);
	static void SetPixelShader(TRndPShader* pShader);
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

#endif
