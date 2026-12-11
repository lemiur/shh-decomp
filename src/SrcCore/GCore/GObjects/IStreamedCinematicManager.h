#ifndef ISTREAMEDCINEMATICMANAGER_H
#define ISTREAMEDCINEMATICMANAGER_H

#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../GSound.h"
#include "IEntity.h"
#include "../../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXEventMapper.h"

struct ICharacter;
struct IObject;
struct TGMMesh;
struct TGMAnimMesh;
struct TFXHandle;
struct TRndMaterial;
struct TRndTexture;
struct TXMLPropertyFormatter;

struct TCinMeshRenderLink
{
	TCinMeshRenderLink() {}
	void XML_Serialize(TXMLPropertyFormatter& formatter);
	TIDString GetSubMeshName() const { return TIDString(m_subMeshName); } // FUNCTION: SHH 0x10772b80

private:
	TString m_subMeshName;
};

struct TTextureHintRecord
{
	TResource<TRndMaterial> m_material;
	TResource<TRndTexture> m_texture;
	int m_TextureIndex;
};

struct TFXRecord
{
	TFXRecord(const char* refID, TFXHandle* pFX) : m_refID(refID), m_pFX(pFX) {}

	TString m_refID;
	TFXHandle* m_pFX;
};

struct TStreamedCinematicObject
{
	ICharacter* m_pCharacter;
	IObject* m_pObject;
	TGMMesh* m_mesh;
	TGMAnimMesh* m_pAnimMesh;
	short m_idxAnim;
	bool m_startGhosted;
	bool m_startAnimGhosted;
	bool m_endGhosted;
	bool m_renderDisabled;
	bool m_loadedFromFile;
	bool m_setPositionAtStartup;
	float m_savedScale;
	int m_headerIndex;
	void* m_hAnim;
	TIDString m_name;
	TArray<TFXRecord> m_fxList;
	TArray<TTextureHintRecord> m_textureHints;
	TStreamedCinematicObject();
	~TStreamedCinematicObject();
};

struct IStreamedCinematicManager;

struct TCineMusic
{
	TCineMusic();
	~TCineMusic();
	void Init(IStreamedCinematicManager* manager, const char* name, bool bAutoPlay);
	void Reset();
	void Play();
	void Stop();
	bool ReadyToStart(float elapsed);
	void StoreVolume();
	void RestoreVolume();
	void AdjustElapsed(float time, float& elapsed, float& m_audioTimeElapsedLastFrame);

	float m_fSavedVolumeMusic;
	IStreamedCinematicManager* m_manager;
	GSound mSound;
	const char* m_name;
	unsigned int m_audioHandle;
	unsigned int m_fadeBus;
	float m_fTimeWaitedForMusic;
	bool m_bAutoPlay;
	bool m_MusicStarted;
};

struct TStreamCinematicStatus;
struct TAnimatedCinematicData;
struct IDirector;
struct TCinEventManager;
namespace HavokAnimationAPI { struct THavokAnimData; extern bool g_bHackMakeAllTrackWeights1; }

struct IStreamedCinematicManager : public IEntity
{
	INSTANCE_DECLARE(IStreamedCinematicManager, IEntity, false)
	IStreamedCinematicManager();
	virtual ~IStreamedCinematicManager();
	virtual void PreCache();
	virtual int GetAnimSize();
	virtual bool Init();
	virtual void InitInLevel();
	virtual bool InitFinal();
	void FreeAnims();
	virtual void CleanData();
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void Tick(const TGTickParams& params);
	void CinObjects_SetShot(int shotIndex);
	void CinObjects_Elapse(float& startFrameShotElapsed, float thisFrameElapsed, float thisTickOnly);
	void ElapseCamera(int iShotIndex, float fElapsed);
	TResource<HavokAnimationAPI::THavokAnimData> QueryObjectTargetMatrix(int iObjectIndex, int iShotIndex, float time, bool isSkinned, TMatrix4& matrix);
	bool HasCinematic() const { return !m_strCinematicStream.IsEmpty(); } // istreamedcinematicmanager.h:124
	bool IsCinematicLoaded() const;
	void Pre_ElapseDirector();
	void InitializeObjects();
	void PreCacheStreamedCinematic();
	void ClearStreamedCinematic();
	void InitStreamedCinematic();
	bool PlayStreamedCinematic();
	virtual void StopStreamedCinematic(bool skipAll, bool allowLoop, bool bDeleting);
	virtual void Event_CineEnd();
	void SetCameraTransformOffset(const TMatrix4& offset);
	bool IsPlaying() const { return m_isPlaying; } // istreamedcinematicmanager.h:143
	void GetPlayInfo(TStreamCinematicStatus& status);
	static IStreamedCinematicManager* IsStreamingCinePlaying();
	static bool IsSubtitleActive();
	virtual int GetStreamedCinematicLength();
	virtual bool Played() { return m_played; }
	static void AddDeletableMesh(TGMMesh* pMesh) { s_dpMeshesToDelete.Add(pMesh); }
	TStreamedCinematicObject* FindObject(const TIDString& meshName) const;
	void HideObject(const TIDString& meshName, bool hide); bool LoadMesh(const TIDString& meshName, const char* targetName, const char* subMesh, const char* textureSuffix, bool isMesh, const TArray<TCinMeshRenderLink>& renderLinks, bool startGhosted, bool startAnimGhosted, bool endGhosted, bool disableStreaming, TString); bool AssignMeshInstance(const TIDString& meshName, IObject* pInstance, bool endGhosted); bool SetMeshInstanceToFinalPosition(const TIDString& meshName, const TString& instanceName); void LoadFX(const TIDString& meshName, TFXHandle* pFX, const char* refID, const TVector& offset, const TVector& rotationDegrees, const TIDString& attachmentName);
	bool ContainsCameraData();
	int GetCineSize();
	int GetCurrentTick() const { return m_iTick; }
	float GetTickCount() const { return m_iTime; }
protected:
	virtual void UpdateStreamCheck(float fElapsed);
	virtual void OnStreamsBegin();
	virtual void OnStreamsStop();
public:
	TString m_strCinematicStream;
	TString m_strCinematicAudioOverride; // PC only, property Cinematic Audio Name Override
	bool m_bMuteMusicBus;
	bool m_bMuteAmbianceBus;
	bool m_bMuteExplosionsBus;
	bool m_bMuteImpactsBus;
	bool m_bMuteAllOtherBusses;
	bool m_streamLevelDataWhilePlaying;
	bool m_skipStream;
	volatile bool m_isCinematicLoaded; // volatile: X360 PDB declaration
	bool unk230; // PC only
	IStreamedCinematicManager* m_pStreamingCinToSkipIfSkipped;
	bool m_abortedCinematicByPredecessor;
	static TArray<IStreamedCinematicManager *> s_dCurrentlyPlaying;
	static bool IsCameraControlledCinePlaying();
	static void ClearDeletableMeshes();
	void StopControllingCamera();
	float GetLastFOV();
	int GetCinematicOrder() const { return m_cinematicOrder; }
	bool IsAssetDataValid() const { return m_assetData.IsPtrValid(); }
protected: friend struct TConsoleDebugDisplayStreamCinematic;
	float m_LastFOV;
	bool m_bShouldControlCamera;
	bool m_WasGodModeOn;
	int m_cineSize; // PC only, cached by GetCineSize
	int m_iTick;
	float m_iTime;
	float m_fracTick;
	float m_iTime_LastFrame;
	float m_iTime_ThisShot;
	int m_iShotIndex;
	float m_audioTimeElapsedLastFrame;
	bool m_ghostNonActors;
	bool m_isStreamedCinematic;
	bool m_dynamicLoad;
	float m_dynamicLoadPredecessorWaitTime;
	IDirector* m_directorToLoadAfter;
	bool m_retriggerable;
	bool m_looping;
	float m_rFOV;
	bool m_played;
	int m_playingIndex;
	int m_cine_ticks;
	TArray<int> m_ghostedNPCs;
	bool m_bAutoPlaySoundTrack;
	bool m_bMuteGameAudio;
	TMatrix4 m_cameraTransform;
	bool m_cameraTransformIsSet;
	bool m_resetCameraOnEnd;
	TArray<TMovieSubtitleManager::TLineEntry> m_subtitleLines;
	int m_currentSubtitleNdx;
	int m_cinematicOrder;
	struct TUnfoundObject
	{
		TUnfoundObject(int index, const TString& name) : m_index(index), m_name(name) {}
		int m_index;
		TString m_name;
	};
	TArray<IStreamedCinematicManager::TUnfoundObject> m_dUnfoundObjects;
	TCineMusic m_cineMusic;
	bool m_bWaitingForStreams;
	float m_fTimeWaitedForStreamedCinematicToLoad;
	int m_charPlayingCinematicDelay;
	bool m_WasPaused;
	int m_fileSeek;
	TCinEventManager* m_pEventManager;
	void LoadEventManager(const TString& resource);
	void PreCacheEventManager(const TString& resource);
	bool m_isPlaying;
	TResource<TAnimatedCinematicData> m_assetData;
	TArray<TStreamedCinematicObject> m_dObject;
	bool m_cameraControlledCine;
	static int m_cameraControlledCineCount;
	static int s_numToInitialize;
private: friend struct ICinematicLoader;
	static TArray<TGMMesh*> s_dpMeshesToDelete;
	void InitCinematic();
	bool LoadAnims();
	void SetDependencyFlags(TResource_Base* resource, unsigned int flags);

public:
	bool ReserveMeshInstance(const TIDString& meshName, bool setPositionAtStartup, const TString& instanceName);
	void TriggerFX(const TIDString& meshName, const char* refID, EParticleEventMsg msg);
};

#endif
