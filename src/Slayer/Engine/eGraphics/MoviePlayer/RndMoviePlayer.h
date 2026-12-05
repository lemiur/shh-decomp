#ifndef RNDMOVIEPLAYER_H
#define RNDMOVIEPLAYER_H

#include "RndPlaybackInterface.h"
#include "Bink.h"

struct TRndMoviePlayerPlatformSpecificData
{
	BINK* m_BinkHandle;
	BINKFRAMEBUFFERS m_BinkBuffers;
	TRndTexture* m_PtrMovieFrame[2][4];
	bool m_bHasAlpha;
	unsigned int m_textureSizes[4];
	unsigned int m_Status;
	unsigned int m_ReferenceCount;
	TRndMoviePlayer* m_pParent;
	TRndTexture* m_pDecodeTextures[4]; // Inferred name for the PC decode textures.

	TRndMoviePlayerPlatformSpecificData();
	~TRndMoviePlayerPlatformSpecificData();
	void Open(const char* pFilename, bool bSoundEnabled, bool bOpenFromMemoryFile);
	void Close();
	void Play();
	void Pause();
	void Seek(unsigned int frameNum);
	void SetVolume(unsigned int track, float volume);
	static void OpenPreview(const char* pFilename, unsigned int& width, unsigned int& height, unsigned int& numFrames, float& frameRate, bool bOpenFromMemoryFile);
	unsigned int GetWidth() const;
	unsigned int GetHeight() const;
	unsigned int GetNumFrames() const;
	float GetFrameRate() const;
	unsigned int GetCurrentFrameNumber() const;
	unsigned int GetFinishedFrameID();
	void DecodeNextFrame();
	void PrintUsageInformation();
private:
	void AllocateTexturesForBink();
	void LockTexturesForBink();
	void UnlockTexturesForBink();
	void CopyDecompressedFrameToRenderableFrame();
};
struct TRndPShader;

struct TRndMoviePlayerTextureFrame
{
	TRndMoviePlayerTextureFrame();
	TRndTexture* RenderedFrame[4];
};

struct TRndMoviePlayer : public TRndPlaybackInterface
{
	TRndMoviePlayer();
	virtual ~TRndMoviePlayer();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void Play();
	virtual void Pause();
	virtual void Seek(unsigned int frameNum);
	virtual void Seek(float time);
	virtual void Loop(bool enable);
	virtual bool IsPlaying();
	virtual bool IsPaused();
	virtual bool IsPlaybackDone();
	virtual void SetVolumeAllTracks(float volume);
	void SetFilenameToOpen(const char* pFilename);
	void SetMemoryFileToOpen(const void* pMemoryFile);
	virtual unsigned int GetWidth() const;
	virtual unsigned int GetHeight() const;
	virtual unsigned int GetNumFrames() const;
	virtual float GetFrameRate() const;
	virtual unsigned int GetCurrentFrameNumber() const;
	virtual TRndTexture* GetCurrentFrame();
protected:
	void OpenPreview();
	virtual void Open();
	virtual void Close();
private:
	friend struct TRndPlaybackInterface;
	friend struct TRndMaterial_MoviePlayback;
	friend struct TRndDeviceManager;
	unsigned int m_playerCommand;
	char* m_movieFilename;
	bool m_bOpenFromMemory;
	const void* m_pMemoryFile;
	unsigned int m_seekToFrameNumber;
	float m_currentVolume;
	TRndMoviePlayerTextureFrame m_currentFrame;
	TRndTexture* m_pFinalCompositeTexture;
	bool m_bLoop;
	unsigned int m_movieWidth;
	unsigned int m_movieHeight;
	unsigned int m_movieNumFrames;
	float m_movieFramerate;
	unsigned int m_movieCurrentFrameNum;
	bool bDoNotRemoveFromGlobalList;
	TRndMoviePlayerPlatformSpecificData* m_pPlatformSpecficData;
	virtual void RenderIntoBackBuffer();
	void RenderFinalCompositeFrame(TRndMoviePlayerTextureFrame& componentFrames, TRndTexture* pOutputCompositeFrame, bool bHasAlpha);
	static TRndPShader* m_pPxlShader_RenderCompositeMovieFrame;
	static TRndPShader* m_pPxlShader_RenderCompositeMovieFrameNoAlpha;
	static TSList<TRndMoviePlayer *>* m_pMoviePlayerList;
	static TSList<TRndMoviePlayerPlatformSpecificData *>* m_pPlatformSpecficDataList;
	static TSList<TRndTexture *>* m_pTexturesToBeDeletedList;
	static void OnMapLoad();
	static void OnMapUnload();
	static void Init();
	static void Shutdown();
	static void BinkDummyOpen();
	static void FreeGlobals();
	static bool m_bAllIOIsSuspended;
	static void SynchronizeAndUpdateMovies();
	static void DecodeNextFrame();
	static void RenderAllCompositeFrames();
	static void DeleteDeferredTextures();
	static unsigned int GetLowestFilledIOBufferPercentage();
	static void SetSuspendAllMovieIO(bool bSuspend);
	static bool AreThereActiveMoviesPlaying();
};

#endif
