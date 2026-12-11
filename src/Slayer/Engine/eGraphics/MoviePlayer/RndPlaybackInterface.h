#ifndef RNDPLAYBACKINTERFACE_H
#define RNDPLAYBACKINTERFACE_H

#include "../../../Standard/StdColor.h"

struct TRndImmGeometry;
struct TRndTexture;
struct TRndMoviePlayer;
template <class T> struct THash;
template <class T> struct TSList;
struct TRndMaterial_MoviePlayback;
template <class T> struct TResource;
struct TRndMaterial;

struct TRndPlaybackInterface
{
	static void PrepareMemoryFileMovie(void* pMemoryFile, unsigned int fileSize);
	static TRndPlaybackInterface* LoadMovie(const char* pMovieFilename, bool bLoadFullScreenMovie, bool bPlayBehindUI);
	static TRndPlaybackInterface* LoadMovieFromMemoryFile(const void* pMemoryFile, bool bLoadFullScreenMovie, bool bPlayBehindUI);
	static TRndPlaybackInterface* GetFullscreenPlaybackInterface();
	static TRndImmGeometry* GetFullscreenQuadGeometry();
	static void SetEnabledPlaybackForAllMovies(bool enable);
	static void Free(TRndPlaybackInterface* pPlaybackInterfaceToFree);
	static void OnMapUnload();
	virtual void Play() = 0;
	virtual void Pause() = 0;
	virtual void Seek(unsigned int) = 0;
	virtual void Seek(float) = 0;
	virtual void Loop(bool) = 0;
	virtual bool IsPlaying() = 0;
	virtual bool IsPaused() = 0;
	virtual bool IsPlaybackDone() = 0;
	virtual void SetVolumeAllTracks(float) = 0;
	void SetTintColor(const TRGBA&);
	void SetTintAmount(float);
	void SetBrightness(float);
	void SetContrast(float);
	void SetAlphaMultiplier(float);
	void SetEnableAlphaBlend(bool);
	virtual unsigned int GetWidth() const = 0;
	virtual unsigned int GetHeight() const = 0;
	virtual unsigned int GetNumFrames() const = 0;
	virtual float GetFrameRate() const = 0;
	virtual unsigned int GetCurrentFrameNumber() const = 0;
	virtual TRndTexture* GetCurrentFrame() = 0;
	bool IsFullScreen();
	bool IsBehindUI();
	bool IsSoundEnabled() { return m_bSoundEnabled; }
	void SetSoundEnabled(bool enabled) { m_bSoundEnabled = enabled; }
protected:
	virtual void Open() = 0;
	virtual void Close() = 0;
	virtual void RenderIntoBackBuffer();
	TRndPlaybackInterface();
	virtual ~TRndPlaybackInterface();
	bool m_bIsFullScreen;
	bool m_bPlayBehindUI;
	bool m_bSoundEnabled;
	float m_tintAmount;
	float m_brightness;
	float m_contrast;
	TRGBA m_tintColor;
	float m_alpha;
	bool m_enableAlphaBlend;
	static void FreePrivate(TRndPlaybackInterface* pPlaybackInterfaceToFree);
private:
	static void Init();
	friend struct TRndDeviceManager;
	static void Shutdown();
	static void AddDeferredData();
	static void DeleteDeferredData();
	static void SynchronizeForMultithreading();
	static TRndMoviePlayer* CreateMovieInterfacePrivate(bool bLoadFullScreenMovie, bool bPlayBehindUI);
	static void CreateMoviePlaybackQuadAndMaterial();
	static void DeleteMoviePlaybackQuadAndMaterial();
	static THash<TRndPlaybackInterface *>* m_pDataHash;
	static TSList<TRndPlaybackInterface *>* m_pDataToBeAdded;
	static TSList<TRndPlaybackInterface *>* m_pDataToBeDeleted;
	static TRndPlaybackInterface* m_pFullscreenMovieInterface;
	static TRndImmGeometry* m_pFullscreenMovieQuad;
	static TRndMaterial_MoviePlayback* m_pFullscreenMovieMaterial;
	static TResource<TRndMaterial> m_pFullscreenMovieMaterialResource;
	static unsigned int m_globalPlaybackInterfaceFlags;
};

#endif
