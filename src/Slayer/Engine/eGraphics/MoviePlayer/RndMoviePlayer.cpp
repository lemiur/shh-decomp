#include "RenderAPI.h"
#include "RndMoviePlayer.h"
#include "../material/RndTexture.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "StdAssert.h"
#include "StdList.h"
#include "StdMemory.h"
#include "StdMem_Track.h"
#include "StdTimer.h"
#include <stddef.h>
#include "StdSimple.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdGlobalResource.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../platform_specific/dx9/RndStateStack_DX9.hpp"
#include "../system/RndCameraState.h"
#include "System/RndDisplayManager.h"
#include "../ViewportFX/RndVFXManager.h"
#include "System/RndCameraState.hpp"
enum { PS_MOVIE_ADJUSTMENTS = 104, PS_MOVIE_TINT = 105 };
enum
{
	RND_MOVIEPLAYER_COMMAND_OPEN = 0x1,
	RND_MOVIEPLAYER_COMMAND_CLOSE = 0x2,
	RND_MOVIEPLAYER_COMMAND_PLAY = 0x4,
	RND_MOVIEPLAYER_COMMAND_PAUSE = 0x8,
	RND_MOVIEPLAYER_COMMAND_SEEK = 0x10,
	RND_MOVIEPLAYER_COMMAND_COMPOSITE = 0x20,
	RND_MOVIEPLAYER_COMMAND_SETVOLUME = 0x40
};
enum
{
	RND_PLATFORMMOVIE_STATUS_CLOSED = 0x1,
	RND_PLATFORMMOVIE_STATUS_OPEN = 0x2, RND_PLATFORMMOVIEPLAYER_STATUS_OPENED = 0x2,
	RND_PLATFORMMOVIE_STATUS_PLAYING = 0x8,
	RND_PLATFORMMOVIE_STATUS_PAUSED = 0x10,
	RND_PLATFORMMOVIE_STATUS_DONE = 0x20,
	RND_PLATFORMMOVIE_STATUS_FRAME_READY = 0x40,
	RND_PLATFORMMOVIE_STATUS_FRAME_DECODED = 0x80,
	RND_BINKSOUNDTRACK_NUMTRACKS = 6
};
inline TRndMoviePlayerTextureFrame::TRndMoviePlayerTextureFrame()
{
	for (unsigned int i = 0; i < 4; ++i)
		RenderedFrame[i] = 0;
}

TRndPShader* TRndMoviePlayer::m_pPxlShader_RenderCompositeMovieFrame;
TRndPShader* TRndMoviePlayer::m_pPxlShader_RenderCompositeMovieFrameNoAlpha = 0;
TSList<TRndMoviePlayer*>* TRndMoviePlayer::m_pMoviePlayerList = 0;
TSList<TRndMoviePlayerPlatformSpecificData*>* TRndMoviePlayer::m_pPlatformSpecficDataList = 0;
TSList<TRndTexture*>* TRndMoviePlayer::m_pTexturesToBeDeletedList = 0;
bool TRndMoviePlayer::m_bAllIOIsSuspended = false;










// Starts with no movie, marked as closed. Open creates the Bink handle and the textures.
TRndMoviePlayerPlatformSpecificData::TRndMoviePlayerPlatformSpecificData() // FUNCTION: SHH 0x111757c0
{
	m_bHasAlpha = false;
	m_BinkHandle = NULL;
	for (unsigned int i = 0; i < 4; ++i)
	{
		m_PtrMovieFrame[0][i] = NULL;
		m_PtrMovieFrame[1][i] = NULL;
	}
	m_Status = 0;
	m_ReferenceCount = 0;
	m_pParent = NULL;

	for (unsigned int i = 0; i < 4; ++i)
		m_pDecodeTextures[i] = NULL;

	m_Status |= RND_PLATFORMMOVIE_STATUS_CLOSED;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_OPEN;
}








// Closes the movie and frees its textures.
TRndMoviePlayerPlatformSpecificData::~TRndMoviePlayerPlatformSpecificData() // FUNCTION: SHH 0x111758a0
{
	Close();
}

// Opens a Bink movie from a file, or from memory when bOpenFromMemoryFile is set, and allocates its textures.
// Reading ahead starts out suspended, and the first frame is ready to be decoded.
void TRndMoviePlayerPlatformSpecificData::Open(const char* pFilename, bool bSoundEnabled, bool bOpenFromMemoryFile) // FUNCTION: SHH 0x111758c0 // MATCH-PENDING: R17, one code-free statement (line 242) at X360 _d lines 169-224 (no code there; owner ruling 2026-12-11)
{





	ASSERT(m_BinkHandle == NULL);


	ASSERT(! ( m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ));

	if (bSoundEnabled)
	{
		unsigned int trackIDs[RND_BINKSOUNDTRACK_NUMTRACKS] = { 0, 1, 2, 3, 4, 5 };













		int retVal = BinkSetSoundSystem(BinkOpenDirectSound, 0);
		ASSERT(retVal != 0);
	}
	else
	{
		BinkSetSoundTrack(0, NULL);
	}

	unsigned int flags = 0x104400;
	if (bOpenFromMemoryFile)
		m_BinkHandle = BinkOpen(pFilename, flags | BINKFROMMEMORY);
	else
		m_BinkHandle = BinkOpen(pFilename, flags);

























	ASSERTMSG(m_BinkHandle != NULL, "Unable to open movie!");











































































	if (0) {}


	BinkGetFrameBuffersInfo(m_BinkHandle, &m_BinkBuffers);
	ASSERT(m_BinkBuffers.TotalFrames == 2);
	AllocateTexturesForBink();
	BinkRegisterFrameBuffers(m_BinkHandle, &m_BinkBuffers);
	BinkControlBackgroundIO(m_BinkHandle, BINKBGIOSUSPEND);
	m_Status |= RND_PLATFORMMOVIE_STATUS_OPEN;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_CLOSED;
	m_Status |= RND_PLATFORMMOVIE_STATUS_FRAME_READY; m_Status &= ~RND_PLATFORMMOVIE_STATUS_DONE; }

// Reads a movie's size, frame count and frame rate by opening it silently and closing it again. The frame rate
// is rounded down to a whole number.
void TRndMoviePlayerPlatformSpecificData::OpenPreview(const char* pFilename, unsigned int& width, unsigned int& height, unsigned int& numFrames, float& frameRate, bool bOpenFromMemoryFile) // FUNCTION: SHH 0x11175b40
{
	BinkSetSoundTrack(0, NULL);
	enum { RND_BINK_PREVIEW_FLAGS = 0x08204400 };
	const unsigned int flags = RND_BINK_PREVIEW_FLAGS;
	BINK* binkHandle;
	if (bOpenFromMemoryFile)
		binkHandle = BinkOpen(pFilename, flags | BINKFROMMEMORY);
	else
		binkHandle = BinkOpen(pFilename, flags);




































	ASSERTMSG(binkHandle != NULL, "Bink was unable to load movie! Make sure the movie you're trying to load exists on disk!");
	if (binkHandle)
	{
		width = binkHandle->Width;
		height = binkHandle->Height;
		numFrames = binkHandle->Frames;
		frameRate = static_cast<float>(binkHandle->FrameRate / binkHandle->FrameRateDiv);
		BinkClose(binkHandle);
	}






}


// Returns which of Bink's two frame buffers holds the frame that was decoded last.
unsigned int TRndMoviePlayerPlatformSpecificData::GetFinishedFrameID() // FUNCTION: SHH 0x11175c70
{
	return m_BinkBuffers.FrameNum;
}


// Starts or resumes playback; does nothing if the movie is already playing.
void TRndMoviePlayerPlatformSpecificData::Play() // FUNCTION: SHH 0x11175c90
{
	if (!(m_Status & RND_PLATFORMMOVIE_STATUS_PLAYING))
		BinkPause(m_BinkHandle, 0);

	m_Status |= RND_PLATFORMMOVIE_STATUS_PLAYING;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_PAUSED;


}


// Pauses playback; does nothing if the movie is already paused.
void TRndMoviePlayerPlatformSpecificData::Pause() // FUNCTION: SHH 0x11175cf0
{
	if (!(m_Status & RND_PLATFORMMOVIE_STATUS_PAUSED))
		BinkPause(m_BinkHandle, 1);

	m_Status |= RND_PLATFORMMOVIE_STATUS_PAUSED;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_PLAYING;


}


// Jumps to a frame, counted from 0. A finished movie can then be played again.
void TRndMoviePlayerPlatformSpecificData::Seek(unsigned int frameNum) // FUNCTION: SHH 0x11175d50
{
	BinkGoto(m_BinkHandle, frameNum + 1, 0);

	m_Status &= ~RND_PLATFORMMOVIE_STATUS_DONE;




}
// Sets the volume of one sound track; 1 is full volume.
void TRndMoviePlayerPlatformSpecificData::SetVolume(unsigned int track, float volume) // FUNCTION: SHH 0x11175d90
{


















	ASSERT(track <= RND_BINKSOUNDTRACK_NUMTRACKS);



	const unsigned int fullVolume = 32768;
	unsigned int scaledVolume = static_cast<unsigned int>(volume * fullVolume);
	BinkSetVolume(m_BinkHandle, track, scaledVolume);
}

// Logs the playback statistics, closes the movie and frees its textures. The status becomes closed and done.
void TRndMoviePlayerPlatformSpecificData::Close() // FUNCTION: SHH 0x11175e10
{

	PrintUsageInformation();
	if (m_BinkHandle)
	{
		BinkClose(m_BinkHandle);
		m_BinkHandle = NULL;
	}

	for (unsigned int i = 0; i < 2; ++i)
	{
		for (unsigned int j = 0; j < 4; ++j)
		{
			if (m_PtrMovieFrame[i][j])
			{
				delete m_PtrMovieFrame[i][j];
				m_PtrMovieFrame[i][j] = NULL;
			}
		}
	}

	for (unsigned int i = 0; i < 4; ++i)
	{
		if (m_pDecodeTextures[i])
		{
			delete m_pDecodeTextures[i];
			m_pDecodeTextures[i] = NULL;
		}
	}

	m_Status = 0;
	m_Status |= RND_PLATFORMMOVIE_STATUS_CLOSED;
	m_Status &= ~RND_PLATFORMMOVIE_STATUS_OPEN;
	m_Status |= RND_PLATFORMMOVIE_STATUS_DONE;













}
void TRndMoviePlayerPlatformSpecificData::DecodeNextFrame() // FUNCTION: SHH 0x11175fb0
{







	TTimerManager::PushTimer(__FILE__, __LINE__, "MovieDecodeNextFrame");

	if (m_BinkHandle->FrameNum == m_BinkHandle->Frames)
	{
		m_Status |= RND_PLATFORMMOVIE_STATUS_DONE;
		m_Status &= ~RND_PLATFORMMOVIE_STATUS_PLAYING;
		m_Status &= ~RND_PLATFORMMOVIE_STATUS_PAUSED;
	}
	else if (!(m_Status & RND_PLATFORMMOVIE_STATUS_DONE))
	{
		if (!BinkWait(m_BinkHandle))
			m_Status |= RND_PLATFORMMOVIE_STATUS_FRAME_READY;

		if (m_Status & RND_PLATFORMMOVIE_STATUS_FRAME_READY)
		{
			LockTexturesForBink();
			BinkDoFrame(m_BinkHandle);
			while (BinkShouldSkip(m_BinkHandle))
			{
				if (m_BinkHandle->FrameNum != m_BinkHandle->Frames)
				{
					BinkNextFrame(m_BinkHandle);
					BinkDoFrame(m_BinkHandle);
				}
				else
					break;
			}

			UnlockTexturesForBink();
			CopyDecompressedFrameToRenderableFrame();
			if (m_BinkHandle->FrameNum != m_BinkHandle->Frames)
				BinkNextFrame(m_BinkHandle);

			m_Status &= ~RND_PLATFORMMOVIE_STATUS_FRAME_READY;
			m_Status |= RND_PLATFORMMOVIE_STATUS_FRAME_DECODED;
		}
	}
































	TTimerManager::PopTimer(__FILE__, __LINE__);
}




// Writes Bink's playback statistics to the log: size, frame rates, skipped frames, read and decode times, and
// memory use.
void TRndMoviePlayerPlatformSpecificData::PrintUsageInformation() // FUNCTION: SHH 0x11176140
{
	BINKSUMMARY summary;
	BinkGetSummary(m_BinkHandle, &summary);

	Log("Bink playback summary:");
	Log(TErrorString("Width:\t%u", summary.Width));
	Log(TErrorString("Height:\t%u", summary.Height));
	Log(TErrorString("TotalTime:\t%u", summary.TotalTime));
	Log(TErrorString("FileFrameRate:\t%u", summary.FileFrameRate));
	Log(TErrorString("FrameRate:\t%u", summary.FrameRate));
	Log(TErrorString("FrameRateDiv:\t%u", summary.FrameRateDiv));
	Log(TErrorString("TotalOpenTime:\t%u", summary.TotalOpenTime));
	Log(TErrorString("TotalFrames:\t%u", summary.TotalFrames));
	Log(TErrorString("TotalPlayedFrames:\t%u", summary.TotalPlayedFrames));
	Log(TErrorString("SkippedFrames:\t%u", summary.SkippedFrames));
	Log(TErrorString("SkippedBlits:\t%u", summary.SkippedBlits));
	Log(TErrorString("SoundSkips:\t%u", summary.SoundSkips));
	Log(TErrorString("TotalBlitTime:\t%u", summary.TotalBlitTime));
	Log(TErrorString("TotalReadTime:\t%u", summary.TotalReadTime));
	Log(TErrorString("TotalVideoDecompTime:\t%u", summary.TotalVideoDecompTime));
	Log(TErrorString("TotalIdleReadTime:\t%u", summary.TotalIdleReadTime));
	Log(TErrorString("TotalBackReadTime:\t%u", summary.TotalBackReadTime));
	Log(TErrorString("TotalReadSpeed:\t%u", summary.TotalReadSpeed));
	Log(TErrorString("SlowestFrameTime:\t%u", summary.SlowestFrameTime));
	Log(TErrorString("Slowest2FrameTime:\t%u", summary.Slowest2FrameTime));
	Log(TErrorString("SlowestFrameNum:\t%u", summary.SlowestFrameNum));
	Log(TErrorString("Slowest2FrameNum:\t%u", summary.Slowest2FrameNum));
	Log(TErrorString("AverageDataRate:\t%u", summary.AverageDataRate));
	Log(TErrorString("AverageFrameSize:\t%u", summary.AverageFrameSize));
	Log(TErrorString("HighestMemAmount:\t%u", summary.HighestMemAmount));
	Log(TErrorString("TotalIOMemory:\t%u", summary.TotalIOMemory));
	Log(TErrorString("HighestIOUsed:\t%u", summary.HighestIOUsed));
	Log(TErrorString("Highest1SecRate:\t%u", summary.Highest1SecRate));
	Log(TErrorString("Highest1SecFrame:\t%u", summary.Highest1SecFrame));
	Log("");


}


// Returns the width of the movie in pixels. The movie must be open.
unsigned int TRndMoviePlayerPlatformSpecificData::GetWidth() const // FUNCTION: SHH 0x11176b80
{
	return m_BinkHandle->Width;
}


// Returns the height of the movie in pixels. The movie must be open.
unsigned int TRndMoviePlayerPlatformSpecificData::GetHeight() const // FUNCTION: SHH 0x11176ba0
{
	return m_BinkHandle->Height;
}


// Returns the number of frames in the movie, which must be open.
unsigned int TRndMoviePlayerPlatformSpecificData::GetNumFrames() const // FUNCTION: SHH 0x11176bc0
{
	return m_BinkHandle->Frames;
}


// Returns the frames per second, rounded down to a whole number because the division is done on integers.
float TRndMoviePlayerPlatformSpecificData::GetFrameRate() const // FUNCTION: SHH 0x11176be0
{
	return static_cast<float>(m_BinkHandle->FrameRate / m_BinkHandle->FrameRateDiv);
}


// Returns the number of the current frame. Bink counts from 1, so the last frame equals GetNumFrames.
unsigned int TRndMoviePlayerPlatformSpecificData::GetCurrentFrameNumber() const // FUNCTION: SHH 0x11176c10
{
	return m_BinkHandle->FrameNum;
}





// Decodes the next frame of every movie that is playing. Each movie decides by its own clock whether a new
// frame is due.
void TRndMoviePlayer::DecodeNextFrame() // FUNCTION: SHH 0x11176c30
{
	if (m_pPlatformSpecficDataList)
	{
		for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
		     it != m_pPlatformSpecficDataList->end(); ++it)
		{
			TRndMoviePlayerPlatformSpecificData* pData = *it;
			if (pData->m_Status & RND_PLATFORMMOVIE_STATUS_PLAYING)
				pData->DecodeNextFrame();
		}
	}



}

// Finds the full path of a movie file by its resource name.
static void GetMovieFilePath(const char* pMovieFilename, TString& outPath) // FUNCTION: SHH 0x11177690 static GetMovieFilePath
{
	TFileName absoluteFileName;
	IStandard->base.pIF->Res()->QueryPath(pMovieFilename, RESOURCETYPE_BINK_MOVIE, absoluteFileName);















	outPath = absoluteFileName.GetFullFilePath();


}

// Carries out the open, close, play, pause, seek and volume requests that the movie players have collected,
// restarts looping movies, and hands each player its latest decoded frame.
void TRndMoviePlayer::SynchronizeAndUpdateMovies() // FUNCTION: SHH 0x11176cb0
{	TTimerManager::PushTimer(__FILE__, __LINE__, "SynchronizeAndUpdateMovies");









	for (TSList<TRndMoviePlayer*>::iterator iter = m_pMoviePlayerList->begin(); iter != m_pMoviePlayerList->end(); ++iter)
	{

		TRndMoviePlayer* pMoviePlayer = *iter;


		TRndMoviePlayerPlatformSpecificData* pPlatformSpecificData = pMoviePlayer->m_pPlatformSpecficData;
		ASSERT(pPlatformSpecificData != NULL);


		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_OPEN)
		{

			ASSERT( ! ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );

			if (pMoviePlayer->m_bOpenFromMemory)

				pPlatformSpecificData->Open((const char*)pMoviePlayer->m_pMemoryFile, pMoviePlayer->IsSoundEnabled(), true);

			else
			{


				TString moviePath;
				GetMovieFilePath(pMoviePlayer->m_movieFilename, moviePath);
				pPlatformSpecificData->Open(*moviePath, pMoviePlayer->IsSoundEnabled(), false);
			}



			pPlatformSpecificData->DecodeNextFrame();


			pMoviePlayer->m_movieWidth = pPlatformSpecificData->GetWidth();
			pMoviePlayer->m_movieHeight = pPlatformSpecificData->GetHeight();
			pMoviePlayer->m_movieNumFrames = pPlatformSpecificData->GetNumFrames();
			pMoviePlayer->m_movieFramerate = pPlatformSpecificData->GetFrameRate();
			pMoviePlayer->m_movieCurrentFrameNum = pPlatformSpecificData->GetCurrentFrameNumber();


			if (pMoviePlayer->m_pFinalCompositeTexture)
			{
				pMoviePlayer->m_pFinalCompositeTexture->Deallocate();
				delete pMoviePlayer->m_pFinalCompositeTexture;
			}


			if (!pMoviePlayer->m_bIsFullScreen)
			{

				pMoviePlayer->m_pFinalCompositeTexture = new TRndTexture;
				pMoviePlayer->m_pFinalCompositeTexture->Allocate("MOV_FRM", pMoviePlayer->m_movieWidth, pMoviePlayer->m_movieHeight, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_COLORBUFFER | RND_TEXTUREUSAGE_DISABLETILING | RND_TEXTUREUSAGE_ALLOC_TEMPORARY, 1);
			}


			ASSERT( ! m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );
			m_pPlatformSpecficDataList->PushBack(pPlatformSpecificData);


			pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_OPEN;
		}

		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_CLOSE)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );


			pPlatformSpecificData->Close();


			ASSERT( m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );
			m_pPlatformSpecficDataList->Remove(pPlatformSpecificData);


			if (pMoviePlayer->m_pFinalCompositeTexture)
			{
				pMoviePlayer->m_pFinalCompositeTexture->Deallocate();
				delete pMoviePlayer->m_pFinalCompositeTexture;
				pMoviePlayer->m_pFinalCompositeTexture = 0;
			}


			pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_CLOSE;
		}

		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_PLAY)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );


			ASSERT( m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );


			pPlatformSpecificData->Play();


			if (pPlatformSpecificData->m_Status & RND_PLATFORMMOVIE_STATUS_DONE)
			{

				if (pMoviePlayer->m_bLoop)
				{
					pPlatformSpecificData->Seek(0);
					pPlatformSpecificData->Play();
				}
				else
				{

					pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_PLAY;
				}
			}


			pMoviePlayer->m_movieCurrentFrameNum = pPlatformSpecificData->GetCurrentFrameNumber();
		}

		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_PAUSE)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );


			ASSERT( m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );


			if (pPlatformSpecificData->m_Status & RND_PLATFORMMOVIE_STATUS_DONE)
			{

				pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_PAUSE;
			}
			else
			{

				pPlatformSpecificData->Pause();
			}
		}


		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_SEEK)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );


			ASSERT( m_pPlatformSpecficDataList->Contains( pPlatformSpecificData ) );


			pPlatformSpecificData->Seek(pMoviePlayer->m_seekToFrameNumber);


			pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_SEEK;
		}


		if (pMoviePlayer->m_playerCommand & RND_MOVIEPLAYER_COMMAND_SETVOLUME)
		{

			ASSERT( ( pPlatformSpecificData->m_Status & RND_PLATFORMMOVIEPLAYER_STATUS_OPENED ) );


			for (unsigned int i = 0; i < 6; i++)
				pPlatformSpecificData->SetVolume(i, pMoviePlayer->m_currentVolume);


			pMoviePlayer->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_SETVOLUME;
		}
	}


	for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator iter = m_pPlatformSpecficDataList->begin(); iter != m_pPlatformSpecficDataList->end(); ++iter)
	{

		TRndMoviePlayerPlatformSpecificData* pPlatformSpecificData = *iter;


		TRndMoviePlayer* pParentMoviePlayer = pPlatformSpecificData->m_pParent;




		for (unsigned int i = 0; i < 4; i++)

			pParentMoviePlayer->m_currentFrame.RenderedFrame[i] = pPlatformSpecificData->m_pDecodeTextures[i];
	}












	for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator iter = m_pPlatformSpecficDataList->begin(); iter != m_pPlatformSpecficDataList->end(); ++iter)
	{

		TRndMoviePlayerPlatformSpecificData* pPlatformSpecificData = *iter;


		TRndMoviePlayer* pParentMoviePlayer = pPlatformSpecificData->m_pParent;


		if (pPlatformSpecificData->m_Status & RND_PLATFORMMOVIE_STATUS_FRAME_DECODED)
		{

			pParentMoviePlayer->m_playerCommand |= RND_MOVIEPLAYER_COMMAND_COMPOSITE;


			pPlatformSpecificData->m_Status &= ~RND_PLATFORMMOVIE_STATUS_FRAME_DECODED;
		}
	}






	TTimerManager::PopTimer(__FILE__, __LINE__);
}

















// Combines a movie's separate colour planes into one output texture, applying the player's tint, brightness,
// contrast and alpha. It uses a simpler shader when the movie has no alpha plane.
void TRndMoviePlayer::RenderFinalCompositeFrame(TRndMoviePlayerTextureFrame& componentFrames, TRndTexture* pOutputCompositeFrame, bool bHasAlpha) // FUNCTION: SHH 0x11177710
{
	float tintBrightnessContrastAlphaAmounts[4];
	float tintColor[4];
	TRndCameraState::PushCurrent(NULL);
	TRndCameraState::BeginContext(0, false);
	for (unsigned int i = 0; i < 4; ++i)
	{
		TRndDriver::SetTexture(i, componentFrames.RenderedFrame[i]);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(i, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(i, RND_SMP_MINFILTER, D3DTEXF_POINT);
	}
	pOutputCompositeFrame->SetDiscardFlag();

	TRndCameraState::SetRenderTarget(pOutputCompositeFrame, true);


	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);

	if (!bHasAlpha)
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrameNoAlpha);
	else
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrame);


	tintBrightnessContrastAlphaAmounts[0] = m_tintAmount;
	tintBrightnessContrastAlphaAmounts[1] = m_brightness;
	tintBrightnessContrastAlphaAmounts[2] = m_contrast;
	tintBrightnessContrastAlphaAmounts[3] = m_alpha;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_ADJUSTMENTS, tintBrightnessContrastAlphaAmounts, 0, 1, 1);


	tintColor[0] = m_tintColor.r;
	tintColor[1] = m_tintColor.g;
	tintColor[2] = m_tintColor.b;
	tintColor[3] = 1.0f;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_TINT, tintColor, 0, 1, 1);

	TRndDriver::DepthTest_Set(false, false);
	TRndDriver::ColorWrite_Set(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
		D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndCameraState::EndContext();

	TRndCameraState::SetRenderTarget(NULL, true);
	TRndCameraState::PopCurrent();








}
void TRndMoviePlayer::RenderAllCompositeFrames() // FUNCTION: SHH 0x111779b0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "RenderAllCompositeFrames");
	for (TSList<TRndMoviePlayer*>::iterator it = m_pMoviePlayerList->begin(); it != m_pMoviePlayerList->end(); ++it)
	{
		TRndMoviePlayer* pMovie = *it;
		if (!pMovie->m_bIsFullScreen && (pMovie->m_playerCommand & RND_MOVIEPLAYER_COMMAND_COMPOSITE))
		{
			pMovie->RenderFinalCompositeFrame(pMovie->m_currentFrame, pMovie->m_pFinalCompositeTexture, pMovie->m_pPlatformSpecficData->m_bHasAlpha);
			pMovie->m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_COMPOSITE;
		}
	}











	TTimerManager::PopTimer(__FILE__, __LINE__);


}

// Draws the current frame of a full-screen movie into the back buffer, with tint and optional blending.
void TRndMoviePlayer::RenderIntoBackBuffer() // FUNCTION: SHH 0x11177a90
{
	ASSERT(m_bIsFullScreen == TRUE);

	TTimerManager::PushTimer(__FILE__, __LINE__, "RenderIntoBackBuffer");

	float tintBrightnessContrastAlphaAmounts[4];
	float tintColor[4];




	TRndTexture* pBackBufferRenderTarget = TRndDisplayManager::GetBackBufferRenderTarget();
	TRndCameraState::PushCurrent(NULL);
	TRndCameraState::BeginContext(0, false);

	TRndCameraState::SetRenderTarget(pBackBufferRenderTarget, true);


	for (unsigned int i = 0; i < 4; ++i)
	{
		TRndDriver::SetTexture(i, m_currentFrame.RenderedFrame[i]);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(i, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(i, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(i, RND_SMP_MINFILTER, D3DTEXF_POINT);
	}

	if (m_enableAlphaBlend)
	{
		TRndDriver::BlendEnable_Set(true);
		TRndDriver::BlendFunc_Set(D3DBLEND_SRCALPHA, D3DBLENDOP_ADD, D3DBLEND_INVSRCALPHA,
			D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);
	}
	else
	{
		TRndDriver::BlendEnable_Set(false);
		TRndDriver::AlphaTestEnable_Set(false);
	}
	TRndDriver::CullMode_Set(D3DCULL_NONE);
	TRndDriver::DepthFunc_Set(D3DCMP_ALWAYS);

	if (!m_pPlatformSpecficData->m_bHasAlpha)
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrameNoAlpha);
	else
		TRndDriver::SetPixelShader(m_pPxlShader_RenderCompositeMovieFrame);


	tintBrightnessContrastAlphaAmounts[0] = m_tintAmount;
	tintBrightnessContrastAlphaAmounts[1] = m_brightness;
	tintBrightnessContrastAlphaAmounts[2] = m_contrast;
	tintBrightnessContrastAlphaAmounts[3] = m_alpha;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_ADJUSTMENTS, tintBrightnessContrastAlphaAmounts, 0, 1, 1);


	tintColor[0] = m_tintColor.r;
	tintColor[1] = m_tintColor.g;
	tintColor[2] = m_tintColor.b;
	tintColor[3] = 1.0f;
	TRndDriver::SetPixelShaderConstant(PS_MOVIE_TINT, tintColor, 0, 1, 1);

	TRndDriver::DepthTest_Set(false, false);
	TRndDriver::ColorWrite_Set(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
		D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
	TRndVFX::DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();
	m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_COMPOSITE;






















	TTimerManager::PopTimer(__FILE__, __LINE__);











}


// Returns how full a movie's read buffer is, in percent; 100 if it has no buffer.
static inline unsigned int BinkPercentageFull(BINK* bink)
{
	BINKREALTIME rt;
	BinkGetRealtime(bink, &rt, 0);
	if (rt.ReadBufferSize == 0)
		return 100;
	else
		return rt.ReadBufferUsed * 100 / rt.ReadBufferSize;
}




// Returns the fill level, in percent, of the emptiest read buffer among all open movies, or 100 if no movie is
// open. A low value means that a movie is about to run out of data.
unsigned int TRndMoviePlayer::GetLowestFilledIOBufferPercentage() // FUNCTION: SHH 0x11177e00
{
	unsigned int lowest = 100;
	for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
	     it != m_pPlatformSpecficDataList->end(); ++it)
	{
		TRndMoviePlayerPlatformSpecificData* pData = *it;
		unsigned int percent = BinkPercentageFull(pData->m_BinkHandle);
		if (percent < lowest)
			lowest = percent;
	}
	return lowest;



}


// Stops or resumes background reading for all open movies and remembers the choice.
void TRndMoviePlayer::SetSuspendAllMovieIO(bool bSuspend) // FUNCTION: SHH 0x11177ec0
{
	unsigned int command = BINKBGIOSUSPEND;
	if (!bSuspend)
		command = BINKBGIORESUME;
	m_bAllIOIsSuspended = bSuspend;
	if (m_pPlatformSpecficDataList)
	{
		for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
		     it != m_pPlatformSpecficDataList->end(); ++it)
		{
			TRndMoviePlayerPlatformSpecificData* pData = *it;
			BinkControlBackgroundIO(pData->m_BinkHandle, command);
		}
	}

}
// Returns true if at least one movie is playing and hasn't reached its end.
bool TRndMoviePlayer::AreThereActiveMoviesPlaying() // FUNCTION: SHH 0x11177f60
{
	bool playing = false;
	if (m_pPlatformSpecficDataList)
	{
		for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
		     it != m_pPlatformSpecficDataList->end(); ++it)
		{
			TRndMoviePlayerPlatformSpecificData* pData = *it;
			if ((pData->m_Status & RND_PLATFORMMOVIE_STATUS_PLAYING) &&
			    !(pData->m_Status & RND_PLATFORMMOVIE_STATUS_DONE))
			{
				playing = true;
				break;
			}
		}
	}
	return playing;
}

// Registers a new player without a movie: not looping and at full volume.
TRndMoviePlayer::TRndMoviePlayer() // FUNCTION: SHH 0x11178000
{
	m_playerCommand = 0;
	m_movieFilename = NULL;
	m_seekToFrameNumber = 0;
	m_pFinalCompositeTexture = NULL;
	m_bLoop = false;
	m_movieWidth = 0;
	m_movieHeight = 0;
	m_movieNumFrames = 0;
	m_movieFramerate = 0.0f;
	m_movieCurrentFrameNum = 0;
	m_pPlatformSpecficData = NULL;
	m_bOpenFromMemory = false;
	m_pMemoryFile = NULL;
	m_currentVolume = 1.0f;
	bDoNotRemoveFromGlobalList = false;

	m_pMoviePlayerList->PushBack(this);
	m_pPlatformSpecficData = new TRndMoviePlayerPlatformSpecificData;
	m_pPlatformSpecficData->m_pParent = this;


}
TRndMoviePlayer::~TRndMoviePlayer() // FUNCTION: SHH 0x11178190
{
	ASSERT(m_pPlatformSpecficDataList->Contains( m_pPlatformSpecficData ));
	m_pPlatformSpecficDataList->Remove(m_pPlatformSpecficData);



	delete m_pPlatformSpecficData;

	if (!bDoNotRemoveFromGlobalList)
		m_pMoviePlayerList->Remove(this);

	if (m_pFinalCompositeTexture)
	{
		m_pTexturesToBeDeletedList->PushBack(m_pFinalCompositeTexture);
		m_pFinalCompositeTexture = NULL;
	}
	if (m_movieFilename)
	{
		delete[] m_movieFilename;
		m_movieFilename = NULL;
	}



}
static void* __stdcall BinkMalloc(unsigned int num_bytes) // FUNCTION: SHH 0x11178430 static BinkMalloc
{
	Mem_PushCategory("Bink", MEMORYGROUP_FIXED_OVERHEAD);
	void* ptr = __Mem_Allocate(num_bytes, 32, __FILE__, __LINE__);
	Mem_PopCategory("Bink");
	return ptr;
}
// Gives memory that Bink allocated back to the engine heap.
static void __stdcall BinkFree(void* ptr) // FUNCTION: SHH 0x11178480 static BinkFree
{
	Mem_Free(ptr);
}


// Creates the global movie lists, loads the movie shaders and makes Bink allocate from the engine heap.
void TRndMoviePlayer::Init() // FUNCTION: SHH 0x11178320
{
	m_pMoviePlayerList = new TSList<TRndMoviePlayer*>;
	m_pPlatformSpecficDataList = new TSList<TRndMoviePlayerPlatformSpecificData*>;
	m_pTexturesToBeDeletedList = new TSList<TRndTexture*>;
	LoadShaders();
	BinkSetMemory(BinkMalloc, BinkFree);





}
void TRndMoviePlayer::LoadShaders() // FUNCTION: SHH 0x111784a0
{
	m_pPxlShader_RenderCompositeMovieFrame = TRndShaderLib::GetPShaderByName("Movie", "PS_RenderCompositeMovieFrame");
	m_pPxlShader_RenderCompositeMovieFrameNoAlpha = TRndShaderLib::GetPShaderByName("Movie", "PS_RenderMovieFrameNoAlpha");

}
// Releases the two pixel shaders that composite movie frames.
void TRndMoviePlayer::UnloadShaders() // FUNCTION: SHH 0x111784e0
{
	if (m_pPxlShader_RenderCompositeMovieFrame)
		TRndShaderLib::ReleasePShader(m_pPxlShader_RenderCompositeMovieFrame);
	if (m_pPxlShader_RenderCompositeMovieFrameNoAlpha)
		TRndShaderLib::ReleasePShader(m_pPxlShader_RenderCompositeMovieFrameNoAlpha);


}
// Closes and deletes every movie, frees the textures that wait for deletion, and releases the shaders.
void TRndMoviePlayer::Shutdown() // FUNCTION: SHH 0x11178520
{
	SetSuspendAllMovieIO(true);
	if (m_pMoviePlayerList)
	{
		for (TSList<TRndMoviePlayer*>::iterator it = m_pMoviePlayerList->begin(); it != m_pMoviePlayerList->end(); ++it)
		{
			TRndMoviePlayer* pMovie = *it;
			pMovie->bDoNotRemoveFromGlobalList = true;
			delete pMovie;
		}
		m_pMoviePlayerList->Clear();
		delete m_pMoviePlayerList;
		m_pMoviePlayerList = NULL;
	}
	if (m_pPlatformSpecficDataList)
	{
		for (TSList<TRndMoviePlayerPlatformSpecificData*>::iterator it = m_pPlatformSpecficDataList->begin();
		     it != m_pPlatformSpecficDataList->end(); ++it)
		{
			TRndMoviePlayerPlatformSpecificData* pData = *it;
			pData->Close();
			delete pData;
		}
		m_pPlatformSpecficDataList->Clear();
		delete m_pPlatformSpecficDataList;
		m_pPlatformSpecficDataList = NULL;
	}
	if (m_pTexturesToBeDeletedList)
	{
		DeleteDeferredTextures();
		m_pTexturesToBeDeletedList->Clear();
		delete m_pTexturesToBeDeletedList;
		m_pTexturesToBeDeletedList = NULL;
	}
	UnloadShaders();






}











// Opens the Start_Loop movie without sound and closes it again without playing it. Asserts if the file can't be
// opened.
void TRndMoviePlayer::BinkDummyOpen() // FUNCTION: SHH 0x111787d0
{
	TString path;
	GetMovieFilePath("Start_Loop", path);
	BinkSetSoundTrack(0, NULL);
	const unsigned int flags = 0x4400;
	BINK* binkHandle = BinkOpen(*path, flags);
	ASSERTMSG(binkHandle != NULL, "Bink was unable to load movie! Make sure the movie you're trying to load exists on disk!");
	BinkClose(binkHandle);
}
void TRndMoviePlayer::FreeGlobals() // FUNCTION: SHH 0x111788d0
{
}
void TRndMoviePlayer::OnMapLoad() // FUNCTION: SHH 0x111788e0
{
}
void TRndMoviePlayer::OnMapUnload() // FUNCTION: SHH 0x111788f0
{
	DeleteDeferredTextures();
}
void TRndMoviePlayer::DeleteDeferredTextures() // FUNCTION: SHH 0x11178900
{
	for (TSList<TRndTexture*>::iterator it = m_pTexturesToBeDeletedList->begin(); it != m_pTexturesToBeDeletedList->end(); ++it)
	{
		TRndTexture* pTexture = *it;
		pTexture->Deallocate();
		delete pTexture;
	}
	m_pTexturesToBeDeletedList->Clear();
}
void TRndMoviePlayer::SetFilenameToOpen(const char* pFilename) // FUNCTION: SHH 0x111789a0
{
	m_bOpenFromMemory = false;
	if (m_movieFilename)
		delete[] m_movieFilename;

	const unsigned int length = StrLen(pFilename) + 1;
	m_movieFilename = new char[length];
	StrCpy(m_movieFilename, pFilename);





}
void TRndMoviePlayer::SetMemoryFileToOpen(const void* pMemoryFile) // FUNCTION: SHH 0x11178a20
{
	m_bOpenFromMemory = true;
	m_pMemoryFile = pMemoryFile;

}
void TRndMoviePlayer::Open() // FUNCTION: SHH 0x11178a40
{
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_OPEN;
}
void TRndMoviePlayer::OpenPreview() // FUNCTION: SHH 0x11178a60
{
	if (m_bOpenFromMemory)
	{
		TRndMoviePlayerPlatformSpecificData::OpenPreview(static_cast<const char*>(m_pMemoryFile),
			m_movieWidth, m_movieHeight, m_movieNumFrames, m_movieFramerate, true);
	}
	else
	{
		TString path;
		GetMovieFilePath(m_movieFilename, path);
		TRndMoviePlayerPlatformSpecificData::OpenPreview(*path, m_movieWidth, m_movieHeight,
			m_movieNumFrames, m_movieFramerate, false);
	}
}
void TRndMoviePlayer::Close() // FUNCTION: SHH 0x11178b30
{
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_CLOSE;
}
void TRndMoviePlayer::Play() // FUNCTION: SHH 0x11178b50
{
	m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_PAUSE;
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_PLAY;
}
void TRndMoviePlayer::Pause() // FUNCTION: SHH 0x11178b80
{
	m_playerCommand &= ~RND_MOVIEPLAYER_COMMAND_PLAY;
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_PAUSE;
}







// Asks for a jump to the given frame, counted from 0. The jump happens at the next movie update.
void TRndMoviePlayer::Seek(unsigned int frameNum) // FUNCTION: SHH 0x11178bb0
{




































	ASSERTMSG(frameNum < GetNumFrames(), "Requested seek frame number exceeds number of frames in the movie!");
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_SEEK;
	m_seekToFrameNumber = frameNum;

}

// Asks for a jump to a time in seconds.
void TRndMoviePlayer::Seek(float time) // FUNCTION: SHH 0x11178c70
{
	unsigned int frameNum = static_cast<unsigned int>(time * GetFrameRate());
	Seek(frameNum);
}


// Chooses whether the movie starts again from the first frame when it ends.
void TRndMoviePlayer::Loop(bool enable) // FUNCTION: SHH 0x11178cc0
{
	m_bLoop = enable;
}


// Returns true from the call to Play until the movie is paused or ends; a looping movie keeps playing.
bool TRndMoviePlayer::IsPlaying() // FUNCTION: SHH 0x11178ce0
{
	return (m_playerCommand & RND_MOVIEPLAYER_COMMAND_PLAY) != 0;
}


// Returns true while the movie is paused before its last frame; at the end it no longer counts as paused.
bool TRndMoviePlayer::IsPaused() // FUNCTION: SHH 0x11178d00
{
	if (m_pPlatformSpecficData)
		return (m_playerCommand & RND_MOVIEPLAYER_COMMAND_PAUSE) && !IsPlaybackDone();
	else
		return false;



}

// Returns true once the last frame is reached, and also before a movie is opened, when both numbers are 0.
bool TRndMoviePlayer::IsPlaybackDone() // FUNCTION: SHH 0x11178d50
{
	return GetCurrentFrameNumber() == GetNumFrames();
}


// Sets the volume of all sound tracks at the next movie update; 1 is full volume.
void TRndMoviePlayer::SetVolumeAllTracks(float volume) // FUNCTION: SHH 0x11178d90
{
	m_playerCommand |= RND_MOVIEPLAYER_COMMAND_SETVOLUME;
	m_currentVolume = volume;
}


// Returns the width of the movie in pixels, or 0 until it has been opened or previewed.
unsigned int TRndMoviePlayer::GetWidth() const // FUNCTION: SHH 0x11178dc0
{
	return m_movieWidth;
}


// Returns the height of the movie in pixels, or 0 until it has been opened or previewed.
unsigned int TRndMoviePlayer::GetHeight() const // FUNCTION: SHH 0x11178de0
{
	return m_movieHeight;
}


// Returns the number of frames in the movie, or 0 until it has been opened or previewed.
unsigned int TRndMoviePlayer::GetNumFrames() const // FUNCTION: SHH 0x11178e00
{
	return m_movieNumFrames;
}


// Returns the movie's frames per second, or 0 until it has been opened or previewed.
float TRndMoviePlayer::GetFrameRate() const // FUNCTION: SHH 0x11178e20
{
	return m_movieFramerate;
}


// Returns the frame number noted at the last movie update, counted from 1; 0 before the movie is opened.
unsigned int TRndMoviePlayer::GetCurrentFrameNumber() const // FUNCTION: SHH 0x11178e40
{
	return m_movieCurrentFrameNum;
}


// Returns the texture with the finished current frame, or null for a full-screen movie or one that isn't open.
TRndTexture* TRndMoviePlayer::GetCurrentFrame() // FUNCTION: SHH 0x11178e60
{
	return m_pFinalCompositeTexture;
}








// Compiler-generated in this object:
// FUNCTION: SHH 0x11179c20 ??_GTRndMoviePlayer@@UAEPAXI@Z

// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11179c60 ?Clear@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAEXXZ
// FUNCTION: SHH 0x11179cd0 ?Remove@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAE?AUiterator@1@ABQAUTRndMoviePlayerPlatformSpecificData@@@Z
// FUNCTION: SHH 0x11179d50 ?PushBack@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAEXABQAUTRndMoviePlayerPlatformSpecificData@@@Z
// FUNCTION: SHH 0x11179de0 ?Clear@?$TSList@PAUTRndMoviePlayer@@@@QAEXXZ
// FUNCTION: SHH 0x11179e50 ?Remove@?$TSList@PAUTRndMoviePlayer@@@@QAE?AUiterator@1@ABQAUTRndMoviePlayer@@@Z
// FUNCTION: SHH 0x11179ed0 ?PushBack@?$TSList@PAUTRndMoviePlayer@@@@QAEXABQAUTRndMoviePlayer@@@Z
// FUNCTION: SHH 0x11179f60 ?Clear@?$TSList@PAUTRndTexture@@@@QAEXXZ
// FUNCTION: SHH 0x11179fd0 ?PushBack@?$TSList@PAUTRndTexture@@@@QAEXABQAUTRndTexture@@@Z
// FUNCTION: SHH 0x1117a060 ?Remove@?$TSList@PAUTRndMoviePlayerPlatformSpecificData@@@@QAE?AUiterator@1@U21@@Z
// FUNCTION: SHH 0x1117a170 ?Remove@?$TSList@PAUTRndMoviePlayer@@@@QAE?AUiterator@1@U21@@Z


