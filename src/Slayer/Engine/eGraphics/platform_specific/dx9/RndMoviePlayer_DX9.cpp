// path: Slayer\Engine\eGraphics\platform_specific\DX9\RndMoviePlayer_DX9.cpp
#include "../../MoviePlayer/RndMoviePlayer.h"
#include "../../material/RndTexture.h"
#include <d3d9.h>

// STUB: SHH 0x111748f0 // Recover the decode and render texture allocation paths.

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

// STUB: SHH 0x11175280 // Recover the BINK dirty-rectangle fields and the PC texture update path.
