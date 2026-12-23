// path: Slayer\Engine\eGraphics\platform_specific\DX9\RndMoviePlayer_DX9.cpp
#include "RenderAPI.h"
#include "../../MoviePlayer/RndMoviePlayer.h"
#include "../../material/RndTexture.h"
#include "../../material/RndDynamicTexture.h"
#include "RndDriver_DX9.hpp"
#include "StdAssert.h"
#include "StdMemory.h"
#include <d3d9.h>
enum
{
	RND_MOVIE_BINK_DECODE_USAGE = 0x000C0009,
	RND_MOVIE_BINK_RENDER_USAGE = 0x00000409
};
// Creates the movie's textures: two sets that Bink decodes into and one for drawing, with alpha if present.
void TRndMoviePlayerPlatformSpecificData::AllocateTexturesForBink() // FUNCTION: SHH 0x111748f0
{
	unsigned int yaBufferWidth = m_BinkBuffers.YABufferWidth;
	unsigned int yaBufferHeight = m_BinkBuffers.YABufferHeight;
	unsigned int cRcBWidth = m_BinkBuffers.cRcBBufferWidth;
	unsigned int cRcBHeight = m_BinkBuffers.cRcBBufferHeight;




	for (unsigned int i = 0; i < 2; ++i)
	{
		ASSERT( m_BinkBuffers.Frames[ i ].YPlane.Allocate != FALSE );
		ASSERT( m_BinkBuffers.Frames[ i ].cRPlane.Allocate != FALSE );
		ASSERT( m_BinkBuffers.Frames[ i ].cBPlane.Allocate != FALSE );

		m_bHasAlpha = (m_BinkBuffers.Frames[i].APlane.Allocate == 1);

		m_PtrMovieFrame[i][0] = new TRndTexture;
		m_PtrMovieFrame[i][0]->Allocate("_YTex_", static_cast<unsigned short>(yaBufferWidth), static_cast<unsigned short>(yaBufferHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_MOVIE_BINK_DECODE_USAGE, 1);

		m_PtrMovieFrame[i][1] = new TRndTexture;
		m_PtrMovieFrame[i][1]->Allocate("_cRTex_", static_cast<unsigned short>(cRcBWidth), static_cast<unsigned short>(cRcBHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_MOVIE_BINK_DECODE_USAGE, 1);

		m_PtrMovieFrame[i][2] = new TRndTexture;
		m_PtrMovieFrame[i][2]->Allocate("_cBTex_", static_cast<unsigned short>(cRcBWidth), static_cast<unsigned short>(cRcBHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_MOVIE_BINK_DECODE_USAGE, 1);

		if (m_bHasAlpha)
		{
			m_PtrMovieFrame[i][3] = new TRndTexture;
			m_PtrMovieFrame[i][3]->Allocate("_alpTex_", static_cast<unsigned short>(yaBufferWidth), static_cast<unsigned short>(yaBufferHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_MOVIE_BINK_DECODE_USAGE, 1);
		}

		IDirect3DTexture9* pTexture = 0;
		D3DLOCKED_RECT sourceRect;

		pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][0]->m_platformSpecific.m_pDX9Handle[0]);
		pTexture->LockRect(0, &sourceRect, 0, D3DLOCK_READONLY);
		m_BinkBuffers.Frames[i].YPlane.BufferPitch = sourceRect.Pitch;
		m_BinkBuffers.Frames[i].YPlane.Buffer = sourceRect.pBits;
		pTexture->UnlockRect(0);

		pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][1]->m_platformSpecific.m_pDX9Handle[0]);
		pTexture->LockRect(0, &sourceRect, 0, D3DLOCK_READONLY);
		m_BinkBuffers.Frames[i].cRPlane.BufferPitch = sourceRect.Pitch;
		m_BinkBuffers.Frames[i].cRPlane.Buffer = sourceRect.pBits;
		pTexture->UnlockRect(0);

		pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][2]->m_platformSpecific.m_pDX9Handle[0]);
		pTexture->LockRect(0, &sourceRect, 0, D3DLOCK_READONLY);
		m_BinkBuffers.Frames[i].cBPlane.BufferPitch = sourceRect.Pitch;
		m_BinkBuffers.Frames[i].cBPlane.Buffer = sourceRect.pBits;
		pTexture->UnlockRect(0);

		if (m_bHasAlpha)
		{
			pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][3]->m_platformSpecific.m_pDX9Handle[0]);
			pTexture->LockRect(0, &sourceRect, 0, D3DLOCK_READONLY);
			m_BinkBuffers.Frames[i].APlane.BufferPitch = sourceRect.Pitch;
			m_BinkBuffers.Frames[i].APlane.Buffer = sourceRect.pBits;
			pTexture->UnlockRect(0);
		}
	}

	m_pDecodeTextures[0] = new TRndTexture;
	m_pDecodeTextures[0]->Allocate("_YTex_", static_cast<unsigned short>(yaBufferWidth), static_cast<unsigned short>(yaBufferHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_MOVIE_BINK_RENDER_USAGE, 1);

	m_pDecodeTextures[1] = new TRndTexture;
	m_pDecodeTextures[1]->Allocate("_cRTex_", static_cast<unsigned short>(cRcBWidth), static_cast<unsigned short>(cRcBHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_MOVIE_BINK_RENDER_USAGE, 1);

	m_pDecodeTextures[2] = new TRndTexture;
	m_pDecodeTextures[2]->Allocate("_cBTex_", static_cast<unsigned short>(cRcBWidth), static_cast<unsigned short>(cRcBHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_MOVIE_BINK_RENDER_USAGE, 1);

	if (m_bHasAlpha)
	{
		m_pDecodeTextures[3] = new TRndTexture;
		m_pDecodeTextures[3]->Allocate("_alpTex_", static_cast<unsigned short>(yaBufferWidth), static_cast<unsigned short>(yaBufferHeight), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_8BIT_INTEGER, RND_MOVIE_BINK_RENDER_USAGE, 1);
	}
}
// Locks both sets of decode textures and gives Bink their addresses, so that it can decode a frame.
void TRndMoviePlayerPlatformSpecificData::LockTexturesForBink() // FUNCTION: SHH 0x11175020
{
	IDirect3DTexture9* pTexture = 0;
	D3DLOCKED_RECT lockedRect;
	for (unsigned int i = 0; i < sizeof(m_PtrMovieFrame) / sizeof(m_PtrMovieFrame[0]); ++i)
	{
		pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][0]->m_platformSpecific.m_pDX9Handle[0]);
		pTexture->LockRect(0, &lockedRect, 0, D3DLOCK_READONLY);
		m_BinkBuffers.Frames[i].YPlane.BufferPitch = lockedRect.Pitch;
		m_BinkBuffers.Frames[i].YPlane.Buffer = lockedRect.pBits;
		pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][1]->m_platformSpecific.m_pDX9Handle[0]);
		pTexture->LockRect(0, &lockedRect, 0, D3DLOCK_READONLY);
		m_BinkBuffers.Frames[i].cRPlane.BufferPitch = lockedRect.Pitch;
		m_BinkBuffers.Frames[i].cRPlane.Buffer = lockedRect.pBits;
		pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][2]->m_platformSpecific.m_pDX9Handle[0]);
		pTexture->LockRect(0, &lockedRect, 0, D3DLOCK_READONLY);
		m_BinkBuffers.Frames[i].cBPlane.BufferPitch = lockedRect.Pitch;
		m_BinkBuffers.Frames[i].cBPlane.Buffer = lockedRect.pBits;
		if (m_bHasAlpha)
		{
			pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][3]->m_platformSpecific.m_pDX9Handle[0]);
			pTexture->LockRect(0, &lockedRect, 0, D3DLOCK_READONLY);
			m_BinkBuffers.Frames[i].APlane.BufferPitch = lockedRect.Pitch;
			m_BinkBuffers.Frames[i].APlane.Buffer = lockedRect.pBits;
		}
	}
}
// Unlocks the decode textures after Bink has written a frame into them.
void TRndMoviePlayerPlatformSpecificData::UnlockTexturesForBink() // FUNCTION: SHH 0x111751a0
{
	IDirect3DTexture9* pTexture = 0;
	for (unsigned int i = 0; i < sizeof(m_PtrMovieFrame) / sizeof(m_PtrMovieFrame[0]); ++i)
	{
		pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][0]->m_platformSpecific.m_pDX9Handle[0]);
		pTexture->UnlockRect(0);
		pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][1]->m_platformSpecific.m_pDX9Handle[0]);
		pTexture->UnlockRect(0);
		pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][2]->m_platformSpecific.m_pDX9Handle[0]);
		pTexture->UnlockRect(0);
		if (m_bHasAlpha)
		{
			pTexture = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[i][3]->m_platformSpecific.m_pDX9Handle[0]);
			pTexture->UnlockRect(0);
		}
	}
}
// Copies the parts of the picture that changed in the last decoded frame to the textures used for drawing.
void TRndMoviePlayerPlatformSpecificData::CopyDecompressedFrameToRenderableFrame() // FUNCTION: SHH 0x11175280
{
	int numRects = BinkGetRects(m_BinkHandle, 0);
	if (numRects > 0)
	{
		unsigned int nFrameIndex = GetFinishedFrameID();
		IDirect3DTexture9* pYFrame = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[nFrameIndex][0]->m_platformSpecific.m_pDX9Handle[0]);
		IDirect3DTexture9* pDecodedCr = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[nFrameIndex][1]->m_platformSpecific.m_pDX9Handle[0]);
		IDirect3DTexture9* pCbSource = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[nFrameIndex][2]->m_platformSpecific.m_pDX9Handle[0]);
		IDirect3DTexture9* pASrc = 0;
		IDirect3DTexture9* pDstY = static_cast<IDirect3DTexture9*>(m_pDecodeTextures[0]->m_platformSpecific.m_pDX9Handle[0]);
		IDirect3DTexture9* pDstCr = static_cast<IDirect3DTexture9*>(m_pDecodeTextures[1]->m_platformSpecific.m_pDX9Handle[0]);
		IDirect3DTexture9* pDstCb = static_cast<IDirect3DTexture9*>(m_pDecodeTextures[2]->m_platformSpecific.m_pDX9Handle[0]);
		IDirect3DTexture9* pATexDst = 0;

		if (m_bHasAlpha)
		{
			pASrc = static_cast<IDirect3DTexture9*>(m_PtrMovieFrame[nFrameIndex][3]->m_platformSpecific.m_pDX9Handle[0]);
			pATexDst = static_cast<IDirect3DTexture9*>(m_pDecodeTextures[3]->m_platformSpecific.m_pDX9Handle[0]);
		}

		for (unsigned int i = 0; i < static_cast<unsigned int>(numRects); ++i)
		{
			BINKRECT* pBinkRect = &m_BinkHandle->FrameRects[i];
			RECT rect;
			rect.left = pBinkRect->Left;
			rect.top = pBinkRect->Top;
			rect.right = rect.left + pBinkRect->Width;
			rect.bottom = rect.top + pBinkRect->Height;

			pYFrame->AddDirtyRect(&rect);
			if (m_bHasAlpha)
				pASrc->AddDirtyRect(&rect);

			rect.left >>= 1;
			rect.top >>= 1;
			rect.right >>= 1;
			rect.bottom >>= 1;

			pDecodedCr->AddDirtyRect(&rect);
			pCbSource->AddDirtyRect(&rect);
		}

		gpD3DDevice->UpdateTexture(pYFrame, pDstY);
		gpD3DDevice->UpdateTexture(pDecodedCr, pDstCr);
		gpD3DDevice->UpdateTexture(pCbSource, pDstCb);
		if (m_bHasAlpha)
			gpD3DDevice->UpdateTexture(pASrc, pATexDst);
	}
}
